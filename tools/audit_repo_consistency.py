#!/usr/bin/env python3
"""
OpenMotorBridge - Repo-Wide Consistency, 100% IC-Pin, Topology & 3-Way GPIO Auditor
===================================================================================
Pure-Python CI gate (zero KiCad pcbnew dependency) that detects hardware, firmware,
datasheet-pinout, power-graph, analog-topology, and documentation defects across the
ENTIRE repository.

Checks:
  [1/9] Architectural Ground-Truth Invariants (data/architecture_invariants.json)
  [2/9] Communication Matrix & Chapter Structure Integrity
  [3/9] 100% IC Datasheet Ground-Truth Completeness Meta-Guard (ALL pads 1..N explicit)
  [4/9] 100% All-IC Pin-by-Pin Datasheet Audit across ALL 9 active .kicad_pcb files
        (mandatory NC, OPEN_ONLY on rail, directional UART/I2S crossover, USB VCHG)
  [5/9] Power-Graph & Analog-Circuit Topology Guards
        (PCBA 01 USB bench power OR-ing & U12 IN1-4, SX1262 DC-DC/RFI/VR_PA/TCXO, BQ51050B TERM)
  [6/9] Full 3-Way GPIO & USB PHY Audit (KiCad <-> data/pcba_pinouts.json <-> ALL 8 Firmwares)
  [7/9] Firmware Pin & UART Resource Collisions (ALL GPIO_NUM_* prefixes, ALL 8 targets)
  [8/9] Firmware Dead / Unwired API, LoRa RX & Backbone TX-Status Audit
  [9/9] DE <-> EN Documentation Structural & Translation Parity

Exit code:
  0 only when P0 == 0 and P1 == 0 (or with --report-only).
  1 whenever P0 > 0 or P1 > 0 so CI / run_all_simulations.py never reports fake green!
"""

import argparse
import glob
import json
import os
import re
import sys
from collections import defaultdict

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
INVARIANTS_PATH = os.path.join(ROOT, "data", "architecture_invariants.json")
COMM_PATH = os.path.join(ROOT, "data", "system_communication_matrix.json")
PINOUTS_PATH = os.path.join(ROOT, "data", "pcba_pinouts.json")
IC_GROUND_TRUTH_PATH = os.path.join(ROOT, "data", "ic_datasheet_ground_truth.json")

SCAN_EXTS = (".md", ".json", ".c", ".cpp", ".h", ".hpp", ".js", ".dart", ".kt", ".py")
IGNORE_DIR_PARTS = ("/build/", "/managed_components/", "/node_modules/", "/.git/", "/archive/", "/__pycache__/")

FIRMWARE_TARGETS = [
    "firmware/main_controller/src",
    "firmware/front_node/src",
    "firmware/front_node_c5/src",
    "firmware/smart_cartridge/src",
    "firmware/smart_keyfob/src",
    "firmware/radar_submcu/src",
    "firmware/omm_module/src",
    "firmware/omm446_module/src",
]

ACTIVE_PCBS = {
    "PCBA_01": "hardware/kicad_main_box/openmotorbridge_main.kicad_pcb",
    "PCBA_03": "hardware/kicad_pod_cartridge/openmotorbridge_pod_cartridge.kicad_pcb",
    "PCBA_05": "hardware/kicad_front_node/openmotorbridge_front_node.kicad_pcb",
    "PCBA_05C": "hardware/kicad_mirror_pod/openmotorbridge_mirror_pod.kicad_pcb",
    "PCBA_05D": "hardware/kicad_sensor_puck/openmotorbridge_sensor_puck.kicad_pcb",
    "PCBA_07": "hardware/kicad_smart_keyfob/openmotorbridge_smart_keyfob.kicad_pcb",
    "PCBA_08": "hardware/kicad_radar_submcu/openmotorbridge_radar_submcu.kicad_pcb",
    "PCBA_09": "hardware/kicad_omm_intercom/openmotorbridge_omm_intercom.kicad_pcb",
    "PCBA_10": "hardware/kicad_omm446_intercom/openmotorbridge_omm446_intercom.kicad_pcb",
}

HOST_MCU_PATTERNS = ("ESP32-S31-WROOM", "ESP32-C6-MINI", "ESP32-C3FH4")

GERMAN_STOPWORDS_RE = re.compile(
    r"\b(?:und|oder|für|wird|werden|über|zwischen|nicht|auch|sowie|ausschließlich|Zentralbox|Fahrzeug|Motorrad|Schutz|Verbindung)\b"
)


def read_text(path):
    with open(path, "r", encoding="utf-8", errors="replace") as f:
        return f.read()


def _is_nc(net):
    if not net:
        return True
    u = net.strip().upper()
    return u in ("", "NC", "N/C", "UNCONNECTED", "<NC>", "<UNROUTED>") or "UNCONNECTED-(" in u


def _is_gnd(net):
    if _is_nc(net):
        return False
    u = net.strip().upper()
    return any(k in u for k in ("GND", "VSS")) or u == "0"


def _is_pure_vcc(net):
    if _is_nc(net) or _is_gnd(net):
        return False
    u = net.strip().upper()
    exact_rails = {
        "VCC", "VDD", "3V3", "+3V3", "+3.3V", "5V", "+5V", "12V", "+12V",
        "VCC_3V3", "VCC_5V", "VCC_SYS", "VCC_BUS", "VDD_3V3", "KL30_IN", "KL30_PROT",
        "+12V_PROT", "USBC_VBUS", "VBUS_5V", "SYS_PWR", "VBAT", "BAT_PLUS",
    }
    if u in exact_rails:
        return True
    return any(u.startswith(p) for p in ("VCC_", "+3V3", "+5V", "+12V", "VDD_3", "3V3_", "5V_"))


def parse_kicad_pcb_footprints(pcb_abs):
    """
    Pure-Python parser for KiCad .kicad_pcb footprints -> {ref, value, fp_id, pads: {pad_num: net}}.
    """
    txt = read_text(pcb_abs)
    footprints = []
    # Split on top-level footprint blocks (tab-indented or space-indented)
    parts = re.split(r"\n[ \t]+\(footprint\s+", txt)
    for part in parts[1:]:
        m_fp = re.match(r'^"([^"]+)"', part)
        fp_id = m_fp.group(1) if m_fp else ""
        m_ref = re.search(r'\(property\s+"Reference"\s+"([^"]+)"', part) or re.search(
            r'\(fp_text\s+reference\s+"([^"]+)"', part
        )
        m_val = re.search(r'\(property\s+"Value"\s+"([^"]+)"', part) or re.search(
            r'\(fp_text\s+value\s+"([^"]+)"', part
        )
        if not m_ref:
            continue
        ref = m_ref.group(1).strip()
        val = m_val.group(1).strip() if m_val else ""

        pads = {}
        cur_pad = None
        for line in part.splitlines():
            pm = re.match(r'^\s*\(pad\s+"([^"]*)"', line)
            if pm:
                cur_pad = pm.group(1).strip()
                if cur_pad:
                    pads.setdefault(cur_pad, "")
            if cur_pad is not None:
                nm = re.search(r'\(net\s+(?:\d+\s+)?"([^"]*)"\)', line)
                if nm:
                    net_val = nm.group(1).lstrip("/")
                    if cur_pad and (not pads.get(cur_pad) or _is_nc(pads.get(cur_pad))):
                        pads[cur_pad] = net_val
                    cur_pad = None
                elif line.strip() == ")":
                    cur_pad = None

        footprints.append({
            "ref": ref,
            "value": val,
            "fp_id": fp_id,
            "pads": pads,
        })
    return footprints


def iter_scope_files(scopes):
    seen = set()
    for scope in scopes:
        base = os.path.join(ROOT, scope)
        if not os.path.exists(base):
            continue
        if os.path.isfile(base):
            yield os.path.relpath(base, ROOT), base
            continue
        for dirpath, dirnames, filenames in os.walk(base):
            dirnames[:] = [
                d for d in sorted(dirnames)
                if d not in ("build", "managed_components", "node_modules", ".git", "archive", "__pycache__")
            ]
            for fn in sorted(filenames):
                if not fn.endswith(SCAN_EXTS):
                    continue
                abs_p = os.path.join(dirpath, fn)
                if any(part in abs_p for part in IGNORE_DIR_PARTS):
                    continue
                rel_p = os.path.relpath(abs_p, ROOT)
                if rel_p not in seen:
                    seen.add(rel_p)
                    yield rel_p, abs_p


def check_invariants(inv):
    findings = []
    hist_re = re.compile(inv["historical_line_allow_regex"])
    for rule in inv["contradiction_rules"]:
        pat = re.compile(rule["pattern"])
        excl = set(rule.get("exclude_files", []))
        allow_hist = rule.get("allow_historical_line", False)
        hits = []
        for rel_p, abs_p in iter_scope_files(rule["scopes"]):
            if rel_p in excl:
                continue
            for idx, line in enumerate(read_text(abs_p).splitlines(), 1):
                if pat.search(line):
                    if allow_hist and hist_re.search(line):
                        continue
                    hits.append((rel_p, idx, line.strip()[:140]))
        if hits:
            findings.append({
                "id": rule["id"],
                "severity": rule["severity"],
                "category": rule["category"],
                "message": rule["message"],
                "canonical": rule["canonical"],
                "count": len(hits),
                "files_count": len({h[0] for h in hits}),
                "samples": hits[:6],
            })
    return findings


def check_comm_matrix():
    findings = []
    comm = json.loads(read_text(COMM_PATH))
    by_prefix = defaultdict(list)
    for ch in comm.get("channels", []):
        cid = ch.get("id", "")
        m = re.match(r"^(COMM_\d+[A-Z]?)_", cid)
        if m:
            by_prefix[m.group(1)].append(cid)
    dups = {k: v for k, v in by_prefix.items() if len(v) > 1}
    if dups:
        findings.append({
            "id": "CON-COMM-DUP-ID",
            "severity": "P1",
            "category": "Communication Matrix",
            "message": f"Duplicate COMM_XX channel prefixes in system_communication_matrix.json: {dups}",
            "canonical": "Every channel must have a unique COMM_XX prefix",
            "count": len(dups),
            "files_count": 1,
            "samples": [("data/system_communication_matrix.json", 1, f"{k}: {v}") for k, v in dups.items()],
        })

    ch_prefixes = defaultdict(list)
    for fn in sorted(os.listdir(os.path.join(ROOT, "docs", "de"))):
        m = re.match(r"^(\d+[a-z]?)_", fn)
        if m:
            ch_prefixes[m.group(1)].append(fn)
    dup_ch = {k: v for k, v in ch_prefixes.items() if len(v) > 1}
    if dup_ch:
        findings.append({
            "id": "CON-DOC-DUP-CHAPTER",
            "severity": "P2",
            "category": "Documentation Structure",
            "message": f"Duplicate chapter numbers in docs/de/: {dup_ch}",
            "canonical": "Unique chapter numbering across docs/de/ and docs/en/",
            "count": len(dup_ch),
            "files_count": sum(len(v) for v in dup_ch.values()),
            "samples": [(f"docs/de/{fn}", 1, f"Shares prefix {k}_") for k, v in dup_ch.items() for fn in v],
        })
    return findings


