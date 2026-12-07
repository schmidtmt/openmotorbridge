#!/usr/bin/env python3
"""
tools/sync_schematics_from_pcbs.py
==================================
Synchronizes KiCad 10 (.kicad_sch version 20260306) parity schematics 1:1 from
the active .kicad_pcb files (pure Python, no pcbnew dependency).

Ensures that pressing "Update PCB from Schematic (F8)" in KiCad 10 produces
100% component, footprint, value, and netlist parity with zero unexpected diffs.
"""

import argparse
import os
import re
import sys
import uuid

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

BOARDS = {
    "PCBA_01": {
        "pcb": "hardware/kicad_main_box/openmotorbridge_main.kicad_pcb",
        "sch": "hardware/kicad_main_box/openmotorbridge_main.kicad_sch",
        "lib": "OMB_Main",
        "paper": "A2",
        "title": "OpenMotorBridge v10.1 - Zentralbox Central Unit (PCBA 01)",
        "rev": "v10.1",
        "comment1": "ESP32-S31-WROOM-1U, LM5164-Q1, Dual-Schottky D4/D5 USB Bench Power, U12 TPS4H160, USB2517I, 3x FSC-BT802, LORA1262-868TCXO (C5356644)",
    },
    "PCBA_03": {
        "pcb": "hardware/kicad_pod_cartridge/openmotorbridge_pod_cartridge.kicad_pcb",
        "sch": "hardware/kicad_pod_cartridge/openmotorbridge_pod_cartridge.kicad_sch",
        "lib": "OMB_Pod",
        "paper": "A2",
        "title": "OpenMotorBridge v10.1 - Universal Smart Cartridge (PCBA 03)",
        "rev": "v10.1",
        "comment1": "ESP32-C6-MINI-1U, SW3526 30W PD, ES8388 Codec, FSC-BT802 + PE4312 DSA, TS5A23157, CH554E, 5x AO3400A",
    },
    "PCBA_05": {
        "pcb": "hardware/kicad_front_node/openmotorbridge_front_node.kicad_pcb",
        "sch": "hardware/kicad_front_node/openmotorbridge_front_node.kicad_sch",
        "lib": "OMB_Front",
        "paper": "A2",
        "title": "OpenMotorBridge v10.1 - Universal Front Node (PCBA 05)",
        "rev": "v10.1",
        "comment1": "ESP32-S31-WROOM-1U, ESP32-C5-WROOM-1U SDIO Wi-Fi 6, FSC-BT802, SW3526 30W PD, TPS1H100-Q1, SPH0645LM4H",
    },
    "PCBA_05D": {
        "pcb": "hardware/kicad_sensor_puck/openmotorbridge_sensor_puck.kicad_pcb",
        "sch": "hardware/kicad_sensor_puck/openmotorbridge_sensor_puck.kicad_sch",
        "lib": "OMB_Puck",
        "paper": "A3",
        "title": "OpenMotorBridge v10.1 - Modular Sensor Puck (PCBA 05D)",
        "rev": "v10.1",
        "comment1": "u-blox SAM-M10Q GNSS, TMP117, OPT3001, BMP390, TLV75533P LDO",
    },
    "PCBA_07": {
        "pcb": "hardware/kicad_smart_keyfob/openmotorbridge_smart_keyfob.kicad_pcb",
        "sch": "hardware/kicad_smart_keyfob/openmotorbridge_smart_keyfob.kicad_sch",
        "lib": "OMB_Keyfob",
        "paper": "A2",
        "title": "OpenMotorBridge v10.1 - 2-in-1 LoRa Smart-Keyfob & Pager (PCBA 07)",
        "rev": "v10.1",
        "comment1": "ESP32-C3FH4 MCU, Discrete SX1262 + PE4259 LoRa, TI BQ51050B Qi Charger + R_TERM, TPS7A02, CPT-9019S",
    },
    "PCBA_08": {
        "pcb": "hardware/kicad_radar_submcu/openmotorbridge_radar_submcu.kicad_pcb",
        "sch": "hardware/kicad_radar_submcu/openmotorbridge_radar_submcu.kicad_sch",
        "lib": "OMB_Radar",
        "paper": "A2",
        "title": "OpenMotorBridge v10.1 - Radar 2.0 Sub-MCU & LED Wings (PCBA 08)",
        "rev": "v10.1",
        "comment1": "ESP32-C5-WROOM-1U (B.Cu), TPS54302 5V Buck, TPS7A0533 LDO, 36x WS2812B-2020 (F.Cu), JST-GH/SH (B.Cu)",
    },
    "PCBA_09": {
        "pcb": "hardware/kicad_omm_intercom/openmotorbridge_omm_intercom.kicad_pcb",
        "sch": "hardware/kicad_omm_intercom/openmotorbridge_omm_intercom.kicad_sch",
        "lib": "OMB_OMM",
        "paper": "A2",
        "title": "OpenMotorBridge v10.1 - OMM 2.4 GHz UCS Intercom (PCBA 09 - U3/J3 DNP)",
        "rev": "v10.1",
        "comment1": "ESP32-C6-MINI-1U, ESP32-PICO-V3-02, ES8388 Codec, BQ24075 Charger (TS/ILIM/ISET), ME6211C33M5G",
    },
    "PCBA_10": {
        "pcb": "hardware/kicad_omm446_intercom/openmotorbridge_omm446_intercom.kicad_pcb",
        "sch": "hardware/kicad_omm446_intercom/openmotorbridge_omm446_intercom.kicad_sch",
        "lib": "OMB_OMM446",
        "paper": "A2",
        "title": "OpenMotorBridge v10.1 - OMM 446 MHz DMR/PMR UCS Intercom (PCBA 10)",
        "rev": "v10.1",
        "comment1": "ESP32-C6-MINI-1U, NiceRF DMR818S-U, ESP32-PICO-V3-02, ES8388 Codec, BQ24075 Charger (TS/ILIM/ISET), ME6211C33M5G",
    },
}


