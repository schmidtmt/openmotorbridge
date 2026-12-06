# 14 - EMV-Härtung, Schirmung & ESD-Schutz

Dieses Dokument spezifiziert die Schutzschaltungen gegen Kfz-Bordnetz-Transienten (ISO 7637-2), die EMV-Härtung des geschirmten 4-Ader Automotive-USB-Busses, die HF-Entkopplung im 2.4-GHz-, 868-MHz-, 5.9-GHz- und 77-GHz-Band, die Schutzlackierung nach IPC-CC-830B sowie die mechanische Vibrations- und Schockdämpfung nach ISO 16750-3 für die OpenMotorBridge v10.0 Standardized Node Architecture.

---

## 1. Kfz-Transienten- und Überspannungsschutz (ISO 7637-2 & ISO 16750-2)

* **Bordnetz-Absicherung:** Vollständige Konformität nach ISO 7637-2 (Pulse 1, 2a, 3a/b bis 100 V) und ISO 16750-2 Load-Dump.
* **Eingangssicherung:** Bourns MF-MSMF050-2 rückstellbare PPTC-Sicherung (1812 SMD, 500 mA Hold / 1.0 A Trip).
* **Überspannungsschutz:** Littelfuse SMBJ33CA bidirektionale TVS-Diode (33 V Standoff, 53.3 V max Clamping) $\rightarrow$ bietet dem 65V LM5164 Regler komfortable $> 11{,}7\,\text{V}$ Sicherheitsabstand bei Load-Dumps.
* **Verpolschutz:** Diodes Inc. DMP6023L P-Kanal MOSFET in der Masseleitung mit extrem geringem Durchlasswiderstand ($R_{\text{DS(on)}} < 25\,\text{m}\Omega$).
* **Filterung & Entstörung:** Zweistufiger LC-PI-Filter ($10\,\mu\text{H}$ Shielded Automotive Inductor / 3 A + 2x $10\,\mu\text{F}$ X7R 100V Keramikkondensatoren) am KL30/KL15-Eingang.

---

## 2. HF-Entkopplung, 4-Ader Automotive-Bus & EMV-Härtung

* **2,4-GHz-Koexistenz (Sena vs. Cardo vs. OMM):** Durch die räumliche Trennung von Pod 1 (Koffer links) und Pod 2 (Koffer rechts) über das metallische Fahrzeugchassis wird eine minimale Freiraumdämpfung von $> 35\,\text{dB}$ sichergestellt. Dies verhindert De-Sensing und HF-Intermodulation effektiv.
* **Geschirmter 4-Ader Automotive-Bus (Ersatz von UWB):**
  * In v10.0 ist das experimentelle 6.5-GHz-UWB-System (DW3110) vollständig entfallen. Die Verbindung zwischen Zentralbox (`PCBA 01`), Intercom-Pods (`PCBA 03`) und Front-Knoten (`PCBA 05`) erfolgt über einen hochrobusten, geschirmten **4-Ader Automotive-Bus** (`VCC_BUS` 12V/PD, `GND`, `USB_D-`, `USB_D+`).
  * **Gleichtakt-Entstörung (Common-Mode Chokes):** Auf allen differentiellen USB-Datenleitungen ($90\,\Omega$ Differenzimpedanz) sitzen Murata DLW21SN900HQ2L Gleichtaktdrosseln ($90\,\Omega$ @ $100\,\text{MHz}$), die Störeinstrahlungen von Zündfunken, Lichtmaschine und Schaltreglern wirksam unterdrücken.
  * **TVS ESD-Schutznetzwerk:** Jede Schnittstelle ist mit STMicroelectronics USBLC6-2SC6 / Littelfuse SP3012 Arrays geschützt (parasitäre Kapazität $< 0{,}5\,\text{pF}$, $\pm 15\,\text{kV}$ Luft- / $\pm 8\,\text{kV}$ Kontaktentladung nach IEC 61000-4-2 Level 4).
  * **Sternmassen-Trennung & Dual-Power Schutz:** Strikte galvanische Trennung von Power-Ground (`PGND`) und Analog-Audio-Masse (`AGND`). Auf `PCBA 01` verhindert der TI LM5050 Ideal-Dioden-Controller Rückspeisungen zwischen dem 12V-Bordnetz und dem USB-PD Sink.
* **LoRa 868 MHz (Semtech SX1262) auf der Zentralbox (`PCBA 01`):**
  * Direkt auf der Zentralbox integriert und 24/7 über die USV-Batterieschiene gepuffert für unterbrechungsfreie Diebstahl-Sentry und Gruppen-Telemetrie.
  * Taoglas FXP895 Flex-Antenne ($110 \times 20 \times 0{,}8\,\text{mm}$) in einer geschützten Tasche im Deckel der Zentralbox mit 50 $\Omega$ U.FL Speisung.