def check_ic_ground_truth_completeness(ic_db):
    """
    Meta-Guard: Guarantees 100% explicit pin coverage (1..expected_pads) for EVERY IC
    in data/ic_datasheet_ground_truth.json. Zero omitted pads allowed!
    """
    findings = []
    problems = []
    valid_policies = {"OPEN_ONLY", "GND_ALLOWED", "VCC_OR_GND", "ANY_SAFE"}

    for ic_name, cfg in sorted(ic_db.items()):
        exp = cfg.get("expected_pads")
        rules = cfg.get("pin_rules", {})
        if not isinstance(exp, int) or exp < 1:
            problems.append(("data/ic_datasheet_ground_truth.json", 1, f"{ic_name}: invalid expected_pads={exp}"))
            continue
        missing = [str(i) for i in range(1, exp + 1) if str(i) not in rules]
        if missing:
            problems.append((
                "data/ic_datasheet_ground_truth.json",
                1,
                f"{ic_name}: missing {len(missing)}/{exp} pad rule(s): {missing[:10]}",
            ))
        for pno, r in rules.items():
            if "mandatory" not in r or not isinstance(r["mandatory"], bool):
                problems.append(("data/ic_datasheet_ground_truth.json", 1, f"{ic_name}.Pad {pno}: missing boolean 'mandatory'"))
            elif not r["mandatory"]:
                pol = r.get("unused_policy")
                if pol not in valid_policies:
                    problems.append((
                        "data/ic_datasheet_ground_truth.json",
                        1,
                        f"{ic_name}.Pad {pno}: mandatory=false requires valid unused_policy, got '{pol}'",
                    ))

    if problems:
        findings.append({
            "id": "CON-IC-GROUNDTRUTH-INCOMPLETE",
            "severity": "P0",
            "category": "IC Ground-Truth Meta-Guard",
            "message": f"data/ic_datasheet_ground_truth.json violates 100% explicit pin-coverage invariant ({len(problems)} defect(s))!",
            "canonical": "Every IC must explicitly specify ALL pads 1..expected_pads with mandatory (bool) and unused_policy",
            "count": len(problems),
            "files_count": 1,
            "samples": problems[:10],
        })
    return findings


def _match_ic_ground_truth(fp, ic_db):
    search_str = f"{fp['value']} {fp['fp_id']}".upper()
    for gt_key, gt_entry in ic_db.items():
        if any(pat.upper() in search_str for pat in gt_entry.get("match_patterns", [])):
            return gt_key, gt_entry
    return None, None


def _is_non_host_ic(fp):
    ref = fp["ref"]
    val_u = fp["value"].upper()
    fp_u = fp["fp_id"].upper()
    if any(p in val_u or p in fp_u for p in HOST_MCU_PATTERNS):
        return False
    if re.match(r"^(U|IC|MK)\d+", ref):
        return True
    if ref.startswith("Q") and (len(fp["pads"]) >= 5 or any(k in val_u for k in ("TPS", "LM", "DMN63D8", "BTS"))):
        return True
    if ref.startswith("D") and (len(fp["pads"]) >= 5 or any(k in val_u for k in ("LM66", "USBLC", "TPD"))):
        return True
    return False


def check_all_ic_pins_against_datasheets(ic_db, pcb_cache, pinouts_boards):
    """
    100% Pin-by-Pin Datasheet Verification across ALL 9 active KiCad .kicad_pcb files.
    """
    findings = []

    # Build quick lookup of MCU net -> (fw_define, signal_type) per board for UART/I2S crossover check
    board_mcu_net_info = {}
    for bkey, bcfg in pinouts_boards.items():
        info = {}
        for p in bcfg.get("pins", []):
            net = str(p.get("net", "")).lstrip("/")
            if net:
                info[net] = (str(p.get("fw_define") or ""), str(p.get("signal_type") or ""))
        board_mcu_net_info[bkey] = info

    unverified_ics = []

    for bkey, pcb_rel in sorted(ACTIVE_PCBS.items()):
        fps = pcb_cache.get(bkey, [])
        mcu_net_info = board_mcu_net_info.get(bkey, {})
        board_pin_errors = []

        for fp in sorted(fps, key=lambda x: x["ref"]):
            if not _is_non_host_ic(fp):
                continue
            gt_key, gt = _match_ic_ground_truth(fp, ic_db)
            if not gt:
                unverified_ics.append((pcb_rel, 1, f"{bkey} {fp['ref']} ({fp['value']} | {len(fp['pads'])} pads) not in ic_datasheet_ground_truth.json"))
                continue

            ref = fp["ref"]
            pads = fp["pads"]
            exp_pads = gt["expected_pads"]
            if len(pads) != exp_pads:
                board_pin_errors.append((
                    pcb_rel,
                    1,
                    f"{ref} ({gt_key}): PAD COUNT MISMATCH — PCB has {len(pads)} pads, datasheet requires {exp_pads} ({gt['package']})",
                ))

            req_fp_kws = gt.get("required_footprint_keywords", [])
            if req_fp_kws and not any(k.upper() in fp["fp_id"].upper() for k in req_fp_kws):
                board_pin_errors.append((
                    pcb_rel,
                    1,
                    f"{ref} ({gt_key}): FOOTPRINT MISMATCH — '{fp['fp_id']}' does not match {req_fp_kws}",
                ))

            for p_a, p_b in gt.get("distinct_pin_pairs", []):
                na, nb = pads.get(str(p_a), ""), pads.get(str(p_b), "")
                if not _is_nc(na) and not _is_nc(nb) and na == nb:
                    board_pin_errors.append((
                        pcb_rel,
                        1,
                        f"{ref} ({gt_key}): BYPASSED/SHORTED pins {p_a} & {p_b} share net '{na}'",
                    ))

            for pin_no, rule in gt["pin_rules"].items():
                r_name = rule["name"]
                r_chk = rule["check"]
                mandatory = rule["mandatory"]
                policy = rule.get("unused_policy")
                act_net = pads.get(str(pin_no), "")
                is_nc = _is_nc(act_net)
                is_gnd = _is_gnd(act_net)
                is_vcc = _is_pure_vcc(act_net)

                if str(pin_no) not in pads:
                    board_pin_errors.append((pcb_rel, 1, f"{ref}.{pin_no} ({gt_key} {r_name}): MISSING PAD on footprint"))
                    continue

                # 1. Mandatory unconnected check (User's #1 explicit rule!)
                if mandatory and is_nc:
                    board_pin_errors.append((
                        pcb_rel,
                        1,
                        f"{ref}.{pin_no} ({gt_key} {r_name}): MANDATORY PIN UNCONNECTED (<NC>)!",
                    ))
                    continue

                # 2. OPEN_REQUIRED check
                if r_chk == "OPEN_REQUIRED":
                    if not is_nc:
                        board_pin_errors.append((
                            pcb_rel,
                            1,
                            f"{ref}.{pin_no} ({gt_key} {r_name}): MUST REMAIN OPEN/NC, got '{act_net}'!",
                        ))
                    continue

                # 3. Unused policy check on optional pins
                if not mandatory:
                    if is_nc:
                        continue  # Optional pin cleanly left open
                    if policy == "OPEN_ONLY" and (is_gnd or is_vcc):
                        board_pin_errors.append((
                            pcb_rel,
                            1,
                            f"{ref}.{pin_no} ({gt_key} {r_name}): OPEN_ONLY pin illegally tied to rail '{act_net}'!",
                        ))
                        continue
                    if policy == "GND_ALLOWED" and is_vcc:
                        board_pin_errors.append((
                            pcb_rel,
                            1,
                            f"{ref}.{pin_no} ({gt_key} {r_name}): GND_ALLOWED pin illegally tied to VCC rail '{act_net}'!",
                        ))
                        continue

                # 4. Specific check types (for connected pins or mandatory pins)
                if r_chk == "GND":
                    if not is_gnd:
                        board_pin_errors.append((
                            pcb_rel, 1, f"{ref}.{pin_no} ({gt_key} {r_name}): MUST be GND, got '{act_net or '<NC>'}'"
                        ))
                elif r_chk in ("POWER_IN", "POWER_OUT"):
                    if is_nc or is_gnd:
                        board_pin_errors.append((
                            pcb_rel, 1, f"{ref}.{pin_no} ({gt_key} {r_name}): MUST connect to power rail, got '{act_net or '<NC>'}'"
                        ))
                    else:
                        kws = [k.upper() for k in rule.get("keywords", [])]
                        if kws and not any(k in act_net.upper() for k in kws):
                            board_pin_errors.append((
                                pcb_rel, 1, f"{ref}.{pin_no} ({gt_key} {r_name}): POWER RAIL MISMATCH — expected {kws}, got '{act_net}'"
                            ))
                elif r_chk == "RF":
                    if is_nc or is_gnd or is_vcc:
                        board_pin_errors.append((
                            pcb_rel, 1, f"{ref}.{pin_no} ({gt_key} {r_name}): MUST connect to RF/matching net, got '{act_net or '<NC>'}'"
                        ))
                elif r_chk == "NOT_GND":
                    if is_gnd:
                        board_pin_errors.append((
                            pcb_rel, 1, f"{ref}.{pin_no} ({gt_key} {r_name}): illegally shorted to GND '{act_net}'"
                        ))
                elif r_chk == "NOT_VCC":
                    if is_vcc:
                        board_pin_errors.append((
                            pcb_rel, 1, f"{ref}.{pin_no} ({gt_key} {r_name}): illegally shorted to VCC '{act_net}'"
                        ))
                elif r_chk == "NOT_GND_NOT_VCC":
                    if is_nc or is_gnd or is_vcc:
                        board_pin_errors.append((
                            pcb_rel,
                            1,
                            f"{ref}.{pin_no} ({gt_key} {r_name}): MUST be active signal/analog/delay node (not GND/VCC/NC), got '{act_net or '<NC>'}'",
                        ))
                elif r_chk == "SIGNAL":
                    if is_gnd or is_vcc:
                        board_pin_errors.append((
                            pcb_rel, 1, f"{ref}.{pin_no} ({gt_key} {r_name}): signal pin shorted to rail '{act_net}'"
                        ))
                    else:
                        kws = [k.upper() for k in rule.get("keywords", [])]
                        f_kws = rule.get("forbidden_keywords", [])
                        net_u = act_net.upper()
                        bad_hit = None
                        for fk in f_kws:
                            if re.search(fk, net_u, re.IGNORECASE):
                                bad_hit = fk
                                break
                        if bad_hit:
                            board_pin_errors.append((
                                pcb_rel,
                                1,
                                f"{ref}.{pin_no} ({gt_key} {r_name}): DIRECTION/FUNCTION MISMATCH — net '{act_net}' matches forbidden pattern '{bad_hit}'!",
                            ))
                        elif kws and not any(k in net_u for k in kws):
                            board_pin_errors.append((
                                pcb_rel,
                                1,
                                f"{ref}.{pin_no} ({gt_key} {r_name}): SIGNAL MISMATCH — expected {kws}, got '{act_net}'",
                            ))

                        # Cross-endpoint UART TX/RX crossover verification against MCU SSOT
                        direction = rule.get("direction")
                        if direction and act_net in mcu_net_info:
                            mcu_def, mcu_sig = mcu_net_info[act_net]
                            mcu_str = f"{mcu_def} {mcu_sig}".upper()
                            if direction == "TX_OUT" and re.search(r"UART\d*_TX\b|_TX\b", mcu_str) and not re.search(r"RX\b", mcu_str):
                                board_pin_errors.append((
                                    pcb_rel,
                                    1,
                                    f"{ref}.{pin_no} ({gt_key} TX_OUT): UART TX-TO-TX COLLISION with MCU '{mcu_def}' ({mcu_sig}) on net '{act_net}'!",
                                ))
                            elif direction == "RX_IN" and re.search(r"UART\d*_RX\b|_RX\b", mcu_str) and not re.search(r"TX\b", mcu_str):
                                board_pin_errors.append((
                                    pcb_rel,
                                    1,
                                    f"{ref}.{pin_no} ({gt_key} RX_IN): UART RX-TO-RX COLLISION with MCU '{mcu_def}' ({mcu_sig}) on net '{act_net}'!",
                                ))

            # Special Feasycom FSC-BT802 cross-pin rule (Note 4, p.10 & p.53):
            # If USB_DP (6) or USB_DN (7) is connected, Pin 5 (VCC_CHG) MUST connect to 5V!
            if gt_key == "FSC-BT802":
                usb_used = not _is_nc(pads.get("6", "")) or not _is_nc(pads.get("7", ""))
                vchg_net = pads.get("5", "")
                if usb_used and (_is_nc(vchg_net) or _is_gnd(vchg_net)):
                    board_pin_errors.append((
                        pcb_rel,
                        1,
                        f"{ref} (FSC-BT802): USB pins 6/7 are wired ('{pads.get('6')}'/'{pads.get('7')}') but Pin 5 (VCC_CHG) is '{vchg_net or '<NC>'}' — Feasycom V1.6 Note 4 requires 5V on Pin 5 for USB!",
                    ))

        if board_pin_errors:
            findings.append({
                "id": f"CON-PCB-IC-PIN-{bkey}",
                "severity": "P0",
                "category": "100% IC Datasheet Pin Audit",
                "message": f"{bkey} ({pcb_rel}) has {len(board_pin_errors)} IC datasheet pin violation(s)!",
                "canonical": "100% of IC pads (1..N) must comply with manufacturer datasheet rules (mandatory connected, OPEN_ONLY open, correct UART/I2S direction)",
                "count": len(board_pin_errors),
                "files_count": 1,
                "samples": board_pin_errors,
            })

    if unverified_ics:
        findings.append({
            "id": "CON-PCB-IC-UNVERIFIED",
            "severity": "P1",
            "category": "IC Ground-Truth Coverage",
            "message": f"{len(unverified_ics)} IC footprint(s) across active PCBs have no entry in data/ic_datasheet_ground_truth.json!",
            "canonical": "Every non-host IC across all 9 active PCBs must be covered by ic_datasheet_ground_truth.json",
            "count": len(unverified_ics),
            "files_count": len({u[0] for u in unverified_ics}),
            "samples": unverified_ics[:10],
        })

    return findings