def esc(s):
    return (s or "").replace("\\", "\\\\").replace('"', '\\"')


def parse_pcb_components(pcb_path):
    txt = open(pcb_path, encoding="utf-8").read()
    comps = []
    pos = 0
    while True:
        idx = txt.find("(footprint ", pos)
        if idx == -1:
            break
        depth = 0
        end = idx
        for i in range(idx, len(txt)):
            c = txt[i]
            if c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
                if depth == 0:
                    end = i + 1
                    break
        blk = txt[idx:end]
        pos = end

        m_fp = re.match(r'\(footprint\s+"([^"]+)"', blk)
        fp_id = m_fp.group(1) if m_fp else ""

        def prop(name):
            m = re.search(rf'\(property\s+"{re.escape(name)}"\s+"((?:\\.|[^"\\])*)"', blk)
            return m.group(1) if m else ""

        ref = prop("Reference")
        val = prop("Value")
        ds = prop("Datasheet")
        desc = prop("Description")
        if not ref or ref.startswith("#") or ref.startswith("REF"):
            continue

        # Parse all pads
        pads = {}
        ppos = 0
        while True:
            pidx = blk.find("(pad ", ppos)
            if pidx == -1:
                break
            pdepth = 0
            pend = pidx
            for j in range(pidx, len(blk)):
                if blk[j] == "(":
                    pdepth += 1
                elif blk[j] == ")":
                    pdepth -= 1
                    if pdepth == 0:
                        pend = j + 1
                        break
            pblk = blk[pidx:pend]
            ppos = pend
            pm = re.match(r'\(pad\s+"([^"]*)"', pblk)
            if not pm or not pm.group(1):
                continue
            pnum = pm.group(1)
            nm = re.search(r'\(net\s+(?:\d+\s+)?"([^"]*)"\)', pblk)
            net = nm.group(1) if nm else ""
            if pnum not in pads or (not pads[pnum] and net):
                pads[pnum] = net

        if not pads:
            continue

        attr_m = re.search(r"\(attr\s+([^\)]+)\)", blk)
        attr_tokens = set(attr_m.group(1).split()) if attr_m else set()
        is_dnp = "dnp" in attr_tokens
        in_bom = "exclude_from_bom" not in attr_tokens

        comps.append({
            "ref": ref,
            "val": val,
            "fp_id": fp_id,
            "datasheet": ds,
            "description": desc,
            "pads": pads,
            "dnp": is_dnp,
            "in_bom": in_bom,
        })

    def sort_key(c):
        m = re.match(r"^([A-Za-z_]+)(\d*)$", c["ref"])
        if m:
            return (m.group(1), int(m.group(2)) if m.group(2) else 0, c["ref"])
        return (c["ref"], 0, c["ref"])

    comps.sort(key=sort_key)
    return comps


