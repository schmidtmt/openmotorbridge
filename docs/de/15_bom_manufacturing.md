# 15 - Stücklisten (BOM), COTS-Kaufteile & SMT-Fertigungsdaten (Das standardisierte v10.0 Lineup)

Dieses Dokument ist die zentrale Referenz (Single Source of Truth) für die vollständige Bauteilliste (Bill of Materials), die Fertigungsspezifikationen aller aktiven Leiterplatten (`PCBA 01`, `03`, `05`, `05B`, `05C`, `05D`, `07`, `08`, `09`, `10` - `PCBA 02`, `04` und `06` sind in der v10.0 Standardized Node Architecture ersatzlos entfallen) bei JLCPCB / Eurocircuits, alle mechanischen 3D-Druck-Komponenten (MJF PA12), die COTS-Einkaufslisten sowie eine detaillierte Kosten- und Bestellkalkulation (Solo-Aufbau vs. Sammelbestellung).

> [!NOTE]
> **v10.0 Stücklisten-Harmonisierung & Standardized Node Architecture:**  
> Alle Bauteile, LCSC-Teilenummern und Steckverbinder wurden mit den finalen Schaltplänen und Layouts in [Spezifikation 07 (PCBA Hardware & Pinouts)](07_pcba_hardware_architecture.md) abgeglichen. Frühere Zwischenplatinen (`PCBA 02`, `04`, `06`) und das experimentelle UWB-Funkbackbone (DW3110) sind vollständig entfallen. OpenMotorBridge v10.0 setzt auf einen hochrobusten, geschirmten **4-Ader Automotive-Bus** (`VCC_BUS` 12V/PD, `GND`, `USB_D-`, `USB_D+`) mit bis zu 60W Ladeleistung und nativer USB 2.0 Datenübertragung. Intercom-Pods (`PCBA 03`) verfügen über interne USB-C Schnellladeports mit EPDM-Dry-Flap und kontaktlos entriegelbaren Slide-in Deckeln.

---

## 1. PCBA 01: Zentralbox Hauptplatine (`openmotorbridge_central_box`, 4-Layer FR4 TG150)

| Designator | Bauteil / MPN | Hersteller | Gehäuse | LCSC / JLCPCB Part # | Funktion |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **U1** | LM5164-Q1 | Texas Instruments | SOIC-8-EP | C2843477 | Automotive 65V/72V Synchronous Buck Converter |
| **U2** | ESP32-S31-WROOM-1U | Espressif Systems | SMD Modul | C2913200 | Haupt-MCU (Dual-Core 320 MHz RISC-V SoC mit nativem 480 Mbps HS USB PHY, AI-SIMD, 16 MB Flash, 8 MB Octal-PSRAM) |
| **U3** | ES8388 | Everest Semi | QFN-28 (B.Cu) | C365736 | 24-Bit Stereo Audio Codec (I2S ADC/DAC) |
| **U5** | BMI270 | Bosch Sensortec | LGA-14 (B.Cu) | C2836813 | 6-Achsen IMU für Schräglagen- & Bewegungserkennung |
| **U6** | TCAN334G | Texas Instruments | SOIC-8 (B.Cu) | C842340 | 3.3V Automotive CAN-FD Transceiver (±58V Fault Protection) |
| **U8** | USB2517I-JZX | Microchip | QFN-64 | C136706 | Industrial 7-Port High-Speed USB 2.0 Hub Controller (-40°C...+85°C) |
| **U9** | Feasycom FSC-BT802 | Feasycom (CSR8670) | 36-Pin LGA (9.7x11.5mm) | C-FSC-BT802 | Bluetooth 5.1 Dual-Mode Audio-Modul (Smartphone Link: A2DP Sink, HFP 1.8 Voice-Rückkanal, AVRCP 1.6) |
| **U13** | Feasycom FSC-BT802 | Feasycom (CSR8670) | 36-Pin LGA (9.7x11.5mm) | C-FSC-BT802 | Bluetooth 5.1 Dual-Mode Audio-Modul (Fahrer-Helm: aptX/AAC/SBC A2DP Source, HFP 1.8 Mikrofon-Uplink) |
| **U14** | Feasycom FSC-BT802 | Feasycom (CSR8670) | 36-Pin LGA (9.7x11.5mm) | C-FSC-BT802 | Bluetooth 5.1 Dual-Mode Audio-Modul (Sozius-Helm: aptX/AAC/SBC A2DP Source, HFP 1.8 Mikrofon-Uplink) |
| **U10** | SX1262IMLTRT | Semtech | QFN-24 | C190184 | Onboard 868/869 MHz LoRa Transceiver (+14 dBm CH1–3 / +22 dBm CH4, 24/7 USV-gepuffert) |
| **U11** | TPS7A0533 | Texas Instruments | SOT-23-5 (B.Cu)| C2845350 | 3.3V Ultra-Low-Noise LDO für analoge Signal- & Audio-Speisung |
| **U12** | TPS4H160BQPWPRQ1 | Texas Instruments | HTSSOP-28-1EP | C969241 | Automotive 40V Quad High-Side Smart Switch (AEC-Q100, getrennte Absicherung Front, Pod 1, Pod 2, Radar) |
| **D3** | LM66100DCKR | Texas Instruments | SOT-23-6 (B.Cu)| C443274 | Automotive Ideal-Diode für verlustarmes Dual-Power OR-ing (12V Bordnetz vs. USB-C 5V) |
| **D1** | WS2812B-B | Worldsemi | 5050 SMD | C114586 | Onboard RGB Status-LED für optische Betriebsmodusanzeige |
| **SW1** | TS-1187A-C-A-B | C&K / Omron | SMD Taster | C318884 | Hardware Pairing- & Reset-Taster (3s Pair, 10s Purge) |
| **Y2** | 24.000 MHz Crystal | Murata / Abracon | SMD 3225-4 | C38378 | 24.000 MHz Quarz für USB2517I USB-Hub |
| **J1** | 505568-0671 | Molex | Micro-Lock Plus 1.25mm 6P Vert.| C2897372 | Kabel 1: Bordnetz & CAN-Bus (KL30, KL15, GND, CAN_H, CAN_L, Schirm) |
| **J6** | 90814-0016 | Molex | Picoflex 1.27mm 16P Vert. SMD | C2901234 | Kabel 2: OMB 4-Kanal Peripherie-Bus (Front 60W, Pod 1 30W, Pod 2 30W, Radar 12V) |
| **J5** | 505568-0471 | Molex | Micro-Lock Plus 1.25mm 4P Vert.| C2897370 | USV-Akku Schnittstelle (BAT+, GND, 10k NTC Thermistor, GND) |
| **J4** | 505568-0371 | Molex | Micro-Lock Plus 1.25mm 3P Vert.| C2897369 | Externe Gehäuse-RGB-Status-LED (5V, WS2812B DIN, GND) |
| **J7** | 505568-0471 | Molex | Micro-Lock Plus 1.25mm 4P Vert.| C2897370 | Reserve USB 2.0 Port 7 (5V, D-, D+, GND) |
| **J3** | TYPE-C-31-M-12 | Korean HRO | USB-C 16-Pin SMD Receptacle | C2765186 | Front Service-, DFU-Flash- & Diagnose-Port (USB 2.0 High-Speed) |
| **J2** | DM3D-SF | Hirose | SMD Push-Pull (B.Cu) | C266624 | 4-Bit High-Speed SDIO MicroSD-Kartenleser für Tour-Logging & Offline-Karten |
| **ANT1** | U.FL-R-SMT-1 | Hirose / Murata | SMD HF | C2834595 | LoRa 868 MHz U.FL Buchse zu Taoglas FXP895 im Deckel |
| **ANT2** | U.FL-R-SMT-1 | Hirose / Murata | SMD HF | C2834595 | Helmaudio 2.4 GHz U.FL Buchse zu Taoglas BT-Antenne im Deckel (Feasycom FSC-BT802 U9) |
| **ANT3** | 2450AT18D0100 | Johanson Technology | SMD 3216 (3.2x1.6mm) | C983086 | Onboard 2.4 GHz Keramik-Chipantenne für ESP32-S31 BLE-Master (Pods, Cam, Keyfob, TPMS) |

*(Hinweis: Alle Platinen-Steckverbinder J1, J6, J5, J4, J7 ragen vertikal nach oben [Pointing UP] in den Gehäuse-Kabelkanal, sodass keine seitlichen Biegeschleifen entstehen und der Slide-In Schlitten vibrationsfrei entnehmbar bleibt).*

---

## 2. Koffer-Pod Gehäusesystem & Universelle Mechatronik (Entfall von PCBA 02)
> **Architektur-Hinweis (v10.0 Standardized Node Architecture):**  
> Die frühere Pod-Bodenplatine `PCBA 02` und kassettengebundene Spezialschlitten sind **vollständig und ersatzlos entfallen**.  
> Das Pod-Gehäuse (`pod_base_housing.stl`) ist ein monolithisches Monocoque-3D-Druckteil. `PCBA 03` ruht vibrationsgedämpft am Gehäuseboden und wird über eine geschirmte 4-adrige Zuleitung (`VCC_BUS`, `GND`, `USB_D-`, `USB_D+`) mit 4-Pin IP67 Magnet-Abrissschnittstelle an der Koffertrennkante versorgt. Ein werkzeugfreier Slide-in Deckel verriegelt selbsttätig und öffnet kontaktlos via N52-Magnet im Smart-Keyfob (`PCBA 07`). Eine EPDM-Dry-Flap schützt die Elektronik und den internen 30W USB-PD Ladeport vor Feuchtigkeit.  
> **Universelle Mechatronik ("One Size Fits All"):** Zum automatisierten, materialschonenden Kaltstart von OEM-Intercoms (Cardo Packtalk Edge, Sena 50S/Spider, Midland) ohne Garantieverlust sitzen **zwei Mini-Hubmagnete** (JF-0530B) auf einer stufenlos verstellbaren Schlittenschiene (`012_universal_actuator_slide_bracket.stl`, 15–85 mm Verstellbereich). Bei Zündung-AN (KL15) schaltet `PCBA 03` beide Aktuatoren für 2,0 s simultan ein.

---

## 3. PCBA 03: Satelliten-Pod Interface Rev 4.0 (`openmotorbridge_pod_cartridge`, 4-Layer FR4 TG150, 1-seitig SMT)
> **Hinweis zur Stückzahl:** Die Trägerplatine ist universell und wird **2x pro Motorrad** verbaut (Pod 1 links, Pod 2 rechts).

| Designator | Bauteil / MPN | Hersteller | Gehäuse | LCSC / JLCPCB Part # | Funktion |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **U1** | SC8721 / TPS25750 | Southchip / TI | QFN-32 | C2843580 | Automotive USB-PD Sink Controller & Synchronous Buck-Boost (bis 30W USB-PD pro Pod) |
| **U2** | ESP32-C6-MINI-1U | Espressif | SMD Modul (Top) | C5267233 | 32-Bit RISC-V Host-MCU (verwaltet Pod-Profile, USB 2.0 Deskriptoren & Power-Gating) |
| **U3** | ES8388 | Everest Semi | QFN-28 (Bottom) | C2845349 | 24-Bit / 48 kHz Stereo Audio Codec (getrennte L/R ADC & DAC Kanäle) |
| **K1** | CPC1017NTR | IXYS / Littelfuse | SOP-4 | C26789 | 60V / 100mA Solid-State OptoMOS Relais für galvanisch getrenntes PTT-Keying (`PTT_KEY`) |
| **Q1, Q2** | AO3400A | Alpha & Omega | SOT-23 | C20917 | 2x N-Kanal MOSFETs (30V / 5.7A) für Mechatronik-Aktuatoren (2.0s Kaltstart-Impuls) |
| **F1** | MF-MSMF150-2 | Bourns | 1812 SMD | C22669 | PPTC 1.5A Schutzsicherung für internen USB-Ladezweig |
| **J_BUS** | SM04B-GHS-TB | JST | 4-Pin 1.25mm SMD Horiz.| C2897370 | 4-Draht Automotive Backbone (`VCC_BUS`, `GND`, `USB_D-`, `USB_D+`) |
| **J_USBC** | TYPE-C-31-M-12 | Korean HRO | SMT/THT IP67 | C2765186 | Interne Koffer-Ladedose für OEM-Headsets & Smartphone (bis 30W USB-PD) |
| **J_ACT** | BM04B-SRSS-TB | JST | 4-Pin 1.0mm SMD Vert. | C160401 | Mechatronik-Aktuator-Header (Pins: 1: VCC_ACT, 2: ACT1_DRIVE, 3: VCC_ACT, 4: ACT2_DRIVE) |
| **J_AUDIO_PWR**| BM08B-SRSS-TB | JST | 8-Pin 1.0mm SMD Vert. | C160404 | Audio- & Power-Header (Top-Entry, vertikal, getrennte PGND / AGND Sternmassen) |

---

## 4. Baugruppe PCBA 04 (Heck-Pod 3): Ersatzlos entfallen (Clean Architecture v8.0)

> [!NOTE]
> **Architektur-Bereinigung v8.0:** Die Leiterplatte `PCBA 04` und das dritte Satellitengehäuse (Heck-Pod 3) wurden **vollständig und ersatzlos gestrichen**:
> 1. **LoRa 868 MHz (SX1262):** Sitzt nun direkt auf der Zentralbox (`PCBA 01`), gepuffert durch den USV-Akku (24/7 Diebstahl-Sentry).
> 2. **Multi-GNSS (SAM-M10Q):** Sitzt im kühlen Fahrtwindbereich, angebunden über den modularen Sensor-Puck (`sensor_puck_environmental.stl`).
> 3. **Fahrzeug-Backbone:** Erfolgt über den geschirmten 4-Ader Automotive-Bus (`VCC_BUS` 12V/PD, `GND`, `USB_D-`, `USB_D+`), der werkzeugfrei durch den Harley-Kabelkanal unter der Tankkonsole verlegt wird (ZERO Tank-Heben!).
> 4. **Heck-Radar:** Schließt direkt über Strang 4 des 16-Pin Peripherie-Busses (Kabel 2) an die Zentralbox an (12V Bordnetz) und überträgt Zieldaten über eine geschirmte 2-Draht High-Speed Leitung.

---

## 5. PCBA 05: Universal Front-Knoten (`openmotorbridge_front_node`, 4-Layer FR4 TG150, 82 x 50 mm)

