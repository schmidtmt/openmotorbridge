# OpenMotorBridge (v10.0) - Universelle Motorrad-Intercom- & Telemetrie-Bridge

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

Die **OpenMotorBridge (OMB)** ist eine offene, herstellerübergreifende Kommunikations- und Telemetrieplattform für Motorräder. Sie verbindet proprietäre Funk- und Mesh-Systeme (z. B. **Sena Mesh 3.0** und **Cardo DMC Gen2**) galvanisch getrennt mit einem offenen **2,4-GHz / 868-MHz OpenMotorMesh (OMM)**, hochpräzisem **GNSS-Tour-Logging (Automotive Dead Reckoning)** und einem **kabellosen WebBLE PWA Cockpit**.

---

## 📚 Inhaltsverzeichnis der Dokumentation

Die modulare technische Gesamtspezifikation gliedert sich in **19 thematische Kapitel** sowie **3 Nachschlage- & SSOT-Anhänge**:

1. [**01 - Systemarchitektur & Satelliten-Topologie**](docs/de/01_system_architecture.md)  
   *Die standardisierten Funktionsknoten, Intercom-Pods, De-Sensing-Philosophie, HF-Diversität, Begleitfahrzeug-Kit und Android Companion Integration.*

2. [**02 - Intercom-Matrix, Profile & Dynamisches Routing**](docs/de/02_intercom_matrix_profiles.md)  
   *Die 5 OEM-Adapterklassen A–E, LittleFS-Profil-Engine, Zero-Latency PTT (< 1,8 ms) und Audio-Cross-Matrix.*

3. [**03 - Audio-DSP, Akustik & Knowles MEMS Wind-Tracking**](docs/de/03_audio_dsp_acoustics.md)  
   *1500V Bourns Trennung, ES8388 Audio-Codec, Knowles MEMS Fahrtwind-Abtastung & Raised-Cosine Ducking.*

4. [**04 - Mesh-Netzwerk, LoRa & GNSS-Navigation**](docs/de/04_mesh_lora_navigation.md)  
   *OpenMotorMesh (OMM), Dynamic Leader Election (DLE), 868 MHz LoRa Fallback & 10 Hz Multi-GNSS.*

4b. [**04b - OMM Autonome Intercom-Module (2.4 GHz & 446 MHz PMR/DMR)**](docs/de/04b_omm_intercom_module.md)  
    *Shared-PCB `PCBA 09` (2.4 GHz HD-Mesh) & `PCBA 10` (Tri-Band 2.4 GHz + BT + 446 MHz PMR/DMR) für ECE 22.06 UCS-Helme und Intercom-Pods.*

5. [**05 - Stromversorgung, USV-Akkusystem & Power-Gate**](docs/de/05_power_management_ups.md)  
   *LM5164-Q1 72V Buck, BQ24075 USV, TPS4H160-Q1 Quad Smart Switch und Front-Node TPS54302 / SW3526 30W USB-PD.*

6. [**06 - Telemetrie-Blackbox, SDIO-Ringpuffer & WebDAV-Sync**](docs/de/06_telemetry_blackbox_webdav.md)  
   *4-Bit High-Speed SDIO, BGH- und DSGVO-konformer Ringspeicher, ECDSA SHA-256 & automatischer Cloud-Sync.*

7. [**07 - Hardware-Architektur & Platinen-Lineup (9 aktive PCBAs)**](docs/de/07_pcba_hardware_architecture.md)  
   *Alle 9 aktiven Leiterplatten (`PCBA 01`, `03`, `05`, `05C`, `05D`, `07`, `08`, `09`, `10`): Lagenaufbau, Impedanzen, 3D-Renderings und Funktionszonen. Vollständige Pinout-Tabellen stehen in [Anhang A](docs/de/appendix/A_pcba_pinouts.md).*

8. [**08 - Mechanische Gehäuse, CAD & Fertigungsspezifikation**](docs/de/08_enclosures_mechanics_cad.md)  
   *Schraubenlose Dual-Rail Slide-In Monocoques (Typ A & B), Universal Front-Knoten (Typ C), Spiegel-Pod (`PCBA 05C`), Sensor-Puck (`PCBA 05D`), Radar 2.0 Flügel-Gehäuse und Smart-Keyfob (Typ D). Fahrzeug-Montagekits & STL-Katalog stehen in [Anhang C](docs/de/appendix/C_vehicle_mounting_kits_cad.md).*

