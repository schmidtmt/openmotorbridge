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
import array
import math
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
# Nanoradar / Wheeltec MR20 14-byte UART Frame (0xAA 0xAA ... 0x55 0x55)
NANO_SYNC_1           = 0xAA
NANO_SYNC_2           = 0xAA
NANO_TAIL_1           = 0x55
NANO_TAIL_2           = 0x55

NANO_MSG_SYS_STATUS   = 0x060A # System Status
NANO_MSG_TARGET_COUNT = 0x070B # Target Output Status
NANO_MSG_TARGET_INFO  = 0x070C # Target Output Information

# Legacy / Alternate Protocols
MR20_SYNC_1           = 0xAA
MR20_SYNC_2           = 0x55
MR20_TYPE_TARGETS     = 0x01

OMB_SYNC_1            = 0x5A
OMB_SYNC_2            = 0xA5
OMB_TYPE_TELEMETRY    = 0x10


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
        attrs[2] &= ~(termios.CSIZE | termios.PARENB | termios.CRTSCTS)
        attrs[2] |= (termios.CS8 | termios.CREAD | termios.CLOCAL)
        attrs[3] &= ~(termios.ECHO | termios.ECHONL | termios.ICANON | termios.ISIG | termios.IEXTEN)

        # Timeout settings
        attrs[6][termios.VMIN] = 0
        attrs[6][termios.VTIME] = int(self.timeout * 10)

        termios.tcsetattr(self.fd, termios.TCSANOW, attrs)
        termios.tcflush(self.fd, termios.TCIOFLUSH)

        # Assert DTR and RTS (some USB-UART chips hold buffer if deasserted)
        try:
            status = struct.pack('I', termios.TIOCM_DTR | termios.TIOCM_RTS)
            fcntl.ioctl(self.fd, termios.TIOCMBIS, status)
        except Exception:
            pass

        # High / Non-standard baudrates on macOS (e.g. 256000, 460800, 921600)
        if sys.platform == 'darwin' and self.baudrate not in (9600, 19200, 38400, 57600, 115200, 230400):
            # pySerial standard macOS ioctl: IOSSIOSPEED = 0x80045402 (_IOW('T', 2, speed_t))
            for ioss in (0x80045402, 0x80085402):
                try:
                    buf = array.array('i', [self.baudrate])
                    fcntl.ioctl(self.fd, ioss, buf, 1)
                    break
                except Exception:
                    try:
                        fcntl.ioctl(self.fd, ioss, struct.pack('Q', self.baudrate))
                        break
                    except Exception:
                        pass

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
        "/dev/cu.wch*",
        "/dev/cu.CH*",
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
# Radar Target Model & Plausibility Tracker
# -----------------------------------------------------------------------------
class RadarTarget:
    def __init__(self, target_id: int, distance_m: float, rel_speed_mps: float, azimuth_deg: float, snr: int, dist_long: float = 0.0, dist_lat: float = 0.0, raw_debug: str = ""):
        self.id = target_id
        self.distance_m = distance_m
        self.dist_long = dist_long
        self.dist_lat = dist_lat
        self.raw_debug = raw_debug
        self.rel_speed_mps = rel_speed_mps # Negative = approaching
        self.rel_speed_kmh = rel_speed_mps * 3.6
        self.azimuth_deg = azimuth_deg     # Negative = Left, Positive = Right
        self.snr = snr
        self.confirmed = False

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