| Designator | Bauteil / MPN | Hersteller | Gehäuse | LCSC / JLCPCB Part # | Funktion |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **U1** | ESP32-S31-WROOM-1U | Espressif Systems | SMD Modul (18x19.2mm) | `C983085` | Dual-Core 320 MHz RISC-V SoC mit nativem 480 Mbps High-Speed USB 2.0 PHY, AI-SIMD, U.FL (2.4 GHz SoftAP für Navis @ +2 dBm gedrosselt) |
| **U9** | ESP32-C5-WROOM-1U-N8R8T2 | Espressif Systems | 32-Pin SMD Modul (B.Cu, 18.0x21.2mm) | `ESP32-C5-WROOM-1U` | 5 GHz Wi-Fi 6 (1T1R, 802.11ax) Co-Prozessor über 4-Bit SDIO (`ESP-Hosted`) & Top-Side U.FL (`ANT1`) |
| **U2** | Feasycom FSC-BT802 | Feasycom (CSR8670) | 36-Pin LGA (9.7x11.5mm) | `C-FSC-BT802` | Bluetooth 5.1 Dual-Mode Audio-Bridge (SkylineOS / Boom! Box GTS / BMW TFT Infotainment) |
| **U3** | TPS54302DDCR | Texas Instruments | SOT-23-6 | `C311974` | Automotive 28V Synchronous Buck (5V / 3.0A) für Cockpit-Peripherie & Pods |
| **U5** | SW3526 | Ismartware | QFN-24 | `C2920045` | Autonomer 30W USB-PD Fast-Charge Buck-Controller (5V/3A, 9V/3A, 12V/2.5A) für Smartphone & Qi-Puck an J4 |
| **U6** | TCAN334GDCNT | Texas Instruments | SOT-23-8 | `C2843515` | 3.3V CAN-Transceiver (5 Mbps CAN-FD fähig, mit Pin 8 Silent-Listen-Only Mode) |
| **U7** | LM5050-Q1 | Texas Instruments | SOT-23-6 (B.Cu)| `C111394` | Automotive Ideal-Diode Controller für Dual-Power Input OR-ing |
| **K1** | CPC1017NTR | IXYS / Littelfuse | SOP-4 | `C26789` | 60V / 100mA 1-Form-A Solid-State Relais für schaltbaren 120R CAN-Abschluss (Auto-Sensing) |
| **Q1** | DMN63D8LDW-7 | Diodes Incorporated| SOT-363 | `C283890` | Dual N-Kanal MOSFET (30V / 260mA) für richtungsgetrennte Spiegel-Totwinkel-LEDs |
| **Q2** | TPS1H100BQPWPRQ1 | Texas Instruments | HTSSOP-14 | `C2843520` | Automotive Smart High-Side Power Switch (bis 3.5A / 40W) für 12V Aux Light |
| **LED1**| WS2812B-2020 | Worldsemi | SMD 2020 | `C2843530` | Digital steuerbare RGB-Status-LED für Gehäusedeckel-Lichtleiter |
| **MK1**| MSM261S4030H0R / SPH0645 | Knowles / Sipeed | 3.5x2.65 mm SMD | `C544577` | Digitales I2S-MEMS Akustik-Mikrofon für adaptive Windgeräuschkompensation |
| **L1** | 4.7 µH Automotive Inductor | Sunlord / Wurth | SMD 5x5 mm | `C2843490` | Speicherdrossel für TPS54302 5V-Hauptregler |
| **L2** | 10 µH Automotive Inductor | Coilcraft / Wurth | SMD 7x7 mm | `C2843525` | Speicherdrossel für SW3526 30W USB-PD Fast-Charge Regler |
| **J_BUS** | SM04B-GHS-TB | JST | 4-Pin 1.25mm SMD | `C2897370` | 4-Draht Automotive Backbone (`VCC_BUS`, `GND`, `USB_D-`, `USB_D+`) zur Zentralbox (Strang 1) |
| **J_SENSOR_EXT**| SM08B-GHS-TB | JST | 8-Pin 1.25mm SMD | `C2897374` | Modulares Sensor-Puck Interface zu `PCBA 05D` (`3V3`, `GND`, `I2C_SDA`, `I2C_SCL`, `GNSS_TIMEPULSE`, `GNSS_TX`, `GNSS_RX`, `GNSS_RESET_N`) |
| **J_POD_L** | SM04B-GHS-TB | JST | 4-Pin 1.25mm SMD | `C2897370` | Cockpit-Anbindung linker Spiegel-Pod (`PCBA 05C`: BSD LED, PTT/Geste) |
| **J_POD_R** | SM04B-GHS-TB | JST | 4-Pin 1.25mm SMD | `C2897370` | Cockpit-Anbindung rechter Spiegel-Pod (`PCBA 05C`: BSD LED, Cam-Tag/Geste) |
| **J7** | TYPE-C-31-M-12 | Korean HRO | SMD Hybrid IP67 | `C2765186` | USB-C Service- & 30W Fast-Charge Feed zum Handschuhfach (Qi-Puck & USB-C) |

---

## 5.1 PCBA 05B: Handschuhfach Media- & Power-Injection Hub (Historisch archiviert)

> [!NOTE]
> **Architekturstand v10.5+:** `PCBA 05B` ist im aktuellen Architekturstand **historisch archiviert und ersatzlos entfallen**. Die Versorgung des Handschuhfachs erfolgt über eine reine 2-adrige DC-Speisung (30W PD) zu einem magnetischen Qi-Ladepuck (15W induktiv) und einer USB-C Buchse. Die Fertigungsdaten bleiben für Bestandsbauten dokumentiert:

| Designator | Bauteil / MPN | Hersteller | Gehäuse | LCSC / JLCPCB Part # | Funktion |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **U1** | USB2514Bi-AEZG / USB2514B | Microchip | QFN-36 (6x6mm) | `C16251` | Industrial 4-Port High-Speed USB 2.0 Hub Controller (-40°C...+85°C) |
| **J1..J5** | TYPE-C-31-M-12 | Korean HRO | USB-C 16-Pin SMD | `C2765186` | 5x Gegenüberliegende Dual-Edge USB-C Ports (Nord: `J2` FRONT_NODE, `J1` SKYLINE_HOST; Süd: `J3` PHONE_CHARGE, `J4` DONGLE, `J5` MEDIA) |
| **R1..R10** | 5.1k 1% | Yageo / Uni-Royal | SMD 0603 (B.Cu) | `C23186` | 10x USB-C CC1/CC2 Pull-Down Widerstände für `J1..J5` |
| **R_RBIAS** | 12.0k 1% | Yageo / Uni-Royal | SMD 0603 | `C22790` | Referenzstrom-Widerstand für `USB2514Bi` |
| **R_RST** | 10k 1% | Yageo / Uni-Royal | SMD 0603 | `C25804` | Pull-Up Widerstand für `RESET_N` |
| **C_XTAL1, C_XTAL2** | 18pF 50V C0G | Murata / Yageo | SMD 0603 | `C1647` | Quarz-/Takt-Lastkondensatoren |
| **C_RST, C_VDD18** | 100nF 50V X7R | Yageo / Samsung | SMD 0603 | `C14663` | Keramische Entkoppelkondensatoren (`RESET_N` & `VDD18` Core) |
| **C_IN1, C_OUT1** | 10µF 25V X5R | Samsung / Murata | SMD 0805 (`C_IN1` B.Cu) | `C15850` | Pufferkondensatoren auf `VBUS_5V` & `VDD33` |
| **H1, H2** | MountingHole_Pad | M2.5 (Ø 2.7 mm) | SMD/THT Pad Ø 5.0 mm | Hardware | 2x Geerdete M2.5 Befestigungsbohrungen (42.0 mm Stichmaß) |

---

## 5.2 PCBA 05C: Ultra-Kompakter Symmetrischer Under-Perch Spiegel-Pod (`openmotorbridge_mirror_pod`, 2-Layer FR4 TG150, 18.25 x 14.0 mm, 2-seitig Z-Stacked SMT)
> **Hinweis zur Stückzahl:** Die Baugruppe ist entlang der Mittelachse ($Y = 7{,}0\,\text{mm}$) 100 % bilateral symmetrisch und wird **2x pro Motorrad** verbaut (Links unter linker Spiegelschraube, Rechts unter rechter Spiegelschraube).

| Designator | Bauteil / MPN | Hersteller | Gehäuse | LCSC / JLCPCB Part # | Funktion |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **SW1** | B3SL-1002P | Omron | SMD 6.2x6.5mm IP67 (`B.Cu`) | `C223874` | Taktiler Goldkontakt-Schalter auf `B.Cu` für 5-Gesten Engine (PTT, Cam-Tag, Hazard-Pin) |
| **LED1, LED2** | Osram Amber SMD LED | ams OSRAM | SMD 1206 (`F.Cu`) | `C2843590` | 2x Ultrahelle bernsteinfarbene Totwinkel-Warn-LEDs (BSD), gerichtet auf Spiegelglas |
| **R1, R2** | 150R 1% | Yageo / Uni-Royal | SMD 0603 (`F.Cu`) | `C22808` | 2x Vorwiderstände für `LED1` & `LED2` |
| **C1** | 100nF 50V X7R | Yageo / Samsung | SMD 0603 (`F.Cu`) | `C14663` | Hardware-RC-Entprellkondensator für `SW1` |
| **D1** | PESD5V0S1BL | Nexperia | SOD-882 (`F.Cu`) | `C19257` | Bidirektionale TVS-Diode zum Schutz des Schalteingangs vor ESD-Entladungen |
| **J1** | SM04B-GHS-TB | JST | 4-Pin 1.25mm SMD Horiz. (`F.Cu`) | `C2897370` | Anschluss an Front-Node (`VCC_3V3`, `LED_CTRL`, `BTN_SIG`, `GND`) |
| **H1** | MountingHole_Pad | M2 (Ø 2.2 mm) | SMD/THT Pad Ø 4.2 mm | Hardware | Zentraler M2-Schraubdom ($X = 15{,}0\,\text{mm}, Y = 7{,}0\,\text{mm}$) zwischen `LED1` und `LED2` |

---

## 5.3 PCBA 05D: Modularer Umwelt- & GNSS-Sensor-Puck (`openmotorbridge_sensor_puck`, 4-Layer FR4 TG150, 34 x 34 mm)

| Designator | Bauteil / MPN | Hersteller | Gehäuse | LCSC / JLCPCB Part # | Funktion |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **U1** | SAM-M10Q | u-blox | SMD Modul (15.5x15.5mm) | `C5141445` | Ultra-Low-Power 10 Hz Multi-GNSS Empfänger mit integrierter Keramik-Patchantenne |
| **U2** | TMP117AIDRVR | Texas Instruments | WSON-6 (2x2mm) | `C2843535` | ±0.1°C hochpräziser digitaler I2C Temperatursensor mit thermischem Entkopplungsschlitz |
| **U3** | OPT3001DNPR | Texas Instruments | USON-6 (2x2mm) | `C70268` | Digitaler Umgebungslichtsensor (0.01 Lux bis 83k Lux) für Auto-Dimming |
| **MIC1** | SPH0645LM4H-B | Knowles | LGA-6 (3.5x2.65mm) | `C544577` | Digitales 24-Bit I2S MEMS-Mikrofon (Bottom-Port) für Fahrtwind-DSP |
| **J1** | SM06B-GHS-TB | JST | 6-Pin 1.25mm SMD Horiz. | `C2897372` | 6-Pin Hauptschnittstelle zum Front-Node (`3V3`, `GND`, `I2C_SDA`, `I2C_SCL`, `GNSS_TX`, `GNSS_RX`) |
| **J2** | SM04B-SRSS-TB | JST | 4-Pin 1.0mm SMD Horiz. | `C160402` | 4-Pin I2S-Mikrofon-Header (`I2S_BCLK`, `I2S_WS`, `I2S_SD`, `GND`) |

---

## 6. Baugruppe PCBA 06 (MagSafe Rahmendock): Ersatzlos entfallen (v10.0)

> [!NOTE]
> **Status:** In der **v10.0 Standardized Node Architecture** entfällt `PCBA 06` vollständig. Die Koffer-Trennstelle wird über eine geschirmte **4-Pin IP67 Magnet-Abreißkupplung (COTS)** ausgeführt, die den 4-Ader Automotive-Bus (`VCC_BUS`, `GND`, `USB_D-`, `USB_D+`) verschleißfrei trennt, sobald der Koffer abgenommen wird.

---

## 7. PCBA 07: 2-in-1 LoRa Smart-Keyfob & Pager (`openmotorbridge_smart_keyfob`, 4-Layer FR4 TG150, 38 x 19 mm)

| Ref | Bauteil / Typ | Gehäuse | Spezifikation & Funktion | LCSC Part |
| :--- | :--- | :--- | :--- | :--- |
| **`U1`** | ESP32-C3FH4 | QFN-32 (5x5mm) | 32-Bit RISC-V SoC mit BLE 5.0, 4MB embedded Flash, 160MHz | `C2877543` |
| **`U2`** | SX1262IMLTRT | QFN-24 (4x4mm) | Semtech 868/869 MHz LoRa Transceiver (CH3 max. +14 dBm ETSI h1.4, TCXO) | `C908200` |
| **`U4`** | BQ51050BRHLR | VQFN-20 (3.5x4.5mm) | TI 5W Qi Wireless Receiver & integrierter LiPo-Direktladeregler (4.2V) | `C89715` |
| **`U6`** | TPS7A0233PDBVR | SOT-23-5 | TI Ultra-Low-Iq (25 nA) 3.3V / 200mA LDO-Linearregler | `C444645` |
| **`LS1`** | CPT-9019S-SMT | SMD 9x9mm | CUI Devices Piezo-Schallwandler (85 dBA @ 10 cm, 2.7–4.0 kHz) | `C966804` |
| **`ANT1`** | 868MHz Keramik-Antenne | SMD 0805 | 868 MHz SMD-Chipantenne für SX1262 LoRa | `C2909988` |
| **`ANT2`** | 2.4GHz Keramik-Antenne | SMD 0805 | 2.4 GHz SMD-Chipantenne für ESP32-C3 BLE 5.0 | `C2909988` |
| **`Y1`** | 40.000 MHz 10ppm | SMD 2016 (4-Pin) | Präzisions-HF-Quarz für ESP32-C3FH4 | `C386341` |
| **`Y3`** | 32.000 MHz ±0.5ppm | SMD 2016 (4-Pin) | Temperaturkompensierter Quarzoszillator (TCXO) für SX1262 | `C2836473` |
| **`SW1`** | Alps SKRK / EVQ-P2 | SMD 3.9x2.9mm | Taktiler IP67 Mikrotaster: ARM / Scharfschaltung (GPIO 9 Boot) | `C115357` |
| **`SW2`** | Alps SKRK / EVQ-P2 | SMD 3.9x2.9mm | Taktiler IP67 Mikrotaster: SOS / Panikalarm (GPIO 10) | `C115357` |
| **`D1`** | WS2812B-2020 | SMD 2020 (PLCC-4) | Digital-RGB-Status-LED (mittig unter PMMA-Lichtleiter, GPIO 8) | `C2843785` |
| **`J1`** | BM02B-SRSS-TB | JST-SH 2-Pin SMD Vertikal | 100 % lötfreier Steckkontakt für 180–200 mAh LiPo-Pouch-Akku (mit PCM) | `C145956` |
| **`J2`** | BM04B-SRSS-TB | JST-SH 4-Pin SMD Vertikal | USB CDC / JTAG Flashing & Telemetrie (3V3, USB_DM, USB_DP, GND) | `C145958` |
| **`J3`** | BM02B-SRSS-TB | JST-SH 2-Pin SMD Vertikal | 100 % lötfreier Steckkontakt für 24 mm Qi-Empfängerspule (AC1/AC2) | `C145956` |
| **`C1`** | 10µF 10V X5R | SMD 0603 | LiPo-Akkupufferung (VBAT) für BQ51050B & LDO | `C19702` |
| **`C2`** | 10µF 6.3V X5R | SMD 0603 | 3.3V VDD Hauptstützkondensator für ESP32-C3 | `C19702` |
| **`C3`** | 100nF 16V X7R | SMD 0402 | ESP32-C3 MCU Entkopplungskondensator | `C1525` |
| **`C4`** | 100nF 16V X7R | SMD 0402 | SX1262 LoRa HF-Entkopplungskondensator | `C1525` |
| **`R1, R2`** | 10kΩ 1% | SMD 0402 | Pull-Up-Widerstände für Taster SW1 (ARM) und SW2 (SOS) | `C25744` |

---

## 8. PCBA 08: Radar 2.0 Sub-MCU & 36-LED Flügel-Träger (`openmotorbridge_radar_submcu`, 2-Layer FR4 TG150, 115 x 65 mm)