def pad_sort_key(pnum):
    if pnum.isdigit():
        return (0, int(pnum), pnum)
    m = re.match(r"^([A-Za-z]+)(\d+)$", pnum)
    if m:
        return (1, m.group(1), int(m.group(2)))
    return (2, pnum, 0)


def build_schematic(cfg):
    pcb_abs = os.path.join(ROOT, cfg["pcb"])
    sch_abs = os.path.join(ROOT, cfg["sch"])
    comps = parse_pcb_components(pcb_abs)

    # Preserve existing root schematic UUID if present
    root_uuid = str(uuid.uuid4())
    if os.path.exists(sch_abs):
        old_txt = open(sch_abs, encoding="utf-8").read(2000)
        m_u = re.search(r'\(uuid\s+"([^"]+)"\)', old_txt)
        if m_u:
            root_uuid = m_u.group(1)

    lib = cfg["lib"]
    lines = [
        "(kicad_sch",
        "  (version 20260306)",
        '  (generator "eeschema")',
        '  (generator_version "10.0")',
        f'  (uuid "{root_uuid}")',
        f'  (paper "{cfg["paper"]}")',
        "  (title_block",
        f'    (title "{esc(cfg["title"])}")',
        '    (date "2026-12-06")',
        f'    (rev "{esc(cfg["rev"])}")',
        '    (company "OpenMotorBridge Open Source Hardware")',
        f'    (comment 1 "{esc(cfg["comment1"])}")',
        "  )",
        "  (lib_symbols",
    ]

    for comp in comps:
        ref = comp["ref"]
        sym_base = f"{ref}_sym"
        sym_id = f"{lib}:{sym_base}"
        comp["sym_id"] = sym_id
        ref_prefix = re.sub(r"\d+$", "", ref) or "U"
        pnums = sorted(comp["pads"].keys(), key=pad_sort_key)
        comp["pnums"] = pnums

        in_bom_s = "yes" if comp["in_bom"] else "no"
        dnp_s = "yes" if comp["dnp"] else "no"
        lines.append(f'    (symbol "{esc(sym_id)}" (in_bom {in_bom_s}) (on_board yes)')
        lines.append(f'      (property "Reference" "{esc(ref_prefix)}" (at 0 2.54 0) (effects (font (size 1.27 1.27))))')
        lines.append(f'      (property "Value" "{esc(comp["val"])}" (at 0 -2.54 0) (effects (font (size 1.27 1.27))))')
        lines.append(f'      (property "Footprint" "{esc(comp["fp_id"])}" (at 0 0 0) (effects (font (size 1.27 1.27)) hide))')
        lines.append(f'      (property "Datasheet" "{esc(comp["datasheet"])}" (at 0 0 0) (effects (font (size 1.27 1.27)) hide))')
        lines.append(f'      (property "Description" "{esc(comp["description"])}" (at 0 0 0) (effects (font (size 1.27 1.27)) hide))')
        lines.append(f'      (symbol "{esc(sym_base)}_1_1"')
        for idx, pnum in enumerate(pnums):
            py = -idx * 2.54
            lines.append(
                f'        (pin passive line (at -5.08 {py:.2f} 0) (length 2.54) '
                f'(name "{esc(pnum)}" (effects (font (size 1.0 1.0)))) '
                f'(number "{esc(pnum)}" (effects (font (size 1.0 1.0)))))'
            )
        lines.append("      )")
        lines.append("    )")

    lines.append("  )")

    # Place symbols on clean 2.54 mm grid columns
    col_x = 45.72  # 18 * 2.54
    cur_y = 30.48  # 12 * 2.54
    col_step = 55.88  # 22 * 2.54
    max_y = 381.00 if cfg["paper"] == "A2" else 266.70

    for comp in comps:
        pnums = comp["pnums"]
        # Height in multiples of 2.54mm
        comp_h = (len(pnums) + 5) * 2.54
        if cur_y + comp_h > max_y and cur_y > 30.48:
            cur_y = 30.48
            col_x += col_step

        sym_uuid = str(uuid.uuid4())
        sx = col_x
        sy = cur_y
        in_bom_s = "yes" if comp["in_bom"] else "no"
        dnp_s = "yes" if comp["dnp"] else "no"
        lines.append(f'  (symbol (lib_id "{esc(comp["sym_id"])}") (at {sx:.2f} {sy:.2f} 0) (unit 1)')
        lines.append(f"    (in_bom {in_bom_s}) (on_board yes) (dnp {dnp_s})")
        lines.append(f'    (uuid "{sym_uuid}")')
        lines.append(f'    (property "Reference" "{esc(comp["ref"])}" (at {sx:.2f} {sy - 5.08:.2f} 0) (effects (font (size 1.27 1.27))))')
        lines.append(f'    (property "Value" "{esc(comp["val"])}" (at {sx:.2f} {sy - 2.54:.2f} 0) (effects (font (size 1.27 1.27))))')
        lines.append(f'    (property "Footprint" "{esc(comp["fp_id"])}" (at {sx:.2f} {sy:.2f} 0) (effects (font (size 1.27 1.27)) hide))')
        lines.append(f'    (property "Datasheet" "{esc(comp["datasheet"])}" (at {sx:.2f} {sy:.2f} 0) (effects (font (size 1.27 1.27)) hide))')
        lines.append(f'    (property "Description" "{esc(comp["description"])}" (at {sx:.2f} {sy:.2f} 0) (effects (font (size 1.27 1.27)) hide))')
        for pnum in pnums:
            lines.append(f'    (pin "{esc(pnum)}" (uuid "{uuid.uuid4()}"))')
        lines.append("    (instances")
        lines.append(f'      (project "{esc(os.path.splitext(os.path.basename(sch_abs))[0])}"')
        lines.append(f'        (path "/{root_uuid}"')
        lines.append(f'          (reference "{esc(comp["ref"])}") (unit 1)')
        lines.append("        )")
        lines.append("      )")
        lines.append("    )")
        lines.append("  )")

        # Wire + global_label for connected pins, no_connect for NC pins
        # Note: KiCad schematic Y axis increases downward; symbol local pin (at -5.08, -idx*2.54) maps to (sx - 5.08, sy + idx*2.54)
        for idx, pnum in enumerate(pnums):
            px = sx - 5.08
            py = sy + idx * 2.54
            net = comp["pads"][pnum]
            if net:
                lx = px - 5.08
                lines.append(
                    f'  (wire (pts (xy {px:.2f} {py:.2f}) (xy {lx:.2f} {py:.2f})) '
                    f'(stroke (width 0) (type default)) (uuid "{uuid.uuid4()}"))'
                )
                lines.append(
                    f'  (global_label "{esc(net)}" (shape passive) (at {lx:.2f} {py:.2f} 180) '
                    f'(effects (font (size 1.0 1.0)) (justify right)) (uuid "{uuid.uuid4()}"))'
                )
            else:
                lines.append(f'  (no_connect (at {px:.2f} {py:.2f}) (uuid "{uuid.uuid4()}"))')

        cur_y += comp_h

    lines.append("  (sheet_instances")
    lines.append('    (path "/" (page "1"))')
    lines.append("  )")
    lines.append(")")
    lines.append("")

    with open(sch_abs, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))

    return len(comps), sum(len(c["pnums"]) for c in comps)


def main():
    parser = argparse.ArgumentParser(description="Sync KiCad 10 schematics 1:1 from active PCBs.")
    parser.add_argument("boards", nargs="*", help="Board keys (default: all 7 patched boards)")
    args = parser.parse_args()

    keys = args.boards if args.boards else list(BOARDS.keys())
    for k in keys:
        if k not in BOARDS:
            print(f"Unknown board key: {k}", file=sys.stderr)
            sys.exit(1)
        n_comp, n_pins = build_schematic(BOARDS[k])
        print(f"[OK] Synced {BOARDS[k]['sch']} ({n_comp} symbols, {n_pins} pins)")


if __name__ == "__main__":
    main()
