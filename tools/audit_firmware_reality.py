#!/usr/bin/env python3
"""
OpenMotorBridge - Firmware Reality & Requirements Traceability Auditor
======================================================================
Enforces ZERO "Schein-Grün" (false-green status) across all 7 firmwares:
  1. Verifies every RTM requirement in `data/feature_traceability_matrix.json`
     claiming `verified` or `implemented_untested` actually contains ALL
     mandatory hardware/IDF symbols and ZERO forbidden stub/dummy patterns.
  2. Scans ALL `firmware/**/*.cpp` files for untracked simulation/stub patterns
     not explicitly accounted for as `stub`/`partial`/`deprecated` in the RTM.
  3. Cross-checks `data/system_communication_matrix.json`: FORBIDS any channel
     from claiming `fw_status == "implemented"` when its backing RTM feature is
     `stub`, `partial`, `missing`, or `deprecated`.
  4. Prints an honest feature reality dashboard (use `--strict-complete` as a
     production release gate to fail until 0 stubs/partial remain).
"""

import argparse
import glob
import json
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
RTM_PATH = os.path.join(ROOT, "data", "feature_traceability_matrix.json")
COMM_PATH = os.path.join(ROOT, "data", "system_communication_matrix.json")


def read_text(rel_or_abs):
    path = rel_or_abs if os.path.isabs(rel_or_abs) else os.path.join(ROOT, rel_or_abs)
    with open(path, "r", encoding="utf-8", errors="replace") as f:
        return f.read()


def main():
    parser = argparse.ArgumentParser(description="OpenMotorBridge Firmware Reality & RTM Auditor")
    parser.add_argument(
        "--strict-complete",
        action="store_true",
        help="Fail with exit code 1 if ANY requirement is still stub/partial/missing.",
    )
    args = parser.parse_args()

    rtm = json.loads(read_text(RTM_PATH))
    comm = json.loads(read_text(COMM_PATH))
    comm_by_id = {c["id"]: c for c in comm.get("channels", [])}

    global_stub_regexes = [re.compile(p) for p in rtm.get("global_forbidden_in_implemented", [])]
    reqs = rtm.get("requirements", [])

    truth_errors = []
    counts = {"verified": 0, "implemented_untested": 0, "partial": 0, "stub": 0, "missing": 0, "deprecated": 0}
    tracked_stub_files = set()

    print("=" * 80)
    print("OPENMOTORBRIDGE FIRMWARE REALITY & REQUIREMENTS TRACEABILITY AUDIT".center(80))
    print("=" * 80)

    # 1. Verify every RTM requirement
    print("\n[1/3] Checking RTM Requirements vs. Actual Firmware C++ Code...")
    for req in reqs:
        rid = req["id"]
        st = req["status"]
        counts[st] = counts.get(st, 0) + 1
        files = req.get("firmware_files", [])

        if st in ("stub", "partial", "missing", "deprecated"):
            for f in files:
                tracked_stub_files.add(os.path.normpath(f))

        # Check all declared files exist
        combined_src = ""
        for rel in files:
            abs_p = os.path.join(ROOT, rel)
            if not os.path.exists(abs_p):
                truth_errors.append(f"{rid}: referenced file missing: {rel}")
            else:
                combined_src += "\n" + read_text(abs_p)

        # If requirement claims implemented or verified -> enforce symbols & zero stubs!
        if st in ("verified", "implemented_untested"):
            for sym in req.get("required_symbols", []):
                if sym not in combined_src:
                    truth_errors.append(
                        f"{rid} claims '{st}' but required hardware/IDF symbol '{sym}' not found in {files}"
                    )
            for pat in req.get("forbidden_stub_patterns", []):
                if re.search(pat, combined_src):
                    truth_errors.append(
                        f"{rid} claims '{st}' but matched forbidden stub pattern /{pat}/ in {files}"
                    )
            for gpat in global_stub_regexes:
                if gpat.search(combined_src):
                    truth_errors.append(
                        f"{rid} claims '{st}' but matched global stub pattern /{gpat.pattern}/ in {files}"
                    )
            if st == "verified" and req.get("verification_test", "NONE") == "NONE":
                truth_errors.append(f"{rid} claims 'verified' but has verification_test == NONE")

        # Cross-check communication matrix honesty
        for cid in req.get("comm_ids", []):
            if cid not in comm_by_id:
                truth_errors.append(f"{rid}: references unknown comm_id '{cid}' not in system_communication_matrix.json")
                continue
            comm_st = comm_by_id[cid].get("fw_status")
            if st in ("stub", "partial", "missing", "deprecated") and comm_st == "implemented":
                truth_errors.append(
                    f"SCHEIN-GRUEN: {cid} claims fw_status='implemented' in system_communication_matrix.json "
                    f"but backing requirement {rid} is '{st}'!"
                )

    # 2. Scan ALL firmware .cpp files for untracked stubs
    print("[2/3] Scanning all firmware/**/*.cpp for untracked simulation/stub patterns...")
    all_cpps = sorted(glob.glob(os.path.join(ROOT, "firmware", "**", "*.cpp"), recursive=True))
    for abs_f in all_cpps:
        if "/build/" in abs_f or "/managed_components/" in abs_f:
            continue
        rel_f = os.path.normpath(os.path.relpath(abs_f, ROOT))
        if rel_f in tracked_stub_files:
            continue
        txt = read_text(abs_f)
        for gpat in global_stub_regexes:
            if gpat.search(txt):
                truth_errors.append(
                    f"UNTRACKED STUB in {rel_f}: matched /{gpat.pattern}/ (not declared as stub/partial/deprecated in RTM!)"
                )

    # 3. Print Honest Reality Dashboard
    print("[3/3] Feature Traceability Reality Summary:\n")
    print(f"  Total documented features tracked : {len(reqs)}")
    print(f"    ✅ Verified (code + unit/ether)  : {counts['verified']}")
    print(f"    🟡 Implemented (build-tested)    : {counts['implemented_untested']}")
    print(f"    🟠 Partial                       : {counts['partial']}")
    print(f"    🔴 Stub / Simulated              : {counts['stub']}")
    print(f"    ⬜ Planned / Not Yet Implemented : {counts['missing']}")
    print(f"    ⚪ Deprecated (cleanup pending)  : {counts['deprecated']}")

    open_reqs = [r for r in reqs if r["status"] in ("partial", "stub", "missing")]
    if open_reqs:
        print("\n  Open Firmware Gaps (honestly tracked):")
        for r in open_reqs:
            print(f"    - [{r['status'].upper():7s}] {r['id']} ({r['target_pcba']}): {r['title']}")

    print("\n" + "=" * 80)
    if truth_errors:
        print(f"❌ TRUTH GATE FAILED — {len(truth_errors)} Schein-Grün / Integrity Error(s):")
        for e in truth_errors:
            print(f"   • {e}")
        print("=" * 80)
        sys.exit(1)

    if args.strict_complete and open_reqs:
        print(f"❌ STRICT-COMPLETE GATE FAILED — {len(open_reqs)} open stub/partial requirement(s) remain.")
        print("=" * 80)
        sys.exit(1)

    print("✅ TRUTH GATE PASSED: Zero Schein-Grün! RTM, Comm-Matrix & Firmware Status are 100% honest.")
    print("=" * 80)


if __name__ == "__main__":
    main()