| Ref | Bauteil / Typ | Gehäuse | Spezifikation & Funktion | LCSC Part |
| :--- | :--- | :--- | :--- | :--- |
| **`U1`** | ESP32-C5-WROOM-1U | SMD Modul | 32-Bit RISC-V Dual-Band Sub-MCU (2.4 GHz + 5.9 GHz V2X, 4MB Flash) | `C2843550` |
| **`U2`** | TPS7A0533 | SOT-23-5 | TI 3.3V / 500mA Low-Noise LDO Spannungsregler | `C505293` |
| **`U3`** | TPS54302DDCR | SOT-23-6 | TI 28V Synchronous Buck (5.0V / 3A) für MR20 Radar & 36x Halo-LEDs | `C311974` |
| **`D1..36`**| WS2812B-2020 | SMD 2020 | 36x Digital RGB-LEDs in Doppel-Warnflügeln (18 links, 18 rechts) | `C2843530` |
| **`J1`** | JST-GH 4-Pin (`BM04B-GHS-TBT`) | SMD Vertikal 1.25mm | 4-Draht Automotive-Bus von Strang 4 (`12V_RADAR`, `GND`, `UART_TX`, `UART_RX`) | `C2897370` |
| **`J2`** | JST-SH 4-Pin (`BM04B-SRSS-TB`) | SMD Vertikal 1.0mm | Pigtail-Interface zum Wheeltec MR20 77-GHz Radar (`12V_OUT`, `GND`, `MR20_TX`, `MR20_RX`) | `C160401` |
| **`SW1..2`**| Alps SKRK SMD | SMD 3.9x2.9mm | Lokale Boot- und Reset-Taster | `C115358` |

---

## 8b. PCBA 09: OMM 2.4 GHz Autonomes Intercom-Modul (`openmotorbridge_omm_intercom`, 4-Layer FR4 TG150, 60 x 30 mm)

| Designator | Bauteil / Wert | Hersteller / Typ | Gehäuse / Footprint | JLCPCB Part # | Funktion / Beschreibung |
| :--- | :--- | :--- | :--- | :---: | :--- |
| **`U1`** | ESP32-C6-MINI-1U | Espressif | SMD Modul (13.2x16.6mm) mit U.FL | `C5267233` | 32-Bit RISC-V 160MHz Host MCU, Wi-Fi 6, 802.15.4 TDMA, BLE 5.3, 4MB Flash, integrierter U.FL HF-Port für Koax-Pigtail / Stummelantenne |
| **`U2`** | BQ24075RGTR | Texas Instruments | QFN-16 (3x3mm) | `C96825` | 1.5A LiPo PMIC mit Dynamic Power Path Management (Zero-Reboot Umschaltung & USV) |
| **`U3`** | XC6206P332MR | Torex Semi | SOT-23-3 | `C5446` | 3.3V / 250mA Low-Iq LDO Spannungsregler |
| **`U4`** | ES8388 | Everest Semi | QFN-28 (4x4mm) | `C365736` | 24-Bit / 96kHz Stereo Audio Codec mit getrenntem L/R Kopfhörertreiber & Differenz-Mic-Preamp |
| **`U5`** | ESP32-PICO-V3-02 | Espressif | QFN-48 (7x7mm) | `C2686884` | Bluetooth Classic / BLE Co-Prozessor (Dual-Engine OMB Lite: HFP HD Voice, A2DP, Cardo/Sena Cross-Bridge, BLE GATT) |
| **`ANT1`** | 2450AT18x100 | Johanson Tech | SMD 3216 (1.2x3.2mm) | `C2909988` | 2.45 GHz Keramik-Chipantenne für ESP32-PICO-V3-02 Bluetooth Co-Prozessor (Nahfeld-Kopplung Smartphone/Display) |
| **`J1`** | TYPE-C-31-M-12 | Korean HRO | SMT/THT IP67 | `C2765186` | Wasserdichte 16-Pin USB-C Buchse (5V Unterwegs-Laden via Powerbank/Front-Node, WebUSB DFU Flashing, Pod-Buchtkontakt) |
| **`J_HELMET`**| SM06B-SRSS-TB | JST | 6-Pin JST-SH 1.0mm SMD Horiz. | `C136657` | Interner Helm-Audio & PTT-Port auf B.Cu (HP_OUT_L, HP_OUT_R, AGND_SPK, MIC_IN+, AGND_MIC, BTN_PTT; 0V DC) |
| **`BAT1`** | BM02B-SRSS-TB | JST | SMD 1.0mm pitch | `C2902341` | Steckverbindung auf B.Cu (direkt unter `J1` USB-C bei `Local 3.45, 15.05`) zum internen 1000-mAh-LiPo Pouch-Akku (`Typ 603040 / 602840`, mit PCM) |
| **`D1`** | WS2812B-2020 | Worldsemi | SMD 2020 | `C2843785` | RGB-Status-LED (Ladezustand, Mesh-Kanal, Pairing-Indikator) |
| **`D2`** | USBLC6-2SC6 | STMicroelectronics | SOT-23-6 | `C7519` | High-Speed TVS-Diodenarray für USB D+/D- und VBUS ESD-Schutz |
| **`SW1..4`** | EVQ-P2 / KMT0 | Panasonic / C&K | SMD 3.5x2.8mm | `C318884` | 4x taktile IP67 Mikrotaster (Power, Mesh, Vol+, Vol-) |
| **`R_NTC`** | 10k NTC 1% | Murata | 0402 | `C25804` | Akku-Temperaturüberwachung nach JEITA-Norm |

---

## 8c. PCBA 10: OMM 446 Analog & Digital PMR446 Intercom-Modul (`openmotorbridge_omm446_ucs`, 4-Layer FR4 TG150, 60 x 30 mm)

| Designator | Bauteil / Wert | Hersteller / Typ | Gehäuse / Footprint | JLCPCB Part # | Funktion / Beschreibung |
| :--- | :--- | :--- | :--- | :---: | :--- |
| **`U1`** | ESP32-C6-MINI-1U | Espressif | SMD Modul (13.2x16.6mm) mit U.FL | `C5267233` | 32-Bit RISC-V Host MCU, BLE 5.3 Smartphone-Setup, WebUSB DFU, 57600 Bd Binärprotokoll (`0x68`) für NiceRF DMR818S |
| **`U2`** | BQ24075RGTR | Texas Instruments | QFN-16 (3x3mm) | `C96825` | 1.5A LiPo PMIC mit DPPM (Laden im Betrieb via USB-C, Akku dient als USV) |
| **`U3`** | DMR818S | NiceRF | 20-Pin SMD Modul (39.5x24.0mm, 4.5mm Pitch) | `NiceRF DMR818S-U` | 446 MHz Analog FM & Digital DMR Tier I/II Transceiver Modul (0.5W Low / 2W High via CMD `0x17`, DNP auf PCBA 09) |
| **`U4`** | ES8388 | Everest Semi | QFN-28 (4x4mm) | `C365736` | 24-Bit Stereo Audio Codec für Funk-Audio Ein-/Ausgabe und Helm-Lautsprecher |
| **`U5`** | ME6211C33M5G | MicrOne | SOT-23-5 | `C82942` | 3.3V / 500mA High-Speed Low-Dropout Spannungsregler |
| **`U6`** | ESP32-PICO-V3-02 | Espressif | QFN-48 (7x7mm) | `C2686884` | Bluetooth Classic / BLE Co-Prozessor (Dual-Engine OMB Lite: HFP HD Voice, A2DP, Cardo/Sena Cross-Bridge, BLE GATT) |
| **`ANT1`** | 2450AT18x100 | Johanson Tech | SMD 3216 (1.2x3.2mm) | `C2909988` | 2.45 GHz Keramik-Chipantenne für ESP32-PICO-V3-02 Bluetooth Co-Prozessor |
| **`J1`** | TYPE-C-31-M-12 | Korean HRO | SMT/THT IP67 | `C2765186` | Wasserdichte 16-Pin USB-C Buchse (5V Unterwegs-Laden, WebUSB DFU, Pod-Buchtkontakt) |
| **`J_HELMET`**| SM06B-SRSS-TB | JST | 6-Pin JST-SH 1.0mm SMD Horiz. | `C136657` | Interner Helm-Audio & PTT-Port auf B.Cu (HP_OUT_L, HP_OUT_R, AGND_SPK, MIC_IN+, AGND_MIC, BTN_PTT; 0V DC) |
| **`J_RF`** | U.FL-R-SMT-1 | Hirose | SMD U.FL Buchse (B.Cu) | `C14899` | 50 Ohm U.FL Buchse für Koax-Pigtail zur wasserdichten SMA-Durchführung oder Bike-Außenantenne |
| **`BAT1`** | BM02B-SRSS-TB | JST | SMD 1.0mm pitch | `C2902341` | Steckverbindung auf B.Cu (direkt unter `J1` USB-C bei `Local 3.45, 15.05`) zum internen 1000-mAh-LiPo Pouch-Akku (`Typ 603040 / 602840`, mit PCM) |
| **`D1`** | WS2812B-2020 | Worldsemi | SMD 2020 | `C2843785` | RGB-Status-LED (RX Grün, TX Rot, DMR Blau, Chg Gelb) |
| **`D2`** | USBLC6-2SC6 | STMicroelectronics | SOT-23-6 | `C7519` | High-Speed TVS-Diodenarray für USB D+/D- und VBUS ESD-Schutz |
| **`SW1..4`** | EVQ-P2 / KMT0 | Panasonic / C&K | SMD 3.5x2.8mm | `C318884` | 4x taktile IP67 Mikrotaster (PTT, Mode, Ch+, Ch-) |

---

## 9. 1-Click Bestellleitfaden für JLCPCB (Alle Leiterplatten fertig bestückt)

Alle Fertigungsdaten liegen im Repository unter `hardware/production_packages/` als fertige ZIP- und CSV-Pakete vor:

| Baugruppe / PCBA | Gerber-ZIP Datei | BOM CSV Datei | CPL (Pick & Place) CSV | Lagen | Fertigungs-Hinweis |
| :--- | :--- | :--- | :--- | :---: | :--- |
| **PCBA 01: Zentralbox** | `01_main_box_pcba_gerbers_jlcpcb.zip` | `01_main_box_pcba_bom_jlcpcb.csv` | `01_main_box_pcba_cpl_jlcpcb.csv` | **4 Lagen** | ENIG (Gold), 1.6 mm, TG150, SMT beidseitig (LM5050-Q1 auf B.Cu) |
| **PCBA 03: Universal-Pod**| `03_pod_cartridge_pcba_gerbers_jlcpcb.zip` | `03_pod_cartridge_pcba_bom_jlcpcb.csv` | `03_pod_cartridge_pcba_cpl_jlcpcb.csv` | **4 Lagen** | ENIG (Gold), 1.6 mm, 1-seitig SMT (Top; 2x pro Fahrzeug bestellen) |
| **PCBA 05: Front-Knoten** | `05_front_node_pcba_gerbers_jlcpcb.zip` | `05_front_node_pcba_bom_jlcpcb.csv` | `05_front_node_pcba_cpl_jlcpcb.csv` | **4 Lagen** | ENIG (Gold), 1.6 mm, TG150, SMT beidseitig (LM5050-Q1 auf B.Cu) |
| **PCBA 05B: Handschuhfach-Hub** | `05b_cockpit_breakout_pcba_gerbers_jlcpcb.zip` | `05b_cockpit_breakout_pcba_bom_jlcpcb.csv` | `05b_cockpit_breakout_pcba_cpl_jlcpcb.csv` | **2 Lagen** | *Historisch archiviert* (ersetzt durch 30W Qi-Schnellladepuck & USB-C Buchse) |
| **PCBA 05C: Spiegel-Pod** | `05c_mirror_pod_pcba_gerbers_jlcpcb.zip` | `05c_mirror_pod_pcba_bom_jlcpcb.csv` | `05c_mirror_pod_pcba_cpl_jlcpcb.csv` | **2 Lagen** | ENIG, 1.6 mm, TG150, 18.25 x 14.0 mm, SMT beidseitig Z-Stacked (2x pro Bike, SW1 auf B.Cu) |
| **PCBA 05D: Sensor-Puck** | `05d_sensor_puck_pcba_gerbers_jlcpcb.zip` | `05d_sensor_puck_pcba_bom_jlcpcb.csv` | `05d_sensor_puck_pcba_cpl_jlcpcb.csv` | **4 Lagen** | ENIG, 1.6 mm, TG150, 34 x 34 mm, SMT Top (SAM-M10Q, TMP117, OPT3001, SPH0645) |
| **PCBA 06: MagSafe Dock** | - | - | - | - | *Ersatzlos gestrichen in v10.0* (ersetzt durch COTS 4-Pin IP67 Magnet-Abrissschnittstelle) |
| **PCBA 07: Smart-Keyfob** | `07_smart_keyfob_pcba_gerbers_jlcpcb.zip` | `07_smart_keyfob_pcba_bom_jlcpcb.csv` | `07_smart_keyfob_pcba_cpl_jlcpcb.csv` | **4 Lagen** | ENIG (Gold), 1.0 mm, TG150, SMT beidseitig |
| **PCBA 08: Radar 2.0 Sub-MCU** | `08_radar_submcu_pcba_gerbers_jlcpcb.zip` | `08_radar_submcu_pcba_bom_jlcpcb.csv` | `08_radar_submcu_pcba_cpl_jlcpcb.csv` | **2 Lagen** | ENIG (Gold), 1.2 mm, TG150, SMT Top (4-Pin JST-GH Bus, 36x WS2812B) |
| **PCBA 09: OMM UCS Modul** | `09_omm_ucs_pcba_gerbers_jlcpcb.zip` | `09_omm_ucs_pcba_bom_jlcpcb.csv` | `09_omm_ucs_pcba_cpl_jlcpcb.csv` | **4 Lagen** | ENIG (Gold), 1.0 mm, TG150, SMT beidseitig (ECE 22.06 & Pod) |
| **PCBA 10: OMM 446 UCS** | `10_omm446_ucs_pcba_gerbers_jlcpcb.zip` | `10_omm446_ucs_pcba_bom_jlcpcb.csv` | `10_omm446_ucs_pcba_cpl_jlcpcb.csv` | **4 Lagen** | ENIG (Gold), 1.0 mm, TG150, SMT beidseitig (ECE 22.06 & Pod) |

---

## 10. Mechanik- & Gehäuse-BOM (3D-Druck MJF PA12 & Normteile)

Alle Hauptgehäuse (Zentralbox, Koffer-Pods, Front-Knoten) nutzen die **schraubenlose v10.0 Dual-Rail Monocoque Slide-In Architektur** (werkzeuglose Schwalbenschwanz-Einschübe mit Kompressions-O-Ring-Stirndeckel und magnetischer Verriegelung). Für sämtliche Halterungen und Schellen gilt das **IKEA-Prinzip**: **Kein Einschmelzen von Gewindeeinsätzen mit dem Lötkolben und kein Gewindeschneiden in Kunststoff erforderlich!** Alle Klemmschellen nutzen formschlüssig integrierte Sechskant-Mutterntaschen (Nut Pockets für Standard DIN 934 V4A-Edelstahlmuttern).