class RadarTrack:
    """M-out-of-N persistence and spatial gating tracker."""
    def __init__(self, target: RadarTarget, now: float):
        self.id = target.id
        self.target = target
        self.hit_count = 1
        self.miss_count = 0
        self.confirmed = False
        self.last_seen = now
        self.prev_dist = target.distance_m

    def update(self, target: RadarTarget, now: float):
        self.hit_count = min(self.hit_count + 1, 20)
        self.miss_count = 0
        if self.hit_count >= 3:
            self.confirmed = True

        # Exponential moving average filter (alpha-beta smoothing)
        alpha_p = 0.65
        alpha_v = 0.50
        dist_long = alpha_p * target.dist_long + (1.0 - alpha_p) * self.target.dist_long
        dist_lat  = alpha_p * target.dist_lat  + (1.0 - alpha_p) * self.target.dist_lat
        vrel      = alpha_v * target.rel_speed_mps + (1.0 - alpha_v) * self.target.rel_speed_mps

        dist_euclid = math.hypot(dist_long, dist_lat)
        azimuth_deg = math.degrees(math.atan2(dist_lat, max(dist_long, 0.02)))

        self.prev_dist = self.target.distance_m
        self.last_seen = now
        self.target = RadarTarget(target.id, dist_euclid, vrel, azimuth_deg, target.snr, dist_long, dist_lat, target.raw_debug)
        self.target.confirmed = self.confirmed


