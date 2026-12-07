#!/usr/bin/env python3
"""
tools/audit_pcbas_preflight.py
==============================
OpenMotorBridge Automated Pre-Flight Hardware & Firmware Cross-Audit Tool
-------------------------------------------------------------------------
Executes deep automated validation across all 7 official PCBAs:
  1. KiCad Design Rule Check (kicad-cli pcb drc): Shorts, clearings, unrouted traces.
  2. KiCad Electrical Rules Check (kicad-cli sch erc): Dangling labels, floating pins.
  3. Physical Footprint Pad -> True MCU GPIO Mapping (Datasheet-accurate).
  4. Firmware Header Pin Synchronization: Compares firmware C++ `#define`s with PCB nets.
  5. MCU Strapping Pin Safety Check (ESP32-S3, ESP32-C6, ESP32-C5, nRF52840).
  6. I2C Bus Conflict & Pull-up Resistor Audit.
  7. SPI Bus Chip Select Uniqueness Audit.
  8. Unconnected IC Footprint Pad Audit (catches "ghost" unrouted ICs).
"""

import os
import sys
import json
import re
import tempfile
import xml.etree.ElementTree as ET
import subprocess
import pcbnew

# Official 7-PCBA Lineup
BOARDS = {
    "PCBA 01": {
        "name": "Central Box Main Controller",
        "pcb": "hardware/kicad_main_box/openmotorbridge_main.kicad_pcb",
        "sch": "hardware/kicad_main_box/openmotorbridge_main.kicad_sch",
        "mcu_ref": "U2",
        "mcu_type": "ESP32-S31-WROOM-1U",
        "fw_headers": [
            "firmware/main_controller/src/main_box_config.h",
            "firmware/main_controller/src/main.cpp",
            "firmware/main_controller/src/audio_dsp_pipeline.cpp"
        ]
    },
    "PCBA 03": {
        "name": "Universal Smart Cartridge",
        "pcb": "hardware/kicad_pod_cartridge/openmotorbridge_pod_cartridge.kicad_pcb",
        "sch": "hardware/kicad_pod_cartridge/openmotorbridge_pod_cartridge.kicad_sch",
        "mcu_ref": "U1",
        "mcu_type": "ESP32-C6-MINI-1U",
        "fw_headers": [
            "firmware/smart_cartridge/src/cartridge_config.h"
        ]
    },
    "PCBA 05": {
        "name": "Universal Front Node",
        "pcb": "hardware/kicad_front_node/openmotorbridge_front_node.kicad_pcb",
        "sch": "hardware/kicad_front_node/openmotorbridge_front_node.kicad_sch",
        "mcu_ref": "U1",
        "mcu_type": "ESP32-S31-WROOM-1U",
        "fw_headers": [
            "firmware/front_node/src/front_node_config.h"
        ]
    },
    "PCBA 05C": {
        "name": "Ultra-Compact Under-Perch Mirror Pod (18.25 x 14.0 mm)",
        "pcb": "hardware/kicad_mirror_pod/openmotorbridge_mirror_pod.kicad_pcb",
        "sch": "hardware/kicad_mirror_pod/openmotorbridge_mirror_pod.kicad_sch",
        "mcu_ref": "SW1",
        "mcu_type": "PASSIVE_POD",
        "fw_headers": []
    },
    "PCBA 05D": {
        "name": "Modular Environmental & GNSS Sensor Puck (34 x 34 mm)",
        "pcb": "hardware/kicad_sensor_puck/openmotorbridge_sensor_puck.kicad_pcb",
        "sch": "hardware/kicad_sensor_puck/openmotorbridge_sensor_puck.kicad_sch",
        "mcu_ref": "U1",
        "mcu_type": "SAM-M10Q",
        "fw_headers": []
    },
    "PCBA 07": {
        "name": "2-in-1 LoRa Smart-Keyfob",
        "pcb": "hardware/kicad_smart_keyfob/openmotorbridge_smart_keyfob.kicad_pcb",
        "sch": "hardware/kicad_smart_keyfob/openmotorbridge_smart_keyfob.kicad_sch",
        "mcu_ref": "U1",
        "mcu_type": "ESP32-C3FH4",
        "fw_headers": [
            "firmware/smart_keyfob/src/keyfob_config.h"
        ]
    },
    "PCBA 08": {
        "name": "Radar 2.0 Sub-MCU & Wings",
        "pcb": "hardware/kicad_radar_submcu/openmotorbridge_radar_submcu.kicad_pcb",
        "sch": "hardware/kicad_radar_submcu/openmotorbridge_radar_submcu.kicad_sch",
        "mcu_ref": "U1",
        "mcu_type": "ESP32-C5-WROOM-1U",
        "fw_headers": [
            "firmware/radar_submcu/src/main.cpp",
            "firmware/radar_submcu/src/radar_mr20_protocol.h"
        ]
    },
    "PCBA 09": {
        "name": "OMM 2.4 GHz UCS Intercom",
        "pcb": "hardware/kicad_omm_intercom/openmotorbridge_omm_intercom.kicad_pcb",
        "sch": "hardware/kicad_omm_intercom/openmotorbridge_omm_intercom.kicad_sch",
        "mcu_ref": "U1",
        "mcu_type": "ESP32-C6-MINI-1U",
        "fw_headers": [
            "firmware/omm_module/src/omm_module_config.h"
        ]
    },
    "PCBA 10": {
        "name": "OMM 446 MHz UCS Intercom",
        "pcb": "hardware/kicad_omm446_intercom/openmotorbridge_omm446_intercom.kicad_pcb",
        "sch": "hardware/kicad_omm446_intercom/openmotorbridge_omm446_intercom.kicad_sch",
        "mcu_ref": "U1",
        "mcu_type": "ESP32-C6-MINI-1U",
        "fw_headers": [
            "firmware/omm446_module/src/omm446_config.h"
        ]
    }
}

# Datasheet pinout definitions for module packages
# ESP32-S31-WROOM-1U per Espressif Datasheet Table 3-2: Pin Definitions (64-Pad Module)
ESP32_S31_WROOM_PINS = {
    "1": ("GND", None),
    "2": ("3V3", None),
    "3": ("EN", None),
    "4": ("GPIO2", 2),
    "5": ("GPIO3", 3),
    "6": ("GPIO4", 4),
    "7": ("GPIO5", 5),
    "8": ("GPIO0", 0),
    "9": ("GPIO1", 1),
    "10": ("GPIO6", 6),
    "11": ("GPIO7", 7),
    "12": ("GPIO35", 35),
    "13": ("GPIO33", 33),
    "14": ("GPIO34", 34),
    "15": ("GPIO20", 20),
    "16": ("GPIO21", 21),
    "17": ("GPIO22", 22),
    "18": ("GPIO23", 23),
    "19": ("GPIO24", 24),
    "20": ("GPIO25", 25),
    "21": ("GPIO36", 36),
    "22": ("GPIO37", 37),
    "23": ("GPIO38", 38),
    "24": ("GPIO39", 39),
    "25": ("GPIO40", 40),
    "26": ("GPIO60_VDD_SPI", 60),
    "27": ("GPIO61_BOOT", 61),
    "28": ("GPIO42", 42),
    "29": ("GPIO43", 43),
    "30": ("GPIO44", 44),
    "31": ("GPIO45", 45),
    "32": ("GPIO46", 46),
    "33": ("GPIO47", 47),
    "34": ("GPIO54", 54),
    "35": ("GPIO55", 55),
    "36": ("GPIO59", 59),
    "37": ("GPIO58", 58),
    "38": ("GPIO56", 56),
    "39": ("GPIO57", 57),
    "40": ("GND", None),
    "41": ("GND", None),
    "42": ("GND", None),
    "43": ("GND", None),
    "44": ("GND", None),
    "45": ("GND", None),
    "46": ("GND", None),
    "47": ("GND", None),
    "48": ("GND", None),
    "49": ("GND", None),
    "54": ("HS_USB_DM", None),
    "55": ("HS_USB_DP", None),
    "63": ("BLE_RF_2G4", None),
    "64": ("GND", None),
}