### 10.1 Basis-System (Universal für jedes Motorrad)
| Baugruppe | STL-Dateiname | Stück | Material & Fertigung | Funktion & Beschreibung |
| :--- | :--- | :---: | :--- | :--- |
| **Main Box Monocoque-Wanne (Typ A)** | [`000_monocoque_tub.stl`](../../hardware/cad/stl/01_main_box/000_monocoque_tub.stl) | **1** | MJF PA12 / ASA | Schraubenlose Monocoque-Außenwanne ($140 \times 70 \times 35\,\text{mm}$) mit Schwalbenschwanz-Schienen & 4x M4 Silentblock-Flanschen |
| **Main Box Einschub-Schublade** | [`010_slide_tray.stl`](../../hardware/cad/stl/01_main_box/010_slide_tray.stl) | **1** | MJF PA12 / ASA | Werkzeugloser Inneneinschub für `PCBA 01` & 2.200 mAh Flat-LiPo ($68 \times 39 \times 5{,}0\,\text{mm}$) |
| **Main Box Einschub-Deckel** | [`020_slide_lid.stl`](../../hardware/cad/stl/01_main_box/020_slide_lid.stl) | **1** | MJF PA12 / ASA | L-Profil Stirndeckel mit 1,5 mm Silikondichtnut, Gore ePTFE-Ventilsitz & Zwei-Kabel-Durchführung |
| **Pod Monocoque-Wanne (Typ B)** | [`002_pod_housing_base.stl`](../../hardware/cad/stl/02_pod_base/002_pod_housing_base.stl) | **2** | MJF PA12 / ASA | Schraubenlose Koffer-Pod Monocoque-Wanne ($150 \times 70 \times 38\,\text{mm}$) für Pod 1 & Pod 2 |
| **Pod Einschub-Schublade (Slide-Tray)** | [`011_pod_slide_tray.stl`](../../hardware/cad/stl/02_pod_base/011_pod_slide_tray.stl) | **2** | MJF PA12 + TPU 95A | Einschub-Tray für `PCBA 03` mit universellem TPU-Elastomerbett für OEM-Headsets & OMM UCS |
| **Pod Slide-in Deckel** | [`021_pod_slide_lid.stl`](../../hardware/cad/stl/02_pod_base/021_pod_slide_lid.stl) | **2** | MJF PA12 / ASA | Werkzeugloser L-Profil Stirndeckel mit 1,5 mm Dichtnut & 4-Pin Bus-Durchführung |
| **Universelle Aktuator-Schlittenschiene**| [`012_universal_actuator_slide_bracket.stl`](../../hardware/cad/stl/02_pod_base/012_universal_actuator_slide_bracket.stl) | **2** | MJF PA12 / ASA | Stufenlose 15–85 mm Schlittenführung für 2x Mini-Hubmagnete (`JF-0530B`) zum Kaltstart |
| **Under-Perch Spiegel-Pod Gehäuse**| [`under_perch_mirror_pod.stl`](../../hardware/cad/stl/05_accessories/under_perch_mirror_pod.stl) | **2 Sets** | MJF PA12 + Clear Resin | 4-teiliges, für Links & Rechts 100 % identisches Spiegelarm-Gehäuse (`base`, `cover`, 45°-Schaltwippe `button`, abgeknicktes TIR-Prisma `lens`) für `PCBA 05C` ($18{,}25 \times 14{,}0\,\text{mm}$) |
| **Front-Knoten Monocoque-Wanne** | [`001_front_node_monocoque_tub.stl`](../../hardware/cad/stl/04_front_node/001_front_node_monocoque_tub.stl) | **1** | MJF PA12 / ASA | Schraubenlose Cockpit-Monocoque-Wanne (Typ A, $98 \times 58 \times 22\,\text{mm}$) mit 4-in-1 Boden (AMPS, Silentblocks), 4x M2.5 Domen für `PCBA 05` & Knowles MEMS Akustik-Vent |
| **Front-Knoten L-Schiebedeckel** | [`020_front_node_slide_lid.stl`](../../hardware/cad/stl/04_front_node/020_front_node_slide_lid.stl) | **1** | MJF PA12 / ASA | L-Profil Schiebedeckel mit Keilanzug, Slam-to-Shut Riegeln, 2.4/5 GHz Dual-Antennen-Clips & Sensor-Puck Rastung |
| **Front-Knoten Dichtkämme** | [`front_node_cable_glands_tpu.stl`](../../hardware/cad/stl/04_front_node/front_node_cable_glands_tpu.stl) | **1 Paar**| TPU 95A / 85A | Elastische Dichtkämme für Front-USB & Signale |
| **Front-Knoten USB-C Kappe**| [`front_node_usbc_cap_tpu.stl`](../../hardware/cad/stl/04_front_node/front_node_usbc_cap_tpu.stl) | **1** | TPU 95A / 85A | Elastische Staubschutzkappe mit Haltekollier für Service-Port |
| **Modulares Sensor-Puck Gehäuse**| [`sensor_puck_top.stl`](../../hardware/cad/stl/05_accessories/sensor_puck_top.stl) | **1 Set** | MJF PA12 / ASA | 2-teiliges Gehäuse (`sensor_puck_top.stl` & `sensor_puck_bottom.stl`) für `PCBA 05D` ($34 \times 34\,\text{mm}$) |
| **Handschuhfach 5-Port USB-C Hub** | [`glovebox_power_injection_hub.stl`](../../hardware/cad/stl/04_front_node/glovebox_power_injection_hub.stl) | *Archiviert* | MJF PA12 / ASA | *(Historisch archiviert / Ersetzt durch 30W Qi-Puck)* Formschlüssiges Hubgehäuse für `PCBA 05B` |
| **Verkleidungs-Rohrschelle**| [`front_node_fairing_tube_clamp.stl`](../../hardware/cad/stl/04_front_node/front_node_fairing_tube_clamp.stl) | *Opt. (1)* | MJF PA12 / ASA | 2-teilige Rohrschelle (Ø 12–22 mm) für Verkleidungsgeweih & Streben unterm Fairing |

### 10.2 OMM UCS Gehäuse & Pod-Aufnahme (ECE 22.06 & Gateway-Betrieb)
> **Hinweis zur Architektur:** In der v10.0 Monocoque-Architektur nimmt das universelle TPU-Elastomerbett auf dem `011_pod_slide_tray.stl` beliebige OEM-Headsets (Sena Spider/50S/60X, Cardo Packtalk Edge) sowie die autonomen OMM UCS Module direkt ohne modellspezifische Hartplastik-Kassetten auf!

| Baugruppe | STL-Dateiname | Stück | Material | Funktion & Beschreibung |
| :--- | :--- | :---: | :--- | :--- |
| **OMM UCS Gehäuse-Oberschale**| [`omm_ucs_top_shell.stl`](../../hardware/cad/stl/03_pod_cartridges/omm_ucs_top_shell.stl) | *Opt. (1..2)*| MJF PA12 / ABS | Autonome OMM UCS Oberschale für `PCBA 09` / `PCBA 10` mit 4x DIN 934 M2 Mutterntaschen |
| **OMM UCS Gehäuse-Unterschale**| [`omm_ucs_bottom_shell.stl`](../../hardware/cad/stl/03_pod_cartridges/omm_ucs_bottom_shell.stl) | *Opt. (1..2)*| MJF PA12 / ABS | Autonome OMM UCS Unterschale mit ECE 22.06 Schnapprasten, Dichtnut & SMA-Durchführung |
| **OMM UCS Silikon-Tastmatte**| [`omm_ucs_silicone_keypad.stl`](../../hardware/cad/stl/03_pod_cartridges/omm_ucs_silicone_keypad.stl) | *Opt. (1..2)*| Shore 50A Silikon| Nahtlose, 100% wasserdichte 4-Tasten-Schaltmatte mit diffusem LED-Dom |
| **OMM UCS Kassetten-/Helm-Aufnahme**| [`cartridge_insert_omm_ucs.stl`](../../hardware/cad/stl/03_pod_cartridges/cartridge_insert_omm_ucs.stl) | *Opt. (1..2)*| MJF PA12 / ASA | Formschlüssige ECE 22.06 UCS Aufnahme- & Kassetten-Adapterplatte |

### 10.3 Fahrzeugspezifische Montage-Kits (3D-Druckteile)
* **Kit 1: BMW R1250 / R1300 GS (Standard / Vario-Koffer):**
  * `adventure_transition_dock_base.stl` (2 Stk.): Kofferunabhängige Basis-Wannen für die Sitzbank-Bügelfalte (Ø 28 mm Rahmenrohr) mit 4x Spanngurt-Freisparungen und 2-Draht DC-Kabelführung.
  * `adventure_transition_dock_lid.stl` (2 Stk.): Aerodynamische Karosserie-Deckel mit Bügelfalten-Lichtkante & Cardo/Sena-Ausschnitt.
  * `adventure_underseat_cross_rail.stl` (1 Stk.): Verwindungssteife Unter-Sitzbank-Sattelbrücke zur 100 % verdrehsicheren Verbindung von links und rechts mit integrierter 2-Draht DC-Kabelrinne.
  * `adventure_rack_radar_mount.stl` & `adventure_rack_radar_clamp_cap.stl` (je 1 Stk.): Minimaler, schottergeschützter Heckradar-Rohrträger unter der Gepäckbrücke (Ø 18 mm Rohr) mit M5-Verschraubung von unten und integriertem Steinschlag-Spoiler.
  * `radar_swivel_tilt_cradle.stl` (1 Stk.): Schwerlast-Neigegelenk (Actioncam/GoPro-Hirth-Cradle) mit 2x M4-Verschraubung ins Radar 2.0 Gehäuse.
  * `radar_vibration_damping_pad.stl` (1 Stk.): Elastomer-Schwingungsdämpfer-Pad ($58 \times 40 \times 2{,}0\,\text{mm}$, Shore 60A/70A EPDM / TPU 85A) zur Entkopplung hochfrequenter Motorvibrationen.
* **Kit 2: BMW R1250 / R1300 GSA (Adventure mit Ø 18 mm Edelstahl-Alukofferträger):**
  * `adventure_gsa_cage_dock_body.stl` & `adventure_gsa_clamp_cap.stl` (je 2 Stk.): Schwerlast-Käfigdocks ("GSA Cage Dock") für Pod 1 & 2 im $45\,\text{mm}$ Totraum des Trägerrahmens mit $85\,\text{mm}$ Doppel-Rohrsattelbasis, 4x M5 Verschraubung, 4x Spanngurt-Freisparungen, Steinschlag-Gleitkeil & verdecktem 2-Draht DC-Kanal mit Kabelbinderbrücke im Rohrschatten.
  * `adventure_rack_radar_mount.stl` & `adventure_rack_radar_clamp_cap.stl` (je 1 Stk.): Schottergeschützter Heckradar-Rohrträger unter der Gepäckbrücke.
  * `radar_swivel_tilt_cradle.stl` (1 Stk.): Schwerlast-Neigegelenk mit 2x M4-Verschraubung.
  * `radar_vibration_damping_pad.stl` (1 Stk.): Elastomer-Schwingungsdämpfer-Pad ($58 \times 40 \times 2{,}0\,\text{mm}$, Shore 60A/70A EPDM / TPU 85A).
* **Kit 3: Harley-Davidson Touring & Classic Bagger (Street Glide, Road Glide, CVO, CVO ST, Road King Special):**
  * `saddlebag_lid_dock.stl` (2 Stk.): Kofferdeckel-Docks mit Scharnier-Torx-Flansch, 4x Spanngurt-Freisparungen & 4-Draht Automotive-Zugentlastung.
  * `010_saddlebag_hole_grommet_split.stl` (2 Stk.): Geteilte EPDM/TPU-Durchführung für Ø 4,2 mm 4-Draht Buskabel in OEM Ø 19,0 mm Kofferwandbohrung (100 % Zero-Drill, oberhalb Schwingenlager) inkl. U-geschlitzter Tunnel-Distanzscheibe.
  * `radar_license_plate_bracket.stl` (1 Stk.): Entkoppelter Kennzeichen-Radarhalter für Strang 4 (Radar).
  * `radar_swivel_tilt_cradle.stl` (1 Stk.): Radar 2.0 Schwerlast-Neigegelenk (Actioncam/GoPro-Hirth-Cradle) mit 2x M4-Verschraubung und 36-Zahn Hirth-Verzahnung.
  * `radar_vibration_damping_pad.stl` (1 Stk.): Elastomer-Schwingungsdämpfer-Pad ($58 \times 40 \times 2{,}0\,\text{mm}$, Shore 60A/70A EPDM / TPU 85A) zur Entkopplung von V2-Motorvibrationen.
  * `radar_mr20_housing.stl` & `radar_mr20_radome.stl` (1 Stk.): Radar 2.0 PA12 Flügel-Gehäuse mit Spritzwasser-Schutzspoiler und PC-Radom.
  * `cots_magnetic_frame_dock_body.stl` (1 Stk.) & `cots_magnetic_frame_clamp.stl` (1 Stk.): COTS 4-Pin Magnet-Rahmendock für werkzeuglose Kofferabnahme am Ø 26 mm Rahmenrohr (optional; bei reinem Inline-Breakaway-Kabelstrang entfällt das Gehäuse).
  * `glovebox_power_injection_hub.stl` (1 Stk.): 4-Port Handschuhfach Media- & Power-Injection Hub für rechtes Handschuhfach (Zero-Drill Durchstich, Abgriff OEM USB-C zu Skyline OS / Boom! Box, 30W Phone Fast Charge, 10W geschalteter Dongle-Port, freier Media-Port; Action-Cam wird direkt am Front-Node versorgt).
  * `cockpit_speaker_corner_pod.stl` (2 Stk.): Symmetrische Cockpit-Display-Pods für die unteren inneren Ecken der Rockford Fosgate Lautsprechergitter (Bagger / CVO ST).
* **Optionale Bobber & Custom-Kit Teile:**
  * `radar_center_underfender_mount.stl` (1 Stk.): Stealth Center Under-Fender Mount mit $46\,\text{mm}$ Tiefgang und integriertem $42\,\text{mm}$ Spritzwasser-Schmutzfänger-Spoiler.
  * `radar_swivel_tilt_cradle.stl` (1 Stk.): Schwerlast-Neigegelenk mit 2x M4-Verschraubung.
  * `radar_vibration_damping_pad.stl` (1 Stk.): Elastomer-Schwingungsdämpfer-Pad ($58 \times 40 \times 2{,}0\,\text{mm}$, Shore 60A/70A EPDM / TPU 85A).
* **Kit 4: Support-Car / Begleitfahrzeug Kolonnen-Kit (Car-Kit / Referenz-Kit 5):**
  * `car_sun_visor_pod_clip.stl` (2 Stk.): Schnellwechsel-Spannclips zur vibrationsfreien Befestigung von Pod 1 und Pod 2 an den beiden Sonnenblenden im Pkw/Van (Fahrer- und Beifahrerseite).
  * `glovebox_power_injection_hub.stl` (1 Stk.): Formschlüssiges Hub-Gehäuse für Mittelkonsole / Armlehne (Power-Injection & USB-Host Abgriff im Begleitfahrzeug).
  * `car_dashboard_wedge_dock.stl` (1 Stk.): Scheibenbasis-Wandlerkeil für abgesetztes Schnapp-Sensor-Puck (`sensor_puck_environmental.stl`) im unbedampften Mautbox-Fenster.

---

## 11. Vorkonfektionierte COTS-Kabel & HF-Antennen (Kein Crimpen, kein Löten!)

Für den Aufbau müssen **keine Kabelbäume selbst gecrimpt oder gelötet werden**. Das System verwendet zu 100 % handelsübliche, industriell gefertigte Standard-Kabel (COTS):

### 11.1 Die Zwei-Kabel-Architektur der Zentralbox

