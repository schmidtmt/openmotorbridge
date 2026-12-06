# OpenMotorBridge (v10.0) - Universal Motorcycle Intercom & Telemetry Bridge

<p align="center">
  <img src="docs/assets/openmotorbridge_logo.svg" alt="OpenMotorBridge Logo" width="220"/>
  &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;
  <img src="docs/assets/openmotormesh_logo.svg" alt="OpenMotorMesh Logo" width="220"/>
</p>

<p align="center">
  <a href="README.md"><img src="https://img.shields.io/badge/Language-English-blue.svg" alt="Language: English"/></a>
  <a href="README.de.md"><img src="https://img.shields.io/badge/Sprache-Deutsch-green.svg" alt="Sprache: Deutsch"/></a>
  <a href="https://cern-ohl.web.cern.ch/"><img src="https://img.shields.io/badge/Hardware%20License-CERN--OHL--S%20v2-orange.svg" alt="Hardware License: CERN-OHL-S v2"/></a>
  <a href="https://www.gnu.org/licenses/gpl-3.0.html"><img src="https://img.shields.io/badge/Software%20License-GPL%20v3-blue.svg" alt="Software License: GPL v3"/></a>
  <a href="https://creativecommons.org/licenses/by-sa/4.0/"><img src="https://img.shields.io/badge/Docs-CC%20BY--SA%204.0-lightgrey.svg" alt="Documentation: CC BY-SA 4.0"/></a>
</p>

**OpenMotorBridge (OMB)** is an open-source, cross-vendor communication and telemetry bridge for motorcycles. It seamlessly interconnects proprietary wireless intercom systems (**Sena Mesh 3.0** and **Cardo DMC Gen2**) with an open **2.4 GHz / 868 MHz OpenMotorMesh (OMM)**, high-precision **GNSS Tour Logging (Automotive Dead Reckoning)**, and a **wireless WebBLE PWA cockpit dashboard**.

---

## 📚 Technical Documentation

The modular technical specification is organized into **19 thematic chapters** plus **3 machine-generated / reference appendices**:

1. [**01 - System Architecture & Satellite Topology**](docs/en/01_system_architecture.md)  
   *The standardized functional nodes, Intercom Pods, de-sensing philosophy, RF diversity, Support-Van kit, and Android Companion integration.*

2. [**02 - Intercom Matrix, Hardware Profiles & Routing**](docs/en/02_intercom_matrix_profiles.md)  
   *The 5 OEM adapter classes A–E, LittleFS profile engine, zero-latency PTT (< 1.8 ms), and audio cross-matrix.*

3. [**03 - Audio DSP, Acoustics & Knowles MEMS Wind Tracking**](docs/en/03_audio_dsp_acoustics.md)  
   *1500V Bourns isolation, ES8388 Codec, Knowles MEMS acoustic wind sampling, and Raised-Cosine Ducking.*

4. [**04 - Mesh Network, LoRa & GNSS Navigation**](docs/en/04_mesh_lora_navigation.md)  
   *OpenMotorMesh (OMM), Dynamic Leader Election (DLE), 868 MHz LoRa fallback, and 10 Hz Multi-GNSS.*

4b. [**04b - OMM Autonomous Intercom Modules (2.4 GHz & 446 MHz PMR/DMR)**](docs/en/04b_omm_intercom_module.md)  
    *Shared-PCB `PCBA 09` (2.4 GHz HD-Mesh) & `PCBA 10` (Tri-Band 2.4 GHz + BT + 446 MHz PMR/DMR) for ECE 22.06 UCS helmets and Intercom Pods.*

5. [**05 - Power Management, UPS Battery & Power Gate**](docs/en/05_power_management_ups.md)  
   *LM5164-Q1 72V buck, BQ24075 UPS, TPS4H160-Q1 Quad Smart Switch, and Front Node TPS54302 / SW3526 30W USB-PD.*

6. [**06 - Telemetry Blackbox, SDIO Ringbuffer & WebDAV Sync**](docs/en/06_telemetry_blackbox_webdav.md)  
   *4-bit high-speed SDIO, GDPR/court-compliant ringbuffer, ECDSA SHA-256, and automated private cloud sync.*

