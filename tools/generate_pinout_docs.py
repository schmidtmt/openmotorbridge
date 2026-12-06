#!/usr/bin/env python3
"""
tools/generate_pinout_docs.py
=============================
Generates the authoritative PCBA Pinout Reference Appendices directly from the
Single Source of Truth (SSOT):
  data/pcba_pinouts.json

Outputs:
  - docs/de/appendix/A_pcba_pinouts.md
  - docs/en/appendix/A_pcba_pinouts.md

Usage:
  python3 tools/generate_pinout_docs.py
"""

import json
import os
import sys

JSON_PATH = os.path.join(os.path.dirname(__file__), "../data/pcba_pinouts.json")
OUTPUT_DE = os.path.join(os.path.dirname(__file__), "../docs/de/appendix/A_pcba_pinouts.md")
OUTPUT_EN = os.path.join(os.path.dirname(__file__), "../docs/en/appendix/A_pcba_pinouts.md")

BOARD_ORDER = [
    "PCBA_01",
    "PCBA_03",
    "PCBA_05",
    "PCBA_07",
    "PCBA_08",
    "PCBA_09",
    "PCBA_10",
]


def render_mcu_table(b, lang="de"):
    pins = b.get("pins", [])
    if not pins:
        return "*Keine MCU-Pinbelegung definiert.*" if lang == "de" else "*No MCU pinout defined.*"

    lines = []
    if lang == "de":
        lines.append("| Pad | Signal / KiCad Net | ESP32 GPIO | Firmware Define | Ziel / IC | Signal-Typ & Elektr. Spezifikation |")
        lines.append("| :---: | :--- | :---: | :--- | :--- | :--- |")
    else:
        lines.append("| Pad | Signal / KiCad Net | ESP32 GPIO | Firmware Define | Target / IC | Signal Type & Electrical Spec |")
        lines.append("| :---: | :--- | :---: | :--- | :--- | :--- |")

    for p in pins:
        pad = str(p.get("pad", "-"))
        net = f"`{p['net']}`" if p.get("net") else "-"
        gpio = f"GPIO {p['gpio']}" if p.get("gpio") is not None else "-"
        fw = f"`{p['fw_define']}`" if p.get("fw_define") else "-"
        target = p.get("target", "-")

        desc = p.get("description", "-")
        sig_type = p.get("signal_type")
        detail = f"**{sig_type}** – {desc}" if sig_type else desc

        lines.append(f"| {pad} | {net} | {gpio} | {fw} | {target} | {detail} |")

    return "\n".join(lines)


def render_subchips_tables(b, lang="de"):
    sub_chips = b.get("sub_chips", {})
    if not sub_chips:
        return "*Keine separaten Sub-Chips auf dieser Baugruppe.*" if lang == "de" else "*No separate sub-chips on this assembly.*"

    blocks = []
    for sc_key, sc in sub_chips.items():
        lines = []
        name = sc.get("name", sc_key)
        ref = sc.get("ref", sc_key)
        pkg = sc.get("package", "")
        ds_url = sc.get("datasheet_url")
        pin_url = sc.get("pin_description_url", ds_url)
        table_ref = sc.get("table_ref", "Pinout & Pin Functions")

        lines.append(f"#### Sub-Chip `{ref}`: {name} ({pkg})")
        if ds_url:
            if lang == "de":
                lines.append(f"> **Hersteller-Datenblatt:** [{name}]({ds_url}) | **Pin-Definition:** [{table_ref}]({pin_url})  ")
            else:
                lines.append(f"> **Manufacturer Datasheet:** [{name}]({ds_url}) | **Pin Definitions:** [{table_ref}]({pin_url})  ")
        lines.append("")

        if lang == "de":
            lines.append("| Pad | Pin-Name | Signal / KiCad Net | Signal-Typ | Ziel / Quelle | Funktion & Elektr. Spezifikation |")
            lines.append("| :---: | :--- | :--- | :---: | :--- | :--- |")
        else:
            lines.append("| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |")
            lines.append("| :---: | :--- | :--- | :---: | :--- | :--- |")

        for p in sc.get("pins", []):
            pad = str(p.get("pad", "-"))
            pname = p.get("pin_name", "-")
            net = f"`{p['net']}`" if p.get("net") else "-"
            stype = p.get("type", "-")
            target = p.get("target", "-")
            spec = p.get("spec", "-")
            lines.append(f"| {pad} | `{pname}` | {net} | **{stype}** | {target} | {spec} |")

        blocks.append("\n".join(lines))

    return "\n\n".join(blocks)