```text
               ZWEI-KABEL-ARCHITEKTUR (PLUG-AND-PLAY COTS FERTIGKABEL)
+-------------------------+
| ZENTRALBOX (PCBA 01)    |
| (Unter Fahrersitzbank)  |
+-+---------------------+-+
  |                     |
  | [J1]                | [J_PERIPH]
  v                     v
KABEL 1 (Bordnetz & CAN) KABEL 2 (OMB Peripherie-Bus)
Deutsch DTM06-6S (IP68)  16-Pin Automotive Header (IP68)
  |                     |
  +-> Pin 1: KL30 (+12V) +-> Strang 1 (1.5 m, AWG22/28): Front-Node (60W USB-PD + USB 2.0 D+/D-)
  +-> Pin 2: KL15 (Ign)  +-> Strang 2 (1.0 m, AWG22/28): Pod 1 Links (30W USB-PD + USB 2.0 D+/D-)
  +-> Pin 3: GND (Masse) +-> Strang 3 (1.0 m, AWG22/28): Pod 2 Rechts (30W USB-PD + USB 2.0 D+/D-)
  +-> Pin 4: CAN_H       +-> Strang 4 (0.5 m, AWG20/26): Heck-Radar MR20 (12V geschaltet + Telemetrie)
  +-> Pin 5: CAN_L
  +-> Pin 6: SHIELD
```

### 11.2 Das 12V Werkstatt- & Begleitfahrzeug-Y-Adapterkabel ("Bench & Support-Car Harness")

Für Laborprüfungen (Tisch-Inbetriebnahme ohne Motorrad-Kabelbaum) sowie den mobilen Einsatz im Begleitfahrzeug (Support-Van, Mietwagen, Pkw-Rennleitung) wird das universelle **12V-Y-Adapterkabel** eingesetzt. Es versorgt Front-Node und Zentralbox parallel aus einer beliebigen 12V-DC-Quelle.

**Architektur-Vorteil:** Der USB-C Port der Zentralbox bleibt hardwareseitig komplett frei für die kabelgebundene Verbindung zur Infotainment-Head-Unit des Autos (Apple CarPlay / Android Auto Audio- und Display-Mirroring) oder zum Laptop (WebSerial Flashing):

| Komponente / Baugruppe | Spezifikation / Herstellernummer | Bezugsquelle / P/N | Menge | Funktion |
| :--- | :--- | :--- | :---: | :--- |
| **12V DC Einspeisestecker** | Kfz-Zigarettenanzünderstecker mit 5A Feinsicherung ($5 \times 20\,\text{mm}$) & LED *oder* 4mm Labor-Bananenstecker | COTS Standard | 1 Stk. | Anschluss an Zigarettenanzünder-Buchse oder Labornetzteil |
| **Stammkabel** | FLRY-B $2 \times 0{,}75\,\text{mm}^2$ (AWG18), Länge $1{,}0\,\text{m}$ (Rot: +12V, Schwarz: GND) | Fahrzeugleitung | 1 m | Zuleitung bis zum Y-Verteilerpunkt |
| **Abzweig A (Front-Node)** | JST JWPF 2-Pin Buchse `02R-JWPF-VSLE-S` mit Kontakten `SWPR-001T-P025` | JST / Mouser | 1 Stk. | Pin 1: +12V (Rot, KL15), Pin 2: GND (Schwarz), Leitung $1{,}5\,\text{m}$ ($2 \times 0{,}5\,\text{mm}^2$) |
| **Abzweig B (Zentralbox)** | Deutsch DTM 6-Pin Buchsengehäuse `DTM06-6S`, Sperrkeil `WM-6S`, Buchsen `0462-201-20141` | TE Connectivity / Mouser | 1 Stk. | Pin 1: KL30 (+12V), Pin 2: KL15 (+12V gebrückt), Pin 3: GND (Schwarz), Leitung $0{,}5\,\text{m}$ ($2 \times 0{,}75\,\text{mm}^2$) |
| **Blindstopfen (DTM-6)** | Dichtstopfen Größe 20 `0413-204-2005` (Weiß/Rot) | TE Connectivity | 3 Stk. | IP68-Versiegelung der ungenutzten Kammern 4–6 (CAN-Pins) |
| **Opt. Abzweig C (Radar)** | JST JWPF 2-Pin Buchse `02R-JWPF-VSLE-S` mit Kontakten `SWPR-001T-P025` | JST / Mouser | Opt. (1)| Pin 1: +12V, Pin 2: GND, Leitung $0{,}5\,\text{m}$ ($2 \times 0{,}35\,\text{mm}^2$) für Radar-Benchtest |
| **Schrumpfschlauch / Y-Splice**| Raychem ATUM 4:1 mit Innenkleber oder Schrumpfformteil | TE Connectivity | 1 Stk. | Wasserdichte, zugentlastete Kapselung der Y-Verzweigung |

### 11.3 HF-Antennen & Sensoren (COTS)
1. **Geschirmtes 4-Draht Automotive Backbone-Kabel (2.5 m):** 2x AWG22 + 2x AWG28 verdrillt mit Folienschirm für USB 2.0 & bis zu 60W USB-PD.
2. **LoRa 868 MHz Flex-Antenne (1 Stk.):** **Taoglas FXP895** ($110 \times 20 \times 0{,}8\,\text{mm}$) mit 50 $\Omega$ U.FL Speisung für Zentralbox-Deckeltasche.
3. **Multi-GNSS Modul (1 Stk.):** **u-blox SAM-M10Q** mit integrierter $15{,}5 \times 15{,}5\,\text{mm}$ Keramik-Patchantenne auf PCBA 05D, angebunden am Port `SENSOR` des Front-Knotens.
4. **Umgebungssensoren (PCBA 05D I2C Bus):**
   * **TI TMP117:** Hochpräziser Temperatursensor ($\pm 0{,}1\,^\circ\text{C}$) für Glatteis-Frühwarnung.
5. **868-MHz-Miniatur-Magnetfuß-Dachantenne (1 Stk., Default im Car-Kit):** Kompakter $\varnothing 30\,\text{mm}$ Magnetfuß mit 8 cm Edelstahlstrahler (+3.0 dBi) und $2{,}5\,\text{m}$ RG-174 Koaxialkabel (SMA-Stecker) für kratzfreie Montage auf dem Fahrzeugdach (überwindet die 20-30 dB Karosseriedämpfung). Ergänzt durch ein $100\,\text{mm}$ IP67 SMA-auf-U.FL Einbau-Pigtail mit O-Ring für den rückseitigen Knockout der Zentralbox.

### 11.4 Vorkonfektioniertes COTS-Kabelset für Front-Node & Peripherie (v10 Multi-Port)

Für alle Verbindungen zwischen dem hermetischen IP68 Front-Node, dem Handschuhfach-Hub und der Cockpit-/Fahrzeugperipherie kommen **ausschließlich industriell vorkonfektionierte COTS-Kabel (Plug & Play)** zum Einsatz. Es muss kein einziger Steckkontakt von Hand gecrimpt werden:

| Funktion / Baugruppe | Header auf Platine | Steckertyp & Raster | Gegenstück / Gehäuseauslass | Länge | Bezugsquelle / Typ |
| :--- | :--- | :--- | :--- | :---: | :--- |
| **Handschuhfach 30W Fast-Charge Zuleitung** | Front-Node `J7` / USB-Out | USB-C Stecker | Handschuhfach Qi-Puck & USB-C Fast-Charge | 60 cm | Geschirmtes 30W USB-PD Ladekabel (reine 2-Ader DC-Versorgung) |
| **Magnetischer Qi-Ladepuck** | Handschuhfach DC-Feed | USB-C Buchse | Induktives Laden (MagSafe) im rechten Handschuhfach | 15 cm | COTS 15W Qi/Qi2 Magnet-Ladepuck (ca. 20–22W DC-Eingang) |
| **Zusatz USB-C Schnellladebuchse** | Handschuhfach DC-Feed | USB-C Buchse | Kabelgebundenes Laden (Zweithandy / Tablet) | Direkt | COTS USB-C PD 3.0 Einbaubuchse |
| **Action-Cam Stromversorgung** | Front-Node `J8` (`CAM 5V`) | JST-PH 2-Pin (2.0 mm) | Action-Cam (GoPro / Insta360) am Lenker/Scheibe | 30–50 cm | COTS JST-PH auf USB-C Power-Only Ladekabel (10W) |
| **Navi 12V Stromversorgung** | Front-Node `J_NAV` (`NAV 12V`) | JST-PH 2-Pin (2.0 mm) | Navigationsgerät (Garmin Zumo / TomTom Rider) | 30–50 cm | COTS JST-PH 2P Pigtail (geschaltete 12V) |
| **Zusatzscheinwerfer (Aux Light)** | Front-Node `J_AUX_LIGHT` (`AUX 12V`)| JST-PH 2-Pin (2.0 mm) | Zusatzscheinwerfer / Nebelleuchten | 40 cm | COTS JST-PH 2P Pigtail (geschaltete 12V / 3.5A via TPS1H100) |
| **Linker Spiegel-Pod (PTT & BSD)**| Front-Node `J_POD_L` | JST-GH 4-Pin (1.25 mm Latch) | `PCBA 05C` im linken Under-Perch Spiegel-Pod (`J1`) | 45 cm | COTS JST-GH 4P Kabel (PTT-Taster & 2x bernsteinfarbene BSD-LEDs) |
| **Rechter Spiegel-Pod (CAM & BSD)**| Front-Node `J_POD_R` | JST-GH 4-Pin (1.25 mm Latch) | `PCBA 05C` im rechten Under-Perch Spiegel-Pod (`J1`) | 45 cm | COTS JST-GH 4P Kabel (Action-Cam Taster & 2x BSD-LEDs) |
| **Sensor-Puck (GNSS / Klima / Licht / Baro)** | Front-Node `J_SENSOR_EXT` | JST-GH 8-Pin (1.25 mm Latch) | `PCBA 05D` im Sensor-Puck Gehäuse (`J1`) | 15–30 cm | COTS JST-GH 8P Kabel (`3V3`, `GND`, `I2C_SDA`, `I2C_SCL`, `GNSS_TIMEPULSE`, `GNSS_TX`, `GNSS_RX`, `GNSS_RESET_N`) |
| **MR20 Radar Pigtail-Adapter** | Radar `PCBA 08` `J2` | JST-SH 4-Pin (1.0 mm) | Y-Kabeladapter: JST-SH 4P auf DC 5,5/2,1mm 90° (12V) + JST-PH 6P Kupplung (TX/RX/GND) | 8–10 cm | Modulares Pigtail-Kabel (schwingungsentkoppelnd) |
| **Zentralbox Service/CarPlay Port**| Zentralbox `PCBA 01` `J3` | USB-C SMD Buchse | Wasserdichte USB-C Buchse (IP67) am Stirndeckel | Direkt | Integriert im `020_slide_lid.stl` |
| **USV LiPo-Akku Anschluss**| Zentralbox `PCBA 01` `J5` | Micro-Lock Plus 4-Pin (1.25 mm) | Anschlusskabel mit 10k NTC-Sensor des 2.200 mAh LiPo Flat-Packs | 8 cm | Am LiPo-Pouch vorkonfektioniert |

### 11.5 Die Gateway-Adapterkabel für OEM-Intercoms (Header `J_AUDIO_PWR` / 8-Pin JST-SH)

Um handelsübliche OEM-Intercom-Module vollkommen zerstörungsfrei und ohne Garantieverlust im Pod-Bucht zu betreiben, wird der 8-polige **JST-SH 1.0 mm Header `J_AUDIO_PWR`** auf `PCBA 03` über modellspezifische COTS-Adapterkabelstränge angeschlossen. Durch die strikte Trennung von Leistungsmasse (`PGND`) und Audio-Massen (`AGND_SPK`, `AGND_MIC`) wird das Übersprechen von Lade- und Sendeströmen vollständig eliminiert:

| Headset-Modell / Klasse | Adapterkabel-Typ & Anschlüsse | Belegung am 8-Pin JST-SH Header | Länge | Funktion & Besonderheiten |
| :--- | :--- | :--- | :---: | :--- |
| **Sena SPIDER X Slim**<br>*(OMB-Referenz K2a)* | **8-Pin JST-SH auf 3-fach Pigtail:**<br>- 2-Pin Micro-JST (Direct-DC 3.85V)<br>- 2.5 mm Klinkenstecker (Mic In)<br>- 3.5 mm Stereo-Klinkenstecker (Spk Out) | **Pin 1:** `GND` (Power Return)<br>**Pin 2:** `VCC_5V_PROT` (Speisung MP2315 Step-Down $\rightarrow 3{,}85\,\text{V}$)<br>**Pin 3:** `GND` (Massebezug)<br>**Pin 4:** `POD_IO_DP_L` (Spk L $\rightarrow$ ES8388 Line-In L via `U4` NO)<br>**Pin 5:** `POD_IO_DM_R` (Spk R $\rightarrow$ ES8388 Line-In R via `U4` NO)<br>**Pin 6:** `OMM_DETECT` (**Offen / N/C** $\rightarrow$ `R9` Pull-Up auf 3.3V hält `U4` auf NO/Analog)<br>**Pin 7:** `VOICE_OUT` (Audio vom ES8388 DAC $\rightarrow$ Sena Mic)<br>**Pin 8:** `PTT_BTN` (PTT Taster / N/C) | 8 cm | **Zero Pogo-Pins & Kein Strombrummen:** Direkte 3.85V Speisung ab Werk ohne LiPo-Akku im Pod. Laststrom fließt isoliert über Pin 1 (`GND`). Audiosignale bleiben über die saubere Masseverbindung frei von Einstreuungen. |
| **Cardo Packtalk Edge / Pro**<br>*(Klasse 4 DMC Gen2)* | **8-Pin JST-SH auf Klinke, Micro-2Pin & 90° USB-C:**<br>- 3.5 mm Stereo-Klinkenstecker (Spk Out L/R)<br>- Cardo 2-Pin Micro-Stecker mit Rastnase (Mic In)<br>- Rechtwinkliger USB-C Stecker (5V Ladeport) | **Pin 1:** `GND` (USB-C Lade-Masserückstrom bis 500 mA)<br>**Pin 2:** `VCC_5V_PROT` (USB-C 5V Lade- & Dauerstrom)<br>**Pin 3:** `GND` (Massebezug)<br>**Pin 4:** `POD_IO_DP_L` (Spk L $\rightarrow$ ES8388 Line-In L via `U4` NO)<br>**Pin 5:** `POD_IO_DM_R` (Spk R $\rightarrow$ ES8388 Line-In R via `U4` NO)<br>**Pin 6:** `OMM_DETECT` (**Offen / N/C** $\rightarrow$ `R9` Pull-Up auf 3.3V hält `U4` auf NO/Analog)<br>**Pin 7:** `VOICE_OUT` (Audio vom ES8388 DAC $\rightarrow$ Cardo Mic)<br>**Pin 8:** `PTT_BTN` (PTT Taster / N/C) | 10 cm | Koppelt wahlweise das Air-Mount Nest oder die Pogo-Pins. Der $500\,\text{mA}$ Ladestrom fließt über Pin 1 ab, während Audio über Pins 4/5 und 7 entkoppelt bleibt. |
| **OpenMotorMesh (OMM) 2.4 GHz / 446**<br>*(Klasse C/D Native UCS)* | **8-Pin JST-SH auf USB-C (90° abgewinkelt, 4-polig):**<br>- 8-Pin JST-SH 1.0mm Buchse<br>- Rechtwinkliger USB-C Stecker (VBUS, GND, D+, D-) | **Pin 1:** `GND` (USB-C GND Power Return)<br>**Pin 2:** `VCC_5V_PROT` (USB-C VBUS 5V Speisung & USV-Ladung)<br>**Pin 3:** `GND` (Massebezug)<br>**Pin 4:** `POD_IO_DP_L` $\rightarrow$ USB-C D+ (`OMM_USB_DP` zum CH554E USB Host via `U4` NC)<br>**Pin 5:** `POD_IO_DM_R` $\rightarrow$ USB-C D- (`OMM_USB_DM` zum CH554E USB Host via `U4` NC)<br>**Pin 6:** `OMM_DETECT` (**GND-Brücke im Stecker / LOW** $\rightarrow$ schaltet `U4` auf NC/Digital)<br>**Pin 7..8:** N/C (Analogpfade unbenutzt) | 5 cm | **Rein digitaler USB 2.0 Full-Speed Audiokanal:** Überträgt digitalen PCM/Opus-Audiostream verlustfrei zwischen CH554E USB-Host / ESP32-C6 (`PCBA 03`) und OMM-Modul (`PCBA 09`/`10`). Null D/A-Wandlungsverluste, null Common-Impedance-Brummen. |