7. [**07 - Hardware Architecture & Board Lineup (9 Active PCBAs)**](docs/en/07_pcba_hardware_architecture.md)  
   *All 9 active circuit boards (`PCBA 01`, `03`, `05`, `05C`, `05D`, `07`, `08`, `09`, `10`): layer stackup, impedance control, 3D renders, and functional zoning. Full pinout tables live in [Appendix A](docs/en/appendix/A_pcba_pinouts.md).*

8. [**08 - Mechanical Enclosures, CAD & Manufacturing Specs**](docs/en/08_enclosures_mechanics_cad.md)  
   *Screwless Dual-Rail Slide-In Monocoques (Type A & B), Universal Front Node (Type C), Mirror Pod (`PCBA 05C`), Sensor Puck (`PCBA 05D`), Radar 2.0 Winged Housing, and Smart-Keyfob (Type D). Vehicle kits & STL catalog live in [Appendix C](docs/en/appendix/C_vehicle_mounting_kits_cad.md).*

9. [**09 - Firmware Architecture, FreeRTOS & Rollback-OTA**](docs/en/09_firmware_architecture.md)  
   *Multi-core `ESP32-S31` (Main) & `ESP32-S31` + `ESP32-C5` 5 GHz Wi-Fi 6 (Front), Pod Co-Processors (`ESP32-C6`), ESP-NOW low-latency protocol (< 1.8 ms), and dual-bank rollback OTA.*

10. [**10 - WebApp PWA & Android Companion Operation**](docs/en/10_webapp_pwa_dashboard.md)  
    *Zero-cloud PWA WebBLE dashboard, native Android Companion (`bar.f0o.omb`), 5 GHz Auto-Hotspot & lwIP NAPT routing, L5 SOCKS5 cellular relay, OpenTrafficMap V2X, and 4-tier GPX export.*

11. [**11 - Smartphone Integration, Fast Charging & Cockpit Navigation**](docs/en/11_smartphone_integration_charging_navigation.md)  
    *30W USB-PD / 15W magnetic Qi charging, FSC-BT802 HFP 1.8 / A2DP audio, 2.4 GHz Cockpit-Navi SoftAP with NAPT routing, and Smart-Docking anti-theft telemetry.*

12. [**12 - Vehicle CAN-Bus Profiles, DBC JSON Schema & Universal Telemetry Engine**](docs/en/12_can_bus_vehicle_profiles.md)  
    *Data-driven LittleFS profiles for Harley-Davidson, BMW Motorrad, KTM, and OBD2, passive listen-only protection, and EKF tunnel dead reckoning.*

13. [**13 - Digital Simulation & Multi-Physics Master Testbench**](docs/en/13_simulation_testbench.md)  
    *9 modular Python testbenches and 10 HIL scenarios verifying SPICE, thermal, transients, RF, and acoustics.*

14. [**14 - EMC Hardening, RF Shielding & Environmental Protection**](docs/en/14_emv_rf_hardening.md)  
    *Automotive transient immunity (ISO 7637-2), 2.4 GHz vs 868 MHz isolation, IPC-CC-830B coating, and shock damping.*

15. [**15 - Bill of Materials (BOM) & SMT Manufacturing**](docs/en/15_bom_manufacturing.md)  
    *Complete BOM for JLCPCB SMT production, ordering checklist, 4-wire backbone harness, and COTS items.*

16. [**16 - Build Instructions, Wiring & Vehicle Installation**](docs/en/16_build_instructions_assembly.md)  
    *Step-by-step assembly guide for screwless v10 Slide-In Monocoques, 3D printing parameters (FDM vs. MJF), Front Node & Intercom Pod mounting, Smart-Keyfob build, and commissioning.*

17. [**17 - Automotive Standards & Technical References**](docs/en/17_standards_references.md)  
    *Index for ISO 7637-2, ISO 16750, ECE R10, RED 2014/53/EU, IEC 61672-1 Class 1, and Bluetooth SIG.*

18. [**18 - Legal Compliance, Privacy (GDPR) & Licensing**](docs/en/18_legal_compliance_dsgvo.md)  
    *Open-source licenses (GPL-3.0, CERN-OHL-S v2, CC BY-SA 4.0), GDPR compliance, and liability disclaimer.*

