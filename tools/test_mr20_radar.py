#!/usr/bin/env python3
"""
================================================================================
OpenMotorBridge - Wheeltec MR20 77-GHz mmWave Radar Hardware Live Tester
================================================================================
Tests and visualizes live target streams from Wheeltec MR20 mmWave Radar sensors
connected via USB-to-UART serial adapters (e.g., CP2102, FTDI, CH340).

Features:
  - Live ANSI Radar Dashboard (Target distance, closing speed, azimuth, TTC, BSD)
  - Visual ASCII Radar Horizon Display (Left/Center/Right threat cones)
  - Native POSIX serial fallback (works out-of-the-box on macOS without pip install)
  - Supports Raw Wheeltec MR20 (0xAA 0x55) and OMB Sub-MCU (0x5A 0xA5) protocols
  - Dual-Sensor Support (monitor both radar sensors concurrently)
  - Hex stream inspector for reverse-engineering & protocol verification
================================================================================
"""

import sys
import os
import glob
import time
import struct
import argparse
import threading
from typing import Optional, List, Dict, Tuple

# Try importing pyserial, fall back to native POSIX termios
try:
    import serial
    HAVE_PYSERIAL = True
except ImportError:
    HAVE_PYSERIAL = False
    import termios
    import fcntl
    import select


# -----------------------------------------------------------------------------
# Color Codes & Terminal Helpers
# -----------------------------------------------------------------------------
CLR_RESET   = "\033[0m"
CLR_BOLD    = "\033[1m"
CLR_RED     = "\033[91m"
CLR_GREEN   = "\033[92m"
CLR_YELLOW  = "\033[93m"
CLR_BLUE    = "\033[94m"
CLR_MAGENTA = "\033[95m"
CLR_CYAN    = "\033[96m"
CLR_WHITE   = "\033[97m"
CLR_BG_RED  = "\033[41m\033[97m"
CLR_BG_YEL  = "\033[43m\033[30m"
CLR_CLEAR_SCREEN = "\033[2J\033[H"


# -----------------------------------------------------------------------------
# Protocol Constants
# -----------------------------------------------------------------------------
MR20_SYNC_1       = 0xAA
MR20_SYNC_2       = 0x55
MR20_TYPE_TARGETS = 0x01

OMB_SYNC_1        = 0x5A
OMB_SYNC_2        = 0xA5
OMB_TYPE_TELEMETRY= 0x10