### 11.6 Mechatronischer Kaltstart & Digitaler 4-Draht Automotive Bus

In OpenMotorBridge v10.0 wird der automatisierte Kaltstart über 2 mechatronische Mini-Hubmagnete auf der universellen Schlittenschiene realisiert (2,0 s gleichzeitiger Tastendruck bei KL15 Zündung EIN über `J_ACT` / Dual-AO3400A MOSFETs auf PCBA 03), während die laufende PTT- und Mediensteuerung digital über BLE GATT / AVRCP oder direkte galvanisch getrennte OptoMOS PTT-Tastung erfolgt:

1. **Mechatronische Kaltstart-Aktuatoren (JF-0530B):**
   * Zwei Mini-Linearhubmagnete (12V DC, 300 mA, 10 mm Hub, ~4 N Druckkraft) mit weichen Shore A50 Silikonkappen auf `012_universal_actuator_slide_bracket.stl`. Sie betätigen die OEM-Tasten (z. B. Cardo Intercom + Media, Sena Phone + Drehrad-Taste) beim Einschalten der Zündung für 2,0 s vollautomatisch – kein manueller Handgriff, kein Garantieverlust durch Löten und kein Entladen des Headset-Akkus im Standby.
2. **4-Draht Automotive Buskabel:**
   * **Spezifikation:** Geschirmtes 4-Ader-Automotive-Kabel (2x AWG22 Stromversorgung `VCC_BUS` / `GND`, 2x AWG28 verdrillt `USB_D-` / `USB_D+`).
   * **Verlegung:** Vom Zentralbox-Kabelbaum durch den Rahmenkabelkanal (ZERO Tank-Lifting) bis zur Koffertrennstelle.
3. **OptoMOS PTT-Keying (`CPC1017N`):**
   * Tastet bei Bedarf analoge Funkgeräte (Midland PMR446) oder Direct-Audio-Ports in $< 10\,\mu\text{s}$ prellfrei gegen Masse.
4. **USB-PD Power-Cycling & In-Bag Fast Charge:**
   * Ermöglicht softwaregesteuertes Power-Gating und bis zu 30W Schnellladen pro Pod im Koffer.

### 11.7 Die Koffer-Trennstelle (Industrielle 4-Pin Magnet-Pogo Abreißkupplung IP67 COTS) & Befestigung

Anstelle der früheren proprietären Platine `PCBA 06` wird die werkzeuglose Koffer-Trennstelle für den **4-Ader Automotive-Bus (`VCC_BUS`, `GND`, `USB_D-`, `USB_D+`)** mit einer industriellen **4-Pin Magnet-Pogo-Abreißkupplung (IP67/IP68 COTS)** realisiert:

```text
                   DIE 4-PIN MAGNET-POGO KOFFER-TRENNSTELLE (IP67 COTS)
  +--------------------+                                    +--------------------+
  | FAHRZEUGRAHMEN     |                                    | SEITENKOFFER       |
  | (Unter der Sitzbank|                                    | (Pannier / Vario)  |
  |  am Rohr Ø 26 mm)  |                                    |                    |
  | [cots_magnetic_    |     Magnetische Abreißtrennung     | [010_saddlebag_    |
  |  frame_dock.stl]   |     (10 - 15 N axiale Haltekraft)  |  grommet_split.stl]|
  |   +--------------+ |             (Klack!)               | +----------------+ |
  |   | 4-Pin Magnet-| | <================================> | | 4-Pin Magnet-  | |
  |   | Pogo BUCHSE  | |  VCC_BUS (30W), GND, USB_D+, D-    | | Pogo STECKER   | |
  |   +-------+------+ |                                    | +-------+--------+ |
  +-----------|--------+                                    +---------|----------+
              | 4-Ader PUR (AWG20/24 geschirmt)                       | 4-Ader PUR (AWG20/24)
              v                                                       v (am Deckel-Fangband)
    [Zentralbox J6 Strang 2/3]                              [Koffer-Pod PCBA 03 J_BUS]
```

1. **Die Magnetkupplung (COTS):**
   * Industrieller 4-Pin Magnet-Pogo-Steckverbinder (IP67/IP68 wasserdicht mit vergoldeten Pogo-Pins für Power + USB 2.0 Daten und N52-Neodym-Ringmagneten).
   * Elektrische Parameter: Bis zu $5{,}0\,\text{A}$ Dauerstrom auf den Power-Pins (für 30W USB-PD pro Pod) sowie geschirmtes Differenzpaar `USB_D+`/`USB_D-`; Übergangswiderstand $< 30\,\text{m}\Omega$.
   * **Mechanische Schutzfunktion ("Mechaniker-Sicherheit"):** Trennt sich bei ca. $10\dots 15\,\text{N}$ axialer Zugkraft völlig verschleiß- und zerstörungsfrei, wenn der Koffer in der Werkstatt oder im Hotel ohne vorheriges Abstecken abgenommen wird. Zieht sich beim Aufsetzen des Koffers selbstzentrierend zusammen.
2. **Mechanische Befestigung Fahrzeugseite (Rahmen):**
   * **Option A (Elastischer Inline-Breakaway-Kabelstrang - Standard für Reiseenduros):** Die Magnetkupplung sitzt fliegend im Leitungsverlauf, geschützt durch Harzverguss und doppelwandigen Klebeschrumpfschlauch. Ein elastischer EPDM-Clip oder Kabelbinder am Rahmenrohr / Soziusfußrastenausleger haltert die Buchse vibrationsfrei. Kein starres Rahmendock erforderlich!
   * **Option B (Stationäres COTS-Rahmendock für Tourer/Harley):** Die COTS-Buchse wird formschlüssig in das 3D-Druck Gehäuse [`cots_magnetic_frame_dock.scad`](../../hardware/cad/scad/02_pod_base/parts/cots_magnetic_frame_dock.scad) eingelegt. Es besitzt einen formschlüssigen Haltekragen gegen axiales Herausziehen, integrierte Zugentlastung und wird mit der Klemmschelle (`cots_magnetic_frame_clamp.stl`) am Ø 25.4–28.6 mm Rahmenrohr mit 4x M3 Schrauben in unverlierbaren DIN 934 Nut-Pockets fest verschraubt (keine Platine, 100 % lötkolbenfrei). *(Hinweis: Das alte `009_magsafe_frame_dock.scad` war für die entfallene PCBA 06 ausgelegt und passt mechanisch nicht für COTS-Steckverbinder).*
3. **Mechanische Befestigung Kofferseite (100 % Zero-Drill):**
   * **Montageort:** Die Koffer-Durchführung nutzt die werksseitige **vordere OEM-Kofferverschraubung (oberhalb des Schwingenlagers)** im absoluten Wind- und Spritzwasserschatten des Rahmens.
   * **100 % Zero-Drill (OEM $\varnothing 19{,}0\,\text{mm}$ Bohrung):** Die originale Vollgummitülle wird entnommen. Durch die freie $\varnothing 19\,\text{mm}$ Bohrung der ABS-Kofferwanne gleitet das vorkonfektionierte OMB-Kabel samt Stecker (USB-C / JST-GH) völlig werkzeuglos ohne Auspinnen oder Löten.
   * **Geteilte Dichtung & U-Tunnel-Distanzscheibe:** Die geteilte EPDM/TPU-Dichtung ([`010_saddlebag_hole_grommet_split.scad`](../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad)) wird zweischalig um Kabel und M8-Stahlhülse gelegt. Eine C-förmig geschlitzte 4 mm PA12-CF/Alu Distanzscheibe unter der OEM-$\varnothing 25\,\text{mm}$-Stahlscheibe leitet 100 % der Schraubenklemmkraft druckfrei um das Kabel herum direkt auf die Hülse. Der OEM-Spannhebel behält 360° Drehfreiheit. Der **Koffer bleibt zu 100 % unversehrt, lochfrei und absolut wasserdicht (IP67)**.
   * **Integrierte Stufe-1 Zugentlastung:** Ein an der Dichtung angeformter Klemmturm fixiert das Kabel per Mini-Kabelbinder formschlüssig. Reißt die Magnetkupplung ab, werden die $10\dots 15\,\text{N}$ Zugkraft vollständig in die Kofferwand eingeleitet – kein Zug auf die Kofferinnenverkabelung!

### 11.8 OMM UCS Helm-Zubehör: Audio-Kabelbaum, HF-Koaxialpigtail & Stummelantennen

Für den Standalone-Einsatz der beiden Intercom-Module (**PCBA 09: OMM 2.4 GHz HD-Mesh** und **PCBA 10: OMM 446 PMR/DMR**) am Fahrer- oder Soziushelm (ECE 22.06 UCS-Schacht) kommen industriell vorkonfektionierte COTS-Zubehörteile zum Einsatz:

1. **OMM UCS Helm-Audio- & PTT-Kabelbaum (`J_HELMET` Pigtail):**
   * **Stecker platinenseitig:** 6-Pin JST-SH Buchse ($1{,}0\,\text{mm}$ Raster, vergoldete Crimpkontakte, formschlüssig rastend auf Header `J_HELMET` auf `B.Cu`).
   * **Kabel:** Hochflexible AWG30/32 Silikonlitzen (halogenfrei, geschmeidig im Helmfutter verlegbar, Länge $120\dots 150\,\text{mm}$).
   * **Verbindung zum Helm:**
     - **Lautsprecher:** $3{,}5\,\text{mm}$ Stereo-Klinkenbuchse (Inline, vergoldet) für Standard-Helmlautsprecher (40 mm JBL, Sena HD, Cardo Sound by JBL) – führt Pin 1 (`HP_OUT_L`), Pin 2 (`HP_OUT_R`) und Pin 3 (`AGND_SPK`).
     - **Mikrofon:** 2-Pin Micro-JST / Molex PicoBlade Buchse mit Verriegelung für Schwanenhals- oder Klebemikrofon (ECM) – führt Pin 4 (`MIC_IN+`) und Pin 5 (`AGND_MIC`).
     - **PTT-Taster:** 2-polige Zuleitung zu wetterfestem Klett- oder Fingertaster am Helmfutter / Kinnteil – führt Pin 6 (`BTN_PTT`) gegen Masse.
   * **Absolute Brummfreiheit:** Der Kabelstrang führt **0 V DC Ladespannung**. Störungen durch Ladeschaltregler oder Masse-Brummschleifen sind physikalisch ausgeschlossen!
   * **Gehäusedurchführung:** Tritt bündig durch den $7{,}0 \times 9{,}0\,\text{mm}$ Bodenschlitz der Gehäuseunterschale direkt in das Helminnere ein – 0 flatternde Kabel im Fahrtwind.