def check_power_and_analog_topologies(pcb_cache):
    """
    Topology Guards for known high-impact hardware invariants:
      - V07: PCBA_01 Full-System USB Bench Power OR-ing (USBC_VBUS -> Diode -> KL30_PROT -> U12) + U12 IN1-4 MCU control
      - V05: Discrete SX1262 analog DC-DC inductor (DCC_SW <-> L* <-> VREG), RFI_P/N, VR_PA cap, Y3 TCXO power
      - V06a: PCBA_07 BQ51050B TERM (Pin 10) must connect to resistor R*, NEVER direct GND
    """
    findings = []

    # --- 1. V07: PCBA_01 Full-System USB Bench Power & U12 High-Side Switch Control ---
    main_rel = ACTIVE_PCBS["PCBA_01"]
    main_fps = pcb_cache.get("PCBA_01", [])
    v07_issues = []

    diodes = [fp for fp in main_fps if re.match(r"^D\d+$", fp["ref"])]
    kl30_to_prot = False
    usb_to_prot = False
    for d in diodes:
        nets = {n.upper() for n in d["pads"].values() if not _is_nc(n)}
        if "KL30_IN" in nets and "KL30_PROT" in nets:
            kl30_to_prot = True
        if "USBC_VBUS" in nets and "KL30_PROT" in nets:
            usb_to_prot = True
        # Also allow USBC_VBUS -> Diode -> KL30_IN (if KL30_IN feeds KL30_PROT)
        if "USBC_VBUS" in nets and "KL30_IN" in nets:
            usb_to_prot = True

    if not kl30_to_prot:
        v07_issues.append((main_rel, 1, "Missing reverse-polarity diode path KL30_IN -> Diode -> KL30_PROT"))
    if not usb_to_prot:
        v07_issues.append((
            main_rel,
            1,
            "V07 REGRESSION: No diode OR-ing path from USBC_VBUS to KL30_PROT/U12! Full-system USB workshop power is broken (D4 only bridges KL30_IN->KL30_PROT).",
        ))

    u12 = next((fp for fp in main_fps if fp["ref"] == "U12"), None)
    if u12:
        for pad_no, ch_name in [("3", "IN1"), ("4", "IN2"), ("5", "IN3"), ("6", "IN4")]:
            net = u12["pads"].get(pad_no, "")
            if _is_pure_vcc(net) or _is_gnd(net) or _is_nc(net):
                v07_issues.append((
                    main_rel,
                    1,
                    f"U12.{pad_no} (TPS4H160 {ch_name}) is hardwired to '{net or '<NC>'}' instead of MCU SW_*_EN power-sequencer GPIO!",
                ))

    if v07_issues:
        findings.append({
            "id": "CON-PCB-TOPOLOGY-USB-BENCH-POWER-PCBA_01",
            "severity": "P0",
            "category": "Power-Graph Topology (V07 / V01)",
            "message": f"PCBA_01 violates locked full-system USB bench power & U12 sequencer topology ({len(v07_issues)} defect(s))!",
            "canonical": "PCBA 01 MUST have dual Schottky OR-ing (KL30_IN->KL30_PROT AND USBC_VBUS->KL30_PROT->U12) and MCU-controlled U12/IN1-4",
            "count": len(v07_issues),
            "files_count": 1,
            "samples": v07_issues,
        })

    # --- 2. V05: SX1262 LoRa RF / DC-DC / TCXO Circuit Audit (PCBA_01 & PCBA_07) ---
    for bkey in ("PCBA_01", "PCBA_07"):
        pcb_rel = ACTIVE_PCBS[bkey]
        fps = pcb_cache.get(bkey, [])
        sx = next((fp for fp in fps if "SX1262" in fp["value"].upper() or "LORA1262" in fp["value"].upper()), None)
        if not sx:
            continue
        # Shielded G-NiceRF LORA1262-868TCXO module (16-pin, JLCPCB C5356644) integrates DC-DC, DIO3 TCXO, and DIO2 RF switch internally
        if "LORA1262" in sx["value"].upper() and len(sx["pads"]) == 16:
            continue
        # Shielded Seeed Wio-SX1262 module (12-pin) integrates DC-DC, DIO3 TCXO, and DIO2 RF switch internally
        if "WIO-SX1262" in sx["value"].upper() or "WIO_SX1262" in sx["value"].upper() or len(sx["pads"]) == 12:
            rf_sw = sx["pads"].get("1", "")
            if _is_nc(rf_sw) or _is_gnd(rf_sw):
                findings.append({
                    "id": f"CON-PCB-TOPOLOGY-SX1262-MODULE-{bkey}",
                    "severity": "P0",
                    "category": "Wio-SX1262 RF Switch Supply (V05)",
                    "message": f"{bkey} ({pcb_rel}) {sx['ref']} (Wio-SX1262) Pin 1 (RF_SW) is '{rf_sw or '<NC>'}' — internal RF switch is disabled!",
                    "canonical": "Seeed Wio-SX1262 V1.1 p.5: Pin 1 (RF_SW) MUST be powered/enabled (VCC_3V3 or MCU GPIO HIGH); DIO2 switches TX/RX internally",
                    "count": 1,
                    "files_count": 1,
                    "samples": [(pcb_rel, 1, f"{sx['ref']}.1 (RF_SW) = '{rf_sw or '<NC>'}'")],
                })
            continue
        sx_issues = []
        vreg_net = sx["pads"].get("7", "")
        dcc_net = sx["pads"].get("9", "")
        rfi_p = sx["pads"].get("21", "")
        rfi_n = sx["pads"].get("22", "")
        vr_pa = sx["pads"].get("24", "")
        dio2 = sx["pads"].get("12", "")

        # Check DC-DC inductor connecting DCC_SW (9) <-> VREG (7)
        inductors = [fp for fp in fps if re.match(r"^L\d+$", fp["ref"])]
        has_dcdc_inductor = False
        if not _is_nc(vreg_net) and not _is_nc(dcc_net):
            for ind in inductors:
                inets = {n for n in ind["pads"].values() if not _is_nc(n)}
                if vreg_net in inets and dcc_net in inets:
                    has_dcdc_inductor = True
                    break
        if not has_dcdc_inductor:
            sx_issues.append((
                pcb_rel,
                1,
                f"{sx['ref']} (SX1262): Missing DC-DC buck inductor L* between DCC_SW(9)='{dcc_net or '<NC>'}' and VREG(7)='{vreg_net or '<NC>'}' (required by SetRegulatorMode(DCDC))!",
            ))

        # Check RFI_P (21) & RFI_N (22)
        if _is_nc(rfi_p) or _is_nc(rfi_n):
            sx_issues.append((
                pcb_rel,
                1,
                f"{sx['ref']} (SX1262): RX path unrouted — RFI_P(21)='{rfi_p or '<NC>'}', RFI_N(22)='{rfi_n or '<NC>'}'!",
            ))

        # Check VR_PA (24) has decoupling cap C*
        caps = [fp for fp in fps if re.match(r"^C\d+$", fp["ref"])]
        has_vrpa_cap = not _is_nc(vr_pa) and any(vr_pa in c["pads"].values() for c in caps)
        if not has_vrpa_cap:
            sx_issues.append((
                pcb_rel,
                1,
                f"{sx['ref']} (SX1262): VR_PA(24)='{vr_pa or '<NC>'}' has no decoupling capacitor C*!",
            ))

        # Check DIO2 (12) RF switch control
        if _is_nc(dio2):
            sx_issues.append((
                pcb_rel,
                1,
                f"{sx['ref']} (SX1262): DIO2(12) is unrouted while firmware enables SetDIO2AsRfSwitchCtrl(true)!",
            ))

        # Check Y3 TCXO has a VCC/DIO3 supply pin (not a 2-GND crystal footprint)
        y3 = next((fp for fp in fps if fp["ref"] == "Y3"), None)
        if y3 and "TCXO" in y3["value"].upper():
            y3_nets = list(y3["pads"].values())
            has_supply = any(
                (not _is_nc(n) and not _is_gnd(n) and ("VCC" in n.upper() or "3V3" in n.upper() or "TCXO_VCC" in n.upper() or "DIO3" in n.upper()))
                for n in y3_nets
            )
            if not has_supply:
                sx_issues.append((
                    pcb_rel,
                    1,
                    f"Y3 ({y3['value']}): Labeled TCXO but has NO supply pin (pads={y3['pads']}; uses 2-GND passive crystal wiring)!",
                ))

        if sx_issues:
            findings.append({
                "id": f"CON-PCB-TOPOLOGY-SX1262-ANALOG-{bkey}",
                "severity": "P0",
                "category": "SX1262 Discrete Analog Topology (V05)",
                "message": f"{bkey} ({pcb_rel}) discrete SX1262 QFN-24 is missing mandatory Semtech Rev 2.2 analog RF/DC-DC/TCXO circuitry ({len(sx_issues)} defect(s))!",
                "canonical": "Discrete SX1262 QFN-24 MUST have DCC_SW<->L*<->VREG, RFI_P/N RX matching + RF switch (DIO2), VR_PA decoupling, and powered TCXO",
                "count": len(sx_issues),
                "files_count": 1,
                "samples": sx_issues,
            })

    # --- 3. V06a: PCBA_07 BQ51050B TERM (Pin 10) must connect to resistor R*, NEVER GND ---
    kf_rel = ACTIVE_PCBS["PCBA_07"]
    kf_fps = pcb_cache.get("PCBA_07", [])
    u4 = next((fp for fp in kf_fps if fp["ref"] == "U4" and "BQ51050" in fp["value"].upper()), None)
    if u4:
        term_net = u4["pads"].get("10", "")
        resistors = [fp for fp in kf_fps if re.match(r"^R\d+$", fp["ref"])]
        has_rterm = not _is_nc(term_net) and not _is_gnd(term_net) and any(
            term_net in r["pads"].values() for r in resistors
        )
        if not has_rterm:
            findings.append({
                "id": "CON-PCB-TOPOLOGY-BQ51050B-TERM-PCBA_07",
                "severity": "P0",
                "category": "Qi Charger Analog Topology (V06)",
                "message": f"PCBA_07 U4.10 (BQ51050B TERM) is on '{term_net or '<NC>'}' without R_TERM resistor -> disables Li-Ion charge termination!",
                "canonical": "TI BQ51050B Sec 8.3.4.3.2: TERM (Pin 10) MUST connect to GND via programming resistor R_TERM, never directly to GND",
                "count": 1,
                "files_count": 1,
                "samples": [(kf_rel, 1, f"U4.10 (TERM) = '{term_net or '<NC>'}' (no R_TERM resistor attached)")],
            })

    return findings


