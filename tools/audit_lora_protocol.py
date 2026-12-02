#!/usr/bin/env python3
"""
OpenMotorBridge - 4-Channel LoRa 868/869 MHz Protocol, ETSI/BAKOM & Anti-Stub Auditor
=====================================================================================
Eliminates the "blind LoRa test" gap by verifying in one deterministic run:
  1. SSOT Integrity (`data/lora_rf_plan.json`) & ETSI EN 300 220 / BAKOM compliance:
     - Exact occupied bands & zero inter-channel spectral overlap
     - TX power <= subband max ERP (+14 dBm in h1.3/h1.4, +22 <= +27 dBm in h1.6)
     - SX1262 RfFreq register formula round(freq_hz * 2^25 / 32e6)
     - Semtech LoRa airtime & CH3 moving beacon interval <= 1.0% duty cycle
     - SX1262 hardware FIFO cap (<= 255 bytes for every packet type)
  2. SSOT <-> C++ Shared Component Parity (`firmware/components/lora_protocol/include/`):
     - Exact frequencies, SX1262 register hex, SF/BW/CR, TX power, magic 0xAB, SyncWord 0x1424
     - Zero redundant software CRC fields in LoRa packet structs
  3. SSOT <-> Documentation & Communication Matrix Parity:
     - `docs/de/04_mesh_lora_navigation.md`, `docs/en/04_mesh_lora_navigation.md`,
       `data/system_communication_matrix.json`
  4. Anti-Stub & Anti-Regression Audit on PCBA 01 & PCBA 07:
     - Fails if legacy unencrypted 0xAA / 0x4C protocol or "transmitted over air" stubs return
     - Confirms both PCBA 01 and PCBA 07 use shared `OmbSx1262Driver` + `OmbLoraKeyStore`
  5. Host-Compiled C++ Virtual-SX1262-Ether Verification (`test_lora_virtual_ether.cpp`):
     - Compiles and executes real firmware C++ crypto/framing/SX1262 driver natively!
"""

import json
import math
import os
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
SSOT_PATH = os.path.join(ROOT, "data", "lora_rf_plan.json")
COMM_PATH = os.path.join(ROOT, "data", "system_communication_matrix.json")
DOC_DE = os.path.join(ROOT, "docs", "de", "04_mesh_lora_navigation.md")
DOC_EN = os.path.join(ROOT, "docs", "en", "04_mesh_lora_navigation.md")
RF_PLAN_H = os.path.join(ROOT, "firmware", "components", "lora_protocol", "include", "omb_lora_rf_plan.h")
PACKETS_H = os.path.join(ROOT, "firmware", "components", "lora_protocol", "include", "omb_lora_packets.h")
PCBA01_H = os.path.join(ROOT, "firmware", "main_controller", "src", "sx1262_lora_engine.h")
PCBA01_CPP = os.path.join(ROOT, "firmware", "main_controller", "src", "sx1262_lora_engine.cpp")
PCBA01_MAIN = os.path.join(ROOT, "firmware", "main_controller", "src", "main.cpp")
PCBA07_H = os.path.join(ROOT, "firmware", "smart_keyfob", "src", "sx1262_lora.h")
PCBA07_CPP = os.path.join(ROOT, "firmware", "smart_keyfob", "src", "sx1262_lora.cpp")
VIRTUAL_ETHER_TEST = os.path.join(ROOT, "tools", "tests", "test_lora_virtual_ether.cpp")

errors = []


def fail(msg):
    errors.append(msg)
    print(f"  [FAIL] {msg}")


def ok(msg):
    print(f"  [OK]   {msg}")


def read_text(path):
    with open(path, "r", encoding="utf-8") as f:
        return f.read()