2. **HF-Mikro-Koaxialpigtail (U.FL auf SMA-Bulkhead):**
   * **HF-Kabel:** 50 $\Omega$ Micro-Koaxialleitung (Typ RG-178 mit FEP-Mantel oder $\varnothing 1{,}13\,\text{mm}$ Low-Loss versilbert, Länge $45\dots 50\,\text{mm}$, Schirmdämpfung $> 60\,\text{dB}$, Einfügedämpfung $< 0{,}15\,\text{dB}$).
   * **Platinenseite:** IPEX MHF1 / U.FL Buchse (Goldkontakte, klickt direkt auf den U.FL-Port des `ESP32-C6-MINI-1U` auf PCBA 09 bzw. `J_RF` auf PCBA 10).
   * **Gehäuseseite:** SMA-Einbaubuchse (SMA-Female Bulkhead, 1/4"-36 UNS Außengewinde mit Verdrehschutz-Abflachung / D-Cut).

3. **IP67 Antennen-Durchführung (Bulkhead mit O-Ring):**
   * **Dichtung:** UV- und ozonbeständiger EPDM- / Silikon-O-Ring (Shore 60A, $\varnothing 6{,}0 \times 1{,}0\,\text{mm}$).
   * **Verschraubung:** V4A Edelstahl-Mutter (1/4" / M6 flach) mit integrierter Fächerscheibe / Zahnscheibe zur rüttelfesten Arretierung.
   * **Passung:** Sitzt passgenau in der $5{,}0 \times 4{,}0\,\text{mm}$ Stirnaussparung an der $+X$-Schmalseite des OMM-UCS-Gehäuses ([`omm_ucs_bottom_shell.scad`](../../hardware/cad/scad/03_pod_cartridges/parts/omm_ucs_module.scad)) und dichtet die Gehäusedurchführung nach Schutzart IP67 hermetisch ab.

4. **Die beiden kompakten Stummelantennen für Helmmontage (COTS Stubby Antennas):**
   * **Stummelantenne 1 (OMM 2.4 GHz HD-Mesh, PCBA 09):**
     - 2.4 GHz ISM-Band Stubby Antenne ($2400\dots 2500\,\text{MHz}$), Gewinn $+2{,}0\dots +2{,}5\,\text{dBi}$, Rundstrahl-Dipol / Wendel.
     - SMA-Stecker (SMA-Male, Messing vergoldet/schwarz), Gesamtlänge nur **$35\dots 40\,\text{mm}$**, Durchmesser $\varnothing 8\,\text{mm}$, Gewicht ca. $6\,\text{g}$.
     - Gummierter, extrem robuster und flexibler TPU-Körper (Rubber-Duck). Verhindert Windflatter-Geräusche (Helmbüffeln) und Hebelbelastungen am Helm zuverlässig.
   * **Stummelantenne 2 (OMM 446 MHz PMR/DMR, PCBA 10):**
     - 446 MHz PMR446 / DMR Tier I Stubby Antenne ($430\dots 470\,\text{MHz}$, resonant abgestimmt auf $446{,}1\,\text{MHz}$), Gewinn ca. $0\dots +1{,}5\,\text{dBi}$.
     - SMA-Stecker (SMA-Male), Gesamtlänge ca. **$45\dots 50\,\text{mm}$**, Durchmesser $\varnothing 10\,\text{mm}$, Gewicht ca. $9\,\text{g}$.
     - Schwingungsgedämpfte Wendel-Helix im elastischen Gummigehäuse mit Knickschutz. Bietet $1{,}5\dots 2{,}5\,\text{km}$ Reichweite bei voller Helm-Ergonomie.

5. **Optionale Festeinbau-Erweiterung im Satelliten-Pod (5V COTS Bi-Directional Booster / LNA):**
   * **Einsatzzweck:** Für dauerhafte Festeinbauten der OMM-Module im geschlossenen Pod (`has_sma_port = false`), um ohne störende Außenantennen die Reichweite durch Kofferdeckel und Fahrzeugabschattung voll zu kompensieren.
   * **Spezifikation:** Ultrakompaktes 5V Bi-Directional RF Booster-Modul ($25 \times 15\,\text{mm}$) mit integriertem Low-Noise Amplifier (+12 dB RX-Gain, NF < 2.5 dB) und automatischem T/R-Switch.
   * **100 % Modulare Trennung:** Wird formschlüssig in die hintere Kammer des Pod-Inlays (`cartridge_insert_omm_ucs.scad`) eingelegt und über 5V von `PCBA 03` gespeist. Die universelle Trägerplatine `PCBA 03` bleibt dadurch für Sena- und Cardo-Pods völlig identisch und unbelastet.
   * **Stromversorgung via 2-Pin Abzweig von `J_AUDIO_PWR`:** Die 5V DC Speisung ($< 100\,\text{mA}$) zweigt direkt von **Pin 1 (`PGND`)** und **Pin 2 (`VCC_5V`)** des 8-Pin Pods-Adapterkabels ab. Durch die strikte Trennung von Leistungsmasse (`PGND`) und den Audio-Massen (`AGND_SPK`, `AGND_MIC`) bleibt das Kelvin-Grounding zu 100 % gewahrt – absolut null HF-Einkopplung oder Störbrummen im Audiokanal!

---

## 12. Zukaufteile & Normteile-Einkaufsliste (1 Komplettset)

<!-- AUTOGEN_BOM_TABLE_START -->

| Bauteil | Spezifikation / Typ | Bezugsquelle | Menge (Ref-Set) | Montageort & Funktion |
| :--- | :--- | :--- | :---: | :--- |
| **3M Dual Lock SJ3550 Klettband** | Pilzkopf-Klettband selbstklebend (VHB-Kleber) | 3M / Amazon | 0.8 m | Rüttelfeste, werkzeuglose Dongle- und Sensor-Montage im Cockpit & Koffer |
| **3M VHB R130 Klebepad** | 3M VHB R130 Hochleistungs-Klebepad passgenau | 3M / COTS | 1 Stk. | Vibrations- und wetterfeste ECE 22.06 Helmbefestigung des OMM UCS Klemmsockels |
| **Edelstahl-Hülse Schlüsselring (Keyfob)** | 316L V4A Ø 8.5 x 4.5 mm, L = 13 mm | Normteil / Misumi | 1 Stk. | Eingepresste Edelstahl-Schutzhülse im Vollmaterial-Block der Keyfob-Öse |
| **M2 Edelstahlmutter (Captive UCS)** | DIN 934 M2 V4A | Normteil / Amazon | 18 Stk. | Formschlüssig eingelegt in OMM UCS Oberschale (4x), Pod Slide-Tray PCBA 03 (4x) & Under-Perch Spiegel-Pods (1x pro Pod) |
| **M2 Halteplattenschraube (Senkkopf)** | DIN 7991 V4A M2 x 6 mm | Normteil / Amazon | 8 Stk. | Fixierung der Aktuator-Niederhalteplatten (4x pro Gateway-Kassette) |
| **M2 Kassetten-Platinenschraube** | DIN 7985 / DIN 912 V4A M2 x 6 mm | Normteil / Amazon | 8 Stk. | Befestigung von PCBA 03 im Kassetten-Schlitten (4x pro Kassette; Schottwandschrauben entfallen) |
| **M2 UCS Modul-Schraube** | DIN 912 V4A M2 x 8 mm | Normteil / Amazon | 10 Stk. | Verschraubung OMM UCS Gehäuseschalen (4x pro Modul) sowie Zentraldom H1 der Under-Perch Spiegel-Pods (1x pro Pod) |
| **M2.5 Edelstahlmutter (Captive)** | DIN 934 M2.5 V4A | Normteil / Amazon | 18 Stk. | Formschlüssig eingelegt in Sechskanttaschen (4x PCBA 01 Slide-Tray, 4x PCBA 05 Front-Node, 2x PCBA 05B Hub, 4x Aktuator-Schlittenbrücke) |
| **M2.5 Platinenschraube** | DIN 912 V4A M2.5 x 6 mm | Normteil / Amazon | 12 Stk. | Befestigung der Platinen & Klemmen (4x PCBA 01, 4x PCBA 05, 2x PCBA 05B Handschuhfach-Hub, 2x OMM Helm-Klemmschelle) |
| **M4 Edelstahlmutter (AMPS & Radar)** | DIN 934 M4 V4A | Normteil / Amazon | 10 Stk. | 4x Zentralbox M4-Silentblöcke, 4x Front-Node Wanne (AMPS-Taschen), 2x Radar 2.0 Gehäuserückwand |
| **M4 Schraube (Radar-Cradle)** | DIN 912 V4A M4 x 12 mm | Normteil / Amazon | 2 Stk. | Verschraubung Adapterplatte radar_swivel_tilt_cradle an Radar 2.0 Gehäuse |
| **M4 Silentblöcke / Gummipuffer** | Typ A M4 Außen/Innen Ø 15 x 10 mm | Ganter / Normteil | 4 Stk. | Schwingungsentkoppelte 4-Punkt Zentralbox-Montage am Motorradrahmen (dämpft 10-100 Hz) |
| **M5 Klemmschraube (Hirth & Rohrschellen)** | DIN 912 V4A M5 x 25 mm | Normteil / Amazon | 3 Stk. | Horizontale Achse für Hirth-Formschlussgelenke & Rohrträger-Klemmschellen (Ø 12-22 mm) |
| **M5 Stopmutter / Edelstahlmutter** | DIN 985 / DIN 934 M5 V4A | Normteil / Amazon | 3 Stk. | Formschlüssig in Gelenkwangen und Rohrschellenkappen eingelassen |
| **N52 Entriegelungsschlüssel** | N52 Neodym-Block 20 x 10 x 5 mm (vernickelt) | Supermagnete / Web | 2 Stk. | Berührungsloser Magnetschlüssel zum diebstahlsicheren Auswurf der Kassetten am Pod |
| **Gore ePTFE Druckausgleichs-Ventil** | Ø 12 mm selbstklebendes ePTFE Membran-Patch IP68 | Gore / COTS | 2 Stk. | Druckausgleich & Kondenswasserschutz in der Deckeltasche der Zentralbox |
| **OMM Silikon-Profildichtung Ø 0.8 mm** | Silikon-Rundschnur Ø 0.8 mm Shore 40A | O-Ring-Shop / Web | 0.4 m | Ultra-elastische Gehäusedichtung für OMM UCS Gehäuse (ca. 22 cm pro Modul, IP67) |
| **Silikon-Dichtschnur Ø 1.5 mm** | Silikon-Rundschnur Ø 1.5 mm Shore 40A | O-Ring-Shop / Amazon | 1.4 m | Endlos-Dichtschnur für Gehäusenut der Zentralbox (40 cm) & Front-Node (30 cm) für IP67 |
| **1S LiPo Pouch-Akku 1000 mAh (OMM)** | 3.7V / 3.70Wh (Typ 603040 / 602840, 40x28x6.0 mm) mit PCM & 2-Pin JST-SH | EEMB / Web | 2 Stk. | Integrierter 1000-mAh-Akku für das universelle OMM Tri-Band UCS Modul (13-18 h Standalone-Betrieb am Helm, sitzt frei zwischen BAT1 und J_HELMET) |
| **1S LiPo Pouch-Akku 180-200 mAh (Keyfob)** | 3.7V / 0.74Wh (Typ 402030, 25x18x3.8 mm) mit PCM & JST-SH 2-Pin | EEMB / Web | 1 Stk. | Flacher LiPo-Pouch für Smart-Keyfob (100 % lötfrei mit JST-SH 2P Stecker) |
| **4-Pin IP67 Pod-Gehäusedurchführung (J_BUS Bulkhead)** | 4-Pin Automotive Magnetkupplung (VCC_BUS, GND, USB_D-, USB_D+) mit EPDM-Flanschdichtung | COTS Automotive / Web | 2 Stk. | Werkzeuglose 4-Pin IP67 Bus-Durchführung für Pod 1 & Pod 2 (30W USB-PD + USB 2.0 Daten) |
| **5V DC Miniatur-Hubmagnet (JF-0530B Kaltstart)** | JF-0530B / Ø 6.5 x 12 mm, Hub 2.0 mm, mit TPU-Dämpfungsspitze | Solenoid / Web | 4 Stk. | Mechatronische Kaltstart-Drücker auf Universal-Schlittenschiene zum Aufwecken von Sena/Cardo (2x pro Pod) |
| **5V RF Bi-Directional Booster / LNA** | 25 x 15 mm, +12 dB RX-LNA, NF < 2.5 dB, 5V DC via J_AUDIO_PWR | COTS Standard / Web | 1 Stk. | Festeinbau-Booster im Kassetten-Inlay für max. Reichweite im geschlossenen Pod |
| **Helmlautsprecher & ECM-Mikrofon Kit** | 40 mm 32 Ohm Hi-Fi Stereo-Lautsprecher + ECM Schwanenhalsmikrofon | COTS Audio / Web | 1 Set | Plug-and-Play Audio-Peripherie für OMM UCS Headset am Helm |
| **Polycarbonat Radom-Sichtfenster** | Laserzuschnitt Polycarbonat 1.6 mm (RF-transparent) | COTS / Plexiglas | 1 Stk. | Mikrowellen- & optisches Fenster für MR20 Radar & 24-LED Halo |
| **Pufferakku (LiPo USV 2.200 mAh)** | 1S 3.7V 2.200 mAh Flat-Pack (Typ 504068) Molex Micro-Fit | EEMB / Enerpower | 1 Stk. | Notstrom-Pufferung in der Zentralbox bei Zündungsaus & Motorstart |
| **Qi Induktions-Empfängerspule Ø 24 mm** | Ø 24 x 0.3 mm Flachspule mit Ferritfolie (0.3 mm) & JST-SH 2-Pin | Sunlord / Web | 1 Stk. | Ultra-flache Qi-Empfängerspule für Smart-Keyfob (100 % lötfrei angesteckt) |
| **Wheeltec MR20 77-GHz mmWave Radar** | 77-GHz FMCW Automotive Radar (150 m Reichweite) | Wheeltec / DE-Distributor | 1 Stk. | Automotive Millimeterwellen-Radar für Totwinkelerkennung & Kollisionswarnung |
| **OMM 2.4 GHz Stummelantenne** | 2.4 GHz Rubber-Duck (38 mm, SMA-Male, +2.5 dBi omni) | COTS Standard | 2 Stk. | Kompakte 38 mm 2.4 GHz Stummelantenne (SMA-Male) für SMA_24G am OMM Tri-Band UCS Modul (flatter- & pfeiffrei am Helm und im Pod) |
| **OMM 446 MHz Stummelantenne** | 446 MHz Helical-Stummelantenne (48 mm, SMA-Male, PMR/DMR) | COTS Standard | 2 Stk. | Kompakte 48 mm 446 MHz Helical-Stummelantenne (SMA-Male) für SMA_446 am OMM Tri-Band UCS Modul (PMR446 & DMR Tier I) |
| **Taoglas FXP524 V2X Flexantenne** | 5.9 GHz Flex-Patch (+3.5 dBi) mit U.FL Buchse (50 mm) | Taoglas / Mouser | 1 Stk. | Car-to-X / ITS-G5 Funk-Uplink für ESP32-C5 Sub-MCU auf PCBA 08 |
| **Taoglas FXP73 2.4 GHz FPC Flexantenne** | 2.4 GHz FPC Klebeantenne (+2.5 dBi) mit U.FL (50 mm) | Taoglas / Mouser | 3 Stk. | Interne 2.4/5 GHz FPC Klebeantenne im Gehäusedeckel der Zentralbox (PCBA 01) und des Front-Knotens (PCBA 05: 1× 2.4 GHz an U1 Onboard-U.FL + 1× 5 GHz an ANT1 U.FL für ESP32-C5) |
| **Taoglas FXP895 LoRa Flexantenne** | 868 MHz Flex-Dipol (+2.0 dBi) U.FL (100 mm) | Taoglas / Mouser | 1 Stk. | Weitbereichs-Kolonnenfunk für SX1262 LoRa in der Deckeltasche der Zentralbox |
| **4-Ader Automotive Pod-Zuleitung (PUR)** | 2x 0.5 mm² (Power) + 2x AWG24 Twisted-Pair (USB 2.0 D+/D-) auf 4-Pin JST-GH (J_BUS) | COTS Standard | 2 Stk. | 4-Draht Automotive-Zuleitung von Strang 2/3 zu Pod 1 & 2 (VCC_BUS, GND, USB_D+, USB_D-) |
| **COTS USB-C Smartphone-Kabel** | Standard USB-C auf USB-C Kabel (20-30 cm, gewinkelt/geflochten) | Amazon / COTS | 2 Stk. | Verbindung von Cockpit-Satellit zum Smartphone mit Zugentlastung |
| **JST-PH Pigtail Sortiments-Set** | 2-Pin, 3-Pin, 4-Pin JST-PH mit vormontierten Litzen | Amazon / COTS | 1 Set | CAN-Bus, Lenkertaster, Spiegel-LEDs, Qi-Lader & Actioncam |
| **J_ACT Aktuator-Kabelbaum** | Vorkonfektioniertes 8-Pin JST-SH Kabel (Top-Entry) auf 2x 2-Pin Litzenpaare für Kaltstart-Hubmagnete (AWG28 Silikon, 60 mm) | Adafruit / SparkFun | 2 Stk. | Verbindet PCBA 03 J_ACT mit den 2 Kaltstart-Hubmagneten auf der Universal-Schlittenschiene |
| **J_AUDIO_PWR Kabel Cardo Packtalk** | 8-Pin JST-SH (Top-Entry) auf 3.5mm Spk, Micro-2Pin Mic & 90° USB-C 5V (10 cm) | COTS Standard | 1 Stk. | Koppelt Cardo Air-Mount Halterung via vertikalem Top-Entry mit 5V Lade- & Audiostrom ohne Brummstörungen |
| **J_AUDIO_PWR Kabel OMM (mit Booster-Abzweig)** | 8-Pin JST-SH (Top-Entry) auf 90° USB-C (5 cm) + 2-Pin 5V Booster-Pigtail (Pin 1 PGND, Pin 2 VCC_5V) | COTS Standard | 1 Stk. | Verbindung PCBA 03 zu OMM USB-C Port (gerade von oben) & Stromabzweig für optionalen Booster |
| **J_AUDIO_PWR Kabel Sena SPIDER X** | 8-Pin JST-SH (Top-Entry) auf 3-fach Pigtail (Direct-DC, 2.5mm Mic, 3.5mm Spk, 8 cm) | COTS Standard | 1 Stk. | Direct-DC Speisung (3.85V) & Stereo-Audio mit Kelvin-Grounding direkt von oben gesteckt (null Pogo-Pins) |
| **KFZ-Sicherungshalter & 2A Sicherung** | Wasserdichter Halter + 2A Mini-Flachsicherung | Hella / MTA | 1 Stk. | Dauerplus-Absicherung an Batteriepol (Klemme 30) |
| **OMM Helm-Audio & PTT-Kabelbaum (J_HELMET)** | 6-Pin JST-SH 1.0mm auf 3.5mm Stereo-Klinke + 2-Pin Mic + PTT (0V DC, 12-15 cm) | COTS Standard | 1 Stk. | Brummfreier Kopfhörer- & Mikrofonkabelbaum für Helm-Innenseite (reine 0V DC Signale) |
| **RF Micro-Koaxial-Pigtail (U.FL zu SMA IP67)** | 50 mm low-loss RG-178 / 1.13mm mit IP67 EPDM O-Ring & V4A-Mutter | COTS Standard | 4 Stk. | Wasserdichte IP67 U.FL-auf-SMA-Bulkhead Durchführung für die Dual-SMA-Ports (SMA_24G & SMA_446) des OMM Tri-Band UCS Moduls (2x pro Modul) |
| **Radar 4-Ader Bus-Zuleitung (PUR)** | 4x 0.34 mm² (AWG22) mit 4-Pin JST-GH Stecker auf PCBA 08 J1 | COTS Standard | 1 Stk. | 4-Draht Anbindung für Heck-Radar PCBA 08 (12V_RADAR, GND, CAN/UART) an Strang 4 |
| **Sensor-Puck 8-Pin JST-GH Anschlusskabel** | 8-Pin JST-GH 1.25 mm (SM08B-GHS-TB) geschirmte Silikon-/PUR-Leitung, 25 cm | COTS Standard | 1 Stk. | Direkte 8-polige Verbindung vom Front-Node (J6) zum ausgelagerten Sensor-Puck PCBA 05D (3V3, GND, I2C_SDA, I2C_SCL, TIMEPULSE, GNSS_TXD, GNSS_RXD, GNSS_RESET_N) |
| **Spiegel-Pod 4-Pin JST-GH Zuleitung (PUR)** | 4-Pin JST-GH 1.25 mm (SM04B-GHS-TB) auf geschirmtes Ø 2.8 mm PUR-Rundkabel, 60 cm | COTS Standard | 2 Stk. | Verbindet den linken und rechten Under-Perch Spiegel-Pod (PCBA 05C J1) mit dem Front-Node (J_POD_L / J_POD_R: VCC_3V3, LED_CTRL, BTN_SIG, GND) |
| **Universal Pigtail Adapterset (JST-JWPF auf offene Enden)** | JST-JWPF 2-Pin & 3-Pin mit verzinnten Aderenden (AWG20) und 4x Posi-Tap Zerstörungsfrei-Klemmen | Posi-Products / COTS | 1 Set | Für Motorräder ohne vorkonfektionierte Stecker: Zerstörungsfreier Abgriff via Posi-Tap Klemmen |
| **Zentralbox USB-C Flashing Pigtail** | IDC 10-Pin auf wasserdichte Panel-Mount USB-C Buchse IP67 | COTS Standard | 1 Stk. | CarPlay / Flashing Port an der Flanke der Zentralbox |
| **Zwei-Kabel-Hauptkabelbaum (6-Pin Power/CAN & 16-Pin Backbone)** | Molex Micro-Lock Plus 6-Pin (J1) + Molex Picoflex 16-Pin (J6) mit 4x 4-Ader Satellitensträngen | COTS / Deutsch | 1 Stk. | Zentraler v10 Zwei-Kabel-Kabelbaum: J1 (Bordnetz & CAN) und J6 (4x 4-Ader Stern-Backbone zu Front-Node, Pod 1/2 & Radar) |

<!-- AUTOGEN_BOM_TABLE_END -->

---

## 13. Minimalistische Werkzeugliste (Das echte IKEA-Prinzip)

Da **weder Löten, noch Crimpen, noch thermisches Einschmelzen von Gewinden** erforderlich ist, schrumpft die Werkzeugliste auf ein absolutes Minimum zusammen, das jeder Motorradfahrer in seinem Standard-Bordwerkzeug besitzt:

| Werkzeug | Größe / Spezifikation | Zweck beim Zusammenbau |
| :--- | :--- | :--- |
| **Innensechskant-Schlüsselsatz**| **1,5 mm / 2,0 mm / 2,5 mm / 3,0 mm** | Verschrauben aller Gehäuse, Platinen und Klemmen |
| **Kreuzschlitz- / Torx-Schlüssel**| **TX10 / PH1** | Gehäusedeckel und Diebstahlsicherungsschraube |
| **Gabelschlüssel / Stecknuss** | **SW 7 mm / SW 8 mm** | Kontern der M4/M5 Muttern bei Schellenmontage |
| **Schere / Cuttermesser** | Standard | Ablängen der Silikon-Dichtschnur |
| **Silikonfett** | Liqui Moly / OKS 1110 (kleine Tube) | Leichtes Einölen der Gehäusedichtungen |

> [!TIP]
> **Es wird keine Lötstation, keine Heißluftpistole, keine Spezial-Crimpzange und kein Einschmelzwerkzeug benötigt.** Alle mechanischen und elektronischen Baugruppen werden ausschließlich gesteckt und geschraubt!

---

## 14. Kostenkalkulation, Bestelltaktik & Skaleneffekt (Solo vs. 2-3 Bikes)

> [!IMPORTANT]
> **Wichtiger Preishinweis zu OEM-Adaptern & Fremdgeräten:**
> Die hier kalkulierten Hardware-Kosten von **ca. 135 € bis 250 €** beziehen sich **ausschließlich auf das OpenMotorBridge-Gesamtsystem** (bestückte PCBAs, 3D-Druckteile, COTS-Kabelbäume, 2.200 mAh Pufferakku, Dichtungen, Normteile).
> Eventuell in die Gateway-Slots eingesetzte kommerzielle Fremd-Intercoms (wie z. B. **Sena SPIDER X Slim**, **Cardo Packtalk Edge**) oder Radargeräte (**Garmin Varia RTL515 / eRTL615**) sind **Zukaufteile des Benutzers** und nicht in den genannten Selbstbau-Kosten enthalten!

### 14.1 Szenario A: Der Solo-Builder (1 Gesamtsystem für 1 Motorrad)
Bestellt ein einzelner Anwender alle Platinen für sich allein:
* JLCPCB liefert 5 Platinen pro Design (davon 2 voll bestückt und 3 unbestückte Ersatzplatinen).
* **Kostenaufstellung Solo-Builder:**
  * JLCPCB PCBAs (PCBA 01, 03 [2x], 05 bestückt inkl. Versand & Zoll): ca. 135-160 €
  * 3D-Druck (MJF PA12 Dienstleister oder eigenes ASA-Filament): ca. 35-45 €
  * COTS-Kabel, 2.200 mAh LiPo, V4A Normteile & Dichtungen: ca. 35-45 €
  * **Gesamtkosten Solo-System: ca. 205 € bis 250 €**

### 14.2 Szenario B: Community- / Gruppenbestellung (2 bis 3 Motorräder)
Bestellen 2 bis 3 Motorradfahrer gemeinsam:
* Bei JLCPCB werden direkt **alle 5 Platinen voll bestückt** bestellt.
* Die fixen Rüstkosten verteilen sich nun auf 5 voll funktionsfähige Platinensätze.
* **Kostenaufstellung pro Motorrad (bei 3 Bikes):**
  * JLCPCB PCBAs (Anteil pro Bike): ca. 70-80 €
  * 3D-Druck (pro Bike): ca. 30-35 €
  * COTS-Kabel, 2.200 mAh LiPo, Normteile (Mengenrabatt): ca. 30 €
  * **Gesamtkosten pro Motorrad: nur noch ca. 130 € bis 145 €!**

### 14.3 Smart-Procurement-Guide & Taktik für COTS-Intercoms (Prime-Day-Fallen, Mechatronik & Generationenwechsel)

Wer für Bucht 1 oder Bucht 2 kommerzielle Fremd-Intercoms zukaufen möchte, sollte folgende markt- und ingenieurstechnische Grundsätze beachten:

1. **Marktdynamik & "Prime-Day-Fallen" bei COTS-Intercoms:**
   * **Sena Spider Serie (Spider ST1 / RT1 / Spider X):** Liegt regulär oft bei ca. 190–210 €. Zu großen Aktionstagen (wie dem Prime Day) wird der Preis von Händlern häufig künstlich auf 260–270 € angehoben, sodass trotz suggeriertem Rabatt faktisch ein empfindlicher Preisaufschlag anfällt.
   * **Cardo Packtalk Edge:** Wird vor Verkaufsaktionen gerne im UVP-Bereich künstlich verteuert, um pünktlich zur Aktion wieder exakt auf das vorherige reguläre Straßenniveau von ca. 260 € herabgesetzt zu werden.
   * **Empfehlung:** Historische Preistracker (z. B. Keepa, CamelCamelCamel) nutzen. Der günstigste Kaufzeitpunkt für Motorrad-Kommunikation liegt verlässlich in der Nebensaison (November bis Februar) oder über zertifizierte Warehouse-Rückläufer.
2. **Die "Helmwechsel-Falle" & Generationen-Obsoleszenz (Schuberth C4 $\rightarrow$ C5 $\rightarrow$ C6):**
   * **Der historische Fehlerteufel:** Beim Schuberth C4 mit integriertem Sena SC1 (reines Bluetooth) benötigten Fahrer für moderne Mesh-Gruppen zwingend einen externen Sena `+Mesh`-Adapter (Zusatzkosten ca. 130 €). Beim Umstieg auf den Schuberth C5 mit SC2 (Mesh 2.0 nativ) wurde der mühsam erworbene Adapter schlagartig überflüssig. Bei einem erneuten Generationswechsel (z. B. Sena 60-Serie mit Mesh 3.0 / Wave) wiederholt sich dieser teure Zwang zum Neukauf proprietärer 400–600 € teurer Helmeinheiten.
   * **Die OpenMotorBridge-Lösung:** Der teure Fahrer-Helm bleibt über Jahre hinweg unangetastet und wird rein per Standard-Bluetooth mit der Zentralbox gekoppelt. Dadurch entfällt der Kauf redundanter OEM-Intercoms vollständig. Ändert sich die Mesh-Generation der Fahrgruppe, wird am Motorrad lediglich das günstige Podsmodul ausgetauscht oder über OMM 2.4G / OMM 446 gefunkt.
   * **Upcycling-Option für ausgemusterte Helme (0 € Anschaffungskosten):** Wird ein Helm nach seiner 5- bis 7-jährigen Nutzungsdauer ersetzt oder die Marke gewechselt (z. B. Schuberth C5 mit SC2, Shoei Neotec 2/3 mit SRL-Mesh/SRL3 oder HJC mit Smart HJC 50B), muss das bisherige System nicht weggeworfen oder mit alterndem Akku billig verkauft werden: Es lässt sich mit einem universellen 3,75V-Battery-Eliminator direkt in Bucht 1 als vollwertiges Sena Mesh 3.0 Bike-Gateway recyclen (Details siehe [Kapitel 02, Abschnitt 3.2](02_intercom_matrix_profiles.md#32-praxis-leitfaden-universelles-oem-upcycling-fuer-helmwechsler-schuberth-sc2-shoei-srl-serie-hjc-smart-50b)).
3. **Mechatronik-Vorteil: Dedizierte Tasten vs. Jog-Dials ("Gift für die Mechatronik"):**
   * Runde Dreh-/Drück-Räder (Jog-Dials, wie bei Sena 50S, 20S, 30K oder dem neuen Sena 60S) besitzen undefiniertes mechanisches Spiel, weiche Druckpunkte ohne harten Anschlag und erfordern rotatorische Momentübertragung. Für mechatronische Aktuatoren (Linear-Solenoids oder Mikrotaster-Aufsätze zum automatisierten Power ON/OFF) sind Jog-Dials mechatronisches Gift.
   * **Verbindliche Kaufempfehlung:** Für Pods-Einsätze strikt Geräte mit **dedizierten, klar definierten Drucktasten** wählen:
     * Bei Sena: **Sena 60X** (statt 60S), **Sena Spider RT1** oder **Sena Spider X Slim** (flaches Tastenfeld mit knackigem Druckpunkt).
     * Bei Cardo: **Cardo Packtalk Edge / Neo** (ausgeprägte 3-Tasten-Ergonomie mit orthogonalem Betätigungsweg).

---

## 15. Bauteilverfügbarkeit, Lifecycle-Audit (EOL/NRND) & Second-Source Alternativen

### 15.1 Kritischer Befund: MEMS-Mikrofon (Knowles SPH0645LM4H-B ist EOL)
* **Status:** Das ursprünglich spezifizierte Knowles **SPH0645LM4H-B** wurde vom Hersteller offiziell abgekündigt (**Obsolete / End-of-Life**).
* **Empfohlener Nachfolger / Primärbauteil:** **Sipeed / Zilltek MSM261S4030H0R** (LCSC Part: **`C544577`**).
  * *Vorteile:* Vollständig Standard-I2S-konform (kein DMA-Workaround im ESP-IDF Treiber nötig), exzellente Großserien-Verfügbarkeit bei LCSC, pin- und footprint-kompatibel.

### 15.2 JLCPCB Extended-Parts & Second-Source Alternativen

| Baugruppe / Funktion | Primärbauteil | JLCPCB / LCSC Part | Status / Verfügbarkeit | Empfohlene Second-Source / Drop-In Alternative |
| :--- | :--- | :--- | :--- | :--- |
| **Zentralbox DCDC 12V Buck** | TI LM5164-Q1 | `C2843477` | Active (TI), oft JLCPCB Extended | **TI LMR36015** (60V 1.5A, `C2843480`) oder **XLSEMI XL7005A** (80V) |
| **Front-Node USB-Hub** | Microchip USB2514Bi | `C16251` | Active, Industrie (-40..+85°C) | **Terminus FE1.1s / FE8.1** (JLCPCB Basic Part, Cent-Artikel) |
| **CAN-FD Transceiver (3.3V)** | TI TCAN334GDCNR | `C842340` | Active (TI) | **TI TCAN332G / TCAN337G** oder **SITCORE SIT1051T/3** |
| **Audio-Übertrager (1500V)**| Bourns LM-NP-1001-B1L| `C114402` | Active, oft JLCPCB Extended | **Triad Magnetics SP-66** oder **Bourns SM-LP-5001** |
| **Stereo DSP Codec** | Everest Semi ES8388 | `C365736` | Active (Standard in ESP-ADF) | **Everest Semi ES8311** oder **TI TLV320AIC3104** |

---

## 16. Fertigungs- & Schutzlackierungs-Richtlinien (Conformal Coating IPC-CC-830B)

Um eine 100%ige Langzeitausfallsicherheit nach Automotive-Standard zu gewährleisten, werden alle 10 aktiven PCBAs im Serienbestellprozess schutzlackiert:

### 16.1 Lackspezifikation & Qualifikation
* **Standard:** Zertifiziert nach **IPC-CC-830B** und **MIL-I-46058C**.
* **Lacktyp:** **Modifizierter Acryllack (AR)**, z. B. *Peters ELPEGUARD SL 1307 FLZ* (schnell trocknend, fluoreszierend unter UV-Licht zur optischen Qualitätskontrolle).
* **Schichtdicke:** $30\,\mu\text{m}$ bis $60\,\mu\text{m}$ gleichmäßig auf Top- und Bottom-Layer.

### 16.2 Maskierungsvorgaben (Kapton-Tape Schutzmaske)
Folgende Bereiche dürfen **unter keinen Umständen** mit Schutzlack benetzt werden:
1. **Steckverbinder & Kontaktbuchsen:**
   * USB-C Buchsen (`J7` Front-Node, Service-Ports)
   * Automotive-Steckverbinder & Kontakte (Deutsch DTM-6 `J1` & 16-Pin Header `J_PERIPH` Zentralbox, `J_DC_IN` Pods-Schlitzbuchse, JST-JWPF 2-Pin Radar `J1`)
   * JST-SH / JST-PH / Qwiic Buchsenleisten (`J_COCKPIT`, `J_VEHICLE`, `J7` Front-Node, `J_ACT`/`J2` Pods, `J2` Radar-Sensor)
   * MicroSD Kartenleser-Slot (`J2` Zentralbox auf B.Cu)
2. **Akustische Sensoren & Ventile:**
   * **MEMS-Mikrofon (`MIC1` MSM261S4030H0R auf PCBA 05):** Schalleintrittsöffnung ($\varnothing 0{,}5\,\text{mm}$) muss zwingend mit Kapton versiegelt werden!
   * **Druckausgleichsmembran (Gore ePTFE Vent):** Darf nicht verkleben.
3. **HF-Antennen & Messpunkte:**
   * U.FL Koaxial-Buchsen (`ANT1`, `ANT2`)
   * Testpunkte für In-Circuit-Flash & Oszilloskop-Abgriffe