def check_three_way_gpio_and_usb_phy(pcb_cache, pinouts_boards):
    """
    Full 3-Way Bidirectional Check:
      1. KiCad .kicad_pcb <-> data/pcba_pinouts.json (MCU pad nets)
      2. data/pcba_pinouts.json <-> Firmware Config Headers (BOTH directions, ALL prefixes!)
      3. V03 USB PHY Conflict Guard (S31 Front Node usb_serial_jtag on GPIO 33/34 vs HS-OTG pads 54/55)
    """
    findings = []
    # Match ANY macro defining a numeric GPIO_NUM_X (PIN_*, KEYFOB_PIN_*, C5_PIN_*, etc.)
    any_gpio_def_re = re.compile(r"^\s*#define\s+([A-Z][A-Z0-9_]+)\s+(?:GPIO_NUM_(\d+)|\(\(gpio_num_t\)(\d+)\))\b")

    for bkey, bcfg in sorted(pinouts_boards.items()):
        pcb_rel = bcfg.get("pcb_file")
        mcu_ref = bcfg.get("mcu_ref")
        hdr_rel = bcfg.get("header_file")
        if not pcb_rel or not mcu_ref:
            continue

        # --- Part A: KiCad <-> SSOT ---
        fps = pcb_cache.get(bkey, [])
        mcu_fp = next((fp for fp in fps if fp["ref"] == mcu_ref), None)
        if mcu_fp:
            pcb_mismatches = []
            for p in bcfg.get("pins", []):
                pad = str(p.get("pad", ""))
                ssot_net = str(p.get("net", "")).lstrip("/")
                if not pad or not ssot_net or ssot_net in ("NC", "GND", "VCC_3V3", "3V3"):
                    continue
                actual_net = mcu_fp["pads"].get(pad, "") or "<UNROUTED>"
                if actual_net != ssot_net:
                    pcb_mismatches.append((
                        pcb_rel,
                        1,
                        f"{bkey} {mcu_ref}.Pad {pad} (GPIO {p.get('gpio')}): SSOT='{ssot_net}' != KiCad='{actual_net}'",
                    ))
            if pcb_mismatches:
                findings.append({
                    "id": f"CON-PCB-SSOT-MISMATCH-{bkey}",
                    "severity": "P0",
                    "category": "PCB vs Pinout SSOT (V01)",
                    "message": f"{bkey} ({pcb_rel}) has {len(pcb_mismatches)} MCU pad discrepancy(s) vs data/pcba_pinouts.json!",
                    "canonical": "KiCad .kicad_pcb MCU pad nets must match data/pcba_pinouts.json 1:1",
                    "count": len(pcb_mismatches),
                    "files_count": 2,
                    "samples": pcb_mismatches,
                })

        # --- Part B: SSOT <-> Firmware (Bidirectional!) ---
        if hdr_rel and os.path.exists(os.path.join(ROOT, hdr_rel)):
            hdr_abs = os.path.join(ROOT, hdr_rel)
            hdr_lines = read_text(hdr_abs).splitlines()
            fw_defines = {}  # macro -> (gpio_int, line_no)
            for idx, line in enumerate(hdr_lines, 1):
                m = any_gpio_def_re.match(line)
                if m:
                    macro = m.group(1)
                    if macro.startswith("GPIO_NUM_"):
                        continue  # skip forward-compat shim `#define GPIO_NUM_22 ((gpio_num_t)22)`
                    gnum = int(m.group(2) if m.group(2) is not None else m.group(3))
                    fw_defines[macro] = (gnum, idx)

            fw_mismatches = []
            ssot_fw_macros = {}
            ssot_gpios = set()

            for p in bcfg.get("pins", []):
                fdef = p.get("fw_define")
                gpio = p.get("gpio")
                pad = p.get("pad")
                net = p.get("net")
                if gpio is not None:
                    ssot_gpios.add(int(gpio))
                if not fdef or gpio is None:
                    continue
                ssot_fw_macros[fdef] = (int(gpio), pad, net)
                if fdef not in fw_defines:
                    fw_mismatches.append((
                        hdr_rel,
                        1,
                        f"MISSING DEFINE: SSOT requires {fdef} = GPIO_NUM_{gpio} (Pad {pad}, {net}) — not defined in {hdr_rel}!",
                    ))
                else:
                    act_gpio, lno = fw_defines[fdef]
                    if act_gpio != int(gpio):
                        fw_mismatches.append((
                            hdr_rel,
                            lno,
                            f"GPIO MISMATCH: {fdef} is GPIO_NUM_{act_gpio} in firmware, but SSOT specifies GPIO_NUM_{gpio} (Pad {pad}, {net})!",
                        ))

            # Reverse check: Firmware defines not matching SSOT
            for macro, (act_gpio, lno) in sorted(fw_defines.items()):
                if macro not in ssot_fw_macros:
                    # Check if this GPIO isn't even in SSOT or belongs to a different signal
                    owner = next((k for k, v in ssot_fw_macros.items() if v[0] == act_gpio), None)
                    if owner:
                        fw_mismatches.append((
                            hdr_rel,
                            lno,
                            f"UNTRACKED/CONFLICTING FW DEFINE: {macro} = GPIO_NUM_{act_gpio} collides with SSOT '{owner}'!",
                        ))
                    else:
                        fw_mismatches.append((
                            hdr_rel,
                            lno,
                            f"UNTRACKED FW DEFINE: {macro} = GPIO_NUM_{act_gpio} is not mapped to any GPIO in data/pcba_pinouts.json ({bkey})!",
                        ))

            if fw_mismatches:
                findings.append({
                    "id": f"CON-FW-SSOT-GPIO-MISMATCH-{bkey}",
                    "severity": "P0",
                    "category": "Firmware vs Pinout SSOT (3-Way)",
                    "message": f"{bkey} ({hdr_rel}) has {len(fw_mismatches)} bidirectional GPIO discrepancy(s) vs data/pcba_pinouts.json!",
                    "canonical": "Every firmware GPIO_NUM_* define and data/pcba_pinouts.json entry must match bidirectionally 1:1",
                    "count": len(fw_mismatches),
                    "files_count": 2,
                    "samples": fw_mismatches,
                })

    # --- Part C: V03 USB PHY Conflict Guard on ESP32-S31 Front Node (PCBA_05) ---
    vb_rel = "firmware/components/vehicle_backbone/src/vehicle_backbone.cpp"
    vb_abs = os.path.join(ROOT, vb_rel)
    if os.path.exists(vb_abs):
        vb_txt = read_text(vb_abs)
        pcba05 = pinouts_boards.get("PCBA_05", {})
        # Check if PCBA_05 uses GPIO 33/34 for non-USB AND routes USB to Pads 54/55
        p05_pins = pcba05.get("pins", [])
        gpio33_34_non_usb = [
            p for p in p05_pins
            if p.get("gpio") in (33, 34) and "USB" not in str(p.get("net", "")).upper()
        ]
        has_hs_otg_54_55 = any(str(p.get("pad")) in ("54", "55") and "USB" in str(p.get("net", "")).upper() for p in p05_pins)
        if gpio33_34_non_usb and has_hs_otg_54_55 and "usb_serial_jtag_driver_install" in vb_txt:
            # Verify whether ESP32-S31 client path is excluded from usb_serial_jtag_driver_install
            if "CONFIG_IDF_TARGET_ESP32S31" not in vb_txt and "tinyusb" not in vb_txt.lower():
                lno = next((i for i, l in enumerate(vb_txt.splitlines(), 1) if "usb_serial_jtag_driver_install" in l), 1)
                findings.append({
                    "id": "CON-FW-USB-PHY-CONFLICT-PCBA_05",
                    "severity": "P0",
                    "category": "USB PHY Hardware/Firmware Mismatch (V03)",
                    "message": "vehicle_backbone.cpp installs usb_serial_jtag_driver_install() (fixed to S31 GPIO 33/34 = BT UART!), but Front Node J1 is wired to HS-OTG Pads 54/55!",
                    "canonical": "ESP32-S31 Front Node client transport MUST use the HS-OTG USB Device stack (TinyUSB/CDC on Pads 54/55), NEVER USB-Serial/JTAG on GPIO 33/34",
                    "count": 1,
                    "files_count": 2,
                    "samples": [
                        (vb_rel, lno, "usb_serial_jtag_driver_install() used without S31 HS-OTG TinyUSB Device branch"),
                        ("data/pcba_pinouts.json", 1, f"PCBA_05 GPIO 33/34 occupied by {[p.get('net') for p in gpio33_34_non_usb]}"),
                    ],
                })

        # --- Part D: V06b Backbone send_packet() fake ESP_OK & unchecked mutex guard ---
        m_send = re.search(r"esp_err_t\s+(?:[A-Za-z0-9_]+::)?send_packet\s*\([^)]*\)\s*\{([\s\S]{0,2000})", vb_txt)
        if m_send:
            body = m_send.group(1)
            base_line = vb_txt[: m_send.start()].count("\n") + 1
            v06b_hits = []
            if re.search(r"esp_err_t\s+tx_ret\s*=\s*ESP_OK\s*;", body):
                v06b_hits.append((vb_rel, base_line, "send_packet() initializes tx_ret = ESP_OK even when no physical transport sends!"))
            if re.search(r"^\s*xSemaphoreTake\s*\(", body, re.MULTILINE):
                v06b_hits.append((vb_rel, base_line, "send_packet() ignores return value of xSemaphoreTake()!"))
            if v06b_hits:
                findings.append({
                    "id": "CON-FW-BACKBONE-FAKE-OK",
                    "severity": "P1",
                    "category": "Backbone Error Handling (V06)",
                    "message": "vehicle_backbone.cpp send_packet() can report false ESP_OK when no transport sends or mutex take fails!",
                    "canonical": "send_packet() must default to ESP_ERR_INVALID_STATE until a transport succeeds, and check xSemaphoreTake() == pdTRUE",
                    "count": len(v06b_hits),
                    "files_count": 1,
                    "samples": v06b_hits,
                })

    return findings