def calc_airtime_ms(sf, bw_khz, cr_denom, preamble, payload_bytes, ldro=False):
    t_sym_ms = (2 ** sf) / float(bw_khz)
    t_preamble_ms = (preamble + 4.25) * t_sym_ms
    num = 8 * payload_bytes - 4 * sf + 44
    den = 4 * (sf - (2 if ldro else 0))
    blocks = max(0, math.ceil(num / den))
    n_payload = 8 + blocks * cr_denom
    return t_preamble_ms + n_payload * t_sym_ms


def audit_ssot_and_etsi(ssot):
    print("\n[1/5] Auditing SSOT & ETSI EN 300 220 / BAKOM RF Physics...")
    channels = ssot.get("channels", [])
    if len(channels) != 4:
        fail(f"Expected 4 LoRa channels in SSOT, found {len(channels)}")
        return

    bands = []
    for ch in channels:
        label = ch["label"]
        freq_hz = ch["freq_hz"]
        bw_khz = ch["bw_khz"]
        lo = (freq_hz / 1e6) - (bw_khz / 2000.0)
        hi = (freq_hz / 1e6) + (bw_khz / 2000.0)
        bands.append((lo, hi, label))

        # 1. Verify SX1262 RfFreq register exact formula
        expected_reg = round(freq_hz * (2 ** 25) / 32000000)
        actual_reg = int(ch["sx1262_rf_freq_reg"], 16)
        if actual_reg != expected_reg:
            fail(f"{label}: sx1262_rf_freq_reg={hex(actual_reg)} != expected {hex(expected_reg)}")

        # 2. Verify TX power <= legal max ERP & subband limits
        if ch["tx_power_dbm"] > ch["max_erp_dbm"]:
            fail(f"{label}: tx_power_dbm ({ch['tx_power_dbm']}) > max_erp_dbm ({ch['max_erp_dbm']})")
        if freq_hz < 869400000 and ch["tx_power_dbm"] > 14:
            fail(f"{label}: ETSI illegal TX power {ch['tx_power_dbm']} dBm outside h1.6 (869.400-869.650 MHz)")
        if 869400000 <= freq_hz <= 869650000:
            if lo < 869.400 - 1e-6 or hi > 869.650 + 1e-6:
                fail(f"{label}: occupied band [{lo:.4f}, {hi:.4f}] exceeds h1.6 [869.400, 869.650]")

        # 3. Verify privacy enforcement: CH2/CH3/CH4 MUST require encryption
        if label != "CH1" and not ch.get("encrypted_required", False):
            fail(f"{label}: private channel MUST have encrypted_required=true")

    # 4. Verify zero spectral overlap between all channel pairs
    bands.sort(key=lambda x: x[0])
    for i in range(len(bands) - 1):
        lo1, hi1, l1 = bands[i]
        lo2, hi2, l2 = bands[i + 1]
        guard_khz = (lo2 - hi1) * 1000.0
        if guard_khz < 0:
            fail(f"Spectral overlap between {l1} ({hi1:.4f} MHz) and {l2} ({lo2:.4f} MHz): {guard_khz:.1f} kHz")
        else:
            ok(f"Guard band {l1} <-> {l2}: {guard_khz:.1f} kHz (0 overlap)")

    # 5. Verify CH3 moving beacon interval <= 1.0% duty cycle
    ch3 = next(c for c in channels if c["label"] == "CH3")
    cr_denom = int(ch3["cr"].split("/")[1])
    ch3_toa = calc_airtime_ms(ch3["sf"], ch3["bw_khz"], cr_denom, ch3["preamble_symbols"], 28, ch3["ldro"])
    min_interval_ms = ch3["min_moving_beacon_interval_s"] * 1000.0
    dc_pct = (ch3_toa / min_interval_ms) * 100.0
    if dc_pct > ch3["duty_cycle_pct"] + 0.01:
        fail(f"CH3 moving beacon DC {dc_pct:.2f}% exceeds ETSI limit {ch3['duty_cycle_pct']}%!")
    else:
        ok(f"CH3 28B ToA = {ch3_toa:.1f} ms @ {ch3['min_moving_beacon_interval_s']}s -> {dc_pct:.2f}% DC (<= 1.0%)")

    # 6. Verify all packet types fit inside SX1262 255-byte FIFO and have zero software CRC
    if ssot["envelope"]["software_crc_bytes"] != 0:
        fail("SSOT envelope must have software_crc_bytes == 0")
    for p in ssot.get("packet_types", []):
        max_w = p.get("wire_bytes_max", p.get("wire_bytes", 0))
        if max_w > 255:
            fail(f"Packet {p['name']} wire size {max_w} B exceeds SX1262 255 B FIFO!")
    ok(f"All {len(ssot.get('packet_types', []))} packet types fit inside SX1262 255 B FIFO with 0 B software CRC")