### 📎 Reference Appendices (SSOT & Catalogs)

* [**Appendix A - Complete PCBA Pinout, Sub-Chip & Connector Tables (SSOT)**](docs/en/appendix/A_pcba_pinouts.md) *(auto-generated from `data/pcba_pinouts.json`)*
* [**Appendix B - System Communication Matrix (SSOT)**](docs/en/appendix/B_system_communication_matrix.md) *(auto-generated from `data/system_communication_matrix.json`)*
* [**Appendix C - Vehicle-Specific Reference Mounting Kits & CAD/STL Catalog**](docs/en/appendix/C_vehicle_mounting_kits_cad.md)

---

## 🛠️ Repository Layout

* **`docs/de/` & `docs/en/`**: Complete technical specifications in German and English (including `appendix/` reference tables).
* **`data/`**: Machine-readable Single Source of Truth (SSOT) JSON registries (`pcba_pinouts.json`, `system_communication_matrix.json`, `feature_traceability_matrix.json`).
* **`firmware/main_controller/`**: ESP-IDF / C++ firmware for the Central Box (`ESP32-S31`, `PCBA 01`).
* **`firmware/front_node/` & `firmware/front_node_c5/`**: ESP-IDF / C++ firmware for the Universal Front Node (`ESP32-S31` + `ESP32-C5` 5 GHz Wi-Fi 6 SDIO Slave, `PCBA 05`).
* **`firmware/smart_cartridge/`**: ESP-IDF / C++ firmware for Intercom Pod Gateways Pod 1 & 2 (`ESP32-C6`, `PCBA 03`).
* **`firmware/smart_keyfob/`**: ESP-IDF / C++ firmware for the 2-in-1 LoRa Smart-Keyfob (`ESP32-C3`, `PCBA 07`).
* **`firmware/radar_submcu/`**: ESP-IDF / C++ firmware for Rear Radar 2.0, 36-LED Halo Wings & 5.9 GHz ITS-G5 V2X sniffer (`ESP32-C5`, `PCBA 08`).
* **`firmware/omm_module/` & `firmware/omm446_module/`**: ESP-IDF / C++ firmware for the OMM 2.4 GHz & 446 MHz PMR/DMR Intercom Modules (`ESP32-C6`, `PCBA 09/10`).
* **`apps/omb_companion/`**: Native Flutter/Kotlin Android Companion App (`bar.f0o.omb`) for 5 GHz Auto-Hotspot (`COMM_69`), L5 SOCKS5 cellular proxy, AssistNow A-GPS, OpenTrafficMap V2X & BLE OTA.
* **`webapp_pwa/`**: Zero-cloud offline WebBLE dashboard (HTML5, Vanilla JS, CSS3, Service Worker, i18n).
* **`hardware/`**: KiCad schematics, PCB layouts, and OpenSCAD/STL 3D enclosure CAD models.
* **`tools/`**: Consistency/truth-gate auditors (`audit_repo_consistency.py`, `audit_firmware_reality.py`), SSOT doc generators, audio DSP testbench, and 9 multi-physics Python simulators.

---

## 📜 Licenses

* **Hardware & PCB Layouts:** [CERN-OHL-S v2](https://ohwr.org/project/cernohl/wikis/Documents/CERN-OHL-version-2) (Strongly Reciprocal)
* **Firmware & Web Dashboard:** [GNU General Public License v3.0 (GPL-3.0)](https://www.gnu.org/licenses/gpl-3.0.html)
* **Documentation & 3D Models:** [Creative Commons Attribution-ShareAlike 4.0 International (CC BY-SA 4.0)](https://creativecommons.org/licenses/by-sa/4.0/)

---

## ⚠️ Liability Disclaimer

All information, schematics, board layouts, 3D printing files, and software published in this project are provided free of charge on an "AS IS" basis. Assembly, installation, and operation occur entirely at the user's own risk. All mentioned brand names (Harley-Davidson®, BMW®, Garmin®, Sena®, Cardo®, Apple CarPlay®) are registered trademarks of their respective owners.