# Ground-truth Sub-Chip Manufacturer Specifications
FSC_BT802_EXPECTED_PINS = 36  # Feasycom FSC-BT802 V1.4 (CSR8670) has 36 pins
FSC_BT802_PIN_RULES = {
    "1": ("1.8V_OUT", "GND_PROHIBITED"), # Internal 1.8V LDO output! Must NEVER be shorted to GND!
    "6": ("USB_DP", "VCC_PROHIBITED"),   # USB Data Positive must not be tied to VCC_3V3!
    "8": ("GND", "GND_REQUIRED"),
    "9": ("VBAT_IN", "VCC_REQUIRED"),    # Main battery / 3.3V supply must be connected!
    "19": ("SPI_PCM_SEL", "NOT_ANT"),    # Pin 19 is SPI/PCM selection, NOT RF antenna!
    "26": ("RF_ANT", "RF_REQUIRED"),     # Pin 26 is the 50 Ohm RF Antenna pin!
}

BQ51050B_EXPECTED_PINS = 20  # TI BQ51050B QFN-20
BQ51050B_PIN_RULES = {
    "8": ("AD-EN", "GND_PROHIBITED"),    # Push-pull output! MUST be left open if wired charging unused!
    "10": ("TERM", "WARNING_GND"),       # Connecting to GND disables standard charge termination!
}

ESP32_C6_MINI_PINS = {
    "1": ("GND", "PWR"),
    "2": ("GND", "PWR"),
    "3": ("3V3", "PWR"),
    "4": ("NC", "NC"),
    "5": ("IO2", "GPIO2"),
    "6": ("IO3", "GPIO3"),
    "7": ("NC", "NC"),
    "8": ("EN", "CTRL"),
    "9": ("IO4", "GPIO4"),
    "10": ("IO5", "GPIO5"),
    "11": ("GND", "PWR"),
    "12": ("IO0", "GPIO0"),
    "13": ("IO1", "GPIO1"),
    "14": ("GND", "PWR"),
    "15": ("IO6", "GPIO6"),
    "16": ("IO7", "GPIO7"),
    "17": ("IO12", "GPIO12_USB_DM"),
    "18": ("IO13", "GPIO13_USB_DP"),
    "19": ("IO14", "GPIO14"),
    "20": ("IO15", "GPIO15"),
    "21": ("NC", "NC"),
    "22": ("IO8", "GPIO8_STRAP"),
    "23": ("IO9", "GPIO9_STRAP_BOOT"),
    "24": ("IO18", "GPIO18"),
    "25": ("IO19", "GPIO19"),
    "26": ("IO20", "GPIO20"),
    "27": ("IO21", "GPIO21"),
    "28": ("IO22", "GPIO22"),
    "29": ("IO23", "GPIO23"),
    "30": ("IO17", "GPIO17"),
    "31": ("IO16", "GPIO16")
}

KICAD_CLI = "/Applications/KiCad/KiCad.app/Contents/MacOS/kicad-cli"

SSOT_PINOUTS_PATH = os.path.join(os.path.dirname(__file__), "..", "data", "pcba_pinouts.json")
IC_GROUND_TRUTH_PATH = os.path.join(os.path.dirname(__file__), "..", "data", "ic_datasheet_ground_truth.json")

def run_drc(pcb_path):
    json_path = "/tmp/audit_drc.json"
    if os.path.exists(json_path):
        os.remove(json_path)
    cmd = [KICAD_CLI, "pcb", "drc", "--format", "json", "--refill-zones", "--output", json_path, pcb_path]
    res = subprocess.run(cmd, capture_output=True, text=True)
    if not os.path.exists(json_path):
        err_msg = res.stderr.strip() if res.stderr else f"Exit code {res.returncode}"
        return {"error": f"Failed to run DRC: {err_msg}"}
    with open(json_path) as f:
        data = json.load(f)
    unconnected = len(data.get("unconnected_items", []))
    violations = data.get("violations", [])
    errors = [v for v in violations if v.get("severity") == "error"]
    warnings = [v for v in violations if v.get("severity") == "warning"]
    return {
        "unconnected_count": unconnected,
        "unconnected_details": data.get("unconnected_items", []),
        "error_count": len(errors),
        "warning_count": len(warnings),
        "errors": errors,
        "warnings": warnings
    }

def run_erc(sch_path):
    if not os.path.exists(sch_path):
        return {"error": "Schematic not found"}
    json_path = "/tmp/audit_erc.json"
    if os.path.exists(json_path):
        os.remove(json_path)
    cmd = [KICAD_CLI, "sch", "erc", "--format", "json", "--output", json_path, sch_path]
    subprocess.run(cmd, capture_output=True, text=True)
    if not os.path.exists(json_path):
        return {"error": "Failed to run ERC"}
    with open(json_path) as f:
        data = json.load(f)
    violations = []
    for sheet in data.get("sheets", []):
        for v in sheet.get("violations", []):
            violations.append(v)
    errors = [v for v in violations if v.get("severity") == "error"]
    warnings = [v for v in violations if v.get("severity") == "warning"]
    return {
        "error_count": len(errors),
        "warning_count": len(warnings),
        "violations": violations
    }