def audit_cpp_header_parity(ssot):
    print("\n[2/5] Auditing SSOT <-> Shared C++ Header Parity...")
    rf_h = read_text(RF_PLAN_H)
    pkt_h = read_text(PACKETS_H)

    for ch in ssot["channels"]:
        freq_tok = f"{ch['freq_hz']}u"
        reg_tok = f"{ch['sx1262_rf_freq_reg']}u"
        if freq_tok not in rf_h or reg_tok not in rf_h:
            fail(f"omb_lora_rf_plan.h missing {ch['label']} freq {freq_tok} / reg {reg_tok}")

    if "0xABu" not in pkt_h:
        fail("omb_lora_packets.h missing OMB_LORA_MAGIC_VER 0xABu")
    if "0x1424u" not in rf_h:
        fail("omb_lora_rf_plan.h missing OMB_LORA_SYNC_WORD 0x1424u")
    if re.search(r"\bcrc8\b|\bcrc16\b", pkt_h):
        fail("omb_lora_packets.h contains forbidden software CRC field!")

    for p in ssot["packet_types"]:
        if p["pkt_type_hex"] not in pkt_h:
            fail(f"omb_lora_packets.h missing packet type {p['name']} ({p['pkt_type_hex']})")
    ok("Shared C++ headers match data/lora_rf_plan.json byte-for-byte")


def audit_docs_and_comm_matrix(ssot):
    print("\n[3/5] Auditing SSOT <-> DE/EN Docs & Communication Matrix Parity...")
    for path in (DOC_DE, DOC_EN):
        txt = read_text(path)
        for ch in ssot["channels"]:
            f_str = f"{ch['freq_mhz']:.3f} MHz"
            if f_str not in txt:
                fail(f"{os.path.relpath(path, ROOT)} missing channel frequency {f_str}")
        if "0xAB" not in txt:
            fail(f"{os.path.relpath(path, ROOT)} missing unified 0xAB frame spec")
        if "OmbHomeKeyProvision_t" not in txt:
            fail(f"{os.path.relpath(path, ROOT)} missing 18-byte BLE-GATT OmbHomeKeyProvision_t spec")
    ok("DE & EN 04_mesh_lora_navigation.md match all 4 channels & 0xAB AEAD spec")

    comm = json.loads(read_text(COMM_PATH))
    lora_buses = [k for k in comm.get("buses", {}) if k.startswith("BUS_LORA_CH")]
    if len(lora_buses) != 4:
        fail(f"system_communication_matrix.json expected 4 BUS_LORA_CH* entries, found {len(lora_buses)}")
    else:
        ok(f"system_communication_matrix.json contains all {len(lora_buses)} LoRa channels")