9. [**09 - Firmware-Architektur, FreeRTOS & Rollback-OTA**](docs/de/09_firmware_architecture.md)  
   *Multi-Core `ESP32-S31` (Main) & `ESP32-S31` + `ESP32-C5` 5 GHz Wi-Fi 6 (Front), Pod-Co-Prozessoren (`ESP32-C6`), ESP-NOW Low-Latency-Protokoll und ausfallsicheres Dual-Bank OTA.*

10. [**10 - WebApp PWA & Android Companion Bedienung**](docs/de/10_webapp_pwa_dashboard.md)  
    *Autarkes WebBLE Dashboard, native Android Companion-App (`bar.f0o.omb`), 5-GHz-Auto-Hotspot & lwIP-NAPT-Routing, L5 SOCKS5 Mobilfunk-Relay, OpenTrafficMap V2X & 4-stufiger GPX-Export.*

11. [**11 - Smartphone-Integration, Schnellladen & Cockpit-Navigation**](docs/de/11_smartphone_integration_charging_navigation.md)  
    *30W USB-PD / 15W magnetischer Qi-Ladepuck, FSC-BT802 HFP 1.8 / A2DP Audio, 2,4-GHz-Cockpit-Navi-SoftAP mit NAPT-Routing & Smart-Docking Diebstahlschutz.*

12. [**12 - Fahrzeug-CAN-Bus-Profile, DBC-JSON-Schema & Universal Telemetrie-Engine**](docs/de/12_can_bus_vehicle_profiles.md)  
    *Datengetriebene LittleFS-Profile für Harley-Davidson, BMW Motorrad, KTM und OBD2, passiver Listen-Only Schutz & EKF-Tunnelführung.*

13. [**13 - Digitale Simulation & Multi-Physik Master-Testbench**](docs/de/13_simulation_testbench.md)  
    *9 modulare Python-Testbenches und 10 HIL-Szenarien für SPICE, Thermik, Transienten, RF und Akustik.*

14. [**14 - EMV-Härtung, Schirmung & ESD-Schutz**](docs/de/14_emv_rf_hardening.md)  
    *Kfz-Transienten nach ISO 7637-2, 2.4 GHz vs 868 MHz Entkopplung, IPC-CC-830B Schutzlack & ISO 16750-3.*

15. [**15 - Stücklisten (BOM) & SMT-Fertigungsdaten**](docs/de/15_bom_manufacturing.md)  
    *Komplette Bauteilliste für JLCPCB SMT-Bestückung, Bestellcheckliste, 4-Draht-Backbone-Kabelbaum & COTS-Einkaufsliste.*

16. [**16 - Bauanleitung, Verkabelung & Fahrzeug-Installation**](docs/de/16_build_instructions_assembly.md)  
    *Schritt-für-Schritt Aufbau der schraubenlosen v10 Slide-In Monocoques, 3D-Druck (FDM vs. MJF), Front-Node & Intercom-Pod Montage, Smart-Keyfob Zusammenbau & Inbetriebnahme.*

17. [**17 - Automotive-Standards & Normen-Referenzen**](docs/de/17_standards_references.md)  
    *Industrienormen: ISO 7637-2, ISO 16750, ECE R10, RED 2014/53/EU, IEC 61672-1 Class 1 und Bluetooth SIG.*

18. [**18 - Datenschutz (DSGVO), Recht & Konformität**](docs/de/18_legal_compliance_dsgvo.md)  
    *Open-Source-Lizenzen (GPL-3.0, CERN-OHL-S v2, CC BY-SA 4.0), DSGVO/BGH-Konformität & Haftungsausschluss.*

### 📎 Nachschlage-Anhänge (SSOT & Kataloge)