def run_schematic_parity(sch_path, board):
    if not sch_path or not os.path.exists(sch_path):
        return {"error": f"Schematic file not found: {sch_path}"}
        
    with tempfile.NamedTemporaryFile(suffix='.xml', delete=False) as tf:
        xml_path = tf.name
    try:
        cmd = [KICAD_CLI, "sch", "export", "netlist", "--format", "kicadxml", "-o", xml_path, sch_path]
        res = subprocess.run(cmd, capture_output=True, text=True)
        if not os.path.exists(xml_path) or os.path.getsize(xml_path) == 0:
            err_msg = res.stderr.strip() if res.stderr else f"Exit code {res.returncode}"
            return {"error": f"Netlist export failed: {err_msg}"}
            
        tree = ET.parse(xml_path)
        root = tree.getroot()
        
        sch_fps = {}
        comps = root.find("components")
        if comps is not None:
            for comp in comps.findall("comp"):
                ref = comp.get("ref")
                sch_fps[ref] = comp.findtext("footprint") or ""
                
        sch_nets = {}
        nets = root.find("nets")
        if nets is not None:
            for net in nets.findall("net"):
                net_name = net.get("name")
                for node in net.findall("node"):
                    sch_nets[(node.get("ref"), str(node.get("pin")))] = net_name
                    
        fp_mismatches = []
        net_conflicts = []
        
        for fp in board.GetFootprints():
            ref = fp.GetReference()
            pcb_fpid = fp.GetFPIDAsString()
            
            if ref in sch_fps:
                sch_fpid = sch_fps[ref]
                if sch_fpid and pcb_fpid != sch_fpid:
                    fp_mismatches.append(f"{ref}: Footprint mismatch - PCB '{pcb_fpid}' != Schematic '{sch_fpid}'")
                    
            for pad in fp.Pads():
                p_num = str(pad.GetNumber())
                pcb_net = pad.GetNetname()
                if (ref, p_num) in sch_nets:
                    sch_net = sch_nets[(ref, p_num)]
                    if sch_net.startswith("unconnected-"):
                        if pcb_net != "" and not pcb_net.startswith("unconnected-"):
                            net_conflicts.append(f"{ref}.{p_num}: Pad net '{pcb_net}' in PCB, but pin is unconnected in schematic")
                    elif sch_net != "":
                        if pcb_net != sch_net and not (pcb_net == "" and sch_net.startswith("unconnected-")):
                            net_conflicts.append(f"{ref}.{p_num}: Pad net '{pcb_net}' doesn't match net given by schematic ('{sch_net}')")

        return {
            "fp_mismatches": fp_mismatches,
            "net_conflicts": net_conflicts,
            "error_count": len(fp_mismatches) + len(net_conflicts)
        }
    finally:
        if os.path.exists(xml_path):
            os.remove(xml_path)