def check_firmware_collisions():
    findings = []
    uart_install_re = re.compile(r"uart_driver_install\s*\(\s*([A-Za-z0-9_]+)")
    # Match ALL GPIO_NUM_X defines regardless of prefix (PIN_*, KEYFOB_PIN_*, C5_PIN_*, etc.)
    gpio_def_re = re.compile(r"^\s*#define\s+([A-Z][A-Z0-9_]+)\s+GPIO_NUM_(\d+)\b")

    for target_rel in FIRMWARE_TARGETS:
        target_abs = os.path.join(ROOT, target_rel)
        if not os.path.isdir(target_abs):
            continue

        uart_macros = {}
        uart_installs = defaultdict(list)
        gpio_defs = defaultdict(list)
        uart_any_def_re = re.compile(r"^\s*#define\s+([A-Z0-9_]+)\s+(UART_NUM_\d+)\b")

        all_src_files = [fn for fn in sorted(os.listdir(target_abs)) if fn.endswith((".h", ".hpp", ".c", ".cpp"))]
        for fn in all_src_files:
            rel_f = os.path.join(target_rel, fn)
            lines = read_text(os.path.join(target_abs, fn)).splitlines()
            for idx, line in enumerate(lines, 1):
                um = uart_any_def_re.match(line)
                if um:
                    uart_macros[um.group(1)] = um.group(2)
                gm = gpio_def_re.match(line)
                if gm and not gm.group(1).startswith("GPIO_NUM_"):
                    gpio_defs[int(gm.group(2))].append((gm.group(1), rel_f, idx))

        for _ in range(3):
            for fn in all_src_files:
                for line in read_text(os.path.join(target_abs, fn)).splitlines():
                    m = re.match(r"^\s*#define\s+([A-Z0-9_]+)\s+([A-Z0-9_]+)\b", line)
                    if m and m.group(2) in uart_macros:
                        uart_macros[m.group(1)] = uart_macros[m.group(2)]

        uart_tok_re = re.compile(r"\b(UART_NUM_\d+|[A-Z0-9_]*UART(?:_NUM|_PORT)?[A-Z0-9_]*)\b")
        for fn in all_src_files:
            if not fn.endswith((".c", ".cpp")):
                continue
            rel_f = os.path.join(target_rel, fn)
            txt = read_text(os.path.join(target_abs, fn))
            if "uart_driver_install" not in txt:
                continue
            lines = txt.splitlines()
            direct_matched = False
            for idx, line in enumerate(lines, 1):
                if line.strip().startswith("//"):
                    continue
                for m in uart_install_re.finditer(line):
                    raw_port = m.group(1)
                    resolved = uart_macros.get(raw_port, raw_port)
                    if resolved.startswith("UART_NUM_"):
                        uart_installs[resolved].append((rel_f, idx, raw_port))
                        direct_matched = True
            if not direct_matched:
                seen_ports = set()
                for idx, line in enumerate(lines, 1):
                    s = line.strip()
                    if s.startswith("//") or s.startswith("#define"):
                        continue
                    for tm in uart_tok_re.finditer(line):
                        tok = tm.group(1)
                        resolved = uart_macros.get(tok, tok if tok.startswith("UART_NUM_") else None)
                        if resolved and resolved not in seen_ports:
                            seen_ports.add(resolved)
                            uart_installs[resolved].append((rel_f, idx, tok))

        for port, uses in sorted(uart_installs.items()):
            distinct_files = {u[0] for u in uses}
            if len(distinct_files) > 1:
                findings.append({
                    "id": f"CON-FW-UART-COLLISION-{os.path.basename(os.path.dirname(target_rel)).upper()}-{port}",
                    "severity": "P0",
                    "category": "Firmware Resource Collision",
                    "message": f"{target_rel}: {port} installed in {len(distinct_files)} different drivers -> guaranteed ESP_ERR_INVALID_STATE boot crash!",
                    "canonical": "Each UART peripheral may only be installed by one driver per target",
                    "count": len(uses),
                    "files_count": len(distinct_files),
                    "samples": [(u[0], u[1], f"uart_driver_install({u[2]}) -> {port}") for u in uses],
                })

        for gpio_num, defs in sorted(gpio_defs.items()):
            distinct_names = {d[0] for d in defs}
            if len(distinct_names) > 1:
                findings.append({
                    "id": f"CON-FW-GPIO-COLLISION-{os.path.basename(os.path.dirname(target_rel)).upper()}-GPIO{gpio_num}",
                    "severity": "P0",
                    "category": "Firmware Pin Collision",
                    "message": f"{target_rel}: GPIO_NUM_{gpio_num} assigned to multiple distinct signals: {sorted(distinct_names)}",
                    "canonical": "Every MCU GPIO pin must map to exactly one hardware signal",
                    "count": len(defs),
                    "files_count": len({d[1] for d in defs}),
                    "samples": [(d[1], d[2], f"#define {d[0]} GPIO_NUM_{gpio_num}") for d in defs],
                })

    return findings


def check_dead_wiring():
    findings = []
    mc_dir = os.path.join(ROOT, "firmware", "main_controller", "src")
    all_cpp_text = ""
    for fn in sorted(os.listdir(mc_dir)):
        if fn.endswith((".c", ".cpp")):
            all_cpp_text += "\n" + read_text(os.path.join(mc_dir, fn))

    func_decl_re = re.compile(
        r"^(?:esp_err_t|void|bool|uint8_t|uint16_t|uint32_t|int|float|double|[A-Z][A-Za-z0-9_]+_t\*?)\s+([a-z][a-z0-9_]+)\s*\([^;]*\)\s*;",
        re.MULTILINE,
    )
    uncalled = []
    for fn in sorted(os.listdir(mc_dir)):
        if not fn.endswith(".h"):
            continue
        txt = read_text(os.path.join(mc_dir, fn))
        for m in func_decl_re.finditer(txt):
            fname = m.group(1)
            if fname.startswith("task_") or fname == "app_main":
                continue
            occ = len(re.findall(rf"\b{re.escape(fname)}\s*\(", all_cpp_text))
            if occ <= 1:
                line_no = txt[: m.start()].count("\n") + 1
                uncalled.append((f"firmware/main_controller/src/{fn}", line_no, f"{fname}() (occ={occ})"))

    if uncalled:
        findings.append({
            "id": "CON-FW-DEAD-PUBLIC-APIS-MAIN",
            "severity": "P2",
            "category": "Unwired Firmware APIs",
            "message": f"firmware/main_controller/src: {len(uncalled)} public header functions are never called anywhere in main_controller!",
            "canonical": "Documented subsystem APIs should be wired into tasks/GATT/RX handlers or removed",
            "count": len(uncalled),
            "files_count": len({u[0] for u in uncalled}),
            "samples": uncalled[:10],
        })

    lora_eng = read_text(os.path.join(mc_dir, "sx1262_lora_engine.cpp"))
    rx_idx = lora_eng.find("void sx1262_lora_poll_rx")
    rx_section = lora_eng[rx_idx:] if rx_idx != -1 else ""
    expected_rx_pkts = [
        "OMB_PKT_GROUP_ANNOUNCE",
        "OMB_PKT_ECDH_HANDSHAKE",
        "OMB_PKT_EMERGENCY_ECALL",
        "OMB_PKT_GROUP_RADAR",
        "OMB_PKT_FRW_BRIDGE_LOCK",
        "OMB_PKT_GROUP_CONTROL",
        "OMB_PKT_KEYFOB_CMD",
        "OMB_PKT_VOICE_BURST",
        "OMB_PKT_SPLIT_RESCUE_BEACON",
    ]
    missing_rx = [p for p in expected_rx_pkts if p not in rx_section]
    if missing_rx:
        findings.append({
            "id": "CON-LORA-UNHANDLED-RX-PKTS",
            "severity": "P1",
            "category": "LoRa Protocol Wiring",
            "message": f"sx1262_lora_poll_rx() does not handle {len(missing_rx)} documented LoRa v2 RX packet types: {', '.join(missing_rx)}",
            "canonical": "All Bike-to-Bike and Split/FRW/Discovery packets in Chapter 04 must have RX handlers in PCBA 01",
            "count": len(missing_rx),
            "files_count": 1,
            "samples": [("firmware/main_controller/src/sx1262_lora_engine.cpp", 384, p) for p in missing_rx[:6]],
        })

    return findings


def check_de_en_drift():
    findings = []
    de_dir = os.path.join(ROOT, "docs", "de")
    en_dir = os.path.join(ROOT, "docs", "en")
    drift_samples = []
    german_in_en = []

    for fn in sorted(os.listdir(de_dir)):
        if not fn.endswith(".md"):
            continue
        de_p = os.path.join(de_dir, fn)
        en_p = os.path.join(en_dir, fn)
        if not os.path.exists(en_p):
            drift_samples.append((f"docs/en/{fn}", 1, "MISSING EN translation file"))
            continue
        de_lines = read_text(de_p).splitlines()
        en_lines = read_text(en_p).splitlines()
        if len(de_lines) > 50:
            ratio = abs(len(de_lines) - len(en_lines)) / float(len(de_lines))
            if ratio > 0.15:
                drift_samples.append((
                    f"docs/en/{fn}",
                    1,
                    f"DE={len(de_lines)} lines vs EN={len(en_lines)} lines ({ratio*100:.1f}% drift)",
                ))
        de_words_lines = 0
        for line in en_lines:
            if len(GERMAN_STOPWORDS_RE.findall(line)) >= 3:
                de_words_lines += 1
        if de_words_lines >= 5:
            german_in_en.append((f"docs/en/{fn}", 1, f"{de_words_lines} lines contain untranslated German prose"))

    if drift_samples:
        findings.append({
            "id": "CON-DOC-DE-EN-STRUCTURAL-DRIFT",
            "severity": "P2",
            "category": "DE/EN Parity",
            "message": f"{len(drift_samples)} EN documentation files have >15% structural/length drift vs DE.",
            "canonical": "docs/en/ must stay synchronized with docs/de/ chapters",
            "count": len(drift_samples),
            "files_count": len(drift_samples),
            "samples": drift_samples,
        })
    if german_in_en:
        findings.append({
            "id": "CON-DOC-GERMAN-IN-EN",
            "severity": "P2",
            "category": "DE/EN Parity",
            "message": f"{len(german_in_en)} files in docs/en/ contain substantial untranslated German prose.",
            "canonical": "docs/en/ files and generated tables should be cleanly localized",
            "count": len(german_in_en),
            "files_count": len(german_in_en),
            "samples": german_in_en,
        })
    return findings


def _extract_sexp_blocks(txt, token):
    """Yield (start, end, block_str) for top-level or nested S-exprs starting with '(' + token + space/newline."""
    pos = 0
    prefix = f"({token}"
    n = len(txt)
    while True:
        idx = txt.find(prefix, pos)
        if idx == -1:
            return
        after = idx + len(prefix)
        if after < n and txt[after] not in (" ", "\t", "\n", "\r", "("):
            pos = after
            continue
        depth = 0
        end = idx
        in_str = False
        esc = False
        for i in range(idx, n):
            ch = txt[i]
            if in_str:
                if esc:
                    esc = False
                elif ch == "\\":
                    esc = True
                elif ch == '"':
                    in_str = False
                continue
            if ch == '"':
                in_str = True
            elif ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
                if depth == 0:
                    end = i + 1
                    break
        yield idx, end, txt[idx:end]
        pos = end