* [**Anhang A - Vollständige PCBA Pinout-, Sub-Chip- & Stecker-Tabellen (SSOT)**](docs/de/appendix/A_pcba_pinouts.md) *(auto-generiert aus `data/pcba_pinouts.json`)*
* [**Anhang B - System-Kommunikationsmatrix (SSOT)**](docs/de/appendix/B_system_communication_matrix.md) *(auto-generiert aus `data/system_communication_matrix.json`)*
* [**Anhang C - Fahrzeugspezifische Referenz-Montagekits & CAD/STL-Katalog**](docs/de/appendix/C_vehicle_mounting_kits_cad.md)

---

## 🛠️ Repository-Übersicht

* **`docs/de/` & `docs/en/`**: Vollständige technische Spezifikationen auf Deutsch und Englisch (inkl. `appendix/` Nachschlagetabellen).
* **`data/`**: Maschinenlesbare Single-Source-of-Truth (SSOT) JSON-Register (`pcba_pinouts.json`, `system_communication_matrix.json`, `feature_traceability_matrix.json`).
* **`firmware/main_controller/`**: ESP-IDF / C++ Quellcode für die zentrale Steuerbox (`ESP32-S31`, `PCBA 01`).
* **`firmware/front_node/` & `firmware/front_node_c5/`**: ESP-IDF / C++ Quellcode für den Universal Front-Knoten (`ESP32-S31` + `ESP32-C5` 5 GHz Wi-Fi 6 SDIO-Slave, `PCBA 05`).
* **`firmware/smart_cartridge/`**: ESP-IDF / C++ Quellcode für die Intercom-Pod-Gateways Pod 1 & 2 (`ESP32-C6`, `PCBA 03`).
* **`firmware/smart_keyfob/`**: ESP-IDF / C++ Quellcode für den 2-in-1 LoRa Smart-Keyfob (`ESP32-C3`, `PCBA 07`).
* **`firmware/radar_submcu/`**: ESP-IDF / C++ Quellcode für Heck-Radar 2.0, 36-LED Halo-Wings & 5,9-GHz-ITS-G5-V2X-Sniffer (`ESP32-C5`, `PCBA 08`).
* **`firmware/omm_module/` & `firmware/omm446_module/`**: ESP-IDF / C++ Quellcode für die OMM 2.4 GHz & 446 MHz PMR/DMR Intercom-Module (`ESP32-C6`, `PCBA 09/10`).
* **`apps/omb_companion/`**: Native Flutter/Kotlin Android Companion-App (`bar.f0o.omb`) für 5-GHz-Auto-Hotspot (`COMM_69`), L5 SOCKS5 Mobilfunk-Proxy, AssistNow A-GPS, OpenTrafficMap V2X & BLE-OTA.
* **`webapp_pwa/`**: Offlinefähiges WebBLE Dashboard (HTML5, Vanilla JS, CSS3, Service Worker, i18n).
* **`hardware/`**: KiCad Schaltpläne, PCB-Layouts und OpenSCAD/STL 3D-Gehäusemodelle.
* **`tools/`**: Konsistenz- & Truth-Gate-Auditoren (`audit_repo_consistency.py`, `audit_firmware_reality.py`), SSOT-Doku-Generatoren, Audio-DSP-Testbench und 9 Multi-Physik Python-Simulatoren.

---

## 📜 Lizenzen

* **Hardware & PCB-Layouts:** [CERN-OHL-S v2](https://ohwr.org/project/cernohl/wikis/Documents/CERN-OHL-version-2) (Strongly Reciprocal)
* **Firmware & Web-Dashboard:** [GNU General Public License v3.0 (GPL-3.0)](https://www.gnu.org/licenses/gpl-3.0.html)
* **Dokumentation & 3D-Modelle:** [Creative Commons Attribution-ShareAlike 4.0 International (CC BY-SA 4.0)](https://creativecommons.org/licenses/by-sa/4.0/)

---

## ⚠️ Haftungsausschluss (Disclaimer)

Die in diesem Projekt veröffentlichten Inhalte werden unentgeltlich und auf "AS IS"-Basis zur Verfügung gestellt. Der Nachbau, Einbau und Betrieb erfolgt vollumfänglich auf eigene Verantwortung und eigenes Risiko des Anwenders. Alle genannten Markennamen (Harley-Davidson®, BMW®, Garmin®, Sena®, Cardo®, Apple CarPlay®) sind eingetragene Warenzeichen ihrer jeweiligen Eigentümer.