def render_connectors_tables(b, lang="de"):
    connectors = b.get("connectors", {})
    if not connectors:
        return "*Keine externen Steckverbinder auf dieser Baugruppe.*" if lang == "de" else "*No external connectors on this assembly.*"

    blocks = []
    for c_key, c in connectors.items():
        lines = []
        ref = c.get("ref", c_key)
        name = c.get("name", "")
        ctype = c.get("type", "")
        mating = c.get("mating", "")

        if lang == "de":
            lines.append(f"#### Stecker `{ref}`: {name}")
        else:
            lines.append(f"#### Connector `{ref}`: {name}")
        meta_info = []
        if ctype:
            meta_info.append(f"**Typ:** `{ctype}`" if lang == "de" else f"**Type:** `{ctype}`")
        if mating:
            meta_info.append(f"**Gegenstecker:** `{mating}`" if lang == "de" else f"**Mating Connector:** `{mating}`")
        if meta_info:
            lines.append(f"> {' | '.join(meta_info)}  ")
        lines.append("")

        if lang == "de":
            lines.append("| Pin | Signal / KiCad Net | Signal-Typ | Elektrische Spezifikation & Funktion |")
            lines.append("| :---: | :--- | :---: | :--- |")
        else:
            lines.append("| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |")
            lines.append("| :---: | :--- | :---: | :--- |")

        for p in c.get("pins", []):
            pin = str(p.get("pin", "-"))
            net = f"`{p['net']}`" if p.get("net") else "-"
            stype = p.get("type", "-")
            spec = p.get("spec", "-")
            lines.append(f"| **{pin}** | {net} | **{stype}** | {spec} |")

        blocks.append("\n".join(lines))

    return "\n\n".join(blocks)