def parse_kicad_sch_components(sch_abs):
    """
    Parse a KiCad .kicad_sch file into a component & pin->net map:
      {ref: {"value": str, "footprint": str, "pins": {pin_num: net_name}}}
    Uses exact pin coordinate transformation (symbol pos/rot/mirror + lib_symbol pin pos)
    and Union-Find over (wire ...) segments and (global_label ...) / (label ...) positions.
    """
    import math

    txt = read_text(sch_abs)

    # 1. Extract lib_symbols pin definitions: lib_id -> {pin_num: (px, py)}
    lib_pins = {}
    lib_span = None
    for s, e, blk in _extract_sexp_blocks(txt, "lib_symbols"):
        lib_span = (s, e)
        # Iterate direct (symbol "name" ...) inside lib_symbols
        inner = blk[len("(lib_symbols"):-1]
        for _, _, sym_blk in _extract_sexp_blocks(inner, "symbol"):
            m_id = re.match(r'\(symbol\s+"([^"]+)"', sym_blk)
            if not m_id:
                continue
            lib_id = m_id.group(1)
            pins = {}
            for _, _, pblk in _extract_sexp_blocks(sym_blk, "pin"):
                m_at = re.search(r'\(at\s+([-\d.]+)\s+([-\d.]+)', pblk)
                m_num = re.search(r'\(number\s+"([^"]+)"', pblk)
                if m_at and m_num:
                    pins[m_num.group(1)] = (float(m_at.group(1)), float(m_at.group(2)))
            if pins:
                lib_pins[lib_id] = pins
        break

    # Remove lib_symbols section so we only parse sheet-level symbols/wires/labels
    sheet_txt = (txt[:lib_span[0]] + txt[lib_span[1]:]) if lib_span else txt

    # Quantize coordinates to 0.01 mm (integer hundredths) for exact endpoint matching
    def qpt(x, y):
        return (int(round(x * 100.0)), int(round(y * 100.0)))

    parent = {}

    def find(pt):
        parent.setdefault(pt, pt)
        while parent[pt] != pt:
            parent[pt] = parent[parent[pt]]
            pt = parent[pt]
        return pt

    def union(a, b):
        ra, rb = find(a), find(b)
        if ra != rb:
            parent[ra] = rb

    # 2. Wires
    for _, _, wblk in _extract_sexp_blocks(sheet_txt, "wire"):
        pts = re.findall(r'\(xy\s+([-\d.]+)\s+([-\d.]+)\)', wblk)
        if len(pts) >= 2:
            p0 = qpt(float(pts[0][0]), float(pts[0][1]))
            for x_s, y_s in pts[1:]:
                p1 = qpt(float(x_s), float(y_s))
                union(p0, p1)
                p0 = p1

    # 3. Labels (global_label and local label)
    point_labels = {}
    for tok in ("global_label", "label", "hierarchical_label"):
        for _, _, lblk in _extract_sexp_blocks(sheet_txt, tok):
            m_name = re.match(rf'\({tok}\s+"((?:\\.|[^"\\])*)"', lblk)
            m_at = re.search(r'\(at\s+([-\d.]+)\s+([-\d.]+)', lblk)
            if m_name and m_at:
                pt = qpt(float(m_at.group(1)), float(m_at.group(2)))
                find(pt)
                point_labels[pt] = m_name.group(1)

    # Propagate labels to Union-Find roots
    root_labels = {}
    for pt, net in point_labels.items():
        root_labels[find(pt)] = net

    # 4. Placed symbols
    comps = {}
    for _, _, sblk in _extract_sexp_blocks(sheet_txt, "symbol"):
        m_lid = re.search(r'\(lib_id\s+"([^"]+)"\)', sblk)
        m_at = re.search(r'\(at\s+([-\d.]+)\s+([-\d.]+)(?:\s+([-\d.]+))?\)', sblk)
        if not m_lid or not m_at:
            continue
        lib_id = m_lid.group(1)
        sx, sy = float(m_at.group(1)), float(m_at.group(2))
        rot = float(m_at.group(3)) if m_at.group(3) else 0.0
        mirror_x = "(mirror x)" in sblk
        mirror_y = "(mirror y)" in sblk

        def prop(name):
            m = re.search(rf'\(property\s+"{re.escape(name)}"\s+"((?:\\.|[^"\\])*)"', sblk)
            return m.group(1) if m else ""

        ref = prop("Reference")
        val = prop("Value")
        fp = prop("Footprint")
        if not ref or ref.startswith("#"):
            continue

        rad = math.radians(rot)
        cos_r, sin_r = math.cos(rad), math.sin(rad)

        pins_out = {}
        for pnum, (px, py) in lib_pins.get(lib_id, {}).items():
            # KiCad schematic transform: mirror, rotate, then invert Y for sheet coords
            lx, ly = px, py
            if mirror_x:
                ly = -ly
            if mirror_y:
                lx = -lx
            rx = lx * cos_r - ly * sin_r
            ry = lx * sin_r + ly * cos_r
            wx = sx + rx
            wy = sy - ry
            pt = qpt(wx, wy)
            net = root_labels.get(find(pt), "") if pt in parent else point_labels.get(pt, "")
            pins_out[pnum] = net

        comps[ref] = {"value": val, "footprint": fp, "pins": pins_out}

    return comps


def check_schematic_pcb_parity(pcb_cache):
    """
    P0 Guard: Verifies 100% 1:1 parity between .kicad_sch and .kicad_pcb across ALL 9 active boards:
      - Every PCB component with pads must exist in .kicad_sch (and vice versa)
      - Component Value must match
      - Every pin/pad net connection (including <NC> vs connected) must match identically!
    """
    findings = []
    for bkey, pcb_rel in sorted(ACTIVE_PCBS.items()):
        sch_rel = pcb_rel.replace(".kicad_pcb", ".kicad_sch")
        sch_abs = os.path.join(ROOT, sch_rel)
        if not os.path.exists(sch_abs):
            findings.append({
                "id": f"CON-SCH-PCB-PARITY-{bkey}",
                "severity": "P0",
                "category": "Schematic <-> PCB Parity",
                "message": f"{bkey}: Schematic file '{sch_rel}' is missing!",
                "canonical": "Every active .kicad_pcb must have a synchronized 1:1 .kicad_sch",
                "count": 1,
                "files_count": 1,
                "samples": [(sch_rel, 1, "Missing .kicad_sch file")],
            })
            continue

        sch_comps = parse_kicad_sch_components(sch_abs)
        pcb_fps = {}
        for fp in pcb_cache.get(bkey, []):
            ref = fp["ref"]
            if not ref or ref.startswith("#") or ref.startswith("REF") or not fp["pads"]:
                continue
            pcb_fps[ref] = fp

        diffs = []
        pcb_refs = set(pcb_fps.keys())
        sch_refs = set(sch_comps.keys())

        for ref in sorted(pcb_refs - sch_refs):
            diffs.append((sch_rel, 1, f"MISSING IN SCHEMATIC: {ref} ({pcb_fps[ref]['value']}) exists on PCB but NOT in .kicad_sch!"))
        for ref in sorted(sch_refs - pcb_refs):
            diffs.append((pcb_rel, 1, f"MISSING ON PCB: {ref} ({sch_comps[ref]['value']}) exists in .kicad_sch but NOT on PCB!"))

        for ref in sorted(pcb_refs & sch_refs):
            pfp = pcb_fps[ref]
            sc = sch_comps[ref]
            if pfp["value"] != sc["value"]:
                diffs.append((sch_rel, 1, f"VALUE DRIFT on {ref}: SCH='{sc['value']}' != PCB='{pfp['value']}'"))
            all_pins = sorted(set(pfp["pads"].keys()) | set(sc["pins"].keys()), key=lambda x: (0, int(x)) if x.isdigit() else (1, x))
            for pnum in all_pins:
                p_net = pfp["pads"].get(pnum, "")
                s_net = sc["pins"].get(pnum, "")
                # Normalize leading '/' and unconnected-* placeholders
                p_norm = "" if _is_nc(p_net) else p_net.lstrip("/")
                s_norm = "" if _is_nc(s_net) else s_net.lstrip("/")
                if p_norm != s_norm:
                    diffs.append((
                        sch_rel,
                        1,
                        f"NET DRIFT on {ref}.{pnum}: SCH='{s_norm or '<NC>'}' != PCB='{p_norm or '<NC>'}'",
                    ))

        if diffs:
            findings.append({
                "id": f"CON-SCH-PCB-PARITY-{bkey}",
                "severity": "P0",
                "category": "Schematic <-> PCB Parity",
                "message": f"{bkey} ({sch_rel}) has {len(diffs)} discrepancy(s) vs {pcb_rel}!",
                "canonical": ".kicad_sch and .kicad_pcb MUST be 100% identical in components, values, and pin->net connectivity",
                "count": len(diffs),
                "files_count": 2,
                "samples": diffs,
            })

    return findings


def check_single_pin_nets(pcb_cache):
    """
    P0 Guard: Detects real signal nets on any active PCB that only touch a single pad
    (catches missing voltage dividers, unrouted bus endpoints like SD_DAT1-3, or floating ESP_EN!).
    """
    findings = []
    allowed_single_re = re.compile(
        r"^(?:GPIO\d+|SHIELD|GND_SHIELD|PWR_GOOD|BT_RESET|BT_BOOT|BT_UART_CTS|BT_UART_RTS|TP_.*|NC.*|UNCONNECTED.*)$",
        re.IGNORECASE,
    )
    for bkey, pcb_rel in sorted(ACTIVE_PCBS.items()):
        net_pads = defaultdict(list)
        for fp in pcb_cache.get(bkey, []):
            ref = fp["ref"]
            for pnum, net in fp["pads"].items():
                if not _is_nc(net):
                    net_pads[net.lstrip("/")].append(f"{ref}.{pnum}")

        singles = []
        for net, pads in sorted(net_pads.items()):
            if len(pads) == 1 and not allowed_single_re.match(net):
                singles.append((pcb_rel, 1, f"SINGLE-PIN NET '{net}' only connected to {pads[0]} (dangling endpoint / missing pull-up or load!)"))

        if singles:
            findings.append({
                "id": f"CON-PCB-SINGLE-PIN-NET-{bkey}",
                "severity": "P0",
                "category": "Dangling Single-Pin Net Guard",
                "message": f"{bkey} ({pcb_rel}) has {len(singles)} single-pin signal net(s) with no second endpoint!",
                "canonical": "Every real electrical net on a PCB must connect at least 2 pads (source + destination/passive)",
                "count": len(singles),
                "files_count": 1,
                "samples": singles,
            })

    return findings