# -----------------------------------------------------------------------------
# Frame Parsers
# -----------------------------------------------------------------------------
def parse_mr20_buffer(buf: bytes) -> Tuple[List[RadarTarget], bytes, bool, Optional[str]]:
    """
    Parses Nanoradar / Wheeltec MR20 raw frames:
      - 14-Byte Nanoradar Frame: [0xAA 0xAA] [MsgID(2)] [Payload(8)] [0x55 0x55]
      - Legacy Frame:  [0xAA 0x55] [Len(1)] [Type(1)] [Count(1)] ...
      - OMB Frame:     [0x5A 0xA5] [0x02] [0x10] ...
    Returns: (targets, remaining_buffer, valid_frame_parsed, status_string)
    """
    targets = []
    idx = 0

    while idx < len(buf) - 4:
        # 1. Nanoradar / Wheeltec 14-Byte Frame: 0xAA 0xAA ... 0x55 0x55
        if buf[idx] == NANO_SYNC_1 and buf[idx + 1] == NANO_SYNC_2:
            if idx + 14 > len(buf):
                # Incomplete 14-byte frame, wait for more data
                break

            if buf[idx + 12] == NANO_TAIL_1 and buf[idx + 13] == NANO_TAIL_2:
                msg_id = (buf[idx + 3] << 8) | buf[idx + 2]
                payload = buf[idx + 4 : idx + 12]
                rem_buf = buf[idx + 14:]

                msg_base = msg_id & 0x0FFF
                # 0x060A: Object List Status / Header
                if msg_base in (0x060A, 0x061A, 0x062A):
                    nof_objects = payload[0]
                    meas_count = payload[1]
                    status = f"Radar Online: {nof_objects} Objekte erfasst (Messzyklus #{meas_count})"
                    return [], rem_buf, True, status

                # 0x060B: Object General Information (Continental / Nanoradar 77GHz standard)
                elif msg_base in (0x060B, 0x061B, 0x062B):
                    tid = payload[0]
                    val64 = struct.unpack("<Q", payload)[0]
                    raw_dist_long = (val64 >> 8) & 0x1FFF   # 13 bits (0..8191)
                    raw_dist_lat  = (val64 >> 21) & 0x07FF  # 11 bits (0..2047)
                    raw_vrel_long = (val64 >> 32) & 0x03FF  # 10 bits (0..1023)

                    # Wheeltec MR20 mmWave Radar:
                    # 13-bit range (0..8191):
                    # Values >= 4000 use base 5000 (0.01m / 1 cm resolution)
                    # Values < 4000 use base 0 (0.01m / 1 cm resolution)
                    if raw_dist_long >= 5000:
                        dist_long = (raw_dist_long - 5000) * 0.01
                    elif raw_dist_long >= 4000:
                        dist_long = (raw_dist_long - 4000) * 0.01
                    else:
                        dist_long = raw_dist_long * 0.01

                    # Lateral position: 11-bit signed two's complement (-1024..+1023 cm)
                    # Sensor ISO convention (Continental / ARS408): +Y = Sensor-Left, -Y = Sensor-Right
                    if raw_dist_lat >= 1024:
                        signed_lat = raw_dist_lat - 2048
                    else:
                        signed_lat = raw_dist_lat
                    sensor_lat = signed_lat * 0.01

                    # Clean boundaries
                    dist_long = max(0.05, min(dist_long, 35.0))
                    if abs(sensor_lat) > 20.0:
                        sensor_lat = 0.0

                    # Coordinate Transformation: On a rear-mounted radar facing backwards,
                    # Sensor-Right (-Y) corresponds to driver's LEFT blind spot, and vice versa!
                    driver_lat = -sensor_lat  # Rear-facing motorcycle default

                    # Relative speed: offset 128 = 0.0 m/s (0.25 m/s per tick, negative = approaching)
                    vrel_long = (raw_vrel_long - 128) * 0.25
                    if abs(vrel_long) < 0.15:
                        vrel_long = 0.0

                    dist_euclid = math.hypot(dist_long, driver_lat)
                    azimuth_deg = math.degrees(math.atan2(driver_lat, max(dist_long, 0.02)))
                    raw_debug = f"L={raw_dist_long} Y={raw_dist_lat} V={raw_vrel_long}"

                    target = RadarTarget(tid, dist_euclid, vrel_long, azimuth_deg, 100, dist_long, driver_lat, raw_debug)
                    return [target], rem_buf, True, None

                # 0x060C: Object Quality Information
                elif msg_base in (0x060C, 0x061C, 0x062C):
                    return [], rem_buf, True, None

                # 0x070B: Nanoradar Target Count Status
                elif msg_base in (0x070B, 0x071B, 0x072B):
                    t_count = payload[0]
                    status = f"Target Status: {t_count} Ziele"
                    return [], rem_buf, True, status

                # 0x070C: Nanoradar Target Information
                elif msg_base in (0x070C, 0x071C, 0x072C):
                    tid = payload[0]
                    rcs_db = payload[1] * 0.5 - 50.0

                    # Range (cm / 0.01m)
                    dist_raw = (payload[2] << 8) | payload[3]
                    dist_m = dist_raw * 0.01
                    if dist_m > 120.0:
                        dist_raw_le = (payload[3] << 8) | payload[2]
                        if dist_raw_le * 0.01 <= 120.0:
                            dist_m = dist_raw_le * 0.01

                    # Azimuth Angle
                    angle_val = payload[4]
                    if angle_val > 180:
                        angle_deg = float(angle_val - 256)
                    elif angle_val > 90:
                        angle_deg = float(angle_val - 90)
                    elif angle_val > 0:
                        angle_deg = float(angle_val * 2 - 90)
                    else:
                        angle_deg = 0.0

                    # Doppler Velocity (closing speed)
                    vrel_raw = ((payload[5] & 0x07) << 8) | payload[6]
                    speed_mps = (vrel_raw * 0.05) - 35.0
                    if abs(speed_mps) > 70.0:
                        speed_mps = struct.unpack(">h", payload[5:7])[0] * 0.05

                    snr = payload[7]
                    target = RadarTarget(tid, dist_m, speed_mps, angle_deg, snr)
                    return [target], rem_buf, True, None

                else:
                    return [], rem_buf, True, f"Frame 0x{msg_id:04X}"

            idx += 1

        # 2. Legacy Raw Frame: 0xAA 0x55
        elif buf[idx] == MR20_SYNC_1 and buf[idx + 1] == MR20_SYNC_2:
            frame_len = buf[idx + 2]
            frame_type = buf[idx + 3]

            if idx + frame_len > len(buf):
                break

            if frame_type == MR20_TYPE_TARGETS:
                target_count = buf[idx + 4]
                if target_count > 8:
                    target_count = 8

                for t in range(target_count):
                    offset = idx + 5 + (t * 8)
                    if offset + 8 <= idx + frame_len:
                        tid = buf[offset]
                        dist_raw = (buf[offset + 1] << 8) | buf[offset + 2]
                        speed_raw = struct.unpack(">h", bytes([buf[offset + 3], buf[offset + 4]]))[0]
                        angle_raw = struct.unpack(">h", bytes([buf[offset + 5], buf[offset + 6]]))[0]
                        snr = buf[offset + 7]

                        if dist_raw > 1500:
                            dist_raw = (buf[offset + 2] << 8) | buf[offset + 1]
                            speed_raw = struct.unpack("<h", bytes([buf[offset + 3], buf[offset + 4]]))[0]
                            angle_raw = struct.unpack("<h", bytes([buf[offset + 5], buf[offset + 6]]))[0]

                        dist_m = dist_raw * 0.1
                        speed_mps = speed_raw * 0.1
                        angle_deg = angle_raw * 0.1
                        targets.append(RadarTarget(tid, dist_m, speed_mps, angle_deg, snr))

                buf = buf[idx + frame_len:]
                return targets, buf, True, None

            idx += 1

        # 3. Sub-MCU Telemetry frame (0x5A 0xA5, 0x02, 0x10)
        elif buf[idx] == OMB_SYNC_1 and buf[idx + 1] == OMB_SYNC_2:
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
                return targets, buf, True, None
            idx += 1
        else:
            idx += 1

    return targets, buf[idx:], False, None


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
# Baudrate Scanner
# -----------------------------------------------------------------------------
def scan_baudrates(port: str):
    """Scans common baudrates on the given port to detect incoming data streams."""
    test_bauds = [921600, 256000, 115200, 460800, 230400, 57600, 38400, 19200, 9600]
    print(f"\n{CLR_BOLD}================================================================================")
    print(f"  🔍 OpenMotorBridge - Baudrate & Protokoll-Auto-Scanner")
    print(f"  Ziel-Port: {port}")
    print(f"================================================================================{CLR_RESET}\n")
    print("Scanne gängige Baudraten (jeweils 1.2s Hörprobe)... Bitte warten:\n")

    candidates = []

    for b in test_bauds:
        sys.stdout.write(f"  • Teste {b:>6} Baud... ")
        sys.stdout.flush()
        try:
            dev = SerialDevice(port, baudrate=b, timeout=0.1)
            dev.open()
        except Exception as e:
            print(f"{CLR_RED}Konnte Port nicht öffnen: {e}{CLR_RESET}")
            continue

        # Listen for 1.2s
        t_end = time.time() + 1.2
        rx_buf = b""
        while time.time() < t_end:
            c = dev.read(256)
            if c:
                rx_buf += c
            time.sleep(0.02)
        dev.close()

        if len(rx_buf) == 0:
            print(f"{CLR_WHITE}0 Bytes (Still){CLR_RESET}")
        else:
            # Check for Nanoradar 14B (0xAA 0xAA ... 0x55 0x55), Wheeltec 0xAA 0x55 or OMB 0x5A 0xA5
            has_nano = (b"\xaa\xaa" in rx_buf and b"\x55\x55" in rx_buf)
            has_mr20 = (b"\xaa\x55" in rx_buf)
            has_omb  = (b"\x5a\xa5" in rx_buf)
            hex_sample = " ".join(f"{x:02X}" for x in rx_buf[:16])

            if has_nano:
                print(f"{CLR_BG_RED} MATCH! {CLR_RESET} {CLR_GREEN}{len(rx_buf)} Bytes | Wheeltec/Nanoradar 14B Frames (0xAA 0xAA ... 0x55 0x55) GEFUNDEN!{CLR_RESET}")
                candidates.append((b, "Wheeltec/Nanoradar (0xAA 0xAA ... 0x55 0x55)", len(rx_buf)))
            elif has_mr20:
                print(f"{CLR_BG_RED} MATCH! {CLR_RESET} {CLR_GREEN}{len(rx_buf)} Bytes | Wheeltec Header (0xAA 0x55) GEFUNDEN!{CLR_RESET}")
                candidates.append((b, "MR20 (0xAA 0x55)", len(rx_buf)))
            elif has_omb:
                print(f"{CLR_GREEN}{len(rx_buf)} Bytes | OMB Sub-MCU Header (0x5A 0xA5) GEFUNDEN!{CLR_RESET}")
                candidates.append((b, "OMB (0x5A 0xA5)", len(rx_buf)))
            else:
                print(f"{CLR_YELLOW}{len(rx_buf)} Bytes empfangen{CLR_RESET} (Hex: {hex_sample}...)")
                candidates.append((b, "Raw Traffic", len(rx_buf)))

    print("\n" + "=" * 80)
    if not candidates:
        print(f"{CLR_RED}Keine Daten auf irgendeiner Baudrate empfangen!{CLR_RESET}\n")
        print(f"{CLR_BOLD}Mögliche Hardware-Ursachen:{CLR_RESET}")
        print("  1. TX/RX gekreuzt? Sensor-TX muss an Adapter-RX (und Sensor-RX an Adapter-TX)!")
        print("  2. Stromversorgung: Hat das MR20 5V und GND? (Automotive mmWave Radare ziehen ~300 mA)")
        print("  3. Ist der USB-Adapter defekt oder nicht richtig mit dem Steckverbinder verbunden?")
    else:
        print(f"{CLR_GREEN}Erfolgreich! Daten empfangen auf folgenden Baudraten:{CLR_RESET}")
        for baud, desc, bcount in candidates:
            print(f"  --> {CLR_BOLD}{baud} Baud{CLR_RESET}: {desc} ({bcount} Bytes/s)")
        best_baud = candidates[0][0]
        print(f"\nStarte jetzt mit: {CLR_CYAN}python3 tools/test_mr20_radar.py -p {port} -b {best_baud}{CLR_RESET}")
    print("=" * 80 + "\n")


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
    total_bytes_rx = 0
    frame_count = 0
    start_time = time.time()
    last_print = 0.0
    last_rx_time = 0.0
    last_hex_wait = time.time()
    recent_hex_sample = ""
    active_tracks: Dict[int, RadarTrack] = {}
    last_status_msg = "Warte auf Synchronisation..."

    print(f"{CLR_GREEN}✓ Connected! Listening for Wheeltec MR20 mmWave frames...{CLR_RESET}")

    try:
        while True:
            chunk = dev.read(256)
            now = time.time()

            if chunk:
                total_bytes_rx += len(chunk)
                last_rx_time = now
                recent_hex_sample = " ".join(f"{b:02X}" for b in chunk[:24])

                if hex_mode:
                    hex_str = " ".join(f"{b:02X}" for b in chunk)
                    print(f"[{label}] {hex_str}")
                    continue

                buffer += chunk
                while True:
                    new_targets, buffer, frame_valid, status_msg = parse_mr20_buffer(buffer)
                    if not frame_valid:
                        break
                    frame_count += 1
                    if status_msg:
                        last_status_msg = status_msg

                    # Ingest targets into Kinematic Gating & Plausibility Tracker
                    for t in new_targets:
                        # Spatial Gating: Find best matching existing track
                        best_tid = None
                        best_dist_sq = 3.5 * 3.5 # 3.5m spatial gate

                        for tid, trk in active_tracks.items():
                            dx = t.dist_long - trk.target.dist_long
                            dy = t.dist_lat - trk.target.dist_lat
                            dist_sq = dx * dx + dy * dy
                            if dist_sq < best_dist_sq and abs(t.rel_speed_mps - trk.target.rel_speed_mps) < 12.0:
                                best_dist_sq = dist_sq
                                best_tid = tid

                        if best_tid is not None:
                            active_tracks[best_tid].update(t, now)
                        else:
                            active_tracks[t.id] = RadarTrack(t, now)

            else:
                if hex_mode:
                    if now - last_hex_wait > 2.0 and total_bytes_rx == 0:
                        last_hex_wait = now
                        elapsed = int(now - start_time)
                        print(f"{CLR_YELLOW}[{label}] Warte auf ankommende serielle Daten auf {port} ({elapsed}s verstrichen, 0 Bytes empfangen)...{CLR_RESET}")
                        print(f"       -> Prüfe: Radar-TX mit Adapter-RX verbunden? 12V Stromversorgung anliegend?")
                    time.sleep(0.01)
                    continue

            # Update display at ~3 Hz or on new targets
            if not hex_mode and (now - last_print > 0.35):
                last_print = now

                # Prune tracks not seen in last 0.45s (~9 cycles missed)
                active_tracks = {tid: trk for tid, trk in active_tracks.items() if now - trk.last_seen <= 0.45}

                # Confirmed vs Candidate targets
                confirmed_targets = sorted([trk.target for trk in active_tracks.values() if trk.confirmed], key=lambda x: x.distance_m)
                all_targets = sorted([trk.target for trk in active_tracks.values()], key=lambda x: x.distance_m)

                # Warnings are triggered ONLY by CONFIRMED targets (suppressing ghost spikes!)
                bsd_left_active = any(t.bsd_left for t in confirmed_targets)
                bsd_right_active = any(t.bsd_right for t in confirmed_targets)
                max_threat = "CLEAR"
                if any(t.threat == "RED" for t in confirmed_targets):
                    max_threat = "RED"
                elif any(t.threat == "AMBER" for t in confirmed_targets):
                    max_threat = "AMBER"

                if log_mode:
                    if total_bytes_rx == 0:
                        elapsed = int(now - start_time)
                        print(f"[{time.strftime('%H:%M:%S')}] [{label}] WAITING: 0 Bytes empfangen ({elapsed}s) | Prüfe 12V Power!")
                    else:
                        t_summary = ", ".join([f"ID={t.id}: {t.distance_m:.1f}m ({t.rel_speed_kmh:+.1f}km/h, {t.azimuth_deg:+.1f}°)" for t in confirmed_targets])
                        print(f"[{time.strftime('%H:%M:%S')}] [{label}] Bytes={total_bytes_rx} | Frames={frame_count} | Targets={len(confirmed_targets)}/{len(all_targets)} | {last_status_msg} | {t_summary}")
                else:
                    # Full Terminal Dashboard
                    sys.stdout.write(CLR_CLEAR_SCREEN)
                    print(f"{CLR_BOLD}================================================================================")
                    print(f"  📡 OpenMotorBridge - Wheeltec MR20 77-GHz mmWave Radar Monitor [{label}]")
                    print(f"  Port: {port} | Baud: {baudrate} | Rx Bytes: {total_bytes_rx} | Frames: {frame_count} | Targets: {len(confirmed_targets)} (Total: {len(all_targets)})")
                    print(f"  Status: {CLR_CYAN}{last_status_msg}{CLR_RESET}")
                    print(f"================================================================================{CLR_RESET}\n")

                    if total_bytes_rx == 0:
                        elapsed = int(now - start_time)
                        print(f"{CLR_BG_RED} ⚠️  STATUS: KEINE SERIELLEN DATEN EMPFANGEN ({elapsed}s) {CLR_RESET}\n")
                        print("┌──────────────────────── HARDWARE-SCHNELLCHECK ───────────────────────────────┐")
                        print("│ 1. Stromversorgung (+12V DC):                                                │")
                        print("│    • Das MR20 benötigt zwingend +12V DC (9V-24V) an VCC (zieht ca. 200 mA).  │")
                        print("│    • USB-Adapter allein versorgt nur den CH9102-Chip, nicht das Radar!       │")
                        print("└──────────────────────────────────────────────────────────────────────────────┘\n")
                    elif frame_count == 0:
                        print(f"{CLR_BG_YEL} ⚠️  STATUS: DATEN EMPFANGEN, ABER NOCH KEIN FRAME ERKANNT {CLR_RESET}")
                        print(f"Empfangene Bytes: {total_bytes_rx} | Letzte Rohdaten: {CLR_CYAN}{recent_hex_sample}{CLR_RESET}\n")
                    else:
                        # BSD Alert Banner
                        bsd_l_banner = f"{CLR_BG_RED} ◄◄ LEFT BLIND SPOT ACTIVE  {CLR_RESET}" if bsd_left_active else f"{CLR_GREEN} [L-BSD CLEAR] {CLR_RESET}"
                        bsd_r_banner = f"{CLR_BG_RED}  RIGHT BLIND SPOT ACTIVE ►► {CLR_RESET}" if bsd_right_active else f"{CLR_GREEN} [R-BSD CLEAR] {CLR_RESET}"
                        threat_color = CLR_BG_RED if max_threat == "RED" else (CLR_BG_YEL if max_threat == "AMBER" else CLR_GREEN)
                        print(f"   {bsd_l_banner}      Threat: {threat_color} {max_threat} {CLR_RESET}      {bsd_r_banner}\n")

                    # Visual Radar Scope (CONFIRMED tracks only - suppresses ghost spikes!)
                    print(render_ascii_radar_scope(confirmed_targets))
                    print("")

                    # Targets Table (Shows confirmed tracks and unconfirmed candidates)
                    print(f"{CLR_BOLD}  ID   Status       Distance   (Long / Lat)      Rel. Speed        Azimuth      TTC       Threat   Blind-Spot{CLR_RESET}")
                    print("  ─────────────────────────────────────────────────────────────────────────────────────────────────────────────")
                    if not all_targets:
                        if total_bytes_rx > 0 and frame_count > 0:
                            print(f"  {CLR_WHITE}Radar aktiv & synchronisiert: Freie Bahn / Keine Objekte im Erfassungsbereich.{CLR_RESET}")
                        else:
                            print(f"  {CLR_WHITE}Warte auf Radar-Telemetrie vom Sensor...{CLR_RESET}")
                    else:
                        for t in all_targets:
                            speed_arrow = "🔴 ◄" if t.rel_speed_mps < -0.5 else ("🟢 ►" if t.rel_speed_mps > 0.5 else "  ═")
                            dir_arrow = "◀ L" if t.azimuth_deg < -1.0 else ("▶ R" if t.azimuth_deg > 1.0 else "  ▲")
                            ttc_str = f"{t.ttc_s:.1f} s" if t.ttc_s < 20.0 else "> 20 s"
                            threat_badge = f"{CLR_RED}CRITICAL{CLR_RESET}" if t.threat == "RED" else (f"{CLR_YELLOW}WARNING{CLR_RESET}" if t.threat == "AMBER" else f"{CLR_GREEN}CLEAR{CLR_RESET}")
                            bsd_str = f"{CLR_RED}LEFT{CLR_RESET}" if t.bsd_left else (f"{CLR_RED}RIGHT{CLR_RESET}" if t.bsd_right else "─")
                            pos_str = f"({t.dist_long:.2f}m/{t.dist_lat:+.2f}m)"
                            status_tag = f"{CLR_GREEN}[CONFIRMED]{CLR_RESET}" if t.confirmed else f"{CLR_YELLOW}[CANDIDATE]{CLR_RESET}"

                            print(f"  #{t.id:<2} {status_tag:<21} {t.distance_m:>5.2f} m  {pos_str:<17} {speed_arrow} {t.rel_speed_kmh:>+5.1f} km/h  {dir_arrow} {t.azimuth_deg:>+5.1f}°  {ttc_str:>6}  {threat_badge:<17} {bsd_str}")
                    print("  ─────────────────────────────────────────────────────────────────────────────────────────────────────────────")
                    print(f"\n{CLR_WHITE}[Tipp: Hand oder Objekt vor den Sensor halten zum Testen | Strg+C zum Beenden]{CLR_RESET}")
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
    parser.add_argument("-s", "--scan", action="store_true", help="Auto-scan common baudrates to find active data stream")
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

    if args.scan:
        scan_baudrates(port)
        return

    if port2:
        run_dual_monitor(port, port2, args.baud)
    else:
        run_radar_monitor(port, args.baud, args.log, args.hex)


if __name__ == "__main__":
    main()