# -----------------------------------------------------------------------------
# Serial Port Abstraction (pyserial OR native POSIX termios)
# -----------------------------------------------------------------------------
class SerialDevice:
    def __init__(self, port: str, baudrate: int = 115200, timeout: float = 0.1):
        self.port = port
        self.baudrate = baudrate
        self.timeout = timeout
        self.ser = None
        self.fd = None

    def open(self):
        if HAVE_PYSERIAL:
            self.ser = serial.Serial(self.port, self.baudrate, timeout=self.timeout)
            return

        # Native macOS/Linux POSIX termios fallback
        self.fd = os.open(self.port, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
        attrs = termios.tcgetattr(self.fd)

        # Set baudrate
        baud_map = {
            9600: termios.B9600,
            19200: termios.B19200,
            38400: termios.B38400,
            57600: termios.B57600,
            115200: termios.B115200,
            230400: getattr(termios, 'B230400', termios.B115200)
        }
        baud = baud_map.get(self.baudrate, termios.B115200)
        attrs[4] = baud # ispeed
        attrs[5] = baud # ospeed

        # 8N1, Raw Input
        attrs[0] &= ~(termios.IGNBRK | termios.BRKINT | termios.PARMRK | termios.ISTRIP |
                      termios.INLCR | termios.IGNCR | termios.ICRNL | termios.IXON)
        attrs[1] &= ~termios.OPOST
        attrs[2] &= ~(termios.CSIZE | termios.PARENB)
        attrs[2] |= (termios.CS8 | termios.CREAD | termios.CLOCAL)
        attrs[3] &= ~(termios.ECHO | termios.ECHONL | termios.ICANON | termios.ISIG | termios.IEXTEN)

        # Timeout settings
        attrs[6][termios.VMIN] = 0
        attrs[6][termios.VTIME] = int(self.timeout * 10)

        termios.tcsetattr(self.fd, termios.TCSANOW, attrs)

    def read(self, size: int = 512) -> bytes:
        if HAVE_PYSERIAL and self.ser:
            return self.ser.read(size)
        
        if self.fd is not None:
            r, _, _ = select.select([self.fd], [], [], self.timeout)
            if r:
                try:
                    return os.read(self.fd, size)
                except OSError:
                    return b""
        return b""

    def write(self, data: bytes):
        if HAVE_PYSERIAL and self.ser:
            self.ser.write(data)
        elif self.fd is not None:
            os.write(self.fd, data)

    def close(self):
        if HAVE_PYSERIAL and self.ser:
            self.ser.close()
            self.ser = None
        if self.fd is not None:
            os.close(self.fd)
            self.fd = None


# -----------------------------------------------------------------------------
# Port Autodetection
# -----------------------------------------------------------------------------
def find_available_serial_ports() -> List[str]:
    """Scans for potential USB-Serial converter ports on macOS / Linux."""
    patterns = [
        "/dev/cu.usbserial*",
        "/dev/cu.wchusbserial*",
        "/dev/cu.SLAB_USBtoUART*",
        "/dev/cu.usbmodem*",
        "/dev/ttyUSB*",
        "/dev/ttyACM*"
    ]
    ports = []
    for pat in patterns:
        ports.extend(glob.glob(pat))
    return sorted(list(set(ports)))


# -----------------------------------------------------------------------------
# Radar Target Model
# -----------------------------------------------------------------------------
class RadarTarget:
    def __init__(self, target_id: int, distance_m: float, rel_speed_mps: float, azimuth_deg: float, snr: int):
        self.id = target_id
        self.distance_m = distance_m
        self.rel_speed_mps = rel_speed_mps # Negative = approaching
        self.rel_speed_kmh = rel_speed_mps * 3.6
        self.azimuth_deg = azimuth_deg     # Negative = Left, Positive = Right
        self.snr = snr

        # Time-to-collision (TTC)
        if self.rel_speed_mps < -0.5 and self.distance_m > 0:
            self.ttc_s = self.distance_m / abs(self.rel_speed_mps)
        else:
            self.ttc_s = 99.9

        # Threat classification
        if self.ttc_s < 1.5:
            self.threat = "RED"
        elif self.ttc_s < 3.0:
            self.threat = "AMBER"
        else:
            self.threat = "CLEAR"

        # Blind Spot Detection (BSD: < 15 m and outside +/- 3° center)
        self.bsd_left = (self.distance_m < 15.0 and self.azimuth_deg < -3.0)
        self.bsd_right = (self.distance_m < 15.0 and self.azimuth_deg > 3.0)


# -----------------------------------------------------------------------------
# Frame Parsers
# -----------------------------------------------------------------------------
def parse_mr20_buffer(buf: bytes) -> Tuple[List[RadarTarget], bytes]:
    """
    Parses Wheeltec MR20 raw frames:
      Byte 0: 0xAA (Sync 1)
      Byte 1: 0x55 (Sync 2)
      Byte 2: Length
      Byte 3: Type (0x01 = Targets)
      Byte 4: Target Count
      Followed by N * 8 Bytes: [ID(1), Dist(2), Speed(2), Angle(2), SNR(1)]
    """
    targets = []
    idx = 0

    while idx < len(buf) - 4:
        # Search for MR20 header 0xAA 0x55
        if buf[idx] == MR20_SYNC_1 and buf[idx + 1] == MR20_SYNC_2:
            frame_len = buf[idx + 2]
            frame_type = buf[idx + 3]

            if idx + frame_len > len(buf):
                # Incomplete frame, wait for more data
                break

            if frame_type == MR20_TYPE_TARGETS:
                target_count = buf[idx + 4]
                if target_count > 8:
                    target_count = 8

                for t in range(target_count):
                    offset = idx + 5 + (t * 8)
                    if offset + 8 <= idx + frame_len:
                        tid = buf[offset]
                        # Try Big-Endian first (Wheeltec MR20 default: 0.1m, 0.1m/s, 0.1deg)
                        dist_raw = (buf[offset + 1] << 8) | buf[offset + 2]
                        speed_raw = struct.unpack(">h", bytes([buf[offset + 3], buf[offset + 4]]))[0]
                        angle_raw = struct.unpack(">h", bytes([buf[offset + 5], buf[offset + 6]]))[0]
                        snr = buf[offset + 7]

                        # Check if Little-Endian makes more sense (if dist_raw > 1500 = 150m)
                        if dist_raw > 1500:
                            dist_raw = (buf[offset + 2] << 8) | buf[offset + 1]
                            speed_raw = struct.unpack("<h", bytes([buf[offset + 3], buf[offset + 4]]))[0]
                            angle_raw = struct.unpack("<h", bytes([buf[offset + 5], buf[offset + 6]]))[0]

                        dist_m = dist_raw * 0.1
                        speed_mps = speed_raw * 0.1
                        angle_deg = angle_raw * 0.1

                        targets.append(RadarTarget(tid, dist_m, speed_mps, angle_deg, snr))

                # Frame successfully parsed, advance index
                buf = buf[idx + frame_len:]
                idx = 0
                return targets, buf

            idx += 1
        elif buf[idx] == OMB_SYNC_1 and buf[idx + 1] == OMB_SYNC_2:
            # Sub-MCU Telemetry frame (0x5A 0xA5, 0x02, 0x10)
            if idx + 72 <= len(buf) and buf[idx + 2] == 0x02 and buf[idx + 3] == OMB_TYPE_TELEMETRY:
                count = buf[idx + 5]
                for t in range(min(count, 8)):
                    toff = idx + 11 + (t * 8)
                    tid = buf[toff]
                    dist_cm = struct.unpack("<H", buf[toff+1:toff+3])[0]
                    speed_cms = struct.unpack("<h", buf[toff+3:toff+5])[0]
                    azim_cdeg = struct.unpack("<h", buf[toff+5:toff+7])[0]
                    targets.append(RadarTarget(tid, dist_cm / 100.0, speed_cms / 100.0, azim_cdeg / 100.0, 100))
                buf = buf[idx + 72:]
                idx = 0
                return targets, buf
            idx += 1
        else:
            idx += 1

    # Keep remainder buffer if sync header found at the end
    return targets, buf[idx:]


# -----------------------------------------------------------------------------
# Visual ASCII Radar Horizon Display
# -----------------------------------------------------------------------------
def render_ascii_radar_scope(targets: List[RadarTarget]) -> str:
    """Renders a 60° rear-view ASCII radar scope."""
    # Scope grid: 5 distance bands (0-5m, 5-15m, 15-30m, 30-50m, 50-80m)
    # 7 azimuth sectors: [-60°..-30°] [-30°..-15°] [-15°..-3°] [-3°..+3°] [+3°..+15°] [+15°..+30°] [+30°..+60°]
    grid = [["   " for _ in range(7)] for _ in range(5)]

    for t in targets:
        # Distance row (0 = close, 4 = far)
        if t.distance_m <= 5.0:
            r = 0
        elif t.distance_m <= 15.0:
            r = 1
        elif t.distance_m <= 30.0:
            r = 2
        elif t.distance_m <= 50.0:
            r = 3
        else:
            r = 4

        # Azimuth col
        if t.azimuth_deg < -30.0:
            c = 0
        elif t.azimuth_deg < -15.0:
            c = 1
        elif t.azimuth_deg < -3.0:
            c = 2
        elif t.azimuth_deg <= 3.0:
            c = 3 # Dead center
        elif t.azimuth_deg <= 15.0:
            c = 4
        elif t.azimuth_deg <= 30.0:
            c = 5
        else:
            c = 6

        # Symbol & color based on threat
        if t.threat == "RED":
            symbol = f"{CLR_BG_RED}#{t.id}{CLR_RESET}"
        elif t.threat == "AMBER":
            symbol = f"{CLR_BG_YEL}#{t.id}{CLR_RESET}"
        else:
            symbol = f"{CLR_GREEN}•{t.id}{CLR_RESET}"

        grid[r][c] = symbol

    out = []
    out.append(f"   {CLR_BOLD}◄── BLIND SPOT LEFT ──┤       CENTER       ├── BLIND SPOT RIGHT ──►{CLR_RESET}")
    out.append(f"   [-60°..-30°] [-30°..-15°] [-15°..-3°] [-3°..+3°] [+3°..+15°] [+15°..+30°] [+30°..+60°]")
    out.append("  ┌───────────┬───────────┬──────────┬────────┬──────────┬───────────┬───────────┐")
    ranges = [" 0- 5m ", " 5-15m ", "15-30m ", "30-50m ", "50-80m "]
    for r in range(5):
        cells = " │ ".join(grid[r])
        out.append(f"{ranges[r]}│    {cells}    │")
    out.append("  └───────────┴───────────┴──────────┴────────┴──────────┴───────────┴───────────┘")
    out.append(f"                                   {CLR_CYAN}[MOTORRAD HECK]{CLR_RESET}")
    return "\n".join(out)


# -----------------------------------------------------------------------------
# Main Dashboard Loop
# -----------------------------------------------------------------------------
def run_radar_monitor(port: str, baudrate: int, log_mode: bool, hex_mode: bool, label: str = "Radar"):
    print(f"{CLR_CYAN}Connecting to {label} on {port} @ {baudrate} baud...{CLR_RESET}")
    try:
        dev = SerialDevice(port, baudrate=baudrate, timeout=0.05)
        dev.open()
    except Exception as e:
        print(f"{CLR_RED}Failed to open port {port}: {e}{CLR_RESET}")
        return

    buffer = b""
    frame_count = 0
    last_print = 0.0

    print(f"{CLR_GREEN}✓ Connected! Listening for Wheeltec MR20 mmWave frames...{CLR_RESET}")
    if not log_mode and not hex_mode:
        time.sleep(0.5)

    try:
        while True:
            chunk = dev.read(256)
            if chunk:
                buffer += chunk

                if hex_mode:
                    hex_str = " ".join(f"{b:02X}" for b in chunk)
                    print(f"[{label}] {hex_str}")
                    continue

                targets, buffer = parse_mr20_buffer(buffer)

                now = time.time()
                # Update display at max ~20 Hz
                if (targets or (now - last_print > 0.5)) and not hex_mode:
                    last_print = now
                    frame_count += 1

                    bsd_left_active = any(t.bsd_left for t in targets)
                    bsd_right_active = any(t.bsd_right for t in targets)
                    max_threat = "CLEAR"
                    if any(t.threat == "RED" for t in targets):
                        max_threat = "RED"
                    elif any(t.threat == "AMBER" for t in targets):
                        max_threat = "AMBER"

                    if log_mode:
                        t_summary = ", ".join([f"ID={t.id}: {t.distance_m:.1f}m ({t.rel_speed_kmh:+.1f}km/h, {t.azimuth_deg:+.1f}°)" for t in targets])
                        print(f"[{time.strftime('%H:%M:%S')}] [{label}] Targets={len(targets)} | Threat={max_threat} | BSD=[L:{bsd_left_active}|R:{bsd_right_active}] | {t_summary}")
                    else:
                        # Full Terminal Dashboard
                        sys.stdout.write(CLR_CLEAR_SCREEN)
                        print(f"{CLR_BOLD}================================================================================")
                        print(f"  📡 OpenMotorBridge - Wheeltec MR20 77-GHz mmWave Radar Monitor [{label}]")
                        print(f"  Port: {port} | Baud: {baudrate} | Frames: {frame_count} | Targets Detected: {len(targets)}")
                        print(f"================================================================================{CLR_RESET}\n")

                        # BSD Alert Banner
                        bsd_l_banner = f"{CLR_BG_RED} ◄◄ LEFT BLIND SPOT ACTIVE  {CLR_RESET}" if bsd_left_active else f"{CLR_GREEN} [L-BSD CLEAR] {CLR_RESET}"
                        bsd_r_banner = f"{CLR_BG_RED}  RIGHT BLIND SPOT ACTIVE ►► {CLR_RESET}" if bsd_right_active else f"{CLR_GREEN} [R-BSD CLEAR] {CLR_RESET}"
                        threat_color = CLR_BG_RED if max_threat == "RED" else (CLR_BG_YEL if max_threat == "AMBER" else CLR_GREEN)
                        print(f"   {bsd_l_banner}      Threat: {threat_color} {max_threat} {CLR_RESET}      {bsd_r_banner}\n")

                        # Visual Radar Scope
                        print(render_ascii_radar_scope(targets))
                        print("")

                        # Targets Table
                        print(f"{CLR_BOLD}  ID   Distance      Rel. Speed          Azimuth       TTC        Threat   Blind-Spot{CLR_RESET}")
                        print("  ─────────────────────────────────────────────────────────────────────────────")
                        if not targets:
                            print(f"  {CLR_WHITE}No mmWave clusters or targets detected in field of view (Clear road).{CLR_RESET}")
                        else:
                            for t in targets:
                                speed_arrow = "🔴 ◄" if t.rel_speed_mps < -0.5 else ("🟢 ►" if t.rel_speed_mps > 0.5 else "  ═")
                                dir_arrow = "◀ L" if t.azimuth_deg < -1.0 else ("▶ R" if t.azimuth_deg > 1.0 else "  ▲")
                                ttc_str = f"{t.ttc_s:.1f} s" if t.ttc_s < 20.0 else "> 20 s"
                                threat_badge = f"{CLR_RED}CRITICAL{CLR_RESET}" if t.threat == "RED" else (f"{CLR_YELLOW}WARNING{CLR_RESET}" if t.threat == "AMBER" else f"{CLR_GREEN}CLEAR{CLR_RESET}")
                                bsd_str = f"{CLR_RED}LEFT{CLR_RESET}" if t.bsd_left else (f"{CLR_RED}RIGHT{CLR_RESET}" if t.bsd_right else "─")

                                print(f"  #{t.id:<3} {t.distance_m:>5.1f} m     {speed_arrow} {t.rel_speed_kmh:>+6.1f} km/h   {dir_arrow} {t.azimuth_deg:>+5.1f}°     {ttc_str:>6}     {threat_badge:<17} {bsd_str}")
                        print("  ─────────────────────────────────────────────────────────────────────────────")
                        print(f"\n{CLR_WHITE}[Tipp: Halte die Hand oder bewege dich vor dem Sensor, um Doppler & Distanz zu sehen!]{CLR_RESET}")
                        print(f"{CLR_WHITE}[Drücke Strg+C zum Beenden]{CLR_RESET}")
                        sys.stdout.flush()

            time.sleep(0.01)

    except KeyboardInterrupt:
        print(f"\n{CLR_YELLOW}Stopping monitor on {port}...{CLR_RESET}")
    finally:
        dev.close()


# -----------------------------------------------------------------------------
# Dual-Sensor Runner
# -----------------------------------------------------------------------------
def run_dual_monitor(port1: str, port2: str, baudrate: int):
    print(f"{CLR_CYAN}Starting Dual-Sensor Monitor on {port1} (Sensor 1) and {port2} (Sensor 2)...{CLR_RESET}")
    t1 = threading.Thread(target=run_radar_monitor, args=(port1, baudrate, True, False, "Radar-1 (Left/Main)"))
    t2 = threading.Thread(target=run_radar_monitor, args=(port2, baudrate, True, False, "Radar-2 (Right/Sec)"))
    t1.daemon = True
    t2.daemon = True
    t1.start()
    t2.start()

    try:
        while t1.is_alive() or t2.is_alive():
            time.sleep(0.5)
    except KeyboardInterrupt:
        print(f"\n{CLR_YELLOW}Terminating Dual-Sensor Monitor.{CLR_RESET}")


# -----------------------------------------------------------------------------
# CLI Entrypoint
# -----------------------------------------------------------------------------
def main():
    parser = argparse.ArgumentParser(
        description="Wheeltec MR20 77-GHz mmWave Radar Hardware Live Tester for OpenMotorBridge",
        formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument("-p", "--port", type=str, help="Serial port (e.g., /dev/cu.usbserial-10 or /dev/ttyUSB0)")
    parser.add_argument("-p2", "--port2", type=str, help="Second serial port for dual radar testing")
    parser.add_argument("-b", "--baud", type=int, default=115200, help="Baudrate (default: 115200)")
    parser.add_argument("-l", "--list", action="store_true", help="List all detected serial ports and exit")
    parser.add_argument("--log", action="store_true", help="Log mode (streaming single lines instead of full dashboard)")
    parser.add_argument("--hex", action="store_true", help="Raw hex inspector mode (prints raw byte stream)")

    args = parser.parse_args()

    available_ports = find_available_serial_ports()

    if args.list:
        print(f"\n{CLR_BOLD}Detected Serial Ports on System:{CLR_RESET}")
        if not available_ports:
            print(f"  {CLR_YELLOW}No USB-Serial adapters detected! Check USB connection.{CLR_RESET}")
        else:
            for p in available_ports:
                print(f"  {CLR_GREEN}• {p}{CLR_RESET}")
        print("")
        return

    # Port selection logic
    port = args.port
    port2 = args.port2

    if not port:
        if len(available_ports) == 1:
            port = available_ports[0]
            print(f"{CLR_GREEN}Auto-selected available port: {port}{CLR_RESET}")
        elif len(available_ports) == 2 and not port2:
            print(f"\n{CLR_BOLD}Two USB-Serial converters detected:{CLR_RESET}")
            print(f"  [1] {available_ports[0]}")
            print(f"  [2] {available_ports[1]}")
            print(f"  [D] Monitor BOTH simultaneously (Dual Mode)")
            choice = input(f"{CLR_CYAN}Select option (1, 2, or D) [Default: 1]: {CLR_RESET}").strip().upper()
            if choice == "D":
                port = available_ports[0]
                port2 = available_ports[1]
            elif choice == "2":
                port = available_ports[1]
            else:
                port = available_ports[0]
        elif len(available_ports) > 2:
            print(f"\n{CLR_YELLOW}Multiple ports found. Please specify with -p / --port:{CLR_RESET}")
            for p in available_ports:
                print(f"  {p}")
            return
        else:
            print(f"{CLR_RED}No USB-Serial adapters detected on system!{CLR_RESET}")
            print(f"Bitte stecke den USB-Serial-Adapter ein und prüfe mit: python3 tools/test_mr20_radar.py --list")
            return

    if port2:
        run_dual_monitor(port, port2, args.baud)
    else:
        run_radar_monitor(port, args.baud, args.log, args.hex)


if __name__ == "__main__":
    main()