* **Multi-GNSS & Sensor-Koexistenz am Front-Knoten (`PCBA 05`):**
  * u-blox SAM-M10Q mit integrierter $15 \times 15\,\text{mm}$ Keramik-Patchantenne, angebunden über Qwiic I2C (`J12`) im kalten Fahrtwind-Staudruckbereich.
  * Koexistenz mit TI TMP117 ($\pm 0{,}1\,^\circ\text{C}$ Temperatur) und OPT3001 Umgebungslichtsensor ohne HF-Einstrahlung auf den GNSS-LNA.
* **Zentrale ePTFE-Druckausgleichsmembran:** $\varnothing\,7{,}0\,\text{mm}$ Gore/Schreiner Air Vent mittig auf dem Gehäusedach gleicht thermische Druckstöße symmetrisch aus, ohne das HF-Fernfeld zu verzerren.
* **Robuste Zwei-Kabel-Architektur (COTS Hauptkabelbäume):**
  * **Kabel 1 (Fahrzeugnetz & CAN):** 6-Pin Deutsch DTM06-6S (`KL30`, `KL15`, `GND`, `CAN_H`, `CAN_L`, `SHIELD`).
  * **Kabel 2 (OMB-Peripheriebus):** 16-Pin Automotive Header mit 4 autarken Strängen à 4 Adern (Front-Knoten 60W, Pod 1 30W, Pod 2 30W, Heck-Radar MR20 12V/Telemetrie).
  * Durchgängige IP68/IP69K Dichtung über Automotive-Verriegelungen und Raychem DR-25 Schrumpfschlauch.

### 2.1 Multi-Band HF-Frequenzbelegungs- & Koexistenzmatrix

Um Interferenzen zwischen den nunmehr 8 simultan aktiven Funksystemen der OpenMotorBridge vollständig auszuschließen, sind Frequenzen, Sendeleistungen und Antennenpositionen streng orthogonal ausgelegt:

| Funksystem / Band | Frequenzbereich | Sendeleistung / EIRP | Einbauort & Antennentyp | Koexistenz- & Entkopplungsmaßnahme |
| :--- | :--- | :---: | :--- | :--- |
| **446 MHz PMR (DMR818S / OMM 446)** | 446.0 - 446.2 MHz | +27 dBm (0,5 W Low / PMR446) / +33 dBm (2 W High via CMD 0x17) | Pod 1/2 (`PCBA 10`) / Helm UCS | Schmalband ($12{,}5\,\text{kHz}$); $> 400\,\text{MHz}$ Abstand zu LoRa; Tiefpassfilter |
| **868 MHz LoRa (SX1262)** | 863.0 - 870.0 MHz | +14 dBm (25 mW) | Zentralbox / Taoglas FXP895 Flex | Harmonischen-Tiefpass ($f_{\text{cut}} = 1{,}0\,\text{GHz}$); 24/7 USV-Dauerbetrieb |
| **1.575 GHz GNSS (SAM-M10Q)** | 1559 - 1610 MHz | Nur Empfang (-167 dBm) | Front-Knoten (`PCBA 05`) / 15x15 Keramik-Patch | SAW-Vorfilter im LNA; räumlich maximal entfernt von 868M/2.4G |
| **2.4 GHz ISM (Sena/Cardo/OMM/BLE)** | 2402 - 2480 MHz | +10 bis +20 dBm | Pod 1 (Links), Pod 2 (Rechts), Cockpit | $> 35\,\text{dB}$ Freiraumdämpfung über Fahrzeugrahmen; AFH & TDMA |
| **5 GHz Wi-Fi 6 (TCU-Uplink)** | 5180 - 5825 MHz | +14 dBm (25 mW) | Cockpit / Front-Knoten (`ESP32-C5`) | Smartphone-Uplink & Garagen-Sync; koexistiert störungsfrei mit 2.4 GHz und 5.9 GHz V2X |
| **5.9 GHz ITS-G5 / C-ITS (ETSI)** | 5855 - 5925 MHz | Nur Empfang (RX-only) | Fahrzeug-Heck (`PCBA 08`) / Taoglas FXP524 | Passiver 802.11p OCB-Sniffer (Zero TX); 2.4 GHz am Heck deaktiviert |
| **77 GHz mmWave Radar (MR20)** | 76.0 - 81.0 GHz | +30 dBm EIRP | Kennzeichen- / Heck-Bracket (`PCBA 08`) | Vollkommen entkoppelt; Millimeterwellen-Spektrum ohne HF-Kopplung |

### 2.2 Verbindliche Gesamtsystem-Antennenmatrix & Exakte Positionen

Zur Gewährleistung maximaler Link-Budgets und reproduzierbarer EMV-Konformität gilt folgende verbindliche Spezifikation aller Antennen und Montagepositionen im Gesamtsystem:

| Baugruppe | Funktechnik | Frequenz | Antennentyp | Genaue Position & Montage |
| :--- | :--- | :--- | :--- | :--- |
| **Zentralbox (`PCBA 01`)** | Semtech SX1262 LoRa | 868 MHz | Taoglas FXP895 Flex | Gekapselt auf Akkubrücke (`ANT1`), U.FL (Deckel 100% kabelfrei) |
| **Zentralbox (`PCBA 01`)** | 3x Feasycom FSC-BT802 BT 5.1 (U9, U13, U14) | 2.4 GHz | Keramik-Chipantennen | Onboard auf Moduloberseite (`F.Cu`), 0 mm Koax |
| **Zentralbox (`PCBA 01`)** | ESP32-S31 BLE/WiFi | 2.4 GHz | Taoglas FXP73 Flex | Gekapselt auf Akkubrücke (`U2` U.FL Koax am WROOM-1U) |
| **Front-Knoten (`PCBA 05`)** | u-blox SAM-M10Q GNSS | 1.575 / 1.602 GHz | Keramik-Patchantenne | Onboard Moduloberseite mit freier Sicht zum Himmel |
| **Front-Knoten (`PCBA 05`)** | ESP32-S31 (2.4G SoftAP) + ESP32-C5 (5G Wi-Fi 6) | 2.4 / 5 GHz | COTS Stummel / Sharknose | U.FL Buchse `ANT1` (C5) & Onboard U.FL (S31) |
| **OMM 2.4G UCS (`PCBA 09`)** | ESP32-C6 TDMA Mesh | 2.4 GHz ISM | Taoglas FXP73 Flex-Dipol | Abgesetzte Helmschalen-Antenne, U.FL Buchse (+3 dBi) |
| **OMM 446 UCS (`PCBA 10`)** | NiceRF DMR818S | 446 MHz PMR / DMR | Abgestimmte Wendel-Helix | Externe SMA-Buchse über `J3` U.FL ($48\,\text{mm}$ Stummelantenne / Bike-Pigtail) |
| **Heck-Radar (`PCBA 08`)** | ESP32-C5 V2X / ITS-G5 | 5.9 GHz (C-V2X) | Taoglas FXP524 Flex | U.FL Buchse `U.FL_5G9_V2X` (2.4G am Heck strikt deaktiviert) |
| **Heck-Radar (`PCBA 08`)** | Wheeltec MR20 Radar | 77 GHz mmWave | On-Chip Patch-Array (AoP)| Radom-Linse im Zentrum von PCBA 08 (keine HF-Koaxleitung) |

---

## 3. Schutzlackierung & Klimabeständigkeit (IPC-CC-830B)

### 3.1 Schutzlack-Spezifikation (Conformal Coating)
* **Material:** Modifizierter Polyurethan-Schutzlack (*Peters Elpeguard SL 1307 FLZ* oder *Electrolube UR5041*).
* **Schichtdicke:** $40\,\mu\text{m}$ bis $60\,\mu\text{m}$ (gemessen auf planen Kupferflächen).
* **Durchschlagfestigkeit:** $> 60\,\text{kV/mm}$ (zuverlässiger Schutz vor Kriechströmen bei Betauung, Nebel und salzhaltigem Spritzwasser).

### 3.2 Maskierungszonen vor dem Lackierprozess
Folgende Bauteile und Kontaktflächen dürfen **nicht** beschichtet werden:
1. MicroSD-Kartenhalter-Kontakte (innenliegende Federzungen auf PCBA 01).
2. Deutsch DTM-6 und 16-Pin Automotive Header-Pins & vergoldete Federzungen-Kontakte.
3. J12 Qwiic I2C Buchsenkontakte auf PCBA 05.
4. USB-Buchsen (USB-A, USB-C) am Front-Knoten.
5. SMD-Testpunkte (TP_5V, TP_3V3, TP_GND).
6. Druckausgleichs-Bohrung der ePTFE-Membran.

---

## 4. Vibrations- & Schockfestigkeit (ISO 16750-3)

### 4.1 Schwingungsdämpfung am Motorrad
* **Platinenentkopplung:** 4x NBR-O-Ringe (Innendurchmesser 3,0 mm, Schnurstärke 1,0 mm) zwischen den Gehäusedomen und der PCB-Unterseite dämpfen hochfrequente Motorvibrationen.
* **Schraubensicherung:** Alle PCB-Befestigungsschrauben (M2,5) werden mit einem Drehmoment von $0{,}35\,\text{Nm}$ angezogen und mit mittelfestem Sicherungslack (blau, *Loctite 243*) gesichert.
* **Bauteilfixierung (Underfill / RTV-Silikon):**
  * **Bourns LM-NP-1001 Übertrager:** Ecken werden mit elastischem Silikonkleber (*Dow Corning 732* / *Dowsil 3145*) gegen Rissbildung an SMD-Lötstellen gesichert.
  * **Pufferakku:** Fixierung in der Oberwanne auf dem Zwischenboden mit vibrationsdämpfendem $1{,}0\,\text{mm}$ Schaumpolster (*3M VHB 4910* / EPDM) und elastischem EPDM-Gummispannband (Shore 50A).
