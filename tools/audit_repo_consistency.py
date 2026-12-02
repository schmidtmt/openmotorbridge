#!/usr/bin/env python3
"""
OpenMotorBridge - Repo-Wide Consistency, Contradiction & Wiring Auditor
=======================================================================
Systematically detects cross-document contradictions, SSOT violations,
firmware pin/UART collisions, dead/unwired public APIs, orphaned protocol
packets, and DE <-> EN documentation drift across the ENTIRE repository.

Checks:
  [1/6] Architectural Ground-Truth Invariants (data/architecture_invariants.json)
        across docs/de/, docs/en/, data/, firmware/, webapp_pwa/, apps/
  [2/6] Communication Matrix Integrity (duplicate COMM_XX prefixes, duplicate links)
  [3/6] Firmware Pin & UART Resource Collisions (per target: duplicate GPIOs,
        duplicate UART_NUM_X driver installs, boot-loop hazards)
  [4/6] Firmware Dead / Unwired API & Orphaned Protocol Packet Audit
        (header functions never called, LoRa/USB TX without RX or vice versa)
  [5/6] DE <-> EN Documentation Structural & Translation Parity
  [6/6] Honest Severity Summary (P0 Critical, P1 High, P2 Medium)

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

SCAN_EXTS = (".md", ".json", ".c", ".cpp", ".h", ".hpp", ".js", ".dart", ".kt", ".py")
IGNORE_DIR_PARTS = ("/build/", "/managed_components/", "/node_modules/", "/.git/", "/archive/", "/__pycache__/")

FIRMWARE_TARGETS = [
    "firmware/main_controller/src",
    "firmware/front_node/src",
    "firmware/smart_cartridge/src",
    "firmware/smart_keyfob/src",
    "firmware/radar_submcu/src",
    "firmware/omm_module/src",
    "firmware/omm446_module/src",
]

GERMAN_STOPWORDS_RE = re.compile(
    r"\b(?:und|oder|für|wird|werden|über|zwischen|nicht|auch|sowie|ausschließlich|Zentralbox|Fahrzeug|Motorrad|Schutz|Verbindung)\b"
)


def read_text(path):
    with open(path, "r", encoding="utf-8", errors="replace") as f:
        return f.read()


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

    # Duplicate chapter prefixes in docs/de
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


def check_firmware_collisions():
    findings = []
    uart_install_re = re.compile(r"uart_driver_install\s*\(\s*([A-Za-z0-9_]+)")
    gpio_def_re = re.compile(r"^\s*#define\s+(PIN_[A-Z0-9_]+)\s+GPIO_NUM_(\d+)\b")
    uart_macro_re = re.compile(r"^\s*#define\s+([A-Z0-9_]+UART_PORT[A-Z0-9_]*)\s+(UART_NUM_\d+)\b")

    for target_rel in FIRMWARE_TARGETS:
        target_abs = os.path.join(ROOT, target_rel)
        if not os.path.isdir(target_abs):
            continue

        # 1. Resolve UART macros across BOTH .h and .cpp & detect multiple drivers installing the same UART_NUM_X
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
                if gm:
                    gpio_defs[int(gm.group(2))].append((gm.group(1), rel_f, idx))

        # Resolve chained UART macros (e.g. QCC_HELM1_UART_PORT -> BT802_HELM1_UART_PORT -> UART_NUM_2)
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
            # If uart_driver_install() uses a struct/array member (e.g. s_qcc_chips[c].uart_port),
            # collect every UART_NUM_X macro/literal referenced in that file's code.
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

        # 2. Detect duplicate GPIO_NUM_X definitions within the same firmware target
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
    # Check main_controller public C functions declared in *.h that have 0 callers in *.cpp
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
            # Count occurrences in all .cpp files: definition = 1, calls >= 1 -> total >= 2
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

    # Check LoRa v2 OMB_PKT_* TX vs RX parity in main_controller/src/sx1262_lora_engine.cpp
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


def check_pcba_pinouts_vs_kicad():
    """
    Compares MCU pad nets in data/pcba_pinouts.json against physical KiCad .kicad_pcb files.
    Intentionally FAILS (P0) whenever target SSOT pinouts have not yet been routed in KiCad!
    """
    findings = []
    pinouts_path = os.path.join(ROOT, "data", "pcba_pinouts.json")
    if not os.path.exists(pinouts_path):
        return findings
    data = json.loads(read_text(pinouts_path))
    boards = data.get("boards", {})

    for bkey, bcfg in sorted(boards.items()):
        pcb_rel = bcfg.get("pcb_file")
        mcu_ref = bcfg.get("mcu_ref")
        if not pcb_rel or not mcu_ref:
            continue
        pcb_abs = os.path.join(ROOT, pcb_rel)
        if not os.path.exists(pcb_abs):
            continue
        pcb_txt = read_text(pcb_abs)
        # Extract the footprint block for mcu_ref
        mcu_block = None
        for blk in pcb_txt.split("\n\t(footprint "):
            if f'"{mcu_ref}"' in blk and (
                f'(property "Reference" "{mcu_ref}"' in blk or f'(fp_text reference "{mcu_ref}"' in blk
            ):
                mcu_block = blk
                break
        if not mcu_block:
            continue

        pcb_pad_nets = {}
        cur_pad = None
        for line in mcu_block.splitlines():
            pm = re.match(r'^\s*\(pad\s+"([^"]+)"', line)
            if pm:
                cur_pad = pm.group(1)
            if cur_pad is not None:
                nm = re.search(r'\(net\s+(?:\d+\s+)?"([^"]*)"\)', line)
                if nm:
                    pcb_pad_nets[cur_pad] = nm.group(1).lstrip("/")
                    cur_pad = None
                elif line.strip() == ")":
                    cur_pad = None

        mismatches = []
        for p in bcfg.get("pins", []):
            pad = str(p.get("pad", ""))
            ssot_net = str(p.get("net", "")).lstrip("/")
            if not pad or not ssot_net or ssot_net in ("NC", "GND", "VCC_3V3", "3V3"):
                continue
            actual_net = pcb_pad_nets.get(pad, "<UNROUTED>")
            if actual_net != ssot_net:
                mismatches.append((
                    pcb_rel,
                    1,
                    f"{bkey} {mcu_ref}.Pad {pad} (GPIO {p.get('gpio')}): SSOT='{ssot_net}' != KiCad='{actual_net}'",
                ))
        if mismatches:
            findings.append({
                "id": f"CON-PCB-SSOT-MISMATCH-{bkey}",
                "severity": "P0",
                "category": "PCB vs Pinout SSOT",
                "message": f"{bkey} ({pcb_rel}) has {len(mismatches)} pin discrepancy(s) vs data/pcba_pinouts.json — KiCad PCB revision required before hardware freeze!",
                "canonical": "KiCad .kicad_pcb pad nets must match data/pcba_pinouts.json 1:1 before Gerber/JLCPCB release",
                "count": len(mismatches),
                "files_count": 2,
                "samples": mismatches[:8],
            })
    return findings


def main():
    parser = argparse.ArgumentParser(description="OpenMotorBridge Cross-Repo Contradiction & Wiring Auditor")
    parser.add_argument("--report-only", action="store_true", help="Exit 0 even when P0/P1 contradictions exist.")
    parser.add_argument("--json", action="store_true", help="Emit JSON report.")
    args = parser.parse_args()

    inv = json.loads(read_text(INVARIANTS_PATH))
    findings = []
    findings.extend(check_invariants(inv))
    findings.extend(check_comm_matrix())
    findings.extend(check_firmware_collisions())
    findings.extend(check_pcba_pinouts_vs_kicad())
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

    print("=" * 80)
    print("OPENMOTORBRIDGE REPO-WIDE CONTRADICTION & WIRING AUDITOR".center(80))
    print("=" * 80)
    print(f"Summary: P0 Critical={counts['P0']} | P1 High={counts['P1']} | P2 Medium={counts['P2']} | Total Rules Triggered={len(findings)}\n")

    for f in findings:
        icon = {"P0": "🔴", "P1": "🟠", "P2": "🟡"}.get(f["severity"], "⚪")
        print(f"{icon} [{f['severity']}] {f['id']} ({f['category']}) — {f['count']} hit(s) across {f['files_count']} file(s)")
        print(f"    Issue     : {f['message']}")
        print(f"    SSOT Rule : {f['canonical']}")
        for s_file, s_line, s_txt in f["samples"][:4]:
            print(f"      -> {s_file}:{s_line}  {s_txt}")
        print()

    print("=" * 80)
    if counts["P0"] > 0 or counts["P1"] > 0:
        print(
            f"❌ CONSISTENCY GATE FAILED: {counts['P0']} P0 Critical + {counts['P1']} P1 High contradiction(s)/collision(s) detected!"
        )
        print("=" * 80)
        sys.exit(0 if args.report_only else 1)

    print("✅ CONSISTENCY GATE PASSED: Zero P0/P1 contradictions or resource collisions!")
    print("=" * 80)


if __name__ == "__main__":
    main()