def generate_appendix(data, lang="de"):
    boards = data.get("boards", {})
    meta = data.get("_meta", {})
    ordered_keys = [k for k in BOARD_ORDER if k in boards] + [k for k in boards if k not in BOARD_ORDER]

    lines = []
    if lang == "de":
        lines.append("# Anhang A – Vollständige PCBA Pinout-, Sub-Chip- & Stecker-Tabellen (SSOT)")
        lines.append("")
        lines.append(f"> **SSOT-Quelldatei:** [`data/pcba_pinouts.json`](../../../data/pcba_pinouts.json)  ")
        lines.append(f"> **Architektur-Hauptkapitel:** [Kapitel 07 – Hardware-Architektur & Platinen-Lineup](../07_pcba_hardware_architecture.md)  ")
        if meta.get("version"):
            lines.append(f"> **Revision:** `{meta.get('version')}`  ")
        lines.append("")
        lines.append("Dieser Anhang enthält sämtliche maschinengenerierten MCU-Pinbelegungen, Sub-Chip-Matrizen und Steckverbinder-Pinouts aller aktiven OpenMotorBridge-Platinen. Die zugehörige Architektur-, Stackup- und Funktionsbeschreibung befindet sich in [Kapitel 07](../07_pcba_hardware_architecture.md).")
        lines.append("")
        lines.append("## Schnellnavigation")
        lines.append("")
        lines.append("| Platinen-ID | Bezeichnung | MCU / SoC | MCU-Pins | Sub-Chips | Stecker |")
        lines.append("| :--- | :--- | :--- | :---: | :---: | :---: |")
    else:
        lines.append("# Appendix A – Complete PCBA Pinout, Sub-Chip & Connector Reference Tables (SSOT)")
        lines.append("")
        lines.append(f"> **SSOT Source File:** [`data/pcba_pinouts.json`](../../../data/pcba_pinouts.json)  ")
        lines.append(f"> **Main Architecture Chapter:** [Chapter 07 – Hardware Architecture & Board Lineup](../07_pcba_hardware_architecture.md)  ")
        if meta.get("version"):
            lines.append(f"> **Revision:** `{meta.get('version')}`  ")
        lines.append("")
        lines.append("This appendix contains all machine-generated MCU pinout tables, sub-chip matrices, and external connector pinouts for every active OpenMotorBridge PCB assembly. For board architecture, layer stackup, 3D renders, and functional descriptions, see [Chapter 07](../07_pcba_hardware_architecture.md).")
        lines.append("")
        lines.append("## Quick Navigation")
        lines.append("")
        lines.append("| Board ID | Designation | MCU / SoC | MCU Pins | Sub-Chips | Connectors |")
        lines.append("| :--- | :--- | :--- | :---: | :---: | :---: |")

    for k in ordered_keys:
        b = boards[k]
        anchor = k.lower().replace("_", "-")
        label = k.replace("_", " ")
        mcu = b.get("mcu", "-")
        lines.append(
            f"| [**{label}**](#{anchor}) | {b.get('name', '-')} | `{mcu}` | {len(b.get('pins', []))} | {len(b.get('sub_chips', {}))} | {len(b.get('connectors', {}))} |"
        )

    lines.append("")
    lines.append("---")
    lines.append("")

    for k in ordered_keys:
        b = boards[k]
        anchor = k.lower().replace("_", "-")
        label = k.replace("_", " ")
        mcu = b.get("mcu", "-")
        kicad = b.get("kicad_pcb", "")
        fw_hdr = b.get("fw_header", "")

        lines.append(f'<a id="{anchor}"></a>')
        lines.append(f"## {label}: {b.get('name', '')}")
        lines.append("")
        meta_parts = [f"**MCU:** `{mcu}`"]
        if kicad:
            meta_parts.append(f"**KiCad PCB:** `{kicad}`")
        if fw_hdr:
            meta_parts.append(f"**Firmware Header:** `{fw_hdr}`")
        lines.append("> " + " | ".join(meta_parts))
        lines.append("")

        if lang == "de":
            lines.append(f"### {label} – Externe Steckverbinder")
        else:
            lines.append(f"### {label} – External Connectors")
        lines.append("")
        lines.append(render_connectors_tables(b, lang))
        lines.append("")

        if lang == "de":
            lines.append(f"### {label} – MCU-Pinout-Matrix (`{mcu}`)")
        else:
            lines.append(f"### {label} – MCU Pinout Matrix (`{mcu}`)")
        lines.append("")
        lines.append(render_mcu_table(b, lang))
        lines.append("")

        if lang == "de":
            lines.append(f"### {label} – Sub-Chips & Peripherie-Bausteine")
        else:
            lines.append(f"### {label} – Sub-Chips & Peripheral ICs")
        lines.append("")
        lines.append(render_subchips_tables(b, lang))
        lines.append("")
        lines.append("---")
        lines.append("")

    if lang == "de":
        lines.append("*Automatisch generiert durch `tools/generate_pinout_docs.py` aus `data/pcba_pinouts.json`.*")
    else:
        lines.append("*Automatically generated by `tools/generate_pinout_docs.py` from `data/pcba_pinouts.json`.*")

    return "\n".join(lines) + "\n"


def main():
    if not os.path.exists(JSON_PATH):
        print(f"Error: {JSON_PATH} not found!")
        sys.exit(1)

    with open(JSON_PATH, "r", encoding="utf-8") as f:
        data = json.load(f)

    for out_path, lang in [(OUTPUT_DE, "de"), (OUTPUT_EN, "en")]:
        os.makedirs(os.path.dirname(out_path), exist_ok=True)
        content = generate_appendix(data, lang=lang)
        with open(out_path, "w", encoding="utf-8") as f:
            f.write(content)
        print(f"[OK] Generated {out_path} ({len(content.splitlines())} lines)")


if __name__ == "__main__":
    main()