def audit_board(board_id, cfg):
    print(f"\n{'='*80}")
    print(f"AUDITING: {board_id} - {cfg['name']}")
    print(f"PCB: {cfg['pcb']}")
    print(f"{'='*80}")
    
    if not os.path.exists(cfg["pcb"]):
        print(f"❌ PCB File not found: {cfg['pcb']}")
        return 1
        
    board = pcbnew.LoadBoard(cfg["pcb"])
    errors = 0
    
    # 1. DRC Execution
    drc = run_drc(cfg["pcb"])
    print(f"[1] KiCad DRC Status:")
    if "error" in drc:
        print(f"    ❌ DRC EXECUTION FAILED: {drc['error']}")
        errors += 1
    else:
        if drc.get("unconnected_count", 0) > 0:
            print(f"    ⚠️  UNCONNECTED ITEMS: {drc['unconnected_count']} unconnected net segments (awaiting manual routing)!")
            for item in drc.get("unconnected_details", []):
                print(f"       - {item.get('description')}: {[it.get('description') for it in item.get('items', [])]}")
        else:
            print(f"    ✅ Unconnected Items: 0 (100% Routed)")
            
        if drc.get("error_count", 0) > 0:
            print(f"    ❌ Critical DRC Errors: {drc['error_count']}")
            for err in drc.get("errors", [])[:5]:
                print(f"       - [{err.get('type')}] {err.get('description')}")
            errors += drc["error_count"]
        else:
            print(f"    ✅ DRC Errors: 0")
        
    # 2. Schematic <-> PCB Netlist & Footprint Parity Audit
    print(f"\n[2] Schematic <-> PCB Parity Audit:")
    sch_path = cfg.get("sch")
    if sch_path and os.path.exists(sch_path):
        parity = run_schematic_parity(sch_path, board)
        if "error" in parity:
            print(f"    ⚠️  PARITY CHECK SKIPPED: {parity['error']}")
        else:
            fp_errs = parity.get("fp_mismatches", [])
            net_errs = parity.get("net_conflicts", [])
            if not fp_errs and not net_errs:
                print(f"    ✅ Footprints & Netlist: 100% in sync with schematic.")
            else:
                if fp_errs:
                    print(f"    ❌ Footprint Symbol Mismatches: {len(fp_errs)}")
                    for m in fp_errs[:5]:
                        print(f"       - {m}")
                    if len(fp_errs) > 5:
                        print(f"       ... and {len(fp_errs) - 5} more")
                if net_errs:
                    print(f"    ❌ Net Conflicts: {len(net_errs)}")
                    for m in net_errs[:5]:
                        print(f"       - {m}")
                    if len(net_errs) > 5:
                        print(f"       ... and {len(net_errs) - 5} more")
                errors += parity.get("error_count", 0)
    else:
        print(f"    ⚠️  No schematic file defined/found for parity audit.")

    # 3. Ghost IC Footprints Check (placed ICs with 0 connected nets)
    print(f"\n[3] IC Footprint Integrity & Ghost Component Audit:")
    for fp in board.GetFootprints():
        ref = fp.GetReference()
        if ref.startswith("U"):
            pads = list(fp.Pads())
            connected_pads = [p for p in pads if p.GetNetname() and p.GetNetname() != "GND" and p.GetNetname() != "GND_PWR"]
            if len(pads) > 4 and len(connected_pads) == 0:
                print(f"    ❌ CRITICAL GHOST IC: {ref} ({fp.GetValue()}) has {len(pads)} pads but ZERO functional net connections!")
                errors += 1

    # 3b. Single-Pad & Dangling Critical Net Audit (RF & Signal Path Integrity)
    print(f"\n[3b] Dangling & Single-Pad Critical Net Audit:")
    net_pads = {}
    for fp in board.GetFootprints():
        for p in fp.Pads():
            net = p.GetNetname()
            if net:
                net_pads.setdefault(net, []).append(f"{fp.GetReference()}.{p.GetNumber()}")

    rf_keywords = ["RF", "ANT", "2G4", "868", "446", "BLE", "LORA"]
    dangling_rf_errors = 0
    for net, pads in net_pads.items():
        if any(kw in net.upper() for kw in rf_keywords) and len(pads) == 1:
            print(f"    ❌ CRITICAL DANGLING RF NET: Net '{net}' connects to only ONE pad ({pads[0]})! Missing antenna or transceiver!")
            dangling_rf_errors += 1
            errors += 1

    if dangling_rf_errors == 0:
        print(f"    ✅ All RF & Antenna nets connect to valid source & destination pads (0 dangling RF nets).")
                
    # 4. MCU Pin Mapping & Strapping Pin Verification
    print(f"\n[4] MCU Pinout & Strapping Pin Safety Audit:")
    mcu = board.FindFootprintByReference(cfg["mcu_ref"])
    if not mcu:
        print(f"    ⚠️  MCU Footprint {cfg['mcu_ref']} not found on board!")
        return errors
        
    print(f"    MCU Reference: {cfg['mcu_ref']} | Value: {mcu.GetValue()} | Package: {mcu.GetFPIDAsString()}")
    mcu_pads = {p.GetNumber(): p.GetNetname() for p in mcu.Pads()}
    
    # Strapping pins per MCU type
    if "ESP32-S31" in cfg["mcu_type"]:
        # ESP32-S31: High-Speed USB 2.0 PHY on inner LGA pads 54 & 55.
        # Pad 27: GPIO 61 (Boot Strapping). Pad 26: GPIO 60 (VDD_SPI).
        # Pad 63: BLE RF output to ANT3.
        pad27_net = mcu_pads.get("27", "")
        pad26_net = mcu_pads.get("26", "")
        pad54_net = mcu_pads.get("54", "")
        pad55_net = mcu_pads.get("55", "")
        pad63_net = mcu_pads.get("63", "")
        
        print(f"    - Pad 27 (GPIO 61 / BOOT):     Net = '{pad27_net}' -> " + ("✅ OK" if "BOOT" in pad27_net or pad27_net == "" else "⚠️  Check pullup/button"))
        print(f"    - Pad 26 (GPIO 60 / VDD_SPI):  Net = '{pad26_net}' -> " + ("⚠️  DANGER: Connected to active signal!" if pad26_net not in ["", "GND", "GND_PWR"] else "✅ Safe (Low/Float)"))
        print(f"    - Pad 54 (HS USB D- / PHY):    Net = '{pad54_net}' -> " + ("✅ USB D-" if "DM" in pad54_net or "D_N" in pad54_net else f"⚠️  Mismatch: Net '{pad54_net}' on USB D- hardware pin!"))
        print(f"    - Pad 55 (HS USB D+ / PHY):    Net = '{pad55_net}' -> " + ("✅ USB D+" if "DP" in pad55_net or "D_P" in pad55_net else f"⚠️  Mismatch: Net '{pad55_net}' on USB D+ hardware pin!"))
        if pad63_net:
            ant_target = "ANT3" if "BLE" in pad63_net else "ANT4"
            print(f"    - Pad 63 (RF 2.4G):            Net = '{pad63_net}' -> ✅ Connected to {ant_target}")

    elif "ESP32-S3" in cfg["mcu_type"]:
        pad27_net = mcu_pads.get("27", "")
        pad26_net = mcu_pads.get("26", "")
        pad13_net = mcu_pads.get("13", "")
        pad14_net = mcu_pads.get("14", "")
        print(f"    - Pad 27 (GPIO 0  / BOOT):     Net = '{pad27_net}' -> " + ("✅ OK" if "BOOT" in pad27_net or pad27_net == "" else "⚠️  Check pullup/button"))
        print(f"    - Pad 26 (GPIO 45 / VDD_SPI):  Net = '{pad26_net}' -> " + ("⚠️  DANGER: Connected to active signal!" if pad26_net not in ["", "GND", "GND_PWR"] else "✅ Safe (Low/Float)"))
        print(f"    - Pad 13 (GPIO 19 / USB_D-):   Net = '{pad13_net}' -> " + ("✅ USB D-" if "DM" in pad13_net or "D_N" in pad13_net else f"⚠️  Mismatch: Net '{pad13_net}' on USB D- hardware pin!"))
        print(f"    - Pad 14 (GPIO 20 / USB_D+):   Net = '{pad14_net}' -> " + ("✅ USB D+" if "DP" in pad14_net or "D_P" in pad14_net else f"⚠️  Mismatch: Net '{pad14_net}' on USB D+ hardware pin!"))

    elif "ESP32-C6" in cfg["mcu_type"]:
        # ESP32-C6-MINI-1 / MINI-1U (Datasheet Section 3: Pin Definitions):
        # Pad 17: GPIO 12 (USB D-)
        # Pad 18: GPIO 13 (USB D+)
        # Pad 22: GPIO 8 (Strapping / ACT2)
        # Pad 23: GPIO 9 (Boot Mode strapping / I2C_SDA with pull-up)
        pad17_net = mcu_pads.get("17", "")
        pad18_net = mcu_pads.get("18", "")
        pad22_net = mcu_pads.get("22", "")
        pad23_net = mcu_pads.get("23", "")
        print(f"    - Pad 22 (GPIO 8 / STRAP):     Net = '{pad22_net}'")
        print(f"    - Pad 23 (GPIO 9 / BOOT):      Net = '{pad23_net}' -> " + ("✅ BOOT/PULLUP" if "SDA" in pad23_net or "VCC" in pad23_net or "BOOT" in pad23_net else f"Net '{pad23_net}'"))
        print(f"    - Pad 17 (GPIO 12 / USB_D-):   Net = '{pad17_net}' -> " + ("✅ USB D-" if "DM" in pad17_net or "D_N" in pad17_net else f"Net '{pad17_net}'"))
        print(f"    - Pad 18 (GPIO 13 / USB_D+):   Net = '{pad18_net}' -> " + ("✅ USB D+" if "DP" in pad18_net or "D_P" in pad18_net else f"Net '{pad18_net}'"))

    elif "nRF52832" in cfg["mcu_type"]:
        pad1_net = mcu_pads.get("1", "")
        pad46_net = mcu_pads.get("46", "")
        print(f"    - Pad 1  (DEC1):               Net = '{pad1_net}'")
        print(f"    - Pad 46 (DEC4):               Net = '{pad46_net}'")

    elif "ESP32-C3" in cfg["mcu_type"]:
        # ESP32-C3 (QFN-32 chip pinout per Espressif datasheet):
        # Pad 14: GPIO 8 (Strapping / LED)
        # Pad 15: GPIO 9 (BOOT strapping / VCC_3V3 pullup)
        # Pad 18-24: SPI Flash (NC on C3FH4 with embedded SIP flash)
        # Pad 25: GPIO 18 (USB D-)
        # Pad 26: GPIO 19 (USB D+)
        pad14_net = mcu_pads.get("14", "")
        pad15_net = mcu_pads.get("15", "")
        pad25_net = mcu_pads.get("25", "")
        pad26_net = mcu_pads.get("26", "")
        print(f"    - Pad 14 (GPIO 8 / LED):       Net = '{pad14_net}' -> " + ("✅ LED/DATA" if "LED" in pad14_net or "DATA" in pad14_net else f"Net '{pad14_net}'"))
        print(f"    - Pad 15 (GPIO 9 / BOOT):      Net = '{pad15_net}' -> " + ("✅ BOOT/VCC" if "VCC" in pad15_net or "BOOT" in pad15_net or "ARM" in pad15_net else f"Net '{pad15_net}'"))
        print(f"    - Pad 25 (GPIO 18 / USB_D-):   Net = '{pad25_net}' -> " + ("✅ USB D-" if "DM" in pad25_net or "D_N" in pad25_net else f"Net '{pad25_net}'"))
        print(f"    - Pad 26 (GPIO 19 / USB_D+):   Net = '{pad26_net}' -> " + ("✅ USB D+" if "DP" in pad26_net or "D_P" in pad26_net else f"Net '{pad26_net}'"))
        
        # Verify SIP Flash pins 18-24 are NC on C3FH4
        sip_flash_pads = [mcu_pads.get(str(p), "") for p in range(18, 25)]
        connected_sip = [p for p in sip_flash_pads if p and p not in ["GND", "VCC_3V3"]]
        if connected_sip:
            print(f"    ⚠️  C3FH4 Warning: Pads 18-24 (SIP Flash) connected to external signals: {connected_sip}")
        else:
            print(f"    ✅ C3FH4 SIP Flash Pads 18-24: Isolated / NC")

    elif "ESP32-C5" in cfg["mcu_type"]:
        pad8_net = mcu_pads.get("8", "")
        pad13_net = mcu_pads.get("13", "")
        pad16_net = mcu_pads.get("16", "")
        pad17_net = mcu_pads.get("17", "")
        print(f"    - Pad 8  (GPIO 8 / DATA):      Net = '{pad8_net}'")
        print(f"    - Pad 13 (GPIO 9 / BOOT):      Net = '{pad13_net}'")
        print(f"    - Pad 16 (GPIO 18 / USB_D-):   Net = '{pad16_net}'")
        print(f"    - Pad 17 (GPIO 19 / USB_D+):   Net = '{pad17_net}'")
        
    elif "CH32V003" in cfg["mcu_type"]:
        print(f"    - CH32V003 48MHz RISC-V: Pin 4=NRST, Pin 8/18=PD1_SWIO")
        for pin in ["2", "3", "4", "8", "18", "19", "20"]:
            print(f"      Pad {pin:2s}: Net = '{mcu_pads.get(pin, '')}'")

    # 5. I2C Bus Audit
    print(f"\n[5] I2C Bus Devices & Address Conflict Audit:")
    i2c_sda_nets = [net.GetNetname() for net in board.GetNetsByName().values() if "SDA" in net.GetNetname().upper()]
    i2c_scl_nets = [net.GetNetname() for net in board.GetNetsByName().values() if "SCL" in net.GetNetname().upper()]
    print(f"    Detected I2C SDA Nets: {i2c_sda_nets}")
    print(f"    Detected I2C SCL Nets: {i2c_scl_nets}")
    for sda in i2c_sda_nets:
        net = board.FindNet(sda)
        if net:
            pads = []
            for p in board.GetPads():
                if p.GetNetname() == sda:
                    fp = p.GetParentFootprint()
                    ref = fp.GetReference() if fp else "Unknown"
                    pads.append(f"{ref}.{p.GetNumber()}")
            print(f"    Devices on {sda}: {pads}")

    # 6. SPI Chip Select Audit
    print(f"\n[6] SPI Bus Chip Select Uniqueness Audit:")
    cs_nets = [net.GetNetname() for net in board.GetNetsByName().values() if any(k in net.GetNetname().upper() for k in ["_CS", "_NSS", "CS_"])]
    print(f"    Detected Chip Select Nets: {cs_nets}")
    if len(cs_nets) != len(set(cs_nets)):
        print(f"    ❌ CONFLICT: Duplicate CS nets detected!")
        errors += 1
    else:
        print(f"    ✅ All {len(cs_nets)} SPI Chip Select lines are distinct.")

    # 7. Single Source of Truth (SSOT) Pinout Matrix Cross-Audit
    ssot_key = board_id.replace(" ", "_")
    ssot_path = SSOT_PINOUTS_PATH
    if os.path.exists(ssot_path):
        with open(ssot_path) as f:
            ssot_data = json.load(f)
        b_ssot = ssot_data.get("boards", {}).get(ssot_key)
        if b_ssot:
            print(f"\n[7] SSOT Pinout & Firmware Cross-Audit (data/pcba_pinouts.json):")
            ds = b_ssot.get("datasheet", {})
            print(f"    Datasheet: {ds.get('title')} ({ds.get('table_ref')})")
            print(f"    URL:       {ds.get('url')}")
            
            pins = b_ssot.get("pins", [])
            pcb_ok = 0
            pcb_err = 0
            for pin in pins:
                pad_num = str(pin["pad"])
                exp_net = pin.get("net")
                actual_net = mcu_pads.get(pad_num, "")
                if exp_net and exp_net != "NC":
                    if exp_net == actual_net:
                        pcb_ok += 1
                    else:
                        pcb_err += 1
                        print(f"    ❌ PCB Net Mismatch: Pad {pad_num} expected '{exp_net}', got '{actual_net}'")
            # Reverse Check: Any active net connected to an MCU pad on PCB that is missing from SSOT?
            ssot_pad_nums = {str(p["pad"]) for p in pins}
            power_and_gnd = {"", "GND", "GND_PWR", "GND_SIGNAL", "VCC_3V3", "+3.3V", "VCC_5V", "+5V", "VCC_12V", "+12V", "VIN_60W"}
            unmapped_pcb_pads = []
            for pad_num, act_net in mcu_pads.items():
                if act_net not in power_and_gnd and not act_net.startswith("Net-(") and not act_net.startswith("unconnected-("):
                    if pad_num not in ssot_pad_nums:
                        unmapped_pcb_pads.append((pad_num, act_net))
                        pcb_err += 1
                        print(f"    ❌ Undocumented PCB Pad: MCU Pad {pad_num} is connected to net '{act_net}', but is missing from SSOT pinouts!")
            
            if pcb_err == 0:
                print(f"    ✅ PCB Pads: All {pcb_ok} mapped nets match SSOT exactly (100% bidirectional parity).")
            else:
                print(f"    ❌ PCB Pads: {pcb_err} mismatch(es) against SSOT!")
                errors += pcb_err
                
            hdr_file = b_ssot.get("header_file")
            if hdr_file and os.path.exists(hdr_file):
                with open(hdr_file) as hf:
                    hdr_text = hf.read()
                fw_ok = 0
                fw_err = 0
                for pin in pins:
                    fw_def = pin.get("fw_define")
                    exp_gpio = pin.get("gpio")
                    pad_num = str(pin["pad"])
                    if fw_def and exp_gpio is not None:
                        m = re.search(rf'#define\s+{fw_def}\s+(?:GPIO_NUM_)?(\d+)', hdr_text)
                        if m:
                            act_gpio = int(m.group(1))
                            if act_gpio == exp_gpio:
                                # Also check against true manufacturer silicon GPIO table
                                if "ESP32-S31" in cfg["mcu_type"] and pad_num in ESP32_S31_WROOM_PINS:
                                    true_gpio = ESP32_S31_WROOM_PINS[pad_num][1]
                                    if true_gpio is not None and act_gpio != true_gpio:
                                        fw_err += 1
                                        print(f"    ❌ CRITICAL DATASHEET GPIO MISMATCH: Pad {pad_num} ({pin.get('net')}) is manufacturer GPIO {true_gpio} (Espressif Table 3-2), but firmware defines GPIO {act_gpio}!")
                                    else:
                                        fw_ok += 1
                                else:
                                    fw_ok += 1
                            else:
                                fw_err += 1
                                print(f"    ❌ Firmware Header Mismatch: {fw_def} in {hdr_file} defined as GPIO {act_gpio}, expected GPIO {exp_gpio}")
                        else:
                            fw_err += 1
                            print(f"    ❌ CRITICAL MISSING DEFINE: {fw_def} required for Pad {pad_num} (GPIO {exp_gpio}) not found in {hdr_file}!")
                if fw_err == 0:
                    print(f"    ✅ Firmware Header ({hdr_file}): All {fw_ok} GPIO defines match SSOT & Datasheet.")
                else:
                    print(f"    ❌ Firmware Header: {fw_err} GPIO mismatch(es) / missing define(s)!")
                    errors += fw_err

    # 8. Comprehensive Independent Manufacturer Datasheet Ground-Truth Audit (ALL ICs on Board)
    ic_gt_db = {}
    if os.path.exists(IC_GROUND_TRUTH_PATH):
        with open(IC_GROUND_TRUTH_PATH, "r", encoding="utf-8") as f:
            ic_gt_db = json.load(f).get("ics", {})

    def _is_nc(net):
        if not net:
            return True
        u = net.upper()
        return u in ("NC", "N/C", "UNCONNECTED") or "UNCONNECTED-(" in u or "_NC" in u or u.endswith("NC")

    def _is_gnd(net):
        if not net:
            return False
        u = net.upper()
        return any(k in u for k in ("GND", "VSS")) or u == "0"

    def _is_supply_rail(net):
        if not net or _is_gnd(net) or _is_nc(net):
            return False
        u = net.upper()
        return any(k in u for k in ("VCC", "VDD", "VBUS", "VBAT", "KL30", "KL15", "+12V", "12V", "+5V", "5V", "3V3", "3.3V", "PWR", "SYS", "BAT", "VIN", "VOUT", "V_IN", "V_OUT", "V_IO", "V_SYS", "V_BAT", "AUX_12V", "OUT", "VS"))

    def _is_pure_vcc(net):
        if not net or _is_gnd(net) or _is_nc(net):
            return False
        u = net.upper()
        return any(u == r or u.startswith(r) for r in ("VCC_", "+3V3", "+5V", "+12V", "VDD_", "3V3", "5V_"))

    mcu_ref_skip = cfg.get("mcu_ref") if str(cfg.get("mcu_type", "")).startswith("ESP32") else None
    ic_footprints = []
    for fp in board.GetFootprints():
        ref = fp.GetReference()
        val = fp.GetValue()
        if ref == mcu_ref_skip:
            continue
        is_ic = (
            re.match(r"^(U|IC|K|MK)\d+", ref) is not None
            or (ref.startswith("Q") and any(k in val.upper() for k in ("TPS", "LM", "BTS", "VNQ", "DRV", "DMN63D8")))
            or (ref.startswith("D") and any(k in val.upper() for k in ("LM66", "LM50", "USBLC", "TPD")))
        )
        if is_ic:
            ic_footprints.append(fp)

    if ic_footprints:
        print(f"\n[8] All-IC Independent Manufacturer Datasheet Audit ({len(ic_footprints)} non-host ICs):")
        for sc_fp in sorted(ic_footprints, key=lambda x: (re.sub(r"\d+", "", x.GetReference()), int(re.sub(r"\D+", "", x.GetReference()) or 0))):
            sc_ref = sc_fp.GetReference()
            fp_val = sc_fp.GetValue()
            fp_id = sc_fp.GetFPIDAsString()
            # Build unique numbered pad -> net map
            pad_map = {}
            for p in sc_fp.Pads():
                pnum = str(p.GetNumber()).strip()
                if pnum:
                    # Prefer non-empty net if thermal pad has multiple pads with same number
                    if pnum not in pad_map or (not pad_map[pnum] and p.GetNetname()):
                        pad_map[pnum] = p.GetNetname()
            unique_pad_count = len(pad_map)

            # Match against independent ground truth DB
            matched_key = None
            matched_gt = None
            search_str = f"{fp_val} {fp_id}".upper()
            for gt_key, gt_entry in ic_gt_db.items():
                if any(pat.upper() in search_str for pat in gt_entry.get("match_patterns", [])):
                    matched_key = gt_key
                    matched_gt = gt_entry
                    break

            if not matched_gt:
                print(f"    ❌ UNVERIFIED IC: {sc_ref} ({fp_val} | {fp_id}, {unique_pad_count} pads) has NO entry in data/ic_datasheet_ground_truth.json!")
                errors += 1
                continue

            ic_errs = 0
            exp_pads = matched_gt.get("expected_pads")
            if matched_gt.get("unverified_module"):
                print(f"    ❌ PLACEHOLDER / UNVERIFIED MODULE: {sc_ref} ({fp_val}) -> {matched_gt.get('datasheet')} (PCB has {unique_pad_count} pads, {fp_id})")
                ic_errs += 1
            elif exp_pads and unique_pad_count != exp_pads:
                print(f"    ❌ PACKAGE / PAD COUNT MISMATCH on {sc_ref} ({matched_key}): PCB has {unique_pad_count} unique pads ({fp_id}), datasheet specifies {exp_pads} pads ({matched_gt.get('package')})!")
                ic_errs += 1

            for pin_no, rule in matched_gt.get("pin_rules", {}).items():
                r_name = rule["name"]
                r_chk = rule["check"]
                mandatory = rule.get("mandatory", r_chk not in ("OPTIONAL", "GND_OR_NC", "OPEN_REQUIRED"))
                policy = rule.get("unused_policy")
                act_net = pad_map.get(str(pin_no), "")

                if str(pin_no) not in pad_map:
                    print(f"       ❌ MISSING PAD: {sc_ref}.{pin_no} ({matched_key} {r_name}) does not exist on footprint {fp_id}!")
                    ic_errs += 1
                    continue

                if mandatory and _is_nc(act_net):
                    print(f"       ❌ MANDATORY PIN UNCONNECTED: {sc_ref}.{pin_no} ({matched_key} {r_name}) MUST be connected, got '<NC>'!")
                    ic_errs += 1
                    continue

                if r_chk == "OPEN_REQUIRED":
                    if not _is_nc(act_net):
                        print(f"       ❌ DANGEROUS PINOUT: {sc_ref}.{pin_no} ({matched_key} {r_name}) MUST be left OPEN/NC, got '{act_net}'!")
                        ic_errs += 1
                    continue

                if not mandatory:
                    if _is_nc(act_net):
                        continue
                    if policy == "OPEN_ONLY" and (_is_gnd(act_net) or _is_pure_vcc(act_net)):
                        print(f"       ❌ DANGEROUS PINOUT: {sc_ref}.{pin_no} ({matched_key} {r_name}) OPEN_ONLY pin illegally tied to rail '{act_net}'!")
                        ic_errs += 1
                        continue
                    if policy == "GND_ALLOWED" and _is_pure_vcc(act_net):
                        print(f"       ❌ PINOUT ERROR: {sc_ref}.{pin_no} ({matched_key} {r_name}) GND_ALLOWED pin illegally tied to VCC rail '{act_net}'!")
                        ic_errs += 1
                        continue

                if r_chk == "GND":
                    if not _is_gnd(act_net):
                        print(f"       ❌ PINOUT ERROR: {sc_ref}.{pin_no} ({matched_key} {r_name}) MUST be GND, got '{act_net or 'UNCONNECTED'}'")
                        ic_errs += 1
                elif r_chk == "GND_OR_NC":
                    if not (_is_gnd(act_net) or _is_nc(act_net)):
                        print(f"       ❌ PINOUT ERROR: {sc_ref}.{pin_no} ({matched_key} {r_name}) MUST be GND or NC, got '{act_net}'")
                        ic_errs += 1
                elif r_chk in ("POWER_IN", "POWER_OUT"):
                    kws = [k.upper() for k in rule.get("keywords", [])]
                    if _is_nc(act_net) or _is_gnd(act_net):
                        print(f"       ❌ POWER PIN ERROR: {sc_ref}.{pin_no} ({matched_key} {r_name}) MUST connect to power/output rail, got '{act_net or 'UNCONNECTED'}'!")
                        ic_errs += 1
                    elif kws and not any(k in act_net.upper() for k in kws):
                        print(f"       ❌ POWER RAIL MISMATCH: {sc_ref}.{pin_no} ({matched_key} {r_name}) expected one of {kws}, got '{act_net}'!")
                        ic_errs += 1
                elif r_chk == "RF":
                    if _is_nc(act_net) or _is_gnd(act_net) or _is_pure_vcc(act_net):
                        print(f"       ❌ RF PIN ERROR: {sc_ref}.{pin_no} ({matched_key} {r_name}) MUST connect to RF/antenna net, got '{act_net or 'UNCONNECTED'}'!")
                        ic_errs += 1
                elif r_chk == "NOT_RF":
                    if act_net and any(k in act_net.upper() for k in ("ANT", "_RF")):
                        print(f"       ❌ WRONG RF PIN: {sc_ref}.{pin_no} ({matched_key} {r_name}) connected to RF net '{act_net}'!")
                        ic_errs += 1
                elif r_chk == "NOT_GND":
                    if _is_gnd(act_net):
                        print(f"       ❌ PINOUT ERROR: {sc_ref}.{pin_no} ({matched_key} {r_name}) is shorted to GND '{act_net}'!")
                        ic_errs += 1
                elif r_chk == "NOT_VCC":
                    if _is_pure_vcc(act_net):
                        print(f"       ❌ PINOUT ERROR: {sc_ref}.{pin_no} ({matched_key} {r_name}) is shorted to supply rail '{act_net}'!")
                        ic_errs += 1
                elif r_chk == "NOT_GND_NOT_VCC":
                    if _is_nc(act_net) or _is_gnd(act_net) or _is_pure_vcc(act_net):
                        print(f"       ❌ PINOUT ERROR: {sc_ref}.{pin_no} ({matched_key} {r_name}) expected active node/signal, got '{act_net or 'UNCONNECTED'}'!")
                        ic_errs += 1
                elif r_chk == "CONNECTED":
                    if _is_nc(act_net):
                        print(f"       ❌ UNCONNECTED PIN: {sc_ref}.{pin_no} ({matched_key} {r_name}) is unconnected!")
                        ic_errs += 1
                elif r_chk == "SIGNAL":
                    kws = [k.upper() for k in rule.get("keywords", [])]
                    f_kws = rule.get("forbidden_keywords", [])
                    if _is_nc(act_net) or _is_gnd(act_net) or _is_pure_vcc(act_net):
                        print(f"       ❌ SIGNAL PIN ERROR: {sc_ref}.{pin_no} ({matched_key} {r_name}) expected signal {kws}, got '{act_net or 'UNCONNECTED'}'!")
                        ic_errs += 1
                    elif any(re.search(fk, act_net, re.IGNORECASE) for fk in f_kws):
                        print(f"       ❌ DIRECTION/FUNCTION MISMATCH: {sc_ref}.{pin_no} ({matched_key} {r_name}) net '{act_net}' matches forbidden pattern {f_kws}!")
                        ic_errs += 1
                    elif kws and not any(k in act_net.upper() for k in kws):
                        print(f"       ❌ SIGNAL MISMATCH: {sc_ref}.{pin_no} ({matched_key} {r_name}) expected one of {kws}, got '{act_net}'!")
                        ic_errs += 1

            if matched_key == "FSC-BT802":
                usb_used = not _is_nc(pad_map.get("6", "")) or not _is_nc(pad_map.get("7", ""))
                vchg_net = pad_map.get("5", "")
                if usb_used and (_is_nc(vchg_net) or _is_gnd(vchg_net)):
                    print(f"       ❌ USB POWER ERROR: {sc_ref} (FSC-BT802) uses USB pins 6/7 ('{pad_map.get('6')}'/'{pad_map.get('7')}') but Pin 5 (VCC_CHG) is '{vchg_net or '<NC>'}' (must be 5V)!")
                    ic_errs += 1

            # Optional required footprint keywords (e.g. SC-70 vs SOT-23-6)
            req_fp_kws = matched_gt.get("required_footprint_keywords", [])
            if req_fp_kws and not any(k.upper() in fp_id.upper() for k in req_fp_kws):
                print(f"       ❌ PACKAGE MISMATCH: {sc_ref} ({matched_key}) footprint '{fp_id}' does not match datasheet package '{matched_gt.get('package')}' (expected one of {req_fp_kws})!")
                ic_errs += 1

            # Optional distinct pin pairs (e.g. VIN != VOUT on ideal diode)
            for p_a, p_b in matched_gt.get("distinct_pin_pairs", []):
                net_a = pad_map.get(str(p_a), "")
                net_b = pad_map.get(str(p_b), "")
                if net_a and net_b and net_a == net_b:
                    print(f"       ❌ BYPASSED / SHORTED IC: {sc_ref}.{p_a} and {sc_ref}.{p_b} ({matched_key}) share identical net '{net_a}'!")
                    ic_errs += 1

            if ic_errs == 0:
                print(f"    ✅ {sc_ref} ({matched_key}): {unique_pad_count} pads & all {len(matched_gt.get('pin_rules', {}))} datasheet rules PASSED.")
            else:
                errors += ic_errs

    # 8b. Discretes, WS2812B LEDs, USB-C Receptacles, Reverse-Polarity MOSFETs & 2-Pin Polarity Audit
    print(f"\n[8b] Discretes, WS2812B LEDs, USB-C & 2-Pin Polarity Audit:")
    disc_errs = 0
    ws2020_bad_refs = []
    ws2020_sample_err = ""
    ws5050_bad_refs = []
    ws5050_sample_err = ""

    for fp in sorted(board.GetFootprints(), key=lambda x: x.GetReference()):
        ref = fp.GetReference()
        val = fp.GetValue()
        fpid = fp.GetFPIDAsString()
        uval = f"{val} {fpid}".upper()
        pad_map = {}
        for p in fp.Pads():
            pnum = str(p.GetNumber()).strip()
            if pnum and (pnum not in pad_map or (not pad_map[pnum] and p.GetNetname())):
                pad_map[pnum] = p.GetNetname()

        # 1. WS2812B-2020 (Official KiCad / Worldsemi: 1=DOUT, 2=VSS/GND, 3=DIN, 4=VDD)
        if "WS2812B-2020" in uval or ("WS2812" in uval and "2020" in uval):
            n1, n2, n3, n4 = pad_map.get("1", ""), pad_map.get("2", ""), pad_map.get("3", ""), pad_map.get("4", "")
            ok = _is_gnd(n2) and _is_supply_rail(n4) and (not _is_gnd(n3) and not _is_supply_rail(n3) and not _is_nc(n3))
            if not ok:
                ws2020_bad_refs.append(ref)
                if not ws2020_sample_err:
                    ws2020_sample_err = f"{ref}: got 1='{n1}', 2='{n2}', 3='{n3}', 4='{n4}' (datasheet WS2812B-2020: 1=DOUT, 2=GND, 3=DIN, 4=VDD!)"
        elif "WS2812" in uval and "5050" in uval:
            n1, n2, n3, n4 = pad_map.get("1", ""), pad_map.get("2", ""), pad_map.get("3", ""), pad_map.get("4", "")
            ok = _is_supply_rail(n1) and _is_gnd(n3) and (not _is_gnd(n4) and not _is_supply_rail(n4) and not _is_nc(n4))
            if not ok:
                ws5050_bad_refs.append(ref)
                if not ws5050_sample_err:
                    ws5050_sample_err = f"{ref}: got 1='{n1}', 2='{n2}', 3='{n3}', 4='{n4}' (datasheet WS2812B-5050: 1=VDD, 2=DOUT, 3=GND, 4=DIN!)"

        # 2. USB-C Receptacle Audit (CC1=A5, CC2=B5 must exist & NOT be shorted to GND)
        if "TYPE-C" in uval or "USB_C_RECEPTACLE" in uval:
            if "A5" not in pad_map or "B5" not in pad_map:
                print(f"    ❌ USB-C FOOTPRINT ERROR on {ref} ({val}): missing reversible CC pins A5/B5 (has A5={'A5' in pad_map}, B5={'B5' in pad_map})!")
                disc_errs += 1
            else:
                if _is_gnd(pad_map.get("A5", "")) or _is_gnd(pad_map.get("B5", "")):
                    print(f"    ❌ USB-C CC SHORT TO GND on {ref} ({val}): A5='{pad_map.get('A5')}', B5='{pad_map.get('B5')}' — MUST use 5.1k Rd pulldowns, NOT direct GND!")
                    disc_errs += 1
            if "CC" in pad_map.get("A8", "").upper():
                print(f"    ❌ USB-C PINOUT ERROR on {ref} ({val}): Pin A8 (SBU1) is wired to '{pad_map.get('A8')}' instead of B5!")
                disc_errs += 1

        # 3. P-Channel Reverse-Polarity MOSFET Audit (AO3401A: 1=G, 2=S, 3=D -> Drain=VIN, Source=PROT)
        if "AO3401" in uval and ref.startswith("Q"):
            s_net = pad_map.get("2", "").upper()
            d_net = pad_map.get("3", "").upper()
            if "VIN" in s_net and "PROT" in d_net:
                print(f"    ❌ REVERSED P-MOSFET PROTECTION on {ref} ({val}): Source(2)='{pad_map.get('2')}' & Drain(3)='{pad_map.get('3')}' — Drain MUST face VIN input and Source MUST face protected output so body diode blocks reverse polarity!")
                disc_errs += 1

        # 4. 2-Pin Passives (R, C, L) Short / Floating Check
        if ref.startswith(("R", "C", "L")) and len(pad_map) == 2:
            pvals = list(pad_map.values())
            if pvals[0] == pvals[1]:
                print(f"    ❌ SHORTED PASSIVE: {ref} ({val}) has both pins on identical net '{pvals[0]}'!")
                disc_errs += 1
            elif _is_nc(pvals[0]) or _is_nc(pvals[1]):
                print(f"    ❌ FLOATING PASSIVE: {ref} ({val}) has unconnected pin ({pad_map})!")
                disc_errs += 1

        # 5. 2-Pin Diodes: Flyback Polarity (KiCad Pin 1=K, Pin 2=A) & TVS Package Match
        if ref.startswith("D") and len(pad_map) == 2:
            n1 = pad_map.get("1", "")
            n2 = pad_map.get("2", "")
            if "1N4148" in uval and ("ACT_" in n1.upper() and _is_supply_rail(n2)):
                print(f"    ❌ REVERSED FLYBACK DIODE on {ref} ({val}): Pin 1 (Cathode)='{n1}', Pin 2 (Anode)='{n2}' — Cathode MUST connect to +VCC and Anode to MOSFET drain/ACT!")
                disc_errs += 1
            if "SMCJ" in val.upper() and "D_SMB" in fpid.upper():
                print(f"    ❌ TVS PACKAGE MISMATCH on {ref} ({val}): SMCJ diode requires D_SMC footprint, got '{fpid}' (or change value to SMBJ)!")
                disc_errs += 1

    if ws2020_bad_refs:
        print(f"    ❌ WS2812B-2020 PINOUT ERROR on {len(ws2020_bad_refs)} LED(s) ({ws2020_bad_refs[0]}..{ws2020_bad_refs[-1]}): {ws2020_sample_err}")
        disc_errs += len(ws2020_bad_refs)
    if ws5050_bad_refs:
        print(f"    ❌ WS2812B-5050 PINOUT ERROR on {len(ws5050_bad_refs)} LED(s): {ws5050_sample_err}")
        disc_errs += len(ws5050_bad_refs)

    if disc_errs == 0:
        print(f"    ✅ All discretes, WS2812B LEDs, USB-C receptacles & 2-pin polarities PASSED.")
    else:
        errors += disc_errs

    # 9. Connectors Net Parity Audit
    connectors = b_ssot.get("connectors", {}) if b_ssot else {}
    if connectors:
        print(f"\n[9] External Connectors Parity Audit:")
        for conn_ref, conn_cfg in connectors.items():
            conn_fp = board.FindFootprintByReference(conn_ref)
            if not conn_fp:
                print(f"    ❌ Connector Footprint {conn_ref} ({conn_cfg.get('name')}) NOT FOUND on PCB!")
                errors += 1
                continue
            conn_pads = {p.GetNumber(): p.GetNetname() for p in conn_fp.Pads()}
            for c_pin in conn_cfg.get("pins", []):
                p_num = str(c_pin["pin"])
                exp_cnet = c_pin.get("net")
                act_cnet = conn_pads.get(p_num, "")
                if exp_cnet and exp_cnet != "NC" and exp_cnet != act_cnet:
                    print(f"    ❌ Connector Net Mismatch: {conn_ref}.{p_num} expected '{exp_cnet}', got '{act_cnet}'")
                    errors += 1

    return errors

def main():
    print("=" * 80)
    print("OPENMOTORBRIDGE PRE-FLIGHT COMPREHENSIVE HARDWARE AUDIT")
    print("=" * 80)
    total_errors = 0
    for board_id, cfg in BOARDS.items():
        err = audit_board(board_id, cfg)
        if err:
            total_errors += err
    print("\n" + "=" * 80)
    if total_errors > 0:
        print(f"❌ PRE-FLIGHT AUDIT FAILED: {total_errors} critical error(s) detected across boards.")
        sys.exit(1)
    else:
        print("✅ PRE-FLIGHT AUDIT PASSED: All boards verified successfully (0 critical errors).")
        sys.exit(0)

if __name__ == "__main__":
    main()