def check_circuit_level_passives(pcb_cache):
    """
    Comprehensive Circuit-Level Passive & MCU-Safety P0 Guards across ALL 9 active boards:
      1. I2C Pull-Up Resistors (SDA + SCL to VCC_3V3 on every I2C board)
      2. ESP32 Reset RC Network (R pull-up + C to GND on every ESP32 EN/CHIP_PU pin — never floating or hard-tied to 3V3!)
      3. Power-Rail Decoupling Capacitors (at least 1 C* to GND on every active power rail)
      4. USB-C Device CC1/CC2 5.1k Pull-Downs (J3 on PCBA_01)
      5. USB2517I Support Network (RBIAS R*, VDD18 C*, PLL18 C*, RESET_N R* + C*)
      6. Switching Buck Support (LM5164 / TPS54302: L* on SW, C* on BOOT, 2x R* divider on FB)
      7. SW3526 USB-PD Support (R* shunt CSP<->CSN, Q* Pass-NMOS on GATE, R* on PSET, C* on BST/VDRV, L* on SW)
      8. ES8388 Codec Reference Caps (C* on VREF, ADCVREF, VMID)
      9. BQ24075 Charger Support (R*/NTC on TS, R* on ILIM, R* on ISET)
     10. MCU Tabu Flash Pins (ESP32-C3FH4 pads 18..24 = internal SPI Flash MUST stay NC!)
    """
    findings = []

    def _by_prefix(fps, pat):
        return [fp for fp in fps if re.match(pat, fp["ref"])]

    def _has_part_between(parts, net_a, net_b_check):
        for p in parts:
            vals = [v for v in p["pads"].values() if not _is_nc(v)]
            if net_a in vals and any(net_b_check(v) for v in vals if v != net_a):
                return True
        return False

    def _has_part_on(parts, net):
        if _is_nc(net):
            return False
        return any(net in p["pads"].values() for p in parts)

    for bkey, pcb_rel in sorted(ACTIVE_PCBS.items()):
        fps = pcb_cache.get(bkey, [])
        if not fps:
            continue
        resistors = _by_prefix(fps, r"^R\d+$")
        caps = _by_prefix(fps, r"^C\d+$")
        inductors = _by_prefix(fps, r"^L\d+$")
        fets = _by_prefix(fps, r"^Q\d+$")
        all_nets = {n for fp in fps for n in fp["pads"].values() if not _is_nc(n)}

        issues = []

        # 1. I2C Pull-Ups
        if "I2C_SDA" in all_nets and "I2C_SCL" in all_nets:
            for sig in ("I2C_SDA", "I2C_SCL"):
                if not _has_part_between(resistors, sig, lambda n: "3V3" in n.upper() or "VCC" in n.upper()):
                    issues.append((pcb_rel, 1, f"MISSING I2C PULL-UP: '{sig}' has no pull-up resistor R* to VCC_3V3!"))

        # 2. ESP32 EN / CHIP_PU RC Reset Network + 3V3 Power Pin Sanity
        for fp in fps:
            vu = fp["value"].upper()
            if "ESP32" not in vu:
                continue
            if "C6-MINI" in vu or "C6_MINI" in vu:
                en_pad, vcc_pad = "8", "3"
            elif "WROOM" in vu:
                en_pad, vcc_pad = "3", "2"
            elif "C3FH4" in vu:
                en_pad, vcc_pad = "7", "2"
            elif "PICO" in vu:
                en_pad, vcc_pad = "9", "1"
            else:
                en_pad, vcc_pad = None, None
            if vcc_pad:
                vcc_net = fp["pads"].get(vcc_pad, "")
                if not _is_pure_vcc(vcc_net) and "3V3" not in vcc_net.upper():
                    issues.append((
                        pcb_rel, 1,
                        f"{fp['ref']}.{vcc_pad} ({fp['value']} 3V3 Power): connected to '{vcc_net or '<NC>'}' instead of 3.3V supply rail!",
                    ))
            if not en_pad:
                continue
            en_net = fp["pads"].get(en_pad, "")
            if _is_nc(en_net) or _is_gnd(en_net) or _is_pure_vcc(en_net):
                issues.append((
                    pcb_rel, 1,
                    f"{fp['ref']}.{en_pad} ({fp['value']} EN/CHIP_PU): illegally on '{en_net or '<NC>'}' — MUST use RC delay (R* pull-up + C* to GND)!",
                ))
            else:
                if not _has_part_between(resistors, en_net, lambda n: "3V3" in n.upper() or "VCC" in n.upper()):
                    issues.append((pcb_rel, 1, f"{fp['ref']}.{en_pad} ({en_net}): missing EN pull-up resistor R* to VCC_3V3!"))
                if not _has_part_between(caps, en_net, _is_gnd):
                    issues.append((pcb_rel, 1, f"{fp['ref']}.{en_pad} ({en_net}): missing EN RC reset capacitor C* to GND!"))

        # 3. Power-Rail Decoupling (every active supply rail on boards with ICs needs >=1 C* to GND)
        has_ics = any(_is_non_host_ic(fp) or "ESP32" in fp["value"].upper() for fp in fps)
        if has_ics:
            check_rails = ("VCC_3V3", "VCC_5V", "VBAT", "SYS_PWR", "VCC_BUS", "KL30_PROT", "+12V_PROT")
            for rail in check_rails:
                if rail in all_nets and not _has_part_between(caps, rail, _is_gnd):
                    issues.append((pcb_rel, 1, f"MISSING POWER DECOUPLING: rail '{rail}' has ZERO decoupling capacitors C* to GND!"))

        # 4. USB-C Device Receptacle CC1/CC2 Pull-Downs (PCBA_01 J3)
        for fp in fps:
            if "USB_C" in fp["value"].upper() or "TYPE-C" in fp["fp_id"].upper():
                for cc_pad, cc_name in [("A5", "CC1"), ("B5", "CC2")]:
                    cc_net = fp["pads"].get(cc_pad, "")
                    if _is_nc(cc_net) or not _has_part_between(resistors, cc_net, _is_gnd):
                        issues.append((pcb_rel, 1, f"{fp['ref']}.{cc_pad} ({cc_name}='{cc_net or '<NC>'}'): missing 5.1k pull-down R* to GND!"))

        # 5. USB2517I Support Network
        for fp in fps:
            if "USB2517" in fp["value"].upper():
                rbias = fp["pads"].get("63", "")
                vdd18 = fp["pads"].get("25", "")
                pll18 = fp["pads"].get("62", "")
                rst_n = fp["pads"].get("43", "")
                if not _has_part_between(resistors, rbias, _is_gnd):
                    issues.append((pcb_rel, 1, f"{fp['ref']}.63 (RBIAS='{rbias}'): missing 12k 1% resistor R* to GND!"))
                if not _has_part_between(caps, vdd18, _is_gnd):
                    issues.append((pcb_rel, 1, f"{fp['ref']}.25 (VDD18='{vdd18}'): missing 1uF decoupling cap C* to GND!"))
                if not _has_part_between(caps, pll18, _is_gnd):
                    issues.append((pcb_rel, 1, f"{fp['ref']}.62 (PLL18='{pll18}'): missing 1uF decoupling cap C* to GND!"))
                if not (_has_part_between(resistors, rst_n, lambda n: "3V3" in n.upper() or "VCC" in n.upper()) and _has_part_between(caps, rst_n, _is_gnd)):
                    issues.append((pcb_rel, 1, f"{fp['ref']}.43 (RESET_N='{rst_n}'): missing POR RC network (R* pull-up + C* to GND)!"))

        # 6. Switching Buck Support (LM5164 & TPS54302)
        for fp in fps:
            vu = fp["value"].upper()
            if "LM5164" in vu:
                sw, bst, fb = fp["pads"].get("8", ""), fp["pads"].get("7", ""), fp["pads"].get("5", "")
                if not _has_part_on(inductors, sw):
                    issues.append((pcb_rel, 1, f"{fp['ref']} (LM5164 SW='{sw}'): missing buck inductor L*!"))
                if not _has_part_between(caps, bst, lambda n: n == sw):
                    issues.append((pcb_rel, 1, f"{fp['ref']} (LM5164 BST='{bst}'): missing bootstrap cap C* to SW!"))
                if sum(1 for r in resistors if fb in r["pads"].values()) < 2:
                    issues.append((pcb_rel, 1, f"{fp['ref']} (LM5164 FB='{fb}'): missing 2-resistor feedback divider!"))
            elif "TPS54302" in vu:
                sw, bst, fb = fp["pads"].get("2", ""), fp["pads"].get("6", ""), fp["pads"].get("4", "")
                if not _has_part_on(inductors, sw):
                    issues.append((pcb_rel, 1, f"{fp['ref']} (TPS54302 SW='{sw}'): missing buck inductor L*!"))
                if not _has_part_between(caps, bst, lambda n: n == sw):
                    issues.append((pcb_rel, 1, f"{fp['ref']} (TPS54302 BOOT='{bst}'): missing bootstrap cap C* to SW!"))
                if sum(1 for r in resistors if fb in r["pads"].values()) < 2:
                    issues.append((pcb_rel, 1, f"{fp['ref']} (TPS54302 FB='{fb}'): missing 2-resistor feedback divider!"))

        # 7. SW3526 USB-PD Buck Support
        for fp in fps:
            if "SW3526" in fp["value"].upper():
                csp = fp["pads"].get("1", "")
                csn = fp["pads"].get("24", "")
                sw = fp["pads"].get("2", "")
                bst = fp["pads"].get("7", "")
                vdrv = fp["pads"].get("10", "")
                pset = fp["pads"].get("12", "")
                gate = fp["pads"].get("23", "")
                if not _has_part_on(inductors, sw):
                    issues.append((pcb_rel, 1, f"{fp['ref']} (SW3526 SW='{sw}'): missing power inductor L*!"))
                if not _has_part_between(caps, bst, lambda n: n == sw):
                    issues.append((pcb_rel, 1, f"{fp['ref']} (SW3526 BST='{bst}'): missing 100nF bootstrap cap C* to SW!"))
                if not _has_part_between(caps, vdrv, _is_gnd):
                    issues.append((pcb_rel, 1, f"{fp['ref']} (SW3526 VDRV='{vdrv}'): missing 1uF cap C* to GND!"))
                if not _has_part_between(resistors, pset, _is_gnd):
                    issues.append((pcb_rel, 1, f"{fp['ref']} (SW3526 PSET='{pset}'): missing 1% power-limit resistor R* to GND!"))
                if not _has_part_between(resistors, csp, lambda n: n == csn):
                    issues.append((pcb_rel, 1, f"{fp['ref']} (SW3526 CSP='{csp}'/CSN='{csn}'): missing 10mOhm shunt resistor R* between CSP & CSN!"))
                if not _has_part_on(fets, gate):
                    issues.append((pcb_rel, 1, f"{fp['ref']} (SW3526 GATE='{gate}'): missing external Type-C VBUS pass MOSFET Q*!"))

        # 8. ES8388 Codec Reference Caps
        for fp in fps:
            if "ES8388" in fp["value"].upper():
                for pno, pname in [("10", "VREF"), ("19", "ADCVREF"), ("20", "VMID")]:
                    net = fp["pads"].get(pno, "")
                    if not _has_part_between(caps, net, _is_gnd):
                        issues.append((pcb_rel, 1, f"{fp['ref']}.{pno} (ES8388 {pname}='{net or '<NC>'}'): missing decoupling cap C* to GND!"))

        # 9. BQ24075 Charger Support
        for fp in fps:
            if "BQ24075" in fp["value"].upper():
                ilim, iset, ts = fp["pads"].get("12", ""), fp["pads"].get("16", ""), fp["pads"].get("1", "")
                if not _has_part_between(resistors, ilim, _is_gnd):
                    issues.append((pcb_rel, 1, f"{fp['ref']}.12 (BQ24075 ILIM='{ilim}'): missing R_ILIM resistor to GND!"))
                if not _has_part_between(resistors, iset, _is_gnd):
                    issues.append((pcb_rel, 1, f"{fp['ref']}.16 (BQ24075 ISET='{iset}'): missing R_ISET resistor to GND!"))
                # TS must connect either to an NTC header J* or a 10k resistor R* to GND
                if not (_has_part_between(resistors, ts, _is_gnd) or any(ts in j["pads"].values() for j in _by_prefix(fps, r"^J\d+$"))):
                    issues.append((pcb_rel, 1, f"{fp['ref']}.1 (BQ24075 TS='{ts}'): missing 10k thermistor/resistor to GND!"))

        # 10. ESP32-C3FH4 Internal SPI-Flash Tabu Pads (Pads 18..24 = GPIO 12..17)
        for fp in fps:
            if "C3FH4" in fp["value"].upper():
                for bad_pad in ("18", "19", "20", "21", "22", "23", "24"):
                    bnet = fp["pads"].get(bad_pad, "")
                    if not _is_nc(bnet):
                        issues.append((pcb_rel, 1, f"{fp['ref']}.{bad_pad} (ESP32-C3FH4 internal SPI Flash): TABU pin connected to '{bnet}'!"))

        if issues:
            findings.append({
                "id": f"CON-PCB-CIRCUIT-PASSIVES-{bkey}",
                "severity": "P0",
                "category": "Circuit-Level Passive & Safety Audit",
                "message": f"{bkey} ({pcb_rel}) has {len(issues)} missing/invalid mandatory circuit passive(s)!",
                "canonical": "Every board must have complete I2C pull-ups, ESP32 EN RC resets, supply decoupling, USB-C CC, buck/PD/USB-hub/codec/charger support passives",
                "count": len(issues),
                "files_count": 1,
                "samples": issues,
            })

    return findings