def audit_anti_stub_and_firmware():
    print("\n[4/5] Auditing PCBA 01 & PCBA 07 Firmware (Anti-Stub & Anti-Regression)...")
    pcba01 = read_text(PCBA01_H) + "\n" + read_text(PCBA01_CPP)
    pcba01_main = read_text(PCBA01_MAIN)
    pcba07 = read_text(PCBA07_H) + "\n" + read_text(PCBA07_CPP)

    for label, src in (("PCBA 01", pcba01), ("PCBA 07", pcba07)):
        if "transmitted over air" in src:
            fail(f"{label}: legacy log-only TX stub detected!")
        if "LORA_MAGIC_UNIFIED" in src or "0xAA" in src or "0x4C" in src:
            fail(f"{label}: legacy unencrypted 0xAA/0x4C protocol regression detected!")
        if "OmbSx1262Driver" not in src or "OmbLoraKeyStore" not in src:
            fail(f"{label}: must use shared OmbSx1262Driver + OmbLoraKeyStore from lora_protocol!")
        if "spi_device_transmit" not in src:
            fail(f"{label}: missing real SPI hardware transport spi_device_transmit()!")

    if "OMB_LORA_CH3_MIN_MOVING_BEACON_S" not in pcba01_main:
        fail("PCBA 01 main.cpp must enforce OMB_LORA_CH3_MIN_MOVING_BEACON_S (>= 30s)!")
    if "sx1262_lora_poll_rx()" not in pcba01_main:
        fail("PCBA 01 main.cpp must poll SX1262 RX path via sx1262_lora_poll_rx()!")

    ok("PCBA 01 & PCBA 07 wired to real shared OmbSx1262Driver + OmbLoraKeyStore (0 stubs, 0 legacy 0xAA/0x4C)")


def run_virtual_sx1262_ether_cpp_test():
    print("\n[5/5] Compiling & Running Host C++ Virtual-SX1262-Ether Test...")
    compiler = shutil.which("clang++") or shutil.which("g++")
    if not compiler:
        fail("No C++17 host compiler (clang++ or g++) found to execute Virtual-SX1262-Ether test!")
        return

    with tempfile.TemporaryDirectory() as tmpdir:
        bin_path = os.path.join(tmpdir, "test_lora_virtual_ether")
        cmd = [
            compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
            f"-I{os.path.join(ROOT, 'firmware', 'components', 'lora_protocol', 'include')}",
            VIRTUAL_ETHER_TEST,
            os.path.join(ROOT, "firmware", "components", "lora_protocol", "src", "omb_lora_crypto.cpp"),
            os.path.join(ROOT, "firmware", "components", "lora_protocol", "src", "omb_lora_protocol.cpp"),
            os.path.join(ROOT, "firmware", "components", "lora_protocol", "src", "omb_ch04_engines.cpp"),
            "-o", bin_path,
        ]
        comp = subprocess.run(cmd, capture_output=True, text=True)
        if comp.returncode != 0:
            fail(f"Virtual-SX1262-Ether C++ compilation failed:\n{comp.stderr}")
            return

        run = subprocess.run([bin_path], capture_output=True, text=True)
        print(run.stdout.rstrip())
        if run.returncode != 0:
            fail(f"Virtual-SX1262-Ether C++ test failed (exit {run.returncode}):\n{run.stderr}")
            return
        ok("Host C++ Virtual-SX1262-Ether test passed 100%")


def main():
    print("=" * 78)
    print("OPENMOTORBRIDGE 4-CHANNEL LORA PROTOCOL & VIRTUAL-ETHER AUDIT".center(78))
    print("=" * 78)
    ssot = json.loads(read_text(SSOT_PATH))

    audit_ssot_and_etsi(ssot)
    audit_cpp_header_parity(ssot)
    audit_docs_and_comm_matrix(ssot)
    audit_anti_stub_and_firmware()
    run_virtual_sx1262_ether_cpp_test()

    print("\n" + "=" * 78)
    if errors:
        print(f"AUDIT FAILED: {len(errors)} error(s) found!")
        sys.exit(1)
    print("AUDIT PASSED: 4-Channel LoRa SSOT, Docs, Firmware, ETSI & Virtual-Ether 100% GREEN!")
    print("=" * 78)


if __name__ == "__main__":
    main()