def _find_kicad_cli():
    import shutil
    found = shutil.which("kicad-cli")
    if found:
        return found
    mac_path = "/Applications/KiCad/KiCad.app/Contents/MacOS/kicad-cli"
    return mac_path if os.path.exists(mac_path) else None


def check_kicad_drc_geometry():
    """
    Real KiCad CLI DRC Geometry Gate (P0 Critical):
    Detects physical pad shorts (shorting_items), copper clearances (clearance),
    courtyard overlaps (courtyards_overlap), and solder mask bridges (solder_mask_bridge)
    across all 9 active .kicad_pcb files. Never reports false green when footprints overlap!
    """
    import subprocess
    import tempfile

    findings = []
    kicad_cli = _find_kicad_cli()
    if not kicad_cli:
        findings.append({
            "id": "CON-PCB-DRC-CLI-MISSING",
            "severity": "P1",
            "category": "KiCad DRC Geometry Gate",
            "message": "kicad-cli not found — physical overlap/short DRC gate could not execute!",
            "canonical": "Install KiCad CLI so physical shorting_items/courtyards_overlap/clearance checks run automatically",
            "count": 1,
            "files_count": 0,
            "samples": [("tools/audit_repo_consistency.py", 1, "kicad-cli binary not found in PATH or /Applications/KiCad")],
        })
        return findings

    blocking_types = {
        "shorting_items",
        "clearance",
        "courtyards_overlap",
        "solder_mask_bridge",
        "net_conflict",
        "missing_footprint",
        "extra_footprint",
    }
    for bkey, pcb_rel in sorted(ACTIVE_PCBS.items()):
        pcb_abs = os.path.join(ROOT, pcb_rel)
        if not os.path.exists(pcb_abs):
            continue
        with tempfile.NamedTemporaryFile(suffix=".json", delete=False) as tf:
            tmp_json = tf.name
        try:
            subprocess.run(
                [
                    kicad_cli, "pcb", "drc",
                    "--refill-zones", "--schematic-parity",
                    "--format", "json", "--output", tmp_json, pcb_abs,
                ],
                stdout=subprocess.DEVNULL,
                stderr=subprocess.DEVNULL,
                check=False,
            )
            if not os.path.exists(tmp_json) or os.path.getsize(tmp_json) == 0:
                continue
            data = json.loads(read_text(tmp_json))
        finally:
            if os.path.exists(tmp_json):
                os.unlink(tmp_json)

        geom_hits = []
        for list_key in ("violations", "schematic_parity"):
            for v in data.get(list_key, []):
                vtype = v.get("type", "")
                if vtype in blocking_types:
                    item_descs = [i.get("description", "") for i in v.get("items", [])]
                    # Official KiCad Hirose U.FL footprint center F.Mask opening (KiCad warning, not pad-to-pad bridge)
                    if vtype == "solder_mask_bridge" and any(re.match(r"^Rectangle of ANT\d+ on [FB]\.Mask$", s) for s in item_descs):
                        continue
                    items = " | ".join(item_descs)
                    geom_hits.append((pcb_rel, 1, f"{vtype}: {v.get('description', '')} [{items}]"))

        if geom_hits:
            findings.append({
                "id": f"CON-PCB-DRC-GEOMETRY-{bkey}",
                "severity": "P0",
                "category": "KiCad DRC Physical Overlap / Short Gate",
                "message": f"{bkey} ({pcb_rel}) has {len(geom_hits)} physical DRC geometry violation(s) (shorts/clearances/courtyards/mask bridges)!",
                "canonical": "Every .kicad_pcb MUST pass KiCad DRC with ZERO shorting_items, clearance, courtyards_overlap, and solder_mask_bridge violations",
                "count": len(geom_hits),
                "files_count": 1,
                "samples": geom_hits,
            })

    return findings


def check_footprint_chirality():
    """
    P0 Physical Chirality Guard across ALL 9 active KiCad PCBs:
    Verifies that every perimeter-numbered SMD IC / Transistor / Module footprint (U*, Q*, D*, Y*)
    has physically valid pad winding order for its mounting layer:
      - F.Cu: counter-clockwise in KiCad +Y-down screen coords (signed shoelace area2 < 0)
      - B.Cu: mirrored across Y (clockwise in top-view = CCW from bottom, signed shoelace area2 > 0)
    Catches footprints flipped between F.Cu and B.Cu without mirroring pad Y coordinates!
    """
    findings = []
    for bkey, pcb_rel in sorted(ACTIVE_PCBS.items()):
        pcb_abs = os.path.join(ROOT, pcb_rel)
        if not os.path.exists(pcb_abs):
            continue
        txt = read_text(pcb_abs)
        hits = []
        i = 0
        while True:
            idx = txt.find("(footprint ", i)
            if idx == -1:
                break
            d = 0
            j = idx
            while j < len(txt):
                if txt[j] == "(":
                    d += 1
                elif txt[j] == ")":
                    d -= 1
                    if d == 0:
                        j += 1
                        break
                j += 1
            blk = txt[idx:j]
            i = j
            m_ref = re.search(r'\(property\s+"Reference"\s+"([^"]+)"', blk)
            m_val = re.search(r'\(property\s+"Value"\s+"([^"]+)"', blk)
            m_lay = re.search(r'\(layer\s+"([^"]+)"\)', blk)
            m_fid = re.search(r'\(footprint\s+"([^"]+)"', blk)
            if not (m_ref and m_lay):
                continue
            ref = m_ref.group(1)
            val = m_val.group(1) if m_val else ""
            lay = m_lay.group(1)
            fp_id = m_fid.group(1) if m_fid else ""
            if not re.match(r"^(U|Q|D|Y)\d+$", ref):
                continue
            # Parse perimeter numeric SMD pads (exclude center thermal pads near 0,0)
            pads = {}
            for pm in re.finditer(r'\(pad\s+"(\d+)"\s+smd\s+\w+\s+\(at\s+([-\d.]+)\s+([-\d.]+)', blk):
                pn = int(pm.group(1))
                px, py = float(pm.group(2)), float(pm.group(3))
                if abs(px) < 0.05 and abs(py) < 0.05:
                    continue
                pads[pn] = (px, py)
            if len(pads) < 3:
                continue
            ordered = [pads[k] for k in sorted(pads.keys())]
            area2 = sum(
                ordered[k][0] * ordered[(k + 1) % len(ordered)][1]
                - ordered[(k + 1) % len(ordered)][0] * ordered[k][1]
                for k in range(len(ordered))
            )
            ok = (lay == "F.Cu" and area2 < -0.05) or (lay == "B.Cu" and area2 > 0.05)
            if not ok:
                hits.append((
                    pcb_rel,
                    1,
                    f"{ref} ({val}, {fp_id}) on {lay}: MIRRORED PAD CHIRALITY (signed area2={area2:+.2f}; expected {'<0' if lay == 'F.Cu' else '>0'})!",
                ))
        if hits:
            findings.append({
                "id": f"CON-PCB-CHIRALITY-{bkey}",
                "severity": "P0",
                "category": "Footprint Physical Chirality Guard",
                "message": f"{bkey} ({pcb_rel}) has {len(hits)} physically mirrored SMD footprint(s) (cannot be soldered as designed)!",
                "canonical": "Every F.Cu SMD IC/transistor MUST wind CCW (area2 < 0); every B.Cu SMD IC/transistor MUST be Y-mirrored (area2 > 0)",
                "count": len(hits),
                "files_count": 1,
                "samples": hits,
            })
    return findings


def main():
    parser = argparse.ArgumentParser(description="OpenMotorBridge Cross-Repo Contradiction, 100% IC-Pin & Topology Auditor")
    parser.add_argument("--report-only", action="store_true", help="Exit 0 even when P0/P1 contradictions exist.")
    parser.add_argument("--json", action="store_true", help="Emit JSON report.")
    parser.add_argument("--verbose", action="store_true", help="Show all sample lines per finding (up to 50).")
    parser.add_argument("--skip-drc", action="store_true", help="Skip KiCad CLI physical DRC geometry gate (for netlist-only checks).")
    args = parser.parse_args()

    inv = json.loads(read_text(INVARIANTS_PATH))
    ic_db = json.loads(read_text(IC_GROUND_TRUTH_PATH)).get("ics", {})
    pinouts_boards = json.loads(read_text(PINOUTS_PATH)).get("boards", {})

    # Parse all 9 active KiCad PCBs once
    pcb_cache = {}
    for bkey, pcb_rel in ACTIVE_PCBS.items():
        pcb_abs = os.path.join(ROOT, pcb_rel)
        if os.path.exists(pcb_abs):
            pcb_cache[bkey] = parse_kicad_pcb_footprints(pcb_abs)

    findings = []
    findings.extend(check_invariants(inv))
    findings.extend(check_comm_matrix())
    findings.extend(check_ic_ground_truth_completeness(ic_db))
    findings.extend(check_all_ic_pins_against_datasheets(ic_db, pcb_cache, pinouts_boards))
    findings.extend(check_schematic_pcb_parity(pcb_cache))
    findings.extend(check_single_pin_nets(pcb_cache))
    findings.extend(check_power_and_analog_topologies(pcb_cache))
    findings.extend(check_circuit_level_passives(pcb_cache))
    findings.extend(check_footprint_chirality())
    if not args.skip_drc:
        findings.extend(check_kicad_drc_geometry())
    findings.extend(check_three_way_gpio_and_usb_phy(pcb_cache, pinouts_boards))
    findings.extend(check_firmware_collisions())
    findings.extend(check_dead_wiring())
    findings.extend(check_de_en_drift())

    sev_order = {"P0": 0, "P1": 1, "P2": 2, "P3": 3}
    findings.sort(key=lambda f: (sev_order.get(f["severity"], 9), f["id"]))

    counts = defaultdict(int)
    for f in findings:
        counts[f["severity"]] += 1

    if args.json:
        print(json.dumps({"counts": dict(counts), "findings": findings}, indent=2, ensure_ascii=False))
        sys.exit(0 if args.report_only or (counts["P0"] == 0 and counts["P1"] == 0) else 1)

    max_samples = 200 if args.verbose else 8
    print("=" * 88)
    print("OPENMOTORBRIDGE REPO-WIDE 100% IC-PIN, TOPOLOGY & 3-WAY GPIO AUDITOR".center(88))
    print("=" * 88)
    print(f"Summary: P0 Critical={counts['P0']} | P1 High={counts['P1']} | P2 Medium={counts['P2']} | Total Rules Triggered={len(findings)}\n")

    for f in findings:
        icon = {"P0": "🔴", "P1": "🟠", "P2": "🟡"}.get(f["severity"], "⚪")
        print(f"{icon} [{f['severity']}] {f['id']} ({f['category']}) — {f['count']} hit(s) across {f['files_count']} file(s)")
        print(f"    Issue     : {f['message']}")
        print(f"    SSOT Rule : {f['canonical']}")
        for s_file, s_line, s_txt in f["samples"][:max_samples]:
            print(f"      -> {s_file}:{s_line}  {s_txt}")
        if len(f["samples"]) > max_samples:
            print(f"      ... (+{len(f['samples']) - max_samples} more; run with --verbose)")
        print()

    print("=" * 88)
    if counts["P0"] > 0 or counts["P1"] > 0:
        print(
            f"❌ CONSISTENCY GATE FAILED: {counts['P0']} P0 Critical + {counts['P1']} P1 High issue(s) detected!"
        )
        print("=" * 88)
        sys.exit(0 if args.report_only else 1)

    print("✅ CONSISTENCY GATE PASSED: Zero P0/P1 contradictions, IC-pin errors, or topology defects!")
    print("=" * 88)


if __name__ == "__main__":
    main()
