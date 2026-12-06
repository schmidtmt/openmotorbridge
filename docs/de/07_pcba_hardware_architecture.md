# 07 - Hardware-Architektur & Platinen-Lineup (v10.0)

Dieses Dokument bildet die **zentrale, autoritative Hardware-Spezifikation aller aktiven Platinen-Baugruppen (`PCBA 01`, `03`, `05`, `05B`, `05C`, `05D`, `07`, `08`, `09`, `10`)** des OpenMotorBridge Gesamtsystems (v10.0 Standardized Node Architecture), einschließlich Lagenaufbau, Impedanzkontrolle, Net-Klassen, Funktionszonen und vollständigen Pinout-Tabellen.

> 📋 **Vollständige Pinout-, Sub-Chip- & Stecker-Referenztabellen (SSOT):** Alle maschinengenerierten MCU-Pinbelegungen, Sub-Chip-Matrizen und Steckverbinder-Tabellen aus `data/pcba_pinouts.json` sind übersichtlich in **[Anhang A – PCBA Pinouts](appendix/A_pcba_pinouts.md)** ausgelagert.

---

## 1. Systemübersicht des v10.0 Hardware-Lineups

OpenMotorBridge v10.0 ersetzt das frühere experimentelle UWB-Funkbackbone durch einen hochrobusten, geschirmten **4-Ader Automotive-Bus** (`VCC_BUS` 12V/PD, `USB_D-`, `USB_D+`, `GND`). Damit stehen an allen Knoten (Intercom-Pods und Front-Node) zeitgleich **massive Ladeleistung (bis zu 60W USB-PD)** und **hochgeschwindigkeits-stabile native USB 2.0 Datenverbindungen** zur Verfügung – vollkommen immun gegen Funkschatten durch nasses Gepäck, Regenkombis oder Aluminiumkoffer.

```
+----------------------------------------------------------------------------------------+
|                   DAS AKTIVE 9-PLATINEN-LINEUP DER OPENMOTORBRIDGE v10.0                     |
+-------+-------------------------------+---------------+---------+----------------------+
| Baugruppe | Name & Funktion           | Platinenmaße  | Lagen   | Kern-ICs / Bauteile  |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 01**| **Zentralbox Main Controller** | 85 x 55 mm    | 4 Lagen | ESP32-S31-WROOM-1U, USB2517I, |
|       | (Unter Sitzbank, Audio/USV/PD)| (77x47 mm M2.5)| (ENIG)  | 3x FSC-BT802 BT 5.1 (U9/13/14),|
|       | Dual-Power: 12V & USB-C Service|               |         | LM5164-Q1, LM66100 Ideal-Diode,|
|       | Vertikal-SMD (MicroLock Plus)   |              |         | Quad eFuse U12, SX1262 LoRa,  |
|       | Triple-FSC-BT802 Gleichteile   |               |         | BMI270 IMU, CAN-FD Transceiver |
|       |                                |               |         | ANT1 LoRa U.FL, Onboard Keramik|
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 03**| **Satelliten-Pod Interface**  | 42 x 48 mm    | 4 Lagen | ESP32-C6, ES8388,    |
|       | (Intercom-Pod 1 & 2 Bodenwanne) | (36x42 mm M2.5| (ENIG)  | 4-Draht Bus, SW3516  |
|       | In-Bag 30W USB-PD Ladebuchse  | 2-seitig SMT  |         | 30W PD, J_AUDIO_PWR  |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 05**| **Universal Front-Knoten**    | 82 x 50 mm    | 4 Lagen | ESP32-S31-WROOM-1U, ESP32-C5, |
|       | (Cockpit Riser Hub & Media)   | (4x M2.5)     | (ENIG)  | 5 GHz Wi-Fi 6, BT802,|
|       | 4-Draht Bus (Zero Tank-Heben!)|               |         | 60W Power, Knowles   |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 05B**| **Handschuhfach-Hub (Archiv)**| 50 x 20 mm    | 2 Lagen | *Historisch archiviert* (ersetzt|
|       | (4-Port Media & Power-Inject) | (2x M2.5)     | (ENIG)  | durch 30W Qi-Puck & USB-C;    |
|       | Harley Skyline OS Upstream    | 2-seitig SMT  |         | entfallen in v10.5+)          |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 05C**| **Symmetrischer Spiegel-Pod** | 18.25 x 14 mm | 2 Lagen | 2x Bernstein BSD LED, |
|       | (2x identisch für Links/Rechts| (M8/M10 Flansch)| (ENIG) | IP67 Taktiltaster (B),|
|       | 100% Software-Defined Gesten) | 2-seitig SMT  |         | TVS ESD, JST-GH 4P   |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 05D**| **Umwelt- & GNSS-Sensor-Puck**| 34 x 34 mm    | 4 Lagen | u-blox SAM-M10Q,     |
|       | (Schnappkorb für Front-Node)  | (Schnapprast) | (ENIG)  | TMP117, OPT3001,     |
|       | I2C/UART/1PPS Umwelt & GNSS   | 100% SMT      |         | JST-GH 8P In (SM08B) |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 07**| **2-in-1 LoRa Smart-Keyfob**  | 38 x 19 mm    | 4 Lagen | ESP32-C3FH4 RISC-V,   |
|       | (Silent Pager, N52 Key & Qi)  | (Tasche M2)   | (ENIG)  | SX1262 LoRa, BQ51050B |
|       | Öffnet Pod-Slide-in Deckel    |               |         | 9mm Piezo-Summer, Qi  |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 08**| **Radar 2.0 Sub-MCU & Wings** | 115 x 65 mm   | 2 Lagen | ESP32-C3/C5 Sub-MCU, |
|       | (Wheeltec 77GHz & V2X Patch)  | (Flügel M3)   | (ENIG)  | Wheeltec MR20 (AoP), |
|       | 12V & Bus Kabelanbindung      |               |         | 36x WS2812B, JST-GH  |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 09**| **OMM 2.4 GHz UCS Intercom**  | 60 x 30 mm    | 4 Lagen | ESP32-C6 + PICO-V3-02,|
|       | (ECE 22.06 Autonom & Pod)     | (UCS M2)      | (ENIG)  | Shared PCB (U3 DNP), |
|       | Nativ Digitales USB-Audio UAC |               |         | BQ24075, ES8388, 1Ah |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 10**| **OMM 446 MHz UCS Intercom**  | 60 x 30 mm    | 4 Lagen | NiceRF DMR818S (2W), |
|       | (DMR Tier I/II & PMR446 FM)   | (UCS M2)      | (ENIG)  | ESP32-C6, PICO-V3-02,|
|       | Dual-Mode PMR/DMR via USB-Audio| (UCS M2)     | (ENIG)  | BQ24075, ES8388, J3  |
+-------+-------------------------------+---------------+---------+----------------------+
```

### 1.1 Gliederung nach Systemkomponenten
1. **Kern-Baugruppen (Standard-Ausstattung jedes Bikes):**
   * **`PCBA 01` (Zentralbox Main Controller):** Zentrale Recheneinheit unter der Sitzbank für Energie-Management, USV, DSP-Mischung, Dual-Bluetooth-Headsets, LoRa-Schwarm und USB-Hub Koordination. Ausgestattet mit **Dual-Power Input** (12V Bordnetz via Molex Micro-Lock Plus `J1` / Gehäuseflansch Deutsch DTM-6 oder 5V USB-C Service-Port `J3` via TI LM66100 Ideal-Dioden-OR-ing für schreibtischbasiertes Flashen ohne 12V-Labornetzteil) und **vertikalen SMD-Steckverbindern (Pointing UP)** (Bordnetz `J1`, 4-Kanal Peripherie-Bus `J6` Micro-Lock Plus 16-Pin, USV-Akku `J5`, Reserve-USB `J7`, USB-C `J3`).
   * **`PCBA 03` (Satelliten-Pod Interface Board):** Universelle Schnittstellenplatine am Boden beider Intercom-Pods (Pod 1 & Pod 2). Bietet einen integrierten USB-C Schnellladeport (bis 30W/60W) direkt im Koffer und bindet Sena, Cardo oder OMM verlustfrei an den 4-Draht-Bus an.
   * **`PCBA 05` (Universal Front-Knoten):** Cockpit-Einheit am Riser mit ESP32-S31-WROOM-1U + ESP32-C5-WROOM-1U Dual-Chip (Dual-Core 320 MHz RISC-V mit nativem 480 Mbps HS USB PHY, gedrosseltem 2.4 GHz Navi-SoftAP [+2 dBm via Onboard-U.FL] und dediziertem 5 GHz Wi-Fi 6 Co-Prozessor via 4-Bit SDIO & Top-Side `ANT1` U.FL), SW3526 30W USB-PD, FSC-BT802 Navi/SkylineOS Audio-Gateway (`ANT3`) und integriertem Knowles SPH0645 MEMS-Mikrofon. Verbunden über den 4-Draht-Kabelbaum durch den Harley-Kabelkanal (**ZERO Tank-Demontage!**).
   * **`PCBA 05B` (Handschuhfach-Hub, Historisch archiviert):** Vormaliger 4-Port Media- & Power-Injection Hub; in v10.5+ ersetzt durch 30W Fast-Charging mit magnetischem Qi-Ladepuck & USB-C Buchse.
   * **`PCBA 05C` (Symmetrische Under-Perch Spiegel-Pods):** Zwei baugleiche Platinen unter den Spiegelschrauben (Links & Rechts) für bilaterale Totwinkelwarnung (BSD bernsteinfarbene LEDs) und softwaredefinierte Daumentaster (PTT, Voice Assistant, 1-Klick Hazard Pin Drop für Waze, Cam-Tags, SOS).
   * **`PCBA 05D` (Modularer Umwelt- & GNSS-Sensor-Puck):** Schnappbares $38 \times 38 \times 15\,\text{mm}$ Cockpit-Gehäuse ($17{,}2\,\text{mm}$ mit flacher 2,2-mm-Deckelplatte, $21{,}7\,\text{mm}$ gesamte Bauhülle inkl. Rastfüßen) für die $34 \times 34\,\text{mm}$ Platine mit u-blox SAM-M10Q Multi-GNSS Patch-Antenne, thermisch entkoppeltem TMP117 NIST-Temperatursensor und OPT3001 Umgebungslichtsensor.
2. **Empfohlene Erweiterungen & Peripherie:**
   * **`PCBA 07` (2-in-1 LoRa Smart-Keyfob & Silent Pager):** Tragbarer Schlüsselanhänger für 4,5 km Weitbereichs-Alarmierung, N52-Magnetschlüssel zum kontaktlosen Entriegeln des Pod-Slide-in Deckels und induktive Qi-Ladung.
   * **`PCBA 08` (Radar 2.0 Sub-MCU & Warnflügel):** Heckmodul mit 77-GHz-mmWave-Sensorik (AoP), autonomem Brems- und Kollisionsstrobe sowie 5.9 GHz V2X-Uplink, fest über 12V und UART angebunden.
   * **`PCBA 09` / `PCBA 10` (OMM UCS Intercom-Module):** Autarke ECE 22.06 Module für den Helm oder als Plug-in Audio-Engines im Intercom-Pod mit dediziertem ES8388 Audio-Codec / I2S-Audio und USB-DFU/CDC-Telemetrie.
3. **Ersatzlos entfallene Baugruppen (Architektur-Bereinigung v10.0):**
   * **`PCBA 02` (Frühere Pod-Basisplatine):** Vollständig entfallen. Das Pod-Gehäuse ist ein Monocoque mit Slide-in Deckel und Dry-Flap; `PCBA 03` ruht direkt auf Dämpfern am Gehäuseboden.
   * **`PCBA 04` (Heck-Pod 3):** Vollständig gestrichen; LoRa sitzt auf `PCBA 01`, GNSS auf `PCBA 05D`.
   * **`PCBA 06` (MagSafe Frame Dock Platine):** Ersetzt durch handelsübliche 4-Pin IP67 Magnet-Abrissschnittstellen (COTS).
   * **Qorvo DW3110 UWB Transceiver:** Auf allen Platinen ersatzlos gestrichen zugunsten des robusten 4-Draht Automotive-Backbones mit nativer USB 2.0 Datenübertragung und WebUSB.

---

## 2. Fertigungsstandard & JLCPCB 4-Lagen Stackup (JLC04161H-7628)

Für alle 4-Lagen-Platinen (`PCBA 01`, `PCBA 03`, `PCBA 05`, `PCBA 05D` und `PCBA 10`) wird der identische, streng impedanzkontrollierte Lagenaufbau verwendet:

```
+-------------------------------------------------------------+
| Layer 1 (F.Cu - Top): High-Speed Signale, USB-Diff, Bauteile|  (35 µm / 1 oz Cu)
+-------------------------------------------------------------+
| -- Prepreg 7628 (Dielektrikum, Er = 4.4, Dicke 0.2 mm) --   |
+-------------------------------------------------------------+
| Layer 2 (In1.Cu): Durchgängige Massefläche (GND_PWR / AGND) |  (17.5 µm Standard)
+-------------------------------------------------------------+
| -- FR4 Core (Isolationskern, Dicke 1.0 mm) --------------   |
+-------------------------------------------------------------+
| Layer 3 (In2.Cu): Power-Planes (VCC_3V3, VCC_5V, VBUS)      |  (17.5 µm Standard)
+-------------------------------------------------------------+
| -- Prepreg 7628 (Dielektrikum, Er = 4.4, Dicke 0.2 mm) --   |
+-------------------------------------------------------------+
| Layer 4 (B.Cu - Bottom): Sekundär-Routing, Masse-Shield     |  (35 µm / 1 oz Cu)
+-------------------------------------------------------------+
```

### 2.1 Standardisierte Net-Klassen & Leiterbahn-Geometrien
* **`Default`:** Leiterbahnbreite $0{,}20\,\text{mm}$, Mindestabstand $0{,}20\,\text{mm}$ (Logiksignale, GPIOs).
* **`Power_5V_12V`:** Leiterbahnbreite $0{,}60\,\text{mm}$ (Stromtragfähigkeit bis $2{,}2\,\text{A}$ bei $\Delta T < 10\,^\circ\text{C}$).
* **`RF_50R`:** Leiterbahnbreite $0{,}35\,\text{mm}$, Koplanarabstand $0{,}20\,\text{mm}$ zur Massefläche (50 Ohm Wellenwiderstand für 868 MHz LoRa und 5.9 GHz V2X).
* **`USB_90R_DIFF`:** Leiterbahnbreite $0{,}20\,\text{mm}$, differentieller Leiterbahnabstand $0{,}15\,\text{mm}$ ($90\,\Omega \pm 10\,\%$ Differenzimpedanz für USB 2.0 High-Speed 480 Mbps).
* **`Audio_Sensitive`:** Leiterbahnbreite $0{,}25\,\text{mm}$, Abstand $0{,}30\,\text{mm}$ (abgeschirmt durch flankierende GND-Leiterbahnen).

---

## 3. PCBA 01: Zentralbox Main Controller (`openmotorbridge_central_box`)

![PCBA 01 Zentralbox Main Controller Top 3D](../images/pcba/pcba01_central_box_3d.png)
*Abbildung 7.1a: KiCad 3D-Render der Zentralbox-Hauptplatine Top (PCBA 01, 85 x 55 mm, 4 Lagen) mit ESP32-S31-WROOM-1U, Microchip USB2517I 7-Port Hub, 3x Feasycom FSC-BT802 BT 5.1 Audio-Modulen (U9, U13, U14), LM5164-Q1 100V Buck, BQ24075 USV-Lader U4, Quad-eFuse U12, SX1262 LoRa 868/869 MHz und vertikal nach oben ragenden SMD-Steckverbindern (J1, J6, J5, J7, J3).*

![PCBA 01 Zentralbox Main Controller Bottom 3D](../images/pcba/pcba01_central_box_bottom_3d.png)
*Abbildung 7.1b: KiCad 3D-Render der Zentralbox-Hauptplatine Bottom mit DM3D MicroSD-Push-Pull-Slot (4-Bit SDIO), TI LM66100 Ideal-Dioden-OR-ing Schaltung für Dual-Power (12V Bordnetz vs. USB-C Service), BMI270 6-Achs-IMU und TCAN334G CAN-FD Transceiver.*

![PCBA 01 Zentralbox Layout Übersicht](../images/pcba/pcba01_layout_v10.svg)
*Abbildung 7.1c: Vektorbasiertes Bestückungs- und Routing-Layout der PCBA 01 (v10.0 Dual-Rail Monocoque Slide-In Standard).*

### 3.1 Technische Platinen-Kenndaten & Top/Bottom-Aufteilung
* **Abmessungen:** $85{,}0 \times 55{,}0\,\text{mm}$ (Außenkontur mit 4x M2.5 Montagebohrungen, $77{,}0 \times 47{,}0\,\text{mm}$ Lochabstand, kompatibel zum Dual-Rail Slide-In Trägerrahmen).
* **Lagenaufbau:** 4 Lagen FR-4 High-TG150 ($1{,}6\,\text{mm}$ Gesamtdicke, $35\,\mu\text{m}$ Cu auf L1/L4, $17{,}5\,\mu\text{m}$ auf L2/L3, ENIG-Goldfinish, Lagenaufbau nach JLCPCB JLC04161H-7628).
* **Dual-Power Input Schaltung:**
  * **12V Bordnetz (Hauptversorgung):** Molex Micro-Lock Plus 1.25mm 6-Pin Vertikal-Header `J1` (interne Silikon-Kabelpeitsche zum Gehäuse-Flansch Deutsch DTM-6), eingangsseitig gegen Verpolung und Transienten geschützt und über Automotive-eFuse abgesichert.
  * **USB-C Service & Flash-Port (`J3`):** 16-Pin USB-C Buchse mit Texas Instruments `LM66100` Ideal-Diode (`D3`) für verlustarmes Ideal-Dioden-OR-ing (Bordnetz vs. USB-VBUS). Ermöglicht den autarken Werkbank-Betrieb, Firmware-Updates via WebUSB/DFU und Sensortests direkt am Schreibtisch über jedes Standard-USB-C-Netzteil (5V) ohne Labornetzteil.
* **Kompakte Vertikal-Steckverbinder (Pointing UP):**
  * Sämtliche internen Anschlüsse sind als ultrakompakte, vertikal nach oben weisende SMT-Stecker ausgeführt. Dadurch werden Biegeschleifen an den Platinenkanten vollständig vermieden und die Kabelpeitschen laufen parallel nach oben in den Kabelkanal des Monocoque-Gehäuses ab.
* **Bestückung Top-Layer (F.Cu):**
  * **Hauptcontroller (`U2`):** Espressif `ESP32-S31-WROOM-1U` (Dual-Core 32-Bit RISC-V @ 320 MHz mit 128-Bit SIMD AI Engine für On-Device Audio-Signalverarbeitung und Sprachfilterung, integriertem BLE 5.x Stack, 16 MB Flash, 8 MB Octal-PSRAM, externe U.FL Buchse) für Systemsteuerung, FreeRTOS DSP-Pipeline, zentralen geometrischen BLE-Master (Lenkertaster, OEM-Adapter, Action-Cam, Keyfob, TPMS) und CAN-FD Management.
  * **Industrial USB 2.0 Hub Controller (`U8`):** Microchip `USB2517I-JZX` (QFN-64, $-40\,^\circ\text{C}\dots+85\,^\circ\text{C}$ Automotive-Grade) 7-Port High-Speed 480 Mbps Hub mit 24.000 MHz Quarz `Y2`. Bindet alle Peripherieknoten (Front, Pod 1, Pod 2, Radar, ESP32 und Service-Port) transparent und synchron an.
  * **Dedizierte Bluetooth 5.1 Audio-Transceiver (`U9`, `U13`, `U14`):** **3× Feasycom `FSC-BT802`** (Qualcomm CSR8670, Bluetooth 5.1 Dual-Mode Audio-Module, 100% Gleichteile) für Smartphone-Link (`U9`, A2DP Sink, HFP 1.8 Low-Latency Voice-Rückkanal, AVRCP 1.6), Fahrer-Helm (`U13`, aptX LL / AAC / SBC, HFP 1.8 Mic-Uplink) und Sozius-Helm (`U14`, A2DP aptX/SBC Zweitstream, HFP 1.8 Mic-Uplink). Die Auslagerung auf drei separate `FSC-BT802` Module garantiert drei vollständig unabhängige, parallele Hi-Fi Streams über rein digitales I2S (ohne analogen Audio-Codec auf `PCBA 01`).
  * **Automotive Power Stage (`U1`):** Texas Instruments `LM5164-Q1` synchroner 100V-Buck-Converter (erzeugt `VCC_5V` aus dem 12V–72V Bordnetz).
  * **LiPo-Lade- & Power-Path-PMIC (`U4`):** Texas Instruments `BQ24075RGTR` (VQFN-16 3x3mm) mit Dynamic Power Path Management (DPPM). Lädt den internen 2.200-mAh-Flach-LiPo (`J5`) automatisch aus `VCC_5V` (LM5164-Q1 oder USB-C `J3`) mit 1,0 A (`R16`), überwacht die Akkutemperatur per NTC (`J5` Pin 3) und puffert Startspannungseinbrüche beim Anlassen des Motors (Cold Crank bis 6,5V) sowie Zündungsabschaltungen unterbrechungsfrei in $< 10\,\mu\text{s}$ auf der Systemspannung `VCC_SYS` (speist den 3.3V Ultra-Low-Noise LDO `U11` `TPS7A0533`).
  * **System-LDO (`U11`):** Texas Instruments `TPS7A0533` Ultra-Low-Noise LDO (speist `VCC_3V3` unterbrechungsfrei aus `VCC_SYS` für ESP32-S31, SX1262 LoRa und Sensorik).
  * **Quad Automotive Smart Switch (`U12`):** HTSSOP-28 4-Kanal-Lastschalter (`TPS4H160-Q1`, `IN1..IN4 = GPIO 53/35/40/42`) zur getrennten Absicherung, Strommessung und thermischen Abschaltung der 4 Peripheriestränge (Front, Pod 1, Pod 2, Radar).
  * **Weitbereichsfunk (`U10`):** Semtech `SX1262` LoRa Transceiver (868/869 MHz; `+14 dBm` auf CH1–3 gem. ETSI `h1.4`, `+22 dBm` auf CH4 `869.525 MHz` gem. ETSI `h1.6`) mit U.FL Buchse `ANT1` zur FXP895 Antenne in der Gehäusedeckeltasche.
  * **Bluetooth Triple-Layout & Antennen-Entkopplung:** Die 3 `FSC-BT802` Transceiver `U9`, `U13` und `U14` nutzen eigene Keramik-Chipantennen. Alle drei Module sind hardwareseitig vollständig HF-entkoppelt.
  * **Status-Anzeige & Bedienelemente:** WS2812B RGB Smart-LED `D1` (an der Südkante rechts neben USB-C `J3`), Pairing-Hardwaretaster `SW1` sowie Vertikalstecker `J1` (Bordnetz 6P), `J6` (Peripherie 16P), `J5` (USV-Akku 4P), `J7` (Reserve USB 4P anstelle von J4) und `J3` (USB-C 16P).
* **Bestückung Bottom-Layer (B.Cu):**
  * **MicroSD-Kartenslot (`J2`):** Hirose `DM3D-SF` Push-Pull MicroSD-Kartenhalter (4-Bit High-Speed SDIO: `CLK=55, CMD=59, DAT0..3=58/50/51/52`), bündig an der Stirnkante platziert für werkzeugfreien Service-Zugang.
  * **6-Achs-IMU (`U5`):** Bosch `BMI270` Ultra-Low-Power IMU (I2C) für Wake-on-Motion Diebstahlüberwachung, Schräglagenmessung und Sturzerkennung.
  * **CAN-FD Transceiver (`U6`):** Texas Instruments `TCAN334G` 5 Mbps CAN-FD Transceiver (SOIC-8).
  * **Ideal-Diode Schaltung (`D3`):** Texas Instruments `LM66100` (SOT-23-6) für rückspeisefreien Dual-Power Betrieb.
  * **Analog-LDO (`U11`):** Texas Instruments `TPS7A0533` 3.3V Ultra-Low-Noise LDO für System-Rails. *(Hinweis: Ein analoger ES8388 Codec ist auf PCBA 01 ersatzlos entfallen — reiner Digital-Audio-Hub).*

---

### 3.2 Platinen-Steckverbinder & Exakte Pinbelegung

> 📋 **PCBA 01 Steckverbinder-Pinouts:** Siehe [Anhang A – PCBA 01](appendix/A_pcba_pinouts.md#pcba-01) *(auto-generiert aus `data/pcba_pinouts.json`)*.

*Hinweis zur Status-LED:* Die Status-Anzeige erfolgt über die onboard platzierte **WS2812B RGB-LED (`D1`)** direkt neben USB-C `J3` (mit $\varnothing 3{,}2\,\text{mm}$ PMMA-Lightpipe in der Frontwand); der frühere externe Header `J4` ist entfallen.
+---------------------------------------------------------------------------------------------------------------+
| KARTENSLOT J2: HIROSE DM3D-SF PUSH-PULL MICROSD-HALTER (4-BIT SDIO)                                           |
+-----+----------------+--------------------------+---------------------+---------------------------------------+
| Pin | Signalname     | Signalart / Pegel        | Verbunden mit       | Funktion & Spezifikation              |
+-----+----------------+--------------------------+---------------------+---------------------------------------+
|  1  | SD_DAT2        | Digital I/O (3.3V SDIO)  | ESP32-S31 (Pin 34)  | SDIO Datenleitung 2 (Pull-Up 10k)     |
|  2  | SD_DAT3        | Digital I/O (3.3V SDIO)  | ESP32-S31 (Pin 38)  | SDIO Datenleitung 3 / Card Select     |
|  3  | SD_CMD         | Digital I/O (3.3V SDIO)  | ESP32-S31 (Pin 36)  | SDIO Command / Response Leitung       |
|  4  | VCC_3V3        | Power In (+3.3V DC)      | 3.3V LDO Rail       | MicroSD Betriebsspannung (100nF+10µF) |
|  5  | SD_CLK         | Digital Out (Clock)      | ESP32-S31 (Pin 35)  | SDIO Bus-Takt (bis 40 MHz)            |
|  6  | GND_PWR        | Masse (0V)               | GND_PWR Masseplane  | Versorgungsmasse                      |
|  7  | SD_DAT0        | Digital I/O (3.3V SDIO)  | ESP32-S31 (Pin 37)  | SDIO Datenleitung 0                   |
|  8  | SD_DAT1        | Digital I/O (3.3V SDIO)  | ESP32-S31 (Pin 33)  | SDIO Datenleitung 1                   |
|  9  | SD_CD          | Digital In (Active Low)  | ESP32-S31 (Pin 39)  | Card Detect Schalter (Karte gesteckt) |
| SH  | GND_PWR        | Gehäuseschirmung         | GND_PWR Masseplane  | 3x Schirm- und Halte-Lötpads (SH1-SH3)|
+-----+----------------+--------------------------+---------------------+---------------------------------------+
```

---

### 3.3 Sub-Chips & Peripherie-Bausteine (USB2517I, 3x FSC-BT802, SX1262, TCAN334G)

> 📋 **PCBA 01 Sub-Chip-Tabellen:** Siehe [Anhang A – PCBA 01](appendix/A_pcba_pinouts.md#pcba-01) *(auto-generiert aus `data/pcba_pinouts.json`)*.

### 3.4 Microchip USB2517I-JZX 7-Port Hub Architektur (`U8`)

Der industrielle 7-Port Hub-Controller bildet das digitale Nervenzentrum der Zentralbox. Er verbindet den Service-Port transparent mit allen Subknoten:

---

### 3.4 Feasycom FSC-BT802 Bluetooth 5.1 Triple-Transceiver (`U9`, `U13`, `U14`)

Die auf der Zentralbox platzierten **3× Feasycom `FSC-BT802`** (Qualcomm CSR8670) Bluetooth 5.1 Audio-Module sind 100% identische Gleichteile. Sie trennen die Funkkanäle physikalisch vollständig und liefern Audio rein digital über I2S:
* **`U9` (Smartphone-Link):** A2DP Sink (aptX/AAC/SBC), HFP 1.8 Low-Latency Voice-Rückkanal (< 20 ms Latenz) für Telefonate & Siri/Google Assistant sowie AVRCP 1.6 Lenkersteuerung.
* **`U13` (Fahrer-Helm):** A2DP Source (aptX LL / AAC / SBC) und HFP 1.8 Helmmikrofon-Uplink.
* **`U14` (Sozius-Helm):** A2DP Source (aptX/SBC Zweitstream) und HFP 1.8 Helmmikrofon-Uplink.

---

### 3.5 Quad Automotive Smart High-Side Switch (`U12`)

Der integrierte 4-Kanal High-Side Smart Switch (TI TPS4H160-Q1 im HTSSOP-28 Gehäuse) schützt die 12V-Peripheriezweige vor Kabelkurzschlüssen, Verpolung und Überlastung. Die Steuereingänge IN1–IN4 (Pins 3–6) sind an `VCC_3V3` hardware-aktiviert (autonome Bestromung sobald die 3,3V-Schiene steht; Kaltstarts und gestaffelte Freigabe der Peripherie erfolgen auf Protokoll-/Knotenebene):

---

### 3.6 ESP32-S31-WROOM-1U (`U2`) Vollständige Pinout-Matrix

> 📋 **PCBA 01 MCU-Pinout-Matrix:** Siehe [Anhang A – PCBA 01](appendix/A_pcba_pinouts.md#pcba-01) *(auto-generiert aus `data/pcba_pinouts.json`)*.

---

### 3.7 Systemweite Funk-Architektur, Frequenztrennung & Geometrischer BLE-Master

In OpenMotorBridge v10.0 ist die drahtlose Kommunikation strikt nach **HF-Physik, geometrischem Schwerpunkt und Frequenztrennung** strukturiert:

```
+---------------------------------------------------------------------------------------------------------------+
|                            GEOMETRISCHE FUNK-TOPOLOGIE DES MOTORRADS (v10.0)                                  |
+---------------------------------------------------------------------------------------------------------------+
|                                    [ LENKER / COCKPIT: FRONT NODE ]                                           |
|                                       • 5 GHz / 6 GHz Wi-Fi (C5 / E22)                                        |
|                                       • Wireless Android Auto / Apple CarPlay (10 cm)                         |
|                                       • High-Speed Dashcam Video-Sync & PWA Webserver                         |
|                                       • Befreit von BLE (keine Kanalüberlastung!)                             |
|                                                       ▲                                                       |
|                                                       │  Kabel 2 Strang 1: USB 2.0 High-Speed                 |
|                                                       │  (480 Mbps) + 12V 60W (MicroLock+ 16P)                |
|                                                       ▼                                                       |
|     [ POD 1 LINKS: 50 cm ]             [ ZENTRALBOX: GEOMETRISCHER SCHWERPUNKT ]        [ POD 2 RECHTS: 50 cm ]|
|  • OEM-Adapter (Sena Mesh)           • ESP32-S31 BLE-Master: Johanson Keramik (ANT3) • OEM-Adapter (Cardo Edge)|
|  • In-Bag Ladeelektronik             • Bündelt BLE: Taster, Cams, Keyfob, TPMS       • In-Bag Ladeelektronik  |
|                                      • 3x Feasycom FSC-BT802 (BT 5.1): Phone, Rider, Pillion Audio              |
|                                      • SX1262 LoRa: 868/869 MHz Schwarm & SOS (U.FL ANT1)                     |
|                                      • S31 Wi-Fi: IM NORMALBETRIEB AUS (Null Störung)                         |
|                                                       ▲                                                       |
|                                                       │  Kabel 2 Strang 4: USB 2.0 High-Speed                 |
|                                                       │  (480 Mbps) + 12V 1.5A (MicroLock+ 16P)                |
|                                                       ▼                                                       |
|                                           [ HECK: RADAR NODE ]                                                |
|                                       • ESP32-C5 Sub-MCU mit 5.9 GHz V2X (RX-only)                            |
|                                       • Wheeltec MR20 Radar & 36-LED Halo                                     |
|                                       • 100% kabelgebundene Datenübertragung                                  |
+---------------------------------------------------------------------------------------------------------------+
```

1. **Zentralbox (PCBA 01) als geometrischer BLE-Master & Triple-Antennen-Topologie:**
   * **Symmetrische Abstände:** Die Zentralbox sitzt mittig auf der Batteriebrücke unter der Sitzbank und hat zu beiden Intercom-Pods links und rechts exakt denselben kurzen Abstand von nur ca. $50\,\text{cm}$, zum Lenker ca. $90\,\text{cm}$ und zum Fahrer ca. $30\,\text{cm}$.
   * **Strikte HF-Trennung durch Triple-Antennen:**
     - **`ANT1` (U.FL, Taoglas FXP895, 868/869 MHz):** Externe Monocoque-Gehäusedeckelantenne für den `SX1262` LoRa Transceiver (Diebstahl-Sentry, Langzeit-Standzeit & Notfall-Schwarmrettung).
     - **`ANT2` (2.4 GHz Keramik):** Onboard-Keramikantennen für die Feasycom `FSC-BT802` Triple-Transceiver. Völlig getrennt vom Fahrzeug-BLE, um Audio-Aussetzer bei aptX durch Pod- oder Cam-Scans auszuschließen.
     - **`ANT3` (SMD-Keramikchip, Johanson 2450AT18D0100, $3.2 \times 1.6\,\text{mm}$):** On-board am linken Platinenrand bei $(X = 117.8\,\text{mm}, Y = 88.25\,\text{mm})$ mit $180^\circ$-Drehung (HF-Speisung nach innen) und $>65\,\text{mm}$ Abstand zu `ANT1`/`ANT2`. Dient dem `ESP32-S31` BLE 5.x Controller für verlustfreie 360°-Nahfeldsteuerung ohne störende Pigtail-Verkabelung.
   * **Zentrale Event-Verarbeitung:** Sämtliche Steuer- und Sensordaten (OEM-Adapter PTT-Status in beiden Intercom-Pods, BMW WonderWheel / Lenkertaster, Action-Cam Trigger, Smart Keyfob und Reifendruck TPMS) laufen direkt per BLE im `ESP32-S31` ein. Dadurch entfällt jede Bus-Latenz über USB.
   * **Wi-Fi-Deaktivierung im Normalbetrieb:** Das interne 2,4-GHz-WLAN des `ESP32-S31` bleibt im Fahrbetrieb deaktiviert, um jegliche HF-Interferenzen mit den direkt benachbarten Feasycom `FSC-BT802` (Helm- & Phone-Audio) auszuschließen.
2. **Front Node (PCBA 05 v10) als Cockpit-WLAN & Infotainment-Spezialist:**
   * **Strikte Frequenztrennung (5 GHz):** Der Front-Knoten betreibt den Internet-/Hotspot-Uplink über den `ESP32-C5-WROOM-1U` exklusiv im 5-GHz-Band (Wi-Fi 6). Da dieses Band physikalisch weit vom 2,4-GHz-Band der Zentralbox entfernt ist, arbeiten Helm-Bluetooth und Cockpit-WLAN völlig störungsfrei parallel.
   * **Line-of-Sight zum Smartphone:** Kurze Distanz zum Smartphone für schnellen Touren- und Telemetriedownload sowie direkte Werksnavi-Spracheinkopplung via FSC-BT802.
   * **Kein BLE-Overhead:** Der Front Node benötigt keinen eigenen BLE-Master-Stack.
3. **Radar Node (PCBA 08 v10) mit 5.9 GHz C-ITS / V2X (ESP32-C5):**
   * Der `ESP32-C5` nutzt seinen Transceiver im 802.11p OCB Promiscuous-Modus (ETSI ITS-G5 auf 5,9 GHz, Kanäle 176/180) zum Empfang unverschlüsselter Car-to-X Broadcasts (Architektur analog zu *OpenTrafficMap* / *CITS-to-go*):
     - **SPATEM / SPaT & GLOSA:** Ampelphasen-Countdown (Restrot / Restgrün) und Geschwindigkeitsempfehlung für die „Grüne Welle“ im Cockpit / HUD.
     - **CAM & DENM:** Frühwarnung vor herannahenden Einsatzfahrzeugen (Blaulicht-Vorrang), ÖPNV, vorausliegenden Stauenden, Pannenstellen und Gefahren.
   * Sämtliche Daten (Radartargets des Wheeltec MR20, C-ITS Telemetrie und Trigger für den 36-LED-Halo) werden zu 100 % kabelgebunden und störungsfrei über das geschirmte Micro-Lock-Plus-USB-Kabel (Kabel 2 Strang 4, USB 2.0 @ 480 Mbps) mit der Zentralbox synchronisiert.

---

---

## 4. Intercom-Pod Gehäusedesign & Entfall von PCBA 02

In OpenMotorBridge v10.0 ist das Kassetten-Schachtsystem vollständig abgelöst:
1. **Monolithisches Pod-Gehäuse mit Slide-in Deckel:** Das Gehäuse verbleibt fest im Koffer. Der Slide-in Deckel verriegelt selbsttätig und öffnet kontaktlos über den N52-Magneten im Smart-Keyfob (`PCBA 07`).
2. **Zwischendeckel (Dry-Flap):** Eine schützende EPDM-Blende schirmt die unten liegende Platine `PCBA 03` hermetisch gegen Tropfwasser beim Kofferöffnen ab.
3. **4-Draht-Backbone & Magnet-Abrissschnittstelle:** Die Zuleitung führt über ein 4-adriges geschirmtes Kabel (12V Bordnetz, GND, USB 2.0 D+/D-) und trennt sich an der Koffer-Teilungskante zerstörungsfrei über eine 4-Pin IP67 Magnetkupplung.

---

## 5. PCBA 03: Satelliten-Pod Interface Board (`openmotorbridge_pod_interface`)

![PCBA 03 Satelliten-Pod Platine Top 3D](../images/pcba/pcba03_pod_cartridge_3d.png)
*Abbildung 7.3a: KiCad 3D-Render der Satelliten-Pod Platine (PCBA 03, 42 x 48 mm) mit ESP32-C6 Host MCU, SW3516 30W USB-PD Ladecontroller, ES8388 Audio-Codec, getrenntem Stirnseiten-Bus & USB-C Abgang sowie rückwärtigen Intercom- und Mechatronik-Headern.*

### 5.1 Technische Platinen-Kenndaten & Architektur
* **Abmessungen:** $42{,}0 \times 48{,}0\,\text{mm}$ (4x M2.5 Befestigungsbohrungen auf $36{,}0 \times 42{,}0\,\text{mm}$ mit Schwingungsdämpfern direkt am Boden der Intercom-Pod Wanne).
  * **Länge in X ($42{,}0\,\text{mm}$):** Strikt nach vorne begrenzt (nur der Raumgewinn durch den Entfall der Kassetten-Frontblende). Der gesamte Raum hinter der Platine bleibt zu 100 % für die OEM-Cradles (Cardo Air-Mount, Sena SPIDER-Schale, OMM) und die 15–85 mm Aktuatorschiene reserviert.
  * **Breite in Y ($48{,}0\,\text{mm}$):** Nutzt die lichte Weite der Pod-Wanne ($63\,\text{mm}$) und der Aktuatorschiene ($54\,\text{mm}$) voll aus. Verdoppelt die Platinenfläche ($2016\,\text{mm}^2$ statt bisher $875\,\text{mm}^2$), schafft massive durchgehende GND-Planes und entzerrt das 4-Lagen-Routing.
* **Lagenaufbau:** 4 Lagen FR-4 High-TG150 ($1{,}6\,\text{mm}$ Dicke, L2 durchgehende GND-Plane, L3 Power-Plane, ENIG-Goldfinish).
* **Entfallene Altlasten (Flächenbereinigung):**
  * **DW3110 UWB Subsystem:** IC `U2`, 38.4 MHz Quarz `Y1`, U.FL Buchse `ANT_UWB` und HF-Keepouts ersatzlos gestrichen.
  * **4-Pin SWD Header (`J_PROG`):** Entfällt vollständig, da der ESP32-C6 über integrierte USB-Serial/JTAG Peripherie verfügt (Flashen & DFU direkt über USB).
  * **Blade-Slot Kontakte (`J_DC_IN` / `PAD1`, `PAD2`):** Die alten 10mm Kassetten-Messerkontakte entfallen.
* **4-Pin Bus-Eingang (`J_BUS` / 4-Pin JST-GH 1.25mm SMD):**
  * Sitzt an der **linken Stirnkante unten** (exakt an der Position des früheren Blade-Slots).
  * Direkter, geradliniger Leitungsweg (< 15 mm) zur Kofferwandtülle ohne Biegeschleifen.
  * Führt die 4 Adern des Strangs von der Zentralbox: `VCC_BUS` (+12V...+20V Bordnetz/PD, abgesichert 30W), `GND`, `USB_D+`, `USB_D-`.
* **Integrierte 30W USB-PD Ladezone & Gehäusebuchsen-Abgang (`J_USB_OUT` / 4-Pin JST-GH 1.25mm SMD):**
  * **Controller:** Ismartware `SW3516` oder Injoinic `IP6538` (QFN-32, $5 \times 5\,\text{mm}$) synchroner Step-Down Konverter mit integriertem USB-PD 3.0 / PPS / QC4+ Protokollcontroller und $7 \times 7\,\text{mm}$ geschirmter Speicherinduktivität ($10\,\mu\text{H}$).
  * **Header `J_USB_OUT`:** Sitzt an der **linken Stirnkante oben**.
* **Stirnseitige interne Anschlüsse & Gehäuse-Buchsenanordnung:**
  * **Anordnung an der kurzen Gehäusestirnwand (Port A & Port B):** Beide Buchsen sitzen horizontal exakt mittig ($Y = 35{,}0\,\text{mm}$) und sind vertikal übereinander gestapelt:
    * **Port A (Bus-Buchse):** Oberhalb der Mitte bei $Z = 26{,}5\,\text{mm}$ (mit M8-Schutzkragen bzw. dichter Kabelverschraubung zur Zentralbox).
    * **Port B (USB-C Ladedose):** Unterhalb der Mitte bei $Z = 11{,}5\,\text{mm}$ (mit $7\,\text{mm}$ tief eingelassener Steckertasche für bündige wasserdichte TPU-Schutzkappe).
  * **Interne Silikon-Kabelpeitschen:** Die Verbindung von der Platine zu den Gehäusebuchsen erfolgt über kurze, hochflexible Silikonkabel von den stirnseitigen Headern `J_BUS` bzw. `J_USB_OUT`. Sämtliche Einsteck-, Rüttel- und Hebelkräfte werden zu 100 % vom stabilen PA12-Monocoque abgefangen – die Platine bleibt völlig zug- und schwingungsfrei!
  * **100 % Symmetriegarantie (Links = Rechts):** Da beide Intercom-Pods an der Stirnseite identisch orientiert sind, bleibt die USB-C Ladedose an beiden Fahrzeugseiten ergonomisch gleich zugänglich.
* **Rückwärtige Schnittstellen (Geräteseite, nach rechts in die Gerätekammer):**
  * **`J_AUDIO_PWR` (8-Pin JST-SH 1.0mm, oben rechts):** Direkte Verbindung zur OEM-Kabelpeitsche des Intercoms (Sena, Cardo, OMM, Midland).
  * **`J_ACT` (8-Pin JST-SH 1.0mm, unten rechts):** Direkte Verbindung zu bis zu 4 Aktuatorkanälen (Hubmagnete / Servos auf der universellen Aktuatorschiene `012_universal_actuator_slide_bracket.scad`).
  * **Vorteil:** Durch den räumlichen Abstand zwischen Audio (oben) und Aktorik (unten) streuen Schaltimpulse der Magnete nicht in die analogen Audioleitungen ein. Beide Kabelstränge laufen parallel nach hinten ab – null Kabelkreuzungen über der Platine!
* **Kommunikations-, Leistungs- & Audio-ICs:**
  * `U1`: Espressif `ESP32-C6-MINI-1U` RISC-V MCU zur Ladeüberwachung, Codec-Steuerung, Aktorik und USB-Audio-Brücke.
  * `U_PD`: Ismartware `SW3516` (QFN-32, $5 \times 5\,\text{mm}$) synchroner 30W USB-PD 3.0 / PPS / QC4+ Step-Down Wandler mit $7 \times 7\,\text{mm}$ geschirmter Speicherinduktivität `L_PD` ($10\,\mu\text{H}$) und 1210er Festpolymer-Filterkondensatoren.
  * `U3`: Everest Semi `ES8388` 24-Bit / 48 kHz Low-Noise Audio-Codec.
  * `U4`: TI `TS5A23157` (MSOP-10) 2-Kanal SPDT Analog/USB-Schalter zur automatischen Umschaltung zwischen analogem Headset-Audio und digitalem OMM-USB-Host via Pin 6 (`OMM_DETECT`).
  * `U7`: WCH `CH554E` (MSOP-10) USB 2.0 Full-Speed Host Controller, angebunden über eine 3.0 Mbps UART-Brücke an den ESP32-C6 (GPIO 20 / GPIO 21).
  * `C8`: 100 nF 0603 Stützkondensator für die 3.3V-Versorgung von U7.
  * `R9`: 100 kΩ 0603 Pull-Up-Widerstand an `OMM_DETECT` (3.3V im Leerlauf).
  * `Q1..Q4`: 4x N-Kanal Power-MOSFETs (`AO3400A`, 30V/4A) mit 4x Freilaufdioden (`1N4148WS`, D1..D4) für 4 unabhängige Schaltkanäle.
  * `F1`: 1812 SMD Polyfuse (PPTC) zur Absicherung der 5V Aktorik- und Peripherieversorgung (`VCC_5V_PROT`).

### 5.2 Externe Steckverbinder & Schnittstellen (J_BUS, J_USB_OUT, J_ACT, J_AUDIO_PWR)

> 📋 **PCBA 03 Steckverbinder-Pinouts:** Siehe [Anhang A – PCBA 03](appendix/A_pcba_pinouts.md#pcba-03) *(auto-generiert aus `data/pcba_pinouts.json`)*.

### 5.3 Sub-Chips & Peripherie-Bausteine (CH554E, TS5A23157, ES8388)

> 📋 **PCBA 03 Sub-Chip-Tabellen:** Siehe [Anhang A – PCBA 03](appendix/A_pcba_pinouts.md#pcba-03) *(auto-generiert aus `data/pcba_pinouts.json`)*.

### 5.4 ESP32-C6-MINI-1U (`U1`) Vollständige Pinout-Matrix

> 📋 **PCBA 03 MCU-Pinout-Matrix:** Siehe [Anhang A – PCBA 03](appendix/A_pcba_pinouts.md#pcba-03) *(auto-generiert aus `data/pcba_pinouts.json`)*.

### 5.5 Funktionsweise der Hardware- und Protokoll-Umschaltung (`J4` / `U4` / `U7`)

1. **Umschalter-Logik (`U4`, TS5A23157):**
   - Das Signal `OMM_DETECT` steuert die beiden Steuereingänge `1IN` und `2IN` des SPDT-Schalters `U4`.
   - **Leerlauf / Analog-Headset:** Solange kein OMM-Modul angeschlossen ist (oder ein passives Adapterkabel für Sena/Cardo ohne Pin-6-GND-Brücke genutzt wird), zieht der onboard 100 kΩ Pull-Up-Widerstand `R9` das Netz `OMM_DETECT` auf logisch HIGH ($3{,}3\,\text{V}$). Dadurch verbindet `U4` die Pins `POD_IO_DP_L` und `POD_IO_DM_R` mit den analogen Line-In Eingängen `AUDIO_IN_L` und `AUDIO_IN_R` des Audio-Codecs ES8388 (`U3`).
   - **OMM-Modul gesteckt:** Im Verbindungskabel zum OpenMotorMesh-Modul (bzw. auf der OMM-Platine PCBA 09 / PCBA 10) ist Pin 6 direkt mit GND gebrückt. Sobald der Stecker kontaktiert, wird `OMM_DETECT` auf 0 V (LOW) gezogen. `U4` schaltet verzögerungsfrei auf die USB-Datenleitungen `OMM_USB_DP` und `OMM_USB_DM` des CH554E-Controllers um.

2. **USB-Host-Architektur mit CH554E (`U7`):**
   - **Das Architektur-Problem:** Der ESP32-C6 (`U1`) auf PCBA 03 arbeitet als nativer USB 2.0 Full-Speed Client am Backbone-Bus zur Zentralbox (`PCBA 01`). Da der ESP32-C6 nur eine einzige USB-Schnittstelle besitzt und diese als Device belegt ist, kann er nicht zeitgleich als USB-Host für das OMM-Modul agieren.
   - **Die Lösung via CH554E:** Der kompakte 8-Bit RISC-USB-Mikrocontroller WCH `CH554E` (MSOP-10) agiert als autonomer, dedizierter **USB 2.0 Full-Speed Host** für das OMM-Modul. Das OMM-Modul (PCBA 09 / PCBA 10) bleibt damit ein stromsparender Standard-USB-Client (Device) und muss keinen Host-Modus betreiben.
   - **Inter-Chip-Kommunikation mit 3.0 Mbps & komprimierten Codecs:** Der CH554E ist über eine vollduplex **3.0 Mbps UART-Verbindung** (`CH554_UART_TX` / `CH554_UART_RX` an ESP32-C6 GPIO 20 / GPIO 21, Teiler $F_{sys}/8$ am CH554E) angebunden. Da im System **kein unkomprimiertes PCM** übertragen wird, sondern strikt komprimierte Audioströme (**Opus HD 24k** für Mesh-Sprache und Stereo-Musiksharing sowie **DMR AMBE+2 / Codec2 / Opus Voice 6–8 kbps** für den 446-MHz-Funk), summiert sich die Netto-Datenrate aller aktiven Kanäle auf lediglich **$\approx 180\,\text{kbps}$** ($\approx 23\,\text{kB/s}$). Bei $3{,}0\,\text{Mbps}$ Netto-Kapazität ($\approx 300\,\text{kB/s}$) beträgt die Busauslastung gerade einmal **$7{,}5\,\%$** – mit über $90\,\%$ Puffer für Jitter, Latenz-Bursts und Bus-DFU!
   - **Die 5 bidirektionalen Audioströme im System:**
     1. **Stream 1 (Upstream): Voice-Mesh** (2.4 GHz Mesh-Intercom von Fahrern im Konvoi via Opus 24k Wideband, $\sim 24\,\text{kbps}$).
     2. **Stream 2 (Upstream): Voice-Funk** (446 MHz PMR/DMR von Funkteilnehmern via AMBE+2 / Codec2 / Opus Voice, $1{,}2\dots 6\,\text{kbps}$).
     3. **Stream 3 (Upstream): Audio-Mesh** (Stereo-Musiksharing von einem Gruppenmitglied via Opus Stereo, $48\dots 64\,\text{kbps}$).
     4. **Stream 4 (Downlink): Voice-Mic-TX** (Fahrer-Helmmikrofon nach DSP-Entstörung zur Aussendung an Mesh und PMR/DMR via Opus 24k, $\sim 24\,\text{kbps}$).
     5. **Stream 5 (Downlink): Audio-Master-Mix** (Lokale Navigation vom Front-Node / Smartphone-Navigation, Radar-Gefahrenton und Systemansagen via Opus Stereo, $48\dots 64\,\text{kbps}$).
     - *Hinweis zum theoretischen 6. Stream:* Ein gleichzeitiges Abspielen zweier unterschiedlicher Musikquellen (z. B. lokales Spotify vom Smartphone und zeitgleiches Musiksharing eines Gruppenpartners aus dem Mesh ins selbe Gehör) ist akustisch widersinnig. Die Audio-Matrix schaltet bei Medien exklusiv (lokale Musik ODER Mesh-Music-Sharing), weshalb zu jedem Zeitpunkt maximal **5 reale Ströme** übertragen werden.
   - **Kanaltrennung bis zur Zentralbox:** Funk-Sprache, Mesh-Sprache und geteilte Musik werden im OMM-Modul nicht zu einem flachen Mono-Mix verschmolzen, sondern als getrennte Sub-Streams im Frameformat belassen. Der ESP32-S31 DSP in der Zentralbox kann so autonomes Ducking (-18 dB Musik bei Spracherkennung), getrennte Lautstärken und 3D-Spatial-Panning (z. B. Funkstimme links, Mesh zentriert) verlustfrei berechnen.
   - **Keine zusätzlichen Leitungen erforderlich:** Da die 5V-Versorgung (`VCC_5V_PROT`) an Pin 2 ohnehin für das Laden des Headsets vorhanden ist, fungiert sie beim OMM-Modul direkt als USB-VBUS. Es werden exakt nur 2 Datenleitungen (D+ und D-) geschaltet, wodurch die kompakte 8-Pin Belegung von `J4` vollständig gewahrt bleibt.

---

## 6. PCBA 04: Heck-Pod 3 (Ersatzlos entfallen)

Die Heckplatine `PCBA 04` und das zugehörige Heckgehäuse Pod 3 sind vollständig gestrichen:
* Der Semtech SX1262 LoRa-Transceiver arbeitet direkt auf der Zentralbox (`PCBA 01`).
* Das u-blox SAM-M10Q GNSS-Modul arbeitet im modularen Sensor-Puck des Front-Knotens (`PCBA 05`).

---

## 7. PCBA 05: Universal Front-Knoten (`openmotorbridge_front_node`)

![PCBA 05 Universal Front-Knoten Top 3D](../images/pcba/pcba05_front_node_3d.png)
*Abbildung 7.5a: KiCad 3D-Render des Universal Front-Knotens Top (PCBA 05, 82 x 50 mm) mit ESP32-S31-WROOM-1U Host MCU (native 480 Mbps USB HS PHY, 2.4 GHz SoftAP über Onboard-U.FL), Top-Side U.FL `ANT1` für den unterseitigen ESP32-C5-WROOM-1U-N8R8T2 5 GHz Wi-Fi 6 Co-Prozessor (4-Bit SDIO / ESP-Hosted), Feasycom FSC-BT802 CSR8670 Navi/SkylineOS Audio Bridge (`ANT3`), modularer Sensor-Puck Schnittstelle, Knowles SPH0645 MEMS Akustiksensor, 60W Power Engine (SW3526 QFN-24 30W USB-PD, TPS54302 5V Buck, TPS1H100 Aux Switch, SMBJ36CA TVS) und modularen JST Automotive-Verbindern.*

### 7.1 Technische Platinen-Kenndaten & v10 Dual-Chip Architektur (ESP32-S31 + ESP32-C5)
* **Abmessungen:** $82{,}0 \times 50{,}0\,\text{mm}$ mit 4x M2.5 Montagebohrungen ($75{,}0 \times 43{,}0\,\text{mm}$ Lochabstand, Gehäuseaußenmaß $98 \times 68 \times 25\,\text{mm}$ im geschlossenen IP68-Monocoque-Gehäuse am Lenker-Riser).
* **Lagenaufbau:** 4 Lagen FR-4 High-TG150 ($1{,}6\,\text{mm}$, ENIG-Goldfinish, impedanzkontrolliert 50 $\Omega$ Single-Ended / 90 $\Omega$ Differential USB & SDIO).
* **Host Microcontroller (`U1`, ESP32-S31-WROOM-1U):**
  * Dual-Core RISC-V Prozessor mit bis zu 320 MHz, AI-SIMD-Pipeline und nativem High-Speed USB 2.0 PHY (480 Mbps).
  * **2.4 GHz Bord-WLAN SoftAP für Cockpit-Navis:** Das interne 2,4-GHz-Funkteil des `ESP32-S31-WROOM-1U` nutzt die **Onboard-U.FL-Buchse** des Moduls und spannt ein dediziertes, stark gedrosseltes Bord-WLAN (`OMB-Vehicle-2.4G`, $+2\,\text{dBm}$) für Cockpit-Navigationsgeräte (BMW Navigator V/VI, Garmin Zūmo) auf. Datenverkehr wird per NAPT/IP-Forwarding über den 4-Bit SDIO Bus an den 5 GHz Wi-Fi 6 Companion `ESP32-C5-WROOM-1U` (Smartphone-Hotspot) geroutet. Keine HF-Interferenz mit dem Bluetooth-Band.
  * Native 480 Mbps USB-Verbindung direkt über Stecker `J1` (4-Draht Automotive-Backbone zur Zentralbox `PCBA 01`) für zentrales Bus-DFU, Telemetrie und GPX-Cloud-Sync.
* **Wireless Companion Radio (`U9`, ESP32-C5-WROOM-1U-N8R8T2 auf `B.Cu`):**
  * Dedizierter **5 GHz Wi-Fi 6 (802.11ax, 1T1R)** Transceiver (~60 Mbit/s realer Nettodurchsatz) im 32-Pin SMD-Modul ($18{,}0 \times 21{,}2 \times 3{,}3\,\text{mm}$) auf der Platinenunterseite (`B.Cu`).
  * **Top-Side U.FL Antennenanschluss (`ANT1`):** Die `-T2`-Variante führt das 5-GHz-HF-Signal über Modul-Pin 31 (`ANT2` / `WIFI_5G_RF_ANT`) via impedanzkontrollierter Durchkontaktierung an die Hirose U.FL-Buchse `ANT1` an der Nordkante der Platinenoberseite (`F.Cu`), sodass das Antennen-Pigtail sauber zum Deckel geführt werden kann.
  * Hochgeschwindigkeits-Anbindung an den Host-MCU `ESP32-S31` über einen 4-Bit SDIO Bus (`ESP-Hosted`: `SDIO_CLK`, `SDIO_CMD`, `SDIO_D0..D3`, `C5_IRQ`, `C5_EN` mit R4/C29 RC-Delay).
  * **Strikte 5 GHz Frequenztrennung:** Smartphone-Hotspot-Uplink und Cloud-Telemetrie laufen exklusiv im 5-GHz-Band. Dadurch keinerlei Interferenz mit den 3× `FSC-BT802` / S31 Bluetooth-Links der Zentralbox.
* **Infotainment Audio Bridge (`U2`, Feasycom FSC-BT802 / CSR8670):**
  * Dediziertes Bluetooth 5.1 Dual-Mode Audio-Subsystem zur verzögerungsfreien drahtlosen Koppelung an die Motorrad-Headunit / das Cockpit-Navi (Harley-Davidson SkylineOS / Boom! Box GTS / Garmin).
  * Digitale I2S-Audioverbindung (`BT_I2S_BCLK`, `BT_I2S_WS`, `BT_I2S_DOUT`, `BT_I2S_DIN`) direkt zum Host-MCU `ESP32-S31` (`U1`) für bidirektionales Streaming (Nav-Ansagen, Musik, Mikrofon).
  * AT-Command UART-Steuerkanal (`BT_UART_TX`, `BT_UART_RX`) an GPIO 43/44 des `ESP32-S31` zur automatischen Profilumschaltung und Statusüberwachung.
  * Keramik-Chipantenne (`ANT3`, Johanson `2450AT18A100` über `BT_RF_ANT`) für kompakte, kabelsparende Cockpit-Nahfeldkopplung.
* **Automotive-Backbone Anbindung (`J1`, Strang 1):** Geschirmtes 4-Ader-Kabel von der Zentralbox (12V-20V Bordnetz, GND, USB 2.0 D+/D-), verlegt durch den Harley-Kabelkanal unter der Tankkonsole (**ZERO Tank-Demontage!**).
* **60W USB-PD Power-Engine (Power-Master):**
  * Low-Dropout Verpolschutz (`Q3`, AO3401A P-Kanal MOSFET mit R19/R20 100k Gate-Widerständen) & 36V TVS-Schutzdiode (`D4`, SMBJ36CA): Ersetzt verlustbehaftete Schottky-Dioden und minimiert den Eingangsabfall auf < 5 mV ($R_{\text{DS(on)}} \le 25\,\text{m}\Omega$). Stellt im 5V-USB-Werkstattbetrieb (Zentraler USB-C Service-Port J3 an PCBA 01) sicher, dass die vollen ~4,95 V bis 5,00 V verlustfrei am TPS54302 anliegen und das Gesamtsystem stabil weit über der UVLO-Abschaltschwelle (typ. 4,30 V, max. 4,50 V) bootet.
  * TPS54302 Synchronous Buck Converter (`U3`): Erzeugt stabile +5V (bis 3A) für Peripherie, Pods und WS2812B.
  * SW3526 QFN-24 Fast-Charge Buck Controller (`U5` auf `B.Cu`, inkl. `C27` 100nF BST, `C28` 1uF VDRV, `R21` 13k PSET): Bis 30W USB-PD (PPS, QC4+, AFC, FCP) für Smartphone-Schnellladen über `J4`.
  * TLV75533P Low-Noise LDO (`U7`): Liefert saubere +3.3V Systemspannung für ESP32-S31, ESP32-C5 und Sensoren.
  * TPS1H100 Smart High-Side Switch (`Q2`): Schaltbarer 12V High-Side Ausgang (`J_AUX_LIGHT`) für LED-Zusatzscheinwerfer oder Heizgriff-Steuerung.
* **Modularer Sensor-Puck ("Körbchen") Schnittstelle (`J_SENSOR_EXT` / `J6` / 8-Pin JST-GH):**
  * Führt Versorgungsspannung (`3V3`, `GND`), I2C-Bus (`SCL`, `SDA`) sowie dedizierte GNSS-Hardwareleitungen (`TIMEPULSE` 1PPS, `GNSS_TXD`, `GNSS_RXD`, `GNSS_RESET_N`) zum schnappbaren Sensor-Puck ([`sensor_puck_environmental.scad`](../../hardware/cad/scad/04_front_node/parts/sensor_puck_environmental.scad)).
  * Beherbergt u-blox SAM-M10Q Multi-GNSS, TI TMP117 Präzisionsthermometer und OPT3001 Umgebungslichtsensor (Knowles I2S MEMS sitzt direkt geschützt auf der Unterseite von PCBA 05).
  * Am Motorrad direkt oben auf den Front-Node gerastet; im Auto/Van per 1,5m Verlängerungskabel absetzbar an der Windschutzscheibe.
* **Peripherie-Ausgänge & Gehäuse-Ports (100% modulare JST-GH SMD-Buchsen horizontal):**
  * **Südflanke / Cockpit-Wand (zum Lenker / Fahrer, Y = 116,50 mm in KiCad / Y = 0 mm im Gehäuse, 3x Oval-Durchbrüche $11{,}0 \times 5{,}5\,\text{mm}$):**
    * **`CKPT 1` (Rechts auf Gehäuse, Gehäuse-Mitte $X = 33{,}50\,\text{mm}$):**
      * `J3` (JST-GH 4P, $X_{\text{rel}} = 19{,}73\,\text{mm}$, Gehäuse $X = 27{,}73\,\text{mm}$): Rechter Spiegel-Pod ([`PCBA 05C`](#73-pcba-05c-symmetrischer-under-perch-spiegel-pod)) (BSD Amber LED + Taster).
      * `J11` (JST-GH 4P, $X_{\text{rel}} = 31{,}24\,\text{mm}$, Gehäuse $X = 39{,}24\,\text{mm}$): Rechtes Cockpit Speaker Corner Pod Display (I2C Bus + 3.3V + GND).
    * **`SENSOR` (Mitte auf Gehäuse, Gehäuse-Mitte $X = 53{,}25\,\text{mm}$):**
      * `J6` (JST-GH 8P, $X_{\text{rel}} = 45{,}25\,\text{mm}$, Gehäuse $X = 53{,}25\,\text{mm}$): Umwelt- & GNSS-Sensor-Puck ([`PCBA 05D`](#74-pcba-05d-modularer-umwelt--gnss-sensor-puck)) nach oben in den Schnappkorb.
    * **`CKPT 2` (Links auf Gehäuse, Gehäuse-Mitte $X = 73{,}00\,\text{mm}$):**
      * `J9` (JST-GH 4P, $X_{\text{rel}} = 59{,}26\,\text{mm}$, Gehäuse $X = 67{,}26\,\text{mm}$): Linkes Cockpit Speaker Corner Pod Display (I2C Bus + 3.3V + GND).
      * `J2` (JST-GH 4P, $X_{\text{rel}} = 70{,}77\,\text{mm}$, Gehäuse $X = 78{,}77\,\text{mm}$): Linker Spiegel-Pod ([`PCBA 05C`](#73-pcba-05c-symmetrischer-under-perch-spiegel-pod)) (BSD Amber LED + Taster).
    * **Software-Defined Cockpit Ports:** Die Zuordnung von `CKPT 1` und `CKPT 2` zur linken bzw. rechten Lenkerseite ist in der Firmware **100 % frei konfigurierbar** (1-Klick Swap in WebUI oder automatischer Setup-Wizard *"Bitte linken Spiegeltaster drücken"*). Dadurch **entfällt jegliches Überkreuzen von Kabeln am Riser**.
  * **Nordflanke / Fahrzeug- & Zubehör-Wand (nach vorne / unten, Y = 73,35 mm in KiCad / Y = 68 mm im Gehäuse):**
    * **`MAIN` (Gehäuse-Mitte $X = 34{,}30\,\text{mm}$, Oval-Port $11{,}0 \times 5{,}5\,\text{mm}$):**
      * `J1` (JST-GH 4P, $X_{\text{rel}} = 19{,}73\,\text{mm}$, Gehäuse $X = 27{,}73\,\text{mm}$): 4-Ader Automotive-Backbone (12V Bordnetz, GND, USB 2.0 D+/D- zur Zentralbox).
      * `J4` (JST-GH 6P, $X_{\text{rel}} = 32{,}85\,\text{mm}$, Gehäuse $X = 40{,}85\,\text{mm}$): Universal Cockpit- & Handschuhfach-Schnellladeleitung (30W USB-PD via SW3526, CC1/CC2, 5V Hilfsspannung).
    * **`AUX 12V` (Gehäuse-Mitte $X = 63{,}35\,\text{mm}$, Mini-Port $6{,}5 \times 4{,}5\,\text{mm}$):**
      * `J7` (JST-GH 2P, $X_{\text{rel}} = 55{,}35\,\text{mm}$, Gehäuse $X = 63{,}35\,\text{mm}$): Geschalteter 12V High-Side Ausgang (bis 2.5 A / 30 W, `TPS1H100`) für Zusatzscheinwerfer oder Heizgriffe.
    * **`NAV 12V` (Gehäuse-Mitte $X = 71{,}48\,\text{mm}$, Mini-Port $6{,}5 \times 4{,}5\,\text{mm}$):**
      * `J10` (JST-GH 2P, $X_{\text{rel}} = 63{,}48\,\text{mm}$, Gehäuse $X = 71{,}48\,\text{mm}$): Dauerhafte 12V / 15W Cockpit-Speisung für Garmin Zūmo XT2 / Tread / Chigee AIO-5 / Carpuride.
    * **`CAM 5V` (Gehäuse-Mitte $X = 79{,}60\,\text{mm}$, Mini-Port $6{,}5 \times 4{,}5\,\text{mm}$):**
      * `J8` (JST-GH 2P, $X_{\text{rel}} = 71{,}60\,\text{mm}$, Gehäuse $X = 79{,}60\,\text{mm}$): Entstörte 5V / 10W Speisung für GoPro / Insta360 Action-Cam am Lenker.

---

### 7.1.1 Port-Matrix & Einsatz-Szenarien

| Gehäuse-Port | PCB-Header | Spezifikation / Signal | Beschriftung | Szenario A: Touring (Skyline OS / GTS & Handschuhfach) | Szenario B: Universal (RKS, GS/GSA, Low Rider ST, Naked) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Cockpit Rechts** | `J3` | JST-GH 4P (5V, BSD LED, Taster, GND) | `CKPT 1` | **Aktiv:** Rechter Spiegel-Pod ([`PCBA 05C`](#73-pcba-05c-symmetrischer-under-perch-spiegel-pod)) | **Aktiv:** Rechter Spiegel-Pod ([`PCBA 05C`](#73-pcba-05c-symmetrischer-under-perch-spiegel-pod)) |
| **Cockpit Rechts** | `J11` | JST-GH 4P (3.3V, GND, I2C SCL/SDA) | `CKPT 1` | **Aktiv:** Speaker Corner Display Rechts | **Blindstopfen** (keine Verkleidungs-Lautsprecher) |
| **Cockpit Mitte** | `J6` | JST-GH 8P (3.3V, GND, I2C, 1PPS, UART, RST)| `SENSOR` | **Aktiv:** Sensor-Puck ([`PCBA 05D`](#74-pcba-05d-modularer-umwelt--gnss-sensor-puck)) oben gerastet | **Aktiv:** Sensor-Puck ([`PCBA 05D`](#74-pcba-05d-modularer-umwelt--gnss-sensor-puck)) oben gerastet |
| **Cockpit Links** | `J9` | JST-GH 4P (3.3V, GND, I2C SCL/SDA) | `CKPT 2` | **Aktiv:** Speaker Corner Display Links | **Blindstopfen** (keine Verkleidungs-Lautsprecher) |
| **Cockpit Links** | `J2` | JST-GH 4P (5V, BSD LED, Taster, GND) | `CKPT 2` | **Aktiv:** Linker Spiegel-Pod ([`PCBA 05C`](#73-pcba-05c-symmetrischer-under-perch-spiegel-pod)) | **Aktiv:** Linker Spiegel-Pod ([`PCBA 05C`](#73-pcba-05c-symmetrischer-under-perch-spiegel-pod)) |
| **Fahrzeug West** | `J1` | JST-GH 4P (12V-20V, GND, USB HS D+/D-)| `MAIN` | **IMMER Aktiv:** 4-Draht Lifeline von Zentralbox [`PCBA 01`](#1-pcba-01-zentralbox-main-controller) | **IMMER Aktiv:** 4-Draht Lifeline von Zentralbox [`PCBA 01`](#1-pcba-01-zentralbox-main-controller) |
| **Fahrzeug West** | `J4` | JST-GH 6P (30W PD, CC1/CC2, 5V Aux)| `MAIN` | **Aktiv:** Schnellladeleitung zu Handschuhfach-Qi-Puck / USB-C | **Aktiv:** Schnellladeleitung zu Lenker QuadLock Wireless Head / USB-C |
| **Fahrzeug Mitte** | `J5` | JST-GH 4P (5V gated, USB DN2 D+/D-) | `DONGLE` | **Blindstopfen** | **NUR aktiv** bei Nachrüst-Display; sonst **Blindstopfen** |
| **Fahrzeug Ost 1** | `J7` | JST-GH 2P (12V switched, max 2.5A) | `AUX 12V`| **Optional:** Zusatzscheinwerfer oder **Mini-Blindstopfen** | **Optional:** Zusatzscheinwerfer oder **Mini-Blindstopfen** |
| **Fahrzeug Ost 2** | `J10` | JST-GH 2P (12V dauerhaft, max 1.5A) | `NAV 12V`| **Mini-Blindstopfen:** Werks-Display (Skyline OS / GTS) aktiv | **Aktiv:** 12V Speisung für Garmin Zūmo XT2 / Chigee AIO-5 |
| **Fahrzeug Ost 3** | `J8` | JST-GH 2P (5V BC1.2 DCP, max 2.0A) | `CAM 5V` | **Mini-Blindstopfen:** Bei Action-Cam Fahrt mit Mini-Kabelstopfen | **Mini-Blindstopfen:** Bei Action-Cam Fahrt mit Mini-Kabelstopfen |

> [!IMPORTANT]
> **Poka-Yoke Überspannungsschutz & Kennzeichnung:**
> Um versehentliche Zerstörung empfindlicher 5V-Peripherie (Action-Cams) durch Anstecken an 12V-Ports zuverlässig zu verhindern, sind alle Durchbrüche im HP MJF PA12 Gehäuse **0,5 mm tief und unverlierbar mit Spannung und Funktion geprägt** (`CAM 5V`, `NAV 12V`, `AUX 12V`, `DONGLE`, `MAIN`, `CKPT 1`, `SENSOR`, `CKPT 2`). Zusätzlich tragen alle TPU-Blindstopfen und Kabel-Dichteinsätze erhabene Buchstabenkürzel (`CAM`, `NAV`, `AUX`, `DONGLE`).

---

### 7.1.2 ESP32-S31-WROOM-1U (`U1`) Vollständige Pinout-Matrix auf PCBA 05

> 📋 **PCBA 05 MCU-Pinout-Matrix:** Siehe [Anhang A – PCBA 05](appendix/A_pcba_pinouts.md#pcba-05) *(auto-generiert aus `data/pcba_pinouts.json`)*.

### 7.1.3 Single-Chip Bluetooth 5.1 Architektur (FSC-BT802 / CSR8670)

> [!NOTE]
> **Architektur-Upgrade auf Single-Chip Bluetooth-Transceiver:**  
> Der vormalige Sub-MCU `U10` (ESP32-C3FH4) und der USB-Hub `U2` (`USB2514Bi`) wurden auf `PCBA 05` vollständig entfernt und konsolidiert. Die Infotainment-, Headset- und Lautsprecheranbindung an Harley SkylineOS / Boom! Box erfolgt nun direkt und verlustfrei über den **Feasycom FSC-BT802** (Qualcomm CSR8670 Dual-Mode BT 5.1 Audio-Transceiver, `U2`) via Onboard-Keramikantenne `ANT3` (`Johanson 2450AT18A100`).

### 7.1.4 Externe Steckverbinder & Schnittstellen (J1..J11)

> 📋 **PCBA 05 Steckverbinder-Pinouts:** Siehe [Anhang A – PCBA 05](appendix/A_pcba_pinouts.md#pcba-05) *(auto-generiert aus `data/pcba_pinouts.json`)*.

### 7.1.5 Sub-Chips & Peripherie-Bausteine (Feasycom FSC-BT802)

> 📋 **PCBA 05 Sub-Chip-Tabellen:** Siehe [Anhang A – PCBA 05](appendix/A_pcba_pinouts.md#pcba-05) *(auto-generiert aus `data/pcba_pinouts.json`)*.

#### 7.1.6 Detail-Pinbelegung Header J4: Handschuhfach Qi-Ladung & Aux Power (JST-GH 1.25mm 6-Pin Horizontal)
Verbindet den Universal Front-Knoten (`PCBA 05`) über ein 6-adriges geschirmtes Kabel mit dem Handschuhfach bzw. Lenker (modularer Anschluss für magnetischen Qi-/QuadLock-Ladepuck oder kabelgebundenes USB-C Laden):

| Pin | Signalname | Typ | Pegel / Strom | Funktion & Beschreibung |
| :-: | :--- | :---: | :---: | :--- |
| **1** | `VBUS_PD1_OUT` | Power Out | 5V / 9V / 12V / 15V / 20V (bis 30W) | USB Power Delivery & BC1.2 Schnellladeleistung vom SW3526 (`U5`) |
| **2** | `GND` | Power | 0 V / Rückleiter | Masse Leistungsrückstrom für USB-PD Schnellladepfad |
| **3** | `USB_DN1_CC1` | Analog/Dig | $0\,\text{V} - 5{,}5\,\text{V}$ | Configuration Channel 1 für native USB-PD / BC1.2 Aushandlung zwischen Endgerät und SW3526 |
| **4** | `USB_DN1_CC2` | Analog/Dig | $0\,\text{V} - 5{,}5\,\text{V}$ | Configuration Channel 2 für native USB-PD / BC1.2 Aushandlung zwischen Endgerät und SW3526 |
| **5** | `VCC_5V` | Power Out | $5{,}0\,\text{V} \pm 2\,\%$ (max. 3.0A) | Stabile 5V-Hilfsspannung vom TPS54302 (`U3`) für Zubehör ohne USB-PD (Legacy 5V) |
| **6** | `GND` | Power | 0 V / Systemmasse | Gemeinsame Signal- und Lastmasse |
| **MP**| `SHIELD` | Shield | Gehäusemasse / PE | 360°-Kabelschirmung & Zugentlastung (SMD-Lötlaschen) |

#### 7.1.4 Pinbelegung Header J6: Sensor-Puck Lifeline (`J_SENSOR_EXT`, JST-GH 1.25mm 8-Pin Horizontal)
Verbindet den Universal Front-Knoten (`PCBA 05`) über ein 8-adriges geschirmtes Kabel direkt mit dem Umwelt- und GNSS-Sensor-Puck (`PCBA 05D`):

| Pin | Signalname | Typ | Pegel / Strom | Funktion & Beschreibung |
| :-: | :--- | :---: | :---: | :--- |
| **1** | `VCC_3V3` | Power Out | $3{,}3\,\text{V} \pm 2\,\%$ (max. 300 mA) | Stabilisierte Systemspannung für SAM-M10Q, TMP117 und OPT3001 |
| **2** | `GND` | Power | 0 V / Systemmasse | Signal- und HF-Rückleiter (direkte Masseanbindung) |
| **3** | `I2C_SDA` | Bidi Open-Drain | $0\,\text{V} - 3{,}3\,\text{V}$ | I2C Datenbus (SAM-M10Q DDC `0x42`, OPT3001 `0x44`, TMP117 `0x48`) vom ESP32-S31 GPIO17 |
| **4** | `I2C_SCL` | Out Open-Drain | $0\,\text{V} - 3{,}3\,\text{V}$ (400 kHz) | I2C Taktbus (Fast-Mode) vom ESP32-S31 GPIO18 |
| **5** | `GNSS_TIMEPULSE` | Digital In | $0\,\text{V} - 3{,}3\,\text{V}$ | Hochpräziser 1PPS Hardware-Zeitsynchronisations-Puls von SAM-M10Q zu ESP32-S31 GPIO4 |
| **6** | `GNSS_TXD` | Digital In | $0\,\text{V} - 3{,}3\,\text{V}$ (UART) | High-Speed Serieller Datenstrom (NMEA-0183 / UBX Protokoll) von SAM-M10Q TXD zu ESP32-S31 GPIO5 RX |
| **7** | `GNSS_RXD` | Digital Out | $0\,\text{V} - 3{,}3\,\text{V}$ (UART) | Serieller Steuerkanal vom ESP32-S31 GPIO10 TX zu SAM-M10Q RXD (Konfiguration, Satellitenauswahl) |
| **8** | `GNSS_RESET_N` | Digital Out | $0\,\text{V} - 3{,}3\,\text{V}$ | Hardware-Reset (Active-Low, 10k Pull-up R3 auf Puck) vom ESP32-S31 GPIO11 zu SAM-M10Q RESET_N |
| **MP**| `SHIELD` | Shield | Gehäusemasse / PE | Kabelschirmung & Zugentlastung (SMD-Lötlaschen) |

---

### 7.2 PCBA 05B: Handschuhfach-Hub (Archiviert / Entfallen)

> [!NOTE]
> `PCBA 05B` und externe CarPlay/AA-Dongles sind ab v10.5+ vollständig entfallen. Die Cockpit-/Handschuhfach-Stromversorgung erfolgt direkt über `PCBA 05` `J4` (30W USB-PD Qi-Ladepuck & USB-C).

---

### 7.3 PCBA 05C: Ultra-Kompakter Bilateral-Symmetrischer Under-Perch Spiegel-Pod (`openmotorbridge_mirror_pod`)

![PCBA 05C Spiegel-Pod 3D](../images/pcba/pcba05c_mirror_pod_3d.png)
*Abbildung 7.5e: 3D-CAD-Ansicht des ultra-kompakten, bilateral-symmetrischen Under-Perch Spiegel-Pods (PCBA 05C, 18,25 x 14,0 mm, Z-Stacking beidseitig SMT) mit dualen Bernstein BSD Totwinkel-Warn-LEDs (LED1/LED2 ober- und unterhalb der M2-Befestigung bei X=15,0 mm), unterseitigem IP67-Kurzhubtaster (Omron B3SL-1002P auf B.Cu bei X=9,0 mm) und horizontalem JST-GH 4-Pin SMD-Steckverbinder an der Stirnseite (X=3,5 mm).*

![PCBA 05C Spiegel-Pod Draufsicht](../images/pcba/pcba05c_mirror_pod_top.png)
*Abbildung 7.5f: Bestückungs-Draufsicht PCBA 05C mit TVS-Diode D1, Entprellkondensator C1 und getrennten Vorwiderständen R1/R2 für maximale Redundanz und Sonnenlicht-Sichtbarkeit.*

#### 7.3.1 Technische Platinen-Kenndaten & Bestückung
* **Abmessungen:** 18,25 x 14,0 mm (43 % kürzer durch Z-Stacking), 2 Lagen FR4 High-TG150 (1,6 mm, ENIG-Goldfinish).
* **Bilateral-Symmetrisches Universal-Design:** Die Platine ist entlang der Mittellinie ($Y = 7{,}0\,\text{mm}$) zu 100 % achsensymmetrisch konstruiert. Dadurch wird **nur noch ein einziger Platinentyp für beide Lenkerseiten (Links & Rechts)** gefertigt. Beim Spiegeln des Gehäuses (`mirror([0, 1, 0])`) bleiben Stirnseiten-Stecker, zentraler M2-Schraubdom und unterseitiger Daumentaster exakt auf $Y=0$, während die beiden synchronen LEDs lediglich ihre Plätze ober- und unterhalb des Schraublochs tauschen.
* **Bauform:** Beidseitiges Z-Stacking SMT (`F.Cu` & `B.Cu`), Formfaktor passgenau für [`under_perch_mirror_pod.scad`](../../hardware/cad/scad/05_accessories/under_perch_mirror_pod.scad).
* **Bestückung:**
  * **Duale `LED1` & `LED2` (Bernstein BSD Totwinkel-Warn-LEDs auf `F.Cu`):** Zwei Hochleistungs-SMD-LEDs (1206, 590 nm Amber, 120° Abstrahlwinkel), symmetrisch oberhalb ($X = 15{,}0\,\text{mm}, Y = 11{,}2\,\text{mm}$) und unterhalb ($X = 15{,}0\,\text{mm}, Y = 2{,}8\,\text{mm}$) des M2-Schraublochs (`H1` bei $X = 15{,}0\,\text{mm}, Y = 7{,}0\,\text{mm}$). Strahlen gemeinsam durch den $38^\circ$-Stadion-Diffusortrichter im Gehäusedeckel für doppelte Leuchtkraft bei direkter Sonneneinstrahlung.
  * **`SW1` (Taktiler Daumen-Mikrotaster auf `B.Cu`):** IP67-versiegelter Kurzhub-Mikrotaster (Omron B3SL-1002P, mittig auf der Platinenunterseite bei $X = 9{,}0\,\text{mm}, Y = 7{,}0\,\text{mm}$) mit spürbarem 300g Druckpunkt für zuverlässige Bedienung mit Winterhandschuhen.
  * **Entprellung & ESD-Schutz:** 100 nF RC-Glied (`C1` bei $X = 9{,}0\,\text{mm}, Y = 12{,}0\,\text{mm}$) zur Hardware-Entprellung und bidirektionale TVS-Diode (`D1`, PESD5V0S1BL bei $X = 9{,}0\,\text{mm}, Y = 2{,}0\,\text{mm}$) gegen elektrostatische Entladungen.
  * **Steckverbinder (`J1`):** 4-polige JST-GH SMD Buchse (`SM04B-GHS-TB`, 1.25 mm Raster) stirnseitig bei $X = 3{,}50\,\text{mm}, Y = 7{,}0\,\text{mm}$ (Kabel führt axial am Lenkerrohr entlang).

#### 7.3.2 Pinbelegung des Spiegel-Pod Headers (`J1` / 4-Pin JST-GH)

| Pin | Signalname | Signalart | Funktion & Pegel |
| :---: | :--- | :---: | :--- |
| **1** | **`VCC_LED`** | Power In (+5V / +12V) | Geschützte Anodenspeisung für Totwinkel-LED |
| **2** | **`BSD_LED_N`** | Kathode (Low-Side) | Geschaltete Masse vom Front-Node MOSFET (Radar-Warnung) |
| **3** | **`BTN_SIG_N`** | Digital In (Active-Low)| Tastersignal gegen Masse, entprellt mit 100 nF RC-Glied |
| **4** | **`GND`** | Masse (0V) | Gemeinsame Signal- und Rückmasse |

#### 7.3.3 100 % Software-Defined Tasterbelegung via PWA-Dashboard
Beide Taster sind hardwareseitig identisch und können über das PWA-Dashboard völlig frei auf 5 Gesten-Events gemappt werden (`SHORT_CLICK`, `DOUBLE_CLICK`, `TRIPLE_CLICK`, `LONG_PRESS`, `HOLD_GATE`):
* **Werks-Default Links:** `HOLD_GATE` -> PTT Intercom; `TRIPLE_CLICK` -> Siri/Google Assistant; `DOUBLE_CLICK` -> Mesh-Kanalwechsel.
* **Werks-Default Rechts:** `SHORT_CLICK` -> Action-Cam Highlight-Tag (Insta360/GoPro BLE); `LONG_PRESS` -> Videoaufnahme Start/Stop; 3s Halten -> 868 MHz LoRa Notfall-SOS.
* **Frei belegbare Aktionen:** 1-Klick Hazard Pin Drop (Waze/OpenTrafficMap), Radar-Stummschaltung 30s, Garagentoröffner (Shelly/Home Assistant), Zusatzscheinwerfer, Heizgriffe.

---

### 7.4 PCBA 05D: Schnappbarer Sensor-Puck (`openmotorbridge_sensor_puck`)

![PCBA 05D Sensor-Puck 3D](../images/pcba/pcba05d_sensor_puck_3d.png)
*Abbildung 7.5g: 3D CAD-Ansicht des schnappbaren 4-Lagen Sensor-Pucks (PCBA 05D, 34 x 34 mm) mit u-blox SAM-M10Q Patch-Antenne, thermischem Doppel-L-Schlitz für TMP117 und horizontaler 8-Pin JST-GH Buchse.*

![PCBA 05D Sensor-Puck Draufsicht](../images/pcba/pcba05d_sensor_puck_top.png)
*Abbildung 7.5h: Bestückungs-Draufsicht PCBA 05D.*

#### 7.4.1 Technische Platinen-Kenndaten & Bestückung
* **Abmessungen:** $34{,}0 \times 34{,}0\,\text{mm}$ mit $2{,}0\,\text{mm}$ Eck-Fasen, 4 Lagen FR-4 High-TG150 ($1{,}6\,\text{mm}$, ENIG-Goldfinish, Layer 2: 100% durchgehende HF-GND-Plane für GNSS-Patch, Layer 3: 3.3V Power-Plane).
* **Befestigung:** Formschlüssig in maßgeschneidertem $38{,}0 \times 38{,}0 \times 15{,}0\,\text{mm}$ Schnapp-Gehäuse ([`sensor_puck_environmental.scad`](../../hardware/cad/scad/04_front_node/parts/sensor_puck_environmental.scad), $34{,}8 \times 34{,}8\,\text{mm}$ Innenkavität mit $0{,}35\,\text{mm}$ Passluft, Schnappdeckel & Rastfüßen) direkt im oberen Dock des Front-Node Gehäusedeckels oder abgesetzt an der Windschutzscheibe via 1,5m JST-GH Verlängerung. Die Nordwand ist vollständig geschlossen (kein `J2`-Durchbruch), was maximale Wetterfestigkeit (IP67) garantiert.
* **Bestückung:**
  * **`U1` (u-blox SAM-M10Q):** Multi-Konstellations-GNSS-Modul (GPS, GLONASS, Galileo, BeiDou) mit integrierter $15{,}5 \times 15{,}5\,\text{mm}$ Keramik-Patch-Antenne.
  * **`U2` (TI TMP117AIDRVR):** NIST-rückführbarer Digital-Temperatursensor ($\pm 0{,}1^\circ\text{C}$ Genauigkeit) auf einer durch einen $0{,}8\,\text{mm}$ U-förmigen Frässchlitz thermisch entkoppelten Platinen-Zunge im laminaren Front-Lufteinlass zur Glatteiswarnung ohne Motorabwärme-Beeinflussung.
  * **`U3` (TI OPT3001DNPR):** Umgebungslichtsensor mit menschlicher Augencharakteristik unter der oberen $\varnothing 4{,}5\,\text{mm}$ optischen Gehäuseöffnung (Lux-Messung zur automatischen Umschaltung Tag/Nacht-Modus in PWA und Instrumenten).
  * **`U4` (Bosch Sensortec BMP390):** Ultra-präziser barometrischer Druck- und Höhensensor im 10-Pin LGA-2x2mm-Gehäuse (I2C-Adresse `0x76`) für präzise Steig-/Sinkraten, Höhenprofile und Wettertrend-Erkennung.
  * **`J1` (Primary In / Lifeline):** 8-polige JST-GH SMD Buchse (`SM08B-GHS-TB`, 1.25 mm Raster) horizontal nach Osten (`+X`) zum Front-Node Kabelstrang.
  *(Hinweis zur Architektur-Bereinigung v10.0: Die ungenutzte Daisy-Chain Buchse `J2` und die I2S-Signalleitungen wurden ersatzlos gestrichen. Anstelle von `J2` wurde der Bosch BMP390 Barometer `U4` integriert. Die 8-polige JST-GH Verbindung führt die vollständige Sensorik- und GNSS-Anbindung: I2C für TMP117, OPT3001 & BMP390, UART TX/RX für High-Speed Telemetrie/Konfiguration, 1PPS Timepulse für hochgenaue Zeitsynchronisation sowie Hardware-Reset an den ESP32-S31 des Front-Knotens. Das Knowles SPH0645 I2S MEMS-Mikrofon sitzt wettergeschützt direkt auf der Unterseite von `PCBA 05`).*

#### 7.4.2 Pinbelegung des Sensor-Puck Primary In (`J1` / 8-Pin JST-GH)

| Pin | Signalname | Signalart | Funktion auf PCBA 05D & Bus-Verhalten |
| :---: | :--- | :--- :| :--- |
| **1** | **`VCC_3V3`** | Power (+3.3V) | Stabilisierte Systemspannung (versorgt L3 Power-Plane, U1, U2, U3, U4) |
| **2** | **`GND`** | Masse (0V) | Signal- und HF-Rückmasse (direkte Anbindung an L2 Solid GND-Plane) |
| **3** | **`I2C_SDA`** | Bidi Open-Drain | I2C Datenbus (SAM-M10Q DDC Addr `0x42`, OPT3001 Addr `0x44`, TMP117 Addr `0x48`, BMP390 Addr `0x76`) |
| **4** | **`I2C_SCL`** | Input Open-Drain | I2C Taktbus (400 kHz Fast-Mode vom Front-Node) |
| **5** | **`GNSS_TIMEPULSE`** | Digital Out | 1PPS Hardware-Zeitsynchronisations-Puls vom SAM-M10Q (Pin 7) |
| **6** | **`GNSS_TXD`** | Digital Out | UART Serieller Datenstrom (NMEA/UBX Telemetrie) vom SAM-M10Q (Pin 13) |
| **7** | **`GNSS_RXD`** | Digital In | UART Serieller Steuerkanal zum SAM-M10Q (Pin 14) |
| **8** | **`GNSS_RESET_N`** | Digital In | Active-Low Hardware Reset zum SAM-M10Q (Pin 18, 10k Pull-up R3 nach 3.3V) |
| **MP** | **`GND`** | Schirmung | Rastlaschen der JST-GH Buchse auf Gehäuse- & GND-Plane |

---

## 8. PCBA 06: MagSafe Frame Dock (Ersatzlos entfallen)

Die separate Platine `PCBA 06` ist in v10.0 **vollständig und ersatzlos entfallen**:
* Da über die fahrzeugseitige Koffer-Trennstelle ausschließlich 2-Draht DC-Gleichspannung geführt wird, kommt anstelle einer proprietären Leiterplatte ein **industrieller 2-Pin Magnet-Pogo-Steckverbinder (IP68 COTS)** zum Einsatz.
* Kurzschlussschutz und Überlastbegrenzung erfolgen zentral auf `PCBA 01` durch den **TI TPS4H160-Q1 Smart Switch**.

---

## 9. PCBA 07: 2-in-1 LoRa Smart-Keyfob (`openmotorbridge_smart_keyfob`)

![PCBA 07 2-in-1 LoRa Smart-Keyfob](../images/pcba/pcba07_smart_keyfob_3d.png)

*Abbildung 7.7: 3D-Render der ultrakompakten PCBA 07 Trägerplatine (38,0 x 19,0 mm, 4 Lagen) mit ESP32-C3FH4 RISC-V MCU (embedded 4MB Flash), Semtech SX1262 LoRa Transceiver, TI BQ51050BRHLR All-in-One Qi-Empfänger- & LiPo-Direktladeregler, CUI CPT-9019S 9mm Piezo-Summer und zentriertem 3-Element-Bedienfeld (SW1, RGB-LED, SW2).*

### 9.1 Technische Platinen-Kenndaten & Lötfreie Qi-Montage
* **Abmessungen:** $38{,}0 \times 19{,}0 \times 1{,}0\,\text{mm}$ (4-Lagen FR-4, ENIG-Goldfinish).
* **Kern-Chips:**
  * Espressif `ESP32-C3FH4` SoC (32-bit RISC-V @ 160 MHz, Bluetooth Low Energy 5.0, integrierter 4 MB SPI-Flash, internes LDO-Decoupling, QFN-32 $5 \times 5\,\text{mm}$, 0,5 mm Pitch).  
    *(100 % einheitlicher ESP-IDF Toolchain-Stack wie alle anderen OMB-Knoten; interner kalibrierter RTC-Oszillator eliminiert den externen 32-kHz-Uhrenquarz; einziger HF-Quarz ist `Y1` 40.000 MHz).*
  * Semtech `SX1262` LoRa Transceiver (**868.000 MHz Kanal 3**, max. `+14 dBm` ETSI `h1.4`, AES-128-GCM, empfängt Alarme bis zu 4,5 km Reichweite).
  * Texas Instruments `BQ51050BRHLR` All-in-One Qi-Wireless-Receiver & integrierter Li-Ion/LiPo-Direktlader (VQFN-20 $3{,}5 \times 4{,}5\,\text{mm}$). Ersetzt den bisherigen BQ51003 BGA und separaten BQ25100 Lade-IC vollständig – lädt die LiPo-Zelle direkt ohne 5V-Zwischenwandler.
  * CUI Devices `CPT-9019S-SMT` 9-mm-Piezo-Summer (`LS1`, 85 dBA @ 10 cm, 2.7–4.0 kHz Resonanzfrequenz) zur durchdringenden akustischen Alarmierung durch dicke Motorrad-Lederjacken.
  * Texas Instruments `TPS7A0233PDBVR` Ultra-Low-$I_q$ 3.3V LDO (`U6`, SOT-23-5, $I_q = 25\,\text{nA}$).
* **Zentrierte 3-Element-Bedienfeld-Ergonomie:**
  * `SW1` (Arm / Disarm): $X = 117{,}0\,\text{mm}$.
  * `D1` (WS2812B-2020 RGB-Status-LED): $X = 122{,}5\,\text{mm}$ – exakt zentriert zwischen den beiden Tastern unter dem PMMA-Lichtleiter.
  * `SW2` (Panic / SOS): $X = 128{,}0\,\text{mm}$.
  * **$11{,}0\,\text{mm}$ echter Fingerabstand** zwischen SW1 und SW2 verhindert Fehlbedienungen mit Motorradhandschuhen; der 9-mm-Piezo-Summer `LS1` liegt frei und isoliert auf der rechten Platinenhälfte ($X = 133{,}5\,\text{mm}$).
* **100 % Lötfreie Induktionsspulen- & Akku-Montage (`J3`, `J1` & `J2`):**
  * Die 24–28 mm Qi-Empfängerspule wird über einen ultrakompakten **2-poligen JST-SH SMD-Header (`J3`, `BM02B-SRSS-TB`, 1.00 mm Raster)** vibrationsfest auf `B.Cu` angesteckt.
  * Der 180–200 mAh LiPo-Pouch-Akku (mit integrierter PCM-Schutzschaltung) wird über einen baugleichen **2-poligen JST-SH SMD-Header (`J1`, `BM02B-SRSS-TB`, 1.00 mm Raster)** auf `B.Cu` angesteckt.
  * Der 4-polige **JST-SH SMD-Header (`J2`, `BM04B-SRSS-TB`, 1.00 mm Raster)** dient als native USB/UART-Programmierschnittstelle (`VCC_3V3`, `USB_DM`, `USB_DP`, `GND`).

### 9.2 Vollständige Pinbelegung des ESP32-C3FH4 SoC (PCBA 07 `U1`)

> 📋 **PCBA 07 MCU-Pinout-Matrix:** Siehe [Anhang A – PCBA 07](appendix/A_pcba_pinouts.md#pcba-07) *(auto-generiert aus `data/pcba_pinouts.json`)*.

### 9.3 Sub-Chips & Peripherie-Bausteine (SX1262 LoRa & BQ51050B Qi-Lader)

> 📋 **PCBA 07 Sub-Chip-Tabellen:** Siehe [Anhang A – PCBA 07](appendix/A_pcba_pinouts.md#pcba-07) *(auto-generiert aus `data/pcba_pinouts.json`)*.

### 9.4 Externe Steckverbinder (J1 LiPo, J3 Qi-Spule)

> 📋 **PCBA 07 Steckverbinder-Pinouts:** Siehe [Anhang A – PCBA 07](appendix/A_pcba_pinouts.md#pcba-07) *(auto-generiert aus `data/pcba_pinouts.json`)*.

---

## 10. PCBA 08: 77 GHz mmWave Radar Sub-MCU & Warnflügel (`openmotorbridge_radar_submcu`)

![PCBA 08 Radar 2.0 Sub-MCU & Warnflügel 3D](../images/pcba/pcba08_radar_submcu_3d.png)

*Abbildung 7.8a: 3D CAD-Ansicht der gerouteten PCBA 08 Top-Seite (115 x 65 mm) mit mittigem 61 x 51 mm Radarausschnitt für das Wheeltec MR20 Horn-Array und 36x WS2812B-2020 Halo-Warnflügel-LEDs.*

![PCBA 08 Radar 2.0 Sub-MCU & Warnflügel Bottom 3D](../images/pcba/pcba08_radar_submcu_bottom_3d.png)

*Abbildung 7.8b: 3D CAD-Ansicht der PCBA 08 Bottom-Seite – Rechts: 12V -> 5V/3.3V TI TPS54302 Buck- und TPS7A0533 LDO-Power-Stage; Links: ESP32-C3-WROOM-02U Sub-MCU mit U.FL-Goldport; Unten: Senkrechte JST-GH (J1, Bus/12V) und JST-SH (J2, Radar) Steckverbinder.*

### 10.1 Technische Platinen-Kenndaten & Lagenaufbau
* **Abmessungen:** $115{,}0 \times 65{,}0 \times 1{,}6\,\text{mm}$ ($R = 5{,}0\,\text{mm}$ Außenkantenrundung).
* **Zentraler Radarausschnitt:** $61{,}0 \times 51{,}0\,\text{mm}$ formschlüssig für das 77-GHz-Hornantennenarray des Wheeltec MR20 mmWave-Radars.
* **Lagenaufbau:** 2-Lagen FR-4 High-TG150, $1{,}6\,\text{mm}$ Materialstärke, $35\,\mu\text{m}$ Cu (1 oz), ENIG-Goldfinish (Electroless Nickel Immersion Gold).
* **Befestigung:** 4x M3 Montagelöcher ($\varnothing 3{,}2\,\text{mm}$) mit $107{,}0 \times 57{,}0\,\text{mm}$ Rastermaß zur schwingungsgedämpften Direktverschraubung im Monocoque-Flügelgehäuse ([`radar_mr20_housing.scad`](../../hardware/cad/scad/05_accessories/radar_mr20_housing.scad)).
* **Design-Regeln:** OMB-v10 Standard ($0{,}127\,\text{mm}$ Trace/Clearance, $0{,}25\,\text{mm}$ Microvias mit $0{,}15\,\text{mm}$ Laserdrill, $0{,}05\,\text{mm}$ Restring).

### 10.2 Bestückung & Schaltungsarchitektur

1. **Top Layer (`F.Cu`) – 36-LED Halo-Warnflügel (`D1` bis `D36`):**
   * 36x ultrahelle **WS2812B-2020** Addressable RGB-LEDs im kompakten $2{,}0 \times 2{,}0\,\text{mm}$ PLCC-4 Gehäuse.
   * **Symmetrische Flügelführung:** 18 LEDs auf dem linken Flügel, 18 LEDs auf dem rechten Flügel.
   * **Störungsfreie Daisy-Chain:** Die Datenleitung läuft von MCU-Pin GPIO8 (`WS2812_DATA`) über Serienwiderstand direkt an `DIN` von D1 und wird über `DOUT` bis D36 durchgeschleift. Das Kettenende an D36 Pad 4 ist sauber als `no_connect` abgeschlossen.
   * **Direkte 5V-Speisung:** Vollflächige 5V-Powerplane auf `F.Cu` zur verlustarmen Stromzuführung bis zu $1{,}8\,\text{A}$ bei simultanem Weiß-Strobe (Blind-Spot / Prio-1 Kollisionswarnung).

2. **Bottom Layer (`B.Cu`) – Getrenntes Power- & MCU-Layout:**
   * **Rechte Hälfte (Integrierte 12V-Power-Stage):**
     - **Texas Instruments TPS54302DDCR (`U3`):** 3A synchroner Abwärtswandler (400 kHz, 4.5V–28V Vin) im SOT-23-6 Gehäuse. Wandelt die geschaltete 12V-Bordnetzspannung (`VCC_12V`) mit $\approx 92\,\%$ Wirkungsgrad in stabile $5{,}0\,\text{V}$ (`VCC_5V`) für die 36 LEDs und das Radar.
     - **Texas Instruments TPS7A0533PDBVR (`U2`):** Ultra-Low-Quiescent-Current LDO ($I_Q = 1\,\mu\text{A}$) im SOT-23-5 Gehäuse. Erzeugt die saubere, hochstabile $3{,}3\,\text{V}$ Versorgungsspannung (`VCC_3V3`) für die Host-MCU.
     - **Filterung & Stützung:** 4.7 µH Shielded Power Inductor (`L1`, SMD 4040), $10\,\mu\text{F}$ / 50V Keramik-Eingangskondensator (`C_IN1`), $22\,\mu\text{F}$ / 16V Ausgangskondensator (`C_OUT1`) sowie $100\,\text{nF}$ Bootstrap-Kondensator (`C_BOOT`).
   * **Linke Hälfte (Sub-MCU & Funksubsystem):**
     - **Espressif ESP32-C5-WROOM-1U (`U1`):** 32-Bit RISC-V Dual-Band Sub-MCU (2.4 GHz + 5 GHz / 5.9 GHz V2X) @ 160/240 MHz mit 4 MB SPI Flash und werksseitigem U.FL-Goldport. Ermöglicht neben der Radardatenauswertung den autarken Empfang von Car-to-X / ITS-G5 Meldungen (802.11p OCB) am Fahrzeugheck.
     - **Boot- & Reset-Schaltung:** Taktiler SMD-Mikrotaster `SW1` (Boot-Mode auf GPIO9), Pull-Up-Widerstände `R1` ($10\,\text{k}\Omega$ für `ESP_EN`), `R2` ($10\,\text{k}\Omega$ für `ESP_IO9_BOOT`) sowie Entkopplungskondensatoren `C3`/`C4` ($100\,\text{nF}$).

3. **Senkrechte Steckverbinder nach hinten (`B.Cu`):**
   * Zur Vermeidung abknickender Kabel im Gehäusehohlraum sind beide Steckbuchsen senkrecht nach hinten montiert:
     - **`J1` (Zentralbox-Bus & Power):** 4-poliger **JST-GH** Header (`BM04B-GHS-TBT`, 1.25 mm Raster mit formschlüssiger Verriegelung).
     - **`J2` (Radar-Direktanschluss):** 4-poliger **JST-SH** Header (`BM04B-SRSS-TB`, 1.00 mm Raster).

---

### 10.3 Steckverbinder-Pinbelegung

> 📋 **PCBA 08 Steckverbinder-Pinouts:** Siehe [Anhang A – PCBA 08](appendix/A_pcba_pinouts.md#pcba-08) *(auto-generiert aus `data/pcba_pinouts.json`)*.

#### 10.3.1 MR20 Flexibles Adapter-Kabel (Pigtail-Spezifikation)
Um das elastisch gedämpfte Wheeltec MR20 Radarmodul schwingungsentkoppelt und ohne Modifikation des Originalkabels mit `PCBA 08` zu verbinden, fungiert ein ca. **8–10 cm langes flexibles Adapterkabel** als Brücke:

* **Platinenseite:** 4-Pin JST-SH Gegenstecker (`SHR-04V-S-B`) an `J2`.
* **Verzweigung (Pigtail):**
  1. **Strom-Zweig (2 Adern):** Führt von Pin 1 (`VCC_12V`) und Pin 2 (`GND`) auf einen flachen **DC 5,5 / 2,1 mm $90^\circ$-Winkelstecker** (Male, Plus innen, Masse außen). Dieser steckt direkt in der Hohlstecker-Buchse des Radars.
  2. **Signal-Zweig (3 Adern):** Führt auf eine **JST-PH 2.0 mm 6-Pin Buchsenleiste/Kupplung** zum direkten Einstecken des weißen Original-Radarsteckers:
     * Pin 1 (Weiß): `MR20_TX` $\rightarrow$ an `J2` Pin 3
     * Pin 2 (Orange): `MR20_RX` $\rightarrow$ an `J2` Pin 4
     * Pin 3 (Grün): `CAN_L` (NC / optionaler Abgriff)
     * Pin 4 (Gelb): `CAN_H` (NC / optionaler Abgriff)
     * Pin 5 (Schwarz): `GND` $\rightarrow$ an `J2` Pin 2
     * Pin 6: `NC` (Leer)

* **Vorteile:**
  * **Null mechanische Belastung:** Keine starren Hohlstecker auf der Platine, Vibrationen werden im flexiblen Kabel absorbiert.
  * **100 % Original-Erhalt:** Das Wheeltec-Radarmodul bleibt unberührt und kann jederzeit als Ersatzteil 1:1 getauscht werden.
  * **Ultra-flache Bauhöhe:** Die Bauhöhe über der Platine bleibt unter 5 mm.

---

### 10.4 Vollständige Pinbelegung der Host-MCU U1 (ESP32-C5-WROOM-1U)

> 📋 **PCBA 08 MCU-Pinout-Matrix:** Siehe [Anhang A – PCBA 08](appendix/A_pcba_pinouts.md#pcba-08) *(auto-generiert aus `data/pcba_pinouts.json`)*.

### 10.4.1 Sub-Chips (Wheeltec MR20 77GHz Radar)

> 📋 **PCBA 08 Sub-Chip-Tabellen:** Siehe [Anhang A – PCBA 08](appendix/A_pcba_pinouts.md#pcba-08) *(auto-generiert aus `data/pcba_pinouts.json`)*.

### 10.4.2 Wheeltec MR20 Radar-Protokoll, Kinematik & Koordinatentransformation

#### 1. Protokoll-Spezifikation (Continental ARS408 / Nanoradar 14-Byte CAN-over-UART)
Das Wheeltec MR20 77-GHz-Radarmodul kommuniziert ab Werk über eine serielle 3,3V-TTL-UART-Schnittstelle mit **115.200 Baud (8N1)**. Es kapselt Continental ARS408-kompatible CAN-Frames in einen 14-Byte-UART-Rahmen:

```text
[0xAA 0xAA] [MsgID_L] [MsgID_H] [D0..D7] [0x55 0x55]
 │           │                   │        │
 ├─ Sync     ├─ CAN Message ID   ├─ Data  └─ Tail (2 Bytes)
 (2 Bytes)   (2 Bytes LE)        (8 Bytes)
```

* **`0x060A` (Obj_0_Status):** Überträgt `NofObjects` (Byte 0: 0–8 aktive Ziele) und `CycleCounter` (Byte 1: Messzyklus-Index).
* **`0x060B` (Obj_1_General):** Überträgt die 64-Bit-Kinematik des jeweiligen Ziels `Obj_ID` (Byte 0):
  * **Längsabstand (`DistLong`):** 13-Bit (`val64 >> 8 & 0x1FFF`). Basis 5000 / 4000 mit $1\,\text{cm}$-Auflösung:
    $$\text{DistLong} = (\text{raw\_dist\_long} - 5000) \times 0{,}01\,\text{m}$$
  * **Querabstand (`DistLat`):** 11-Bit vorzeichenbehaftetes 2er-Komplement (`val64 >> 21 & 0x07FF`, Vorzeichen-Bit bei 1024) mit $1\,\text{cm}$-Auflösung:
    $$\text{Sensor\_Lat} = (\text{raw} \ge 1024 \;?\; \text{raw} - 2048 : \text{raw}) \times 0{,}01\,\text{m}$$
  * **Doppler-Geschwindigkeit (`VrelLong`):** 10-Bit (`val64 >> 32 & 0x03FF`). Ruhepunktoffset bei 128 mit $0{,}25\,\text{m/s}$ Auflösung (negativ = nähert sich):
    $$\text{Vrel} = (\text{raw\_vrel} - 128) \times 0{,}25\,\text{m/s}$$

#### 2. Koordinatensystem: Sensor-ISO vs. Motorrad-Heckmontage
Nach dem automotiven Standard (ISO 8855 / Continental DBC) gilt für das Radar selbst:
* $+X$ (DistLong): Blickrichtung der Antenne nach vorn.
* $+Y$ (DistLat): **Sensor-LINKS**.
* $-Y$ (DistLat): **Sensor-RECHTS**.

Da das Totwinkel-Radar am Motorrad-Heck montiert wird und **nach HINTEN** in den rückwärtigen Verkehr blickt, ist das Sichtfeld um $180^\circ$ gedreht. Für die Fahrer-Perspektive (Außenspiegel links/rechts) invertiert die Firmware die Querachse (`RADAR_MOUNT_REAR_FACING`):
$$\text{Fahrer\_Lateral} = -\text{Sensor\_Lateral}$$

* Nähert sich ein Fahrzeug von hinten links (Überholspur), erfasst das nach hinten gerichtete Radar das Objekt auf seiner **rechten** Seite ($-Y$). Durch die Invertierung schlägt korrekt die Warnung für den **linken Toten Winkel** an (`blind_spot_left`, linker Spiegel).
* Nähert sich ein Fahrzeug von hinten rechts, schlägt die Warnung für den **rechten Toten Winkel** an (`blind_spot_right`, rechter Spiegel).

#### 3. Hardware-Verifikation & Test-Tooling
Zur Verifikation und Kalibrierung im Labor existiert das native Test-Skript:
```bash
# Automatischer Baudraten- & Protokoll-Scan
python3 tools/test_mr20_radar.py --scan

# Live-Monitor mit 2D ASCII-Horizon-Scope & Totwinkel-Anzeige
python3 tools/test_mr20_radar.py --port /dev/cu.usbserial-00061 --baud 115200
```
Das Skript visualisiert Zieldistanzen, Relativgeschwindigkeiten, TTC (Time-to-Collision), Azimut und Blind-Spot-Zustände in Echtzeit auf jedem macOS-/Linux-Terminal ohne zusätzliche Python-Dependencies.

### 10.5 5.9 GHz C-ITS / ITS-G5 Funk-Subsystem & Radar-Telemetrie
* **Autonomer V2X-Uplink:**
  * Über die U.FL-Goldbuchse und ein kurzes $40\,\text{mm}$ RG-178 Koaxialkabel wird die externe 5.9 GHz Keramik-Patchantenne in der seitlichen Gehäuseaussparung angesteuert.
  * Unterstützt ETSI ITS-G5 (802.11p OCB) auf den V2X-Sicherheitskanälen 176 und 180:
    - **SPATEM / SPaT:** Live-Ampelphasen und sekundengenauer Restrot-/Restgrün-Countdown im Cockpit.
    - **GLOSA:** Geschwindigkeitsempfehlung zur Nutzung der „Grünen Welle“.
    - **MAPEM:** Spurgenaue Kreuzungsgeometrie zur Vermeidung falscher Ampelsignalisierungen.
    - **CAM:** Positionsmeldungen von Rettungsfahrzeugen (Blaulichtvorrang), Bussen/Bahnen und vernetzten Serien-Pkw.
    - **DENM:** Dezentrale Gefahrenmeldungen (Stauenden, Glatteis, Pannen, Unfälle).
* **Lokale Edge-AI TTC-Berechnung:**
  * Das MR20 mmWave-Frontend liefert 20-Hz-Rohzielvektoren (Distanz, Relativgeschwindigkeit, Azimutwinkel).
  * Die Sub-MCU berechnet in Echtzeit Time-to-Collision ($\text{TTC} = \frac{d}{v_{\text{rel}}}$).
  * Bei $\text{TTC} < 2{,}5\,\text{s}$ wird autonom und ohne USB-Latenz das Prio-1 Warnflügel-Stroboskop ausgelöst und simultan ein USB-Interrupt (`USB_PKT_RADAR_TARGETS` mit `URGENT`-Flag) an die Zentralbox gesendet, der das Helm-Audio um $-12\,\text{dB}$ absenkt und den Warn-Ping einspielt.

### 10.6 Hardware Power-On Self-Test (POST) 36-LED Diagnose-Matrix

Beim Einschalten der Zündung (KL15) führt das System für **2,5 Sekunden einen optischen POST-Diagnosemodus** durch. Die 36 kreisförmig um die Radaröffnung angeordneten WS2812B-LEDs sind in **18 funktionale 2er-Gruppen** ($18 \times 2 = 36$) unterteilt:

```text
                          TOP BROW: D13 .. D18 (6 LEDs = 3 Paare)
                      +-------------------------------------------+
                      |   [GNSS]       [LoRa Mesh]      [V2X/Wi-Fi]|
                      +-------------------------------------------+
   LEFT WING                                                                 RIGHT WING
   D1 .. D12 (12 LEDs = 6 Paare)                                             D19 .. D30 (12 LEDs = 6 Paare)
 +---------------------------+   +-------------------------------------+   +---------------------------+
 | D1/D2:   Front Node       |   |                                     |   | D19/D20: Pod 2 Funk       |
 | D3/D4:   CAN-Bus          |   |         WHEELTEC MR20               |   | D21/D22: 4-Draht USB Bus  |
 | D5/D6:   Pod 1 Intercom   |   |       77-GHz mmWave Radar           |   | D23/D24: BSD Spiegel R    |
 | D7/D8:   BSD Spiegel L    |   |                                     |   | D25/D26: RDKS Hinten      |
 | D9/D10:  RDKS Vorne       |   |                                     |   | D27/D28: Dallas DS18B20   |
 | D11/D12: Actioncam BLE    |   |                                     |   | D29/D30: MicroSD Logger   |
 +---------------------------+   +-------------------------------------+   +---------------------------+
                      +-------------------------------------------+
                      |   [12V KL15]     [18650 USV]     [77GHz Radar]|
                      +-------------------------------------------+
                         BOTTOM CHIN: D31 .. D36 (6 LEDs = 3 Paare)
```

#### Das 2-LED-Prinzip pro Funktion:
* **LED A (Links / Oben): Hardware- & Bus-Präsenz:**
  - **Grün:** Subsystem antwortet auf Bus (1-Wire ROM-ID, I2C ACK, UART Ping, USB/BLE Link OK).
  - **Gelb:** Handshake / Bootloader aktiv.
  - **Blinkend Rot:** Hardware fehlt / Kurzschluss / Bus-Timeout.
  - **Dunkel:** Komponente im Fahrzeugprofil als „nicht installiert / optional“ deklariert.
* **LED B (Rechts / Unten): Funktionszustand & Datenstrom:**
  - **Grün:** Normalbetrieb aktiv (Datenstrom fließt, gültiger 3D-Fix, Reifendruck im Soll).
  - **Gelb:** Initialisierung (z. B. GNSS sucht Satelliten, Straßenglätte $T \le +3^\circ\text{C}$).
  - **Rot:** Sensorfehler / Plausibilitätsfehler.

#### Zuordnung der 18 Motorrad-Subsysteme:
1. **Linker Flügel (Cockpit, Bus & linke Fahrzeugseite):**
   * **D1 / D2:** Front-Node (PCBA 05) 4-Draht Automotive USB-PD Link & Cockpit-Versorgung (KL15).
   * **D3 / D4:** Motorrad CAN-Bus (HD-LAN / K-CAN) Transceiver & Telemetrie-Datenstrom.
   * **D5 / D6:** Pod 1 (Koffereinschub Links PCBA 03) 4-Draht USB-Bus & Ladezustand bereit.
   * **D7 / D8:** BSD Spiegelwarnung Links (Header `J9`) N-MOSFET & Treiberkreis bereit.
   * **D9 / D10:** RDKS Vorne (Bluetooth LE Reifendrucksensor) Datenpaket empfangen & Druck im Soll.
   * **D11 / D12:** Actioncam BLE Shutter Link gekoppelt & Kamera aufnahmebereit.
2. **Rechter Flügel (Funk, Heck & rechte Fahrzeugseite):**
   * **D19 / D20:** Pod 2 (Koffereinschub Rechts PCBA 03) 4-Draht USB-Bus & Ladezustand bereit.
   * **D21 / D22:** Automotive USB 2.0 Backbone Link & WebUSB Enumeration aktiv.
   * **D23 / D24:** BSD Spiegelwarnung Rechts (Header `J9`) N-MOSFET & Treiberkreis bereit.
   * **D25 / D26:** RDKS Hinten (Bluetooth LE Reifendrucksensor) Datenpaket empfangen & Druck im Soll.
   * **D27 / D28:** Dallas DS18B20 Straßentemperatursensor (`J6`) 1-Wire ansprechbar & plausibel.
   * **D29 / D30:** MicroSD-Karte & Telemetrie-Blackbox SDIO 4-Bit gemountet & Logging aktiv.
3. **Oberer Brauenbogen (Navigation, Mesh & RF):**
   * **D13 / D14:** u-blox SAM-M10Q Multi-GNSS I2C Link & 3D-Fix ($\ge 6$ Satelliten).
   * **D15 / D16:** Semtech SX1262 LoRa (OpenMotorMesh 868 MHz) SPI PLL-Lock & Mesh-Beacon.
   * **D17 / D18:** 5.9 GHz ITS-G5 / Wi-Fi 6 (V2X) HF-Transceiver aktiv & PWA-Hotspot online.
4. **Unterer Kinnbogen (Versorgung & Radartransceiver):**
   * **D31 / D32:** Bordnetz 12V Versorgungsspannung stabil ($11{,}5\dots 14{,}8\,\text{V}$) & KL15 Gate geschlossen.
   * **D33 / D34:** Interne 18650 USV-Batterieladung `BQ25895` & Kapazität $> 50\,\%$.
   * **D35 / D36:** Wheeltec MR20 77-GHz Radartransceiver 20 Hz UART Target-Cluster & keine Tracking-Fehler.

#### Nicht-blockierende Architektur (Zubehör-Sicher):
* **Kein Radar installiert / Garmin Varia:** Wird kein Radar 2.0 Sub-MCU auf dem UART detektiert oder ist `radar_type: "none"` konfiguriert, startet die Zentralbox **asynchron in $< 800\,\text{ms}$** ohne blockierende Wartezeiten.
* **Cockpit-Quittierung:** Die beiden **BSD-Spiegel-LEDs (`J9`) leuchten für 1,0 Sekunde bernsteinfarben**, um dem Fahrer beim Start sofortige visuelle Rückmeldung zu geben.
* **Begleitfahrzeug (Kit 5):** Da Begleit-Vans kein Heckradar montieren, wird die Diagnosetelemetrie direkt auf dem Tablet-Dashboard der PWA dargestellt.

---

### 10.7 Konfigurierbare Warn-Makros & Lichtmuster-Management

Alle optischen Warn- und Lichtmakros der Radar 2.0 Sub-MCU sind über **NVS-Bitmasken frei konfigurierbar** (`RadarMacroConfigBits_t`), um sowohl lokalen Zulassungsvorschriften (ECE / StVZO) als auch Fahrerwünschen gerecht zu werden:

| Makro ID | Name & Funktion | Auslöser & Dynamik | Config-Flag (JSON / NVS) | Default |
| :--- | :--- | :--- | :--- | :---: |
| **`0x01`** | **Welcome & POST Sweep** | 2,5s 18-Paar Diagnose-Matrix $\rightarrow$ Sweep-Wisch ins Rücklicht | `post_matrix_enabled` | `true` |
| **`0x02`** | **ESS Notbrems-Strobe** | $4{,}5\,\text{Hz}$ Vollintensitäts-Rot-Strobe bei Verzögerung $a_x < -0{,}6\,\text{g}$ | `ess_strobe_enabled` | `true` |
| **`0x03`** | **Warnblink-Bake** | $1{,}2\,\text{Hz}$ Bernstein-Doppelblitz (*„Blitz-Blitz-Pause“*) bei Fahrzeugstillstand mit Warnblinker | `hazard_beacon_enabled` | `true` |
| **`0x04`** | **Diebstahlabwehr-Strobe**| $12\,\text{Hz}$ desorientierender Weiß/Rot-Strobe + Spiegelflash bei Alarmauslösung | `theft_strobe_enabled` | `true` |
| **`0x05`** | **Konvoi- / Follow-Me-Puls**| Sanft pulsierendes Wischlicht für Tourguides und Besenfahrzeuge | `convoy_marker_enabled` | `false` |
| **`0x06`** | **Drängler-Abstandswarner** | Nach innen laufender Warn-Wisch bei extremem Auffahren ($d < 3\,\text{m}, v > 50$) | `tailgating_guard_enabled` | `false` |
| **`0x07`** | **Standlicht (Astro-Dim)** | Sanftes rotes Positionslicht (18%-50% PWM, tageszeitabhängig gedimmt via Solar-Engine) | `ambient_glow_enabled` | `true` |

* **PWA & Lenkerbedienung:** Jedes Makro kann in der PWA unter *Beleuchtung & Sicherheit* geschaltet und getestet werden. Im Stand ($v = 0\,\text{km/h}$) startet 4-maliges Tippen der Harley TRIP-Taste oder des Front-Node PTT-Tasters den POST-Diagnoselauf für 10 Sekunden.

---

## 11. PCBA 09 / 10: OMM Universal Tri-Band & 2.4 GHz Autonomes Intercom-Modul (`openmotorbridge_omm_ucs`)

Die Platinen **`PCBA 09`** und **`PCBA 10`** nutzen dasselbe vereinheitlichte $60{,}0 \times 30{,}0 \times 1{,}0\,\text{mm}$ Layout für das OpenMotorMesh (OMM) UCS-System ($68{,}0 \times 36{,}0 \times 16{,}0\,\text{mm}$ Gehäuse mit **1000-mAh-LiPo-Akku `Typ 603040 / 602840`**). Da jedes Bauteil von `PCBA 09` auf exakt denselben X/Y-Koordinaten sitzt wie auf `PCBA 10`, bildet `PCBA 10` die **Universal Tri-Band Einheitsplatine** (OMM 2.4 GHz Mesh + BT-Mesh/Bridge + 446 MHz Analog PMR446 & Digital DMR Tier I mit **100 % Software-Umschaltung & Kombimodi**), während `PCBA 09` derselben Platine als optionale 2.4-GHz-Bestückungsvariante (ohne `U3` / `J_RF`) entspricht.

![PCBA 09 OMM 2.4 GHz Intercom & UCS Modul Top 3D](../images/pcba/pcba09_omm_intercom_top_3d.png)
*Abbildung 7.9a: PCBA 09 Top 3D (Aktuelles Routing & Placement) – ESP32-C6 Host-MCU (U1), ES8388 Audio-Codec (U4), BQ24075 PMIC (U2), ME6211 3.3V LDO (U3/U5), IP67 USB-C (J1) und 4-Tasten-Reihe.*

![PCBA 09 OMM 2.4 GHz Intercom & UCS Modul Bottom 3D (Dual-Engine)](../images/pcba/pcba09_omm_intercom_bottom_3d.png)
*Abbildung 7.9b: PCBA 09 Bottom 3D (Dual-Engine OMB Lite) – 2-Pin LiPo-Header `BAT1` direkt unterhalb von `J1` USB-C (`Local X=3.45, Y=15.05`), dedizierter ESP32-PICO-V3-02 Bluetooth Classic/BLE Co-Prozessor (U5), Johanson 2450AT Chipantenne (ANT1) und 6-Pin Helm-Header `J_HELMET` rechts außen (`Local X=57.05, Y=14.70`).*

### 11.1 Technische Platinen-Kenndaten & Lagenaufbau
* **Abmessungen:** $60{,}0 \times 30{,}0 \times 1{,}0\,\text{mm}$ ($R = 2{,}5\,\text{mm}$ Kantenradius).
* **Lagenaufbau:** 2/4-Lagen FR-4 High-TG150, $1{,}0\,\text{mm}$ Materialstärke, $35\,\mu\text{m}$ Cu (1 oz), ENIG-Goldfinish (Electroless Nickel Immersion Gold).
* **Befestigung:** 4x M2-Montagelöcher ($\varnothing 2{,}2\,\text{mm}$) mit $52{,}0 \times 22{,}0\,\text{mm}$ Rastermaß für formschlüssige DIN 934 M2 Mutterntaschen im $68{,}0 \times 36{,}0 \times 16{,}0\,\text{mm}$ UCS-Gehäuse.

### 11.2 Bestückung & Schaltkreis-Architektur

1. **Host-Mikrocontroller (`U1`):**
   * **Espressif ESP32-C6-MINI-1U** (32-Bit RISC-V Single-Core @ 160 MHz, 512 kB SRAM, 4 MB Quad-SPI Flash, integrierte U.FL-Goldbuchse).
   * Unterstützt 2.4 GHz Wi-Fi 6 ($802.11\text{ax}$), IEEE 802.15.4 (deterministischer TDMA Mesh-Stack) und Bluetooth 5.3 LE / LE Audio LC3.
2. **Power-Management & Lade-IC (`U2`):**
   * **Texas Instruments BQ24075RGTR** (QFN-16 3x3mm) mit Dynamic Power Path Management (DPPM).
   * Unterbrechungsfreie Umschaltung zwischen USB-C 5V-Speisung (Bordnetz über Kassetten-Schlitten oder Powerbank) und dem internen **1000-mAh-LiPo-Akku (`Typ 603040 / 602840`, $40 \times 28 \times 6{,}0\,\text{mm}$, $3{,}7\,\text{Wh}$)** in $< 10\,\mu\text{s}$ ohne MCU-Reboot (13–18 h autarke Helmlaufzeit). Der interne Akku dient im Kassettenbetrieb als unterbrechungsfreie Stromversorgung (USV).
   * Einstellbarer Ladestrom ($500\,\text{mA}$), JEITA-konforme Temperaturüberwachung über NTC-Thermistor ($10\,\text{k}\Omega$). Im Helmbetrieb steuert die MCU bei schwachem Akku autonome Sprachansagen über den Codec `ES8388` ein (20 %: *„Battery low“*, 10 %: *„Battery critical“*, 5 %: *„Battery empty – shutting down“*).
3. **Audio-Frontend Stereo Codec (`U4`):**
   * **Everest Semi ES8388** (QFN-28 4x4mm): Ultra-Low-Power Stereo Audio Codec mit 24-Bit / 96 kHz I2S-Interface.
   * Getrennte linke und rechte Kopfhörer-Treiber ($2\times 45\,\text{mW}$ @ $16\,\Omega$ / $25\,\text{mW}$ @ $32\,\Omega$) für echten Stereo-Klang (A2DP-Musik, räumliche Navigationshinweise, LE Audio).
   * Rauscharmer Differenz-Mikrofon-Vorverstärker ($+0\dots +30\,\text{dB}$ Gain) mit programmierbarer interner `MICBIAS`-Erzeugung ($2{,}0\dots 2{,}8\,\text{V}$) für Schwanenhals- und Klebemikrofone.
4. **2.4-GHz-HF-Antennensystem & Dual-/Triple-Engine:**
   * **Host MCU (`U1`):** Nutzt direkt den werkseitig integrierten U.FL-Goldport auf dem `ESP32-C6-MINI-1U` Modul.
   * **Helm-Default:** Im Helmbetrieb wird die ultrakompakte Stummelantenne bzw. interne FPC-Antenne genutzt.
   * **Bluetooth Co-Prozessor (`U5/U6`):** Der `ESP32-PICO-V3-02` arbeitet auf eine eigene Johanson 2450AT Keramik-Chipantenne (`ANT1`, SMD 3216) für Nahfeld-Kopplungen zum Smartphone, Cardo/Sena-Bridge oder Cockpit-Display.
5. **Bedienung & Sensorik:**
   * 4x taktile IP67-Mikrotaster (`SW1` bis `SW4`, C&K KMT0 / Alps SKRK) auf `F.Cu`.
   * 1x RGB Status-LED (`D1`, WS2812B-2020) zur Einkopplung in den Gehäuse-Lichtleiter.
6. **Schnittstellen & Symmetrische Steckverbinder-Anordnung (`B.Cu`):**
   * `J1`: Wasserdichte IP67 USB-C Buchse (16-Pin) auf `F.Cu` bündig an der linken Stirnkante (`X=73.50, Y=100.00`) mit USBLC6-2SC6 TVS-ESD-Schutzarray (Laden unterwegs via Powerbank/Front-Node, WebUSB DFU Flashing, Kassetten-Einschubkontakt).
   * **`BAT1`: 2-polige JST-SH Micro-Buchse (`BM02B-SRSS-TB` Vertikal) auf `B.Cu` direkt unterhalb des USB-C Ports `J1` (`KiCad X=73.45, Y=100.05 mm` / `Local X=3.45, Y=15.05 mm`, `rot = -90°`)** zum **1S LiPo Pouch-Akku (1000 mAh `Typ 603040 / 602840`, $40 \times 28 \times 6{,}0\,\text{mm}$ mit integriertem PCM)**.
   * **`J_HELMET`: 6-Pin JST-SH 1.0mm SMD Vertikal-Header (`BM06B-SRSS-TB`) auf `B.Cu` symmetrisch gegenüber am rechten Platinenrand (`KiCad X=127.05, Y=99.70 mm` / `Local X=57.05, Y=14.70 mm`, `rot = +90°`)**. Führt reines, brummfreies Audio ins Helminnere. Zwischen `BAT1` und `J_HELMET` bleibt ein **komplett freier $48{,}0 \times 30{,}0\,\text{mm}$ Zentralbereich (`Local X = 6.0 .. 54.0 mm`)** für Transceiver & 1000-mAh-Akku, sodass beide Stecker zu 100 % unverdeckt bleiben.

### 11.3 Vollständige GPIO-Pinbelegung (ESP32-C6-MINI-1U)

> 📋 **PCBA 09 MCU-Pinout-Matrix:** Siehe [Anhang A – PCBA 09](appendix/A_pcba_pinouts.md#pcba-09) *(auto-generiert aus `data/pcba_pinouts.json`)*.

### 11.3.1 Sub-Chips (ES8388 Codec & BQ24075 Lader)

> 📋 **PCBA 09 Sub-Chip-Tabellen:** Siehe [Anhang A – PCBA 09](appendix/A_pcba_pinouts.md#pcba-09) *(auto-generiert aus `data/pcba_pinouts.json`)*.

### 11.4 Externe Steckverbinder (J1 USB-C & J2 Helm-Audio)

> 📋 **PCBA 09 Steckverbinder-Pinouts:** Siehe [Anhang A – PCBA 09](appendix/A_pcba_pinouts.md#pcba-09) *(auto-generiert aus `data/pcba_pinouts.json`)*.

#### 11.4.1 Detailbeschreibung Multi-Use USB-C (`J1`)

Der stirnseitige USB-C Port `J1` (`TYPE-C-31-M-12_IP67`) dient als universelle Schnittstelle für **Laden (5V Bordnetz / Powerbank)**, **WebUSB/DFU-Flashing** und die **digitale USB-Audio-Anbindung** im Kassetten-Schlitten (`PCBA 03`):

| USB-C Pins | Netzname | Signal-Typ | Funktion & Kassetten-Verbindung (`J_AUDIO_PWR`) |
| :---: | :--- | :--- | :--- |
| **A1, B12, A12, B1, SH** | `GND` / `PGND` | Power Ground | Pin 1 Kassetten-Header `J_AUDIO_PWR` & Schirmung: Führt Lade- & Betriebs-Rückstrom |
| **A4, B9, A9, B4** | `VBUS_5V` | Power In (+5V) | Pin 2 Kassetten-Header `VCC_5V_PROT` & USB-Ladekabel: 5V Speisung & BQ24075 USV-Ladung |
| **A6, B6 (`DP1`, `DP2`)** | `USB_DP` | USB 2.0 PHY | Pin 7 Kassetten-Header `AUDIO_IO_P` $\rightarrow$ ESP32-C6 GPIO 13 (via TVS `D2`): **Digital-Audio USB D+ & WebUSB** |
| **A7, B7 (`DN1`, `DN2`)** | `USB_DN` | USB 2.0 PHY | Pin 8 Kassetten-Header `PTT_USB_N` $\rightarrow$ ESP32-C6 GPIO 12 (via TVS `D2`): **Digital-Audio USB D- & WebUSB** |
| **A5 (`CC1`)** | `CC1` | USB-C UFP | $5{,}1\,\text{k}\Omega$ Pull-Down nach GND (UFP Sink-Erkennung für Standard 5V Speisung) |
| **B5 (`CC2`)** | `CC2` | USB-C UFP | $5{,}1\,\text{k}\Omega$ Pull-Down nach GND (UFP Sink-Erkennung für Standard 5V Speisung) |
| **A8, B8 (`SBU1`, `SBU2`)** | `NC` | Nicht belegt | Frei / Nicht beschaltet (Analogaudio verbleibt 100 % auf `J_HELMET` auf B.Cu) |

> [!NOTE]
> **Digitales USB-Audio statt analoger Wandlung:**
> Im Kassettenbetrieb am Bike wird das Audiosignal zwischen der Host-MCU auf `PCBA 03` und dem OMM-Modul (`PCBA 09`) rein digital als USB-Audiostream (UAC / ESP-USB-Serial) über `USB_DP` und `USB_DN` übertragen. Es finden im Kassetten-Einschub keinerlei verlustbehaftete D/A- oder A/D-Wandlungen statt; Common-Impedance-Brummschleifen sind physikalisch ausgeschlossen. Analoges Audio für Helmlautsprecher und Mikrofon wird ausschließlich über den separaten Header `J_HELMET` (Platinenunterseite) geführt.

### 11.5 Belegung des 6-Pin Internen Helm-Audio & PTT Steckverbinders (`J_HELMET`)

Der auf der Platinenunterseite (`B.Cu`) platzierte 6-polige Header `J_HELMET` (JST-SH 1.0 mm, LCSC `C136657`) führt alle analogen Audio- und Steuersignale für den Helmeinsatz heraus. Durch die strikte Trennung von 5V Ladespannung (verbleibt ausschließlich auf USB-C `J1`) ist die Verbindung zu 100 % brumm- und störungsfrei:

| Pin # | Netzname (KiCad / Funktion) | Signal-Typ | Ziel / Helm-Headset Peripherie | Elektrische Spezifikation |
| :---: | :--- | :--- | :--- | :--- |
| **1** | **`AUDIO_OUT_L`** (`HP_OUT_L`) | Audio Out | Linker Helmlautsprecher (Tip 3.5mm Klinke) | ES8388 `LOUT1`, $45\,\text{mW}$ @ $16\,\Omega$, AC-gekoppelt |
| **2** | **`AUDIO_OUT_R`** (`HP_OUT_R`) | Audio Out | Rechter Helmlautsprecher (Ring 3.5mm Klinke) | ES8388 `ROUT1`, $45\,\text{mW}$ @ $16\,\Omega$, AC-gekoppelt |
| **3** | **`AGND_SPK`** | Audio Ground | Lautsprecher-Masse (Sleeve 3.5mm Klinke) | Stromlose Analogmasse ($I = 0\,\text{mA}$), kein Ladestrom |
| **4** | **`VOICE_IN`** (`MIC_IN+`) | Audio In | Mikrofon-Kapsel (2-Pin Micro-JST Pin 1) | ES8388 `MIC1P` mit programmierbarem `MICBIAS` (2.2V) |
| **5** | **`AGND_MIC`** | Mic Ground | Mikrofon-Rückleitung (2-Pin Micro-JST Pin 2) | Getrennte, rauscharme Vorverstärker-Masse |
| **6** | **`BTN_1`** (`BTN_PTT`) | Digital In | Helm-PTT-Taster / Kinn-Klicker | ESP32-C6 GPIO 2, interner $45\,\text{k}\Omega$ Pullup, schaltet gegen GND |

---

## 12. PCBA 10: OMM Universal Tri-Band (2.4 GHz Mesh + BT-Mesh/Bridge + 446 MHz PMR/DMR) Intercom-Modul (`openmotorbridge_omm446_ucs`)

Die Platine **`PCBA 10`** ist das vereinheitlichte **Universal Tri-Band Open-Source-Hardwaremodul** (Shared 4-Layer PCB mit `PCBA 09`), das sämtliche Komponenten von `PCBA 09` (2.4 GHz OMM-Mesh auf `U1` + Bluetooth Classic/BLE Co-Prozessor `U6` auf `F.Cu` neben `ANT1`) auf exakt denselben X/Y-Koordinaten enthält und zusätzlich den lizenzfreien Jedermannfunk im 446-MHz-Band (`U3` **NiceRF DMR818S** + `J3` U.FL) bestückt. Auf `PCBA 09` bleiben `U3` und `J3` einfach unbestückt (DNP). Damit erfolgt die Umschaltung zwischen **OMM 2.4 GHz Mesh**, **BT-Mesh / Bridge**, **446 MHz Analog PMR446**, **446 MHz Digital DMR Tier I/II** sowie simultanen **Kombimodi** zu **100 % rein per Software**:
* **Formfaktor-Gleichheit:** Exakt identische Außenmaße ($60{,}0 \times 30{,}0 \times 1{,}0\,\text{mm}$) und Montagepunkte wie `PCBA 09` im $68{,}0 \times 36{,}0 \times 16{,}0\,\text{mm}$ ECE 22.06 UCS-Gehäuse.
* **Universal-Einsatz:** Passt mechanisch und elektrisch sowohl in standardisierte ECE 22.06 UCS-Helmmulden als auch in den Kassetten-Schlitten (`PCBA 03`) am Motorrad.
* **Tri-Band HF-Funk:** 2.4 GHz OMM HD-Mesh (`U1`), Bluetooth Classic HFP/A2DP/Bridge (`U6` auf `F.Cu`), Analog-FM (16 PMR446 Kanäle, CTCSS/DCS) und Digital-DMR Tier I/II (16 digitale Kanäle, TDMA 4FSK, glasklare Sprache ohne Rauschen auf `U3`).

![PCBA 10 OMM 446 PMR446 Intercom Modul Top 3D](../images/pcba/pcba10_omm446_intercom_top_3d.png)
*Abbildung 7.10a: PCBA 10 Top 3D (Aktuelles Routing & Placement) – ESP32-C6 Host-MCU (U1), ESP32-PICO-V3-02 Bluetooth Co-Prozessor (U6) direkt neben Johanson 2450AT Chipantenne (ANT1), ES8388 Audio-Codec (U4), BQ24075 PMIC (U2), ME6211C33M5G 3.3V LDO (U5), IP67 USB-C (J1), U.FL Buchse (J3) und 4-Tasten-Reihe.*

![PCBA 10 OMM 446 PMR446 Intercom Modul Bottom 3D](../images/pcba/pcba10_omm446_intercom_bottom_3d.png)
*Abbildung 7.10b: PCBA 10 Bottom 3D (Universal Tri-Band: NiceRF DMR818S) – 2-Pin LiPo-Header `BAT1` direkt unter `J1` USB-C (`Local X=3.45, Y=15.05`), NiceRF DMR818S 20-Pin SMD Transceiver (`U3`, $39{,}5 \times 24{,}0\,\text{mm}$) im freien Zentralfach und 6-Pin Helm-Header `J_HELMET` rechts außen (`Local X=57.05, Y=14.70`).*

### 12.1 Technische Platinen-Kenndaten & Lagenaufbau
* **Abmessungen:** $60{,}0 \times 30{,}0 \times 1{,}0\,\text{mm}$ ($R = 2{,}5\,\text{mm}$ Kantenradius).
* **Lagenaufbau:** 4-Lagen FR-4 High-TG150, $1{,}0\,\text{mm}$ Materialstärke, $35\,\mu\text{m}$ Cu (Außenlagen) / $17{,}5\,\mu\text{m}$ Cu (Innenlagen für GND-Shielding und Power-Planes), ENIG-Goldfinish.
* **Befestigung:** 4x M2-Montagelöcher ($\varnothing 2{,}2\,\text{mm}$) mit $52{,}0 \times 22{,}0\,\text{mm}$ Rastermaß für formschlüssige DIN 934 M2 Mutterntaschen im $68{,}0 \times 36{,}0 \times 16{,}0\,\text{mm}$ 3D-Druck-Gehäuse.

### 12.2 Bestückung & Schaltkreis-Architektur

1. **Dual-Mode 446-MHz-Funktransceiver-Modul (`U3`):**
   * **NiceRF DMR818S** (20-Pin SMD Transceiver-Modul, $39{,}5 \times 24{,}0 \times 3{,}5\,\text{mm}$, $4{,}50\,\text{mm}$ Pin-Raster, $3{,}3\text{–}5{,}0\,\text{V}$ direkt an `SYS_PWR`):
     * **Analog PMR446:** 16 Kanäle ($446{,}00625\dots 446{,}19375\,\text{MHz}$), $12{,}5\,\text{kHz}$ Kanalraster, 38 CTCSS-Subtöne und 83 DCS-Digitalcodes.
     * **Digital DMR Tier I/II:** ETSI TS 102 361-1 konform, 2-Slot TDMA 4FSK Modulation, Color Code 0–15, Direktmodus (DMO) ohne Repeater (kompatibel zu Midland D10).
   * **Dual-Power Umschaltung (Software-gesteuert via Binärbefehl `0x17`):**
     * **0,5 W ERP (Low / PMR446-konform & Helm-Modus):** Gesetzliches PMR446-Limit für den lizenzfreien Betrieb (Reichweite ca. 2–4 km).
     * **2,0 W ERP (High / Export & Off-Road Pod-Modus):** Maximale Modul-Ausgangsleistung über CMD `0x17` für abgesetzte Fahrzeugantennen im Kassetten-Pod.
2. **Host-Mikrocontroller, 2.4 GHz Mesh-Engine & Steuer-MCU (`U1`):**
   * **Espressif ESP32-C6-MINI-1U** (32-Bit RISC-V Single-Core @ 160 MHz):
     * Betreibt das **2.4 GHz OMM HD-Mesh** (Wi-Fi 6 / 802.15.4 TDMA) über den integrierten U.FL-Port und steuert parallel das **NiceRF DMR818S** per UART (57600 Bd Binärprotokoll `0x68`: Frequenz, CTCSS/CDCSS, DMR Color Code, Squelch, RF Power `0x17`, `CS` Sleep/Wake, `SPKEN` Voice Detect).
     * Unterstützt WebUSB DFU Flashing und digitales USB-Audio über den USB-C Port.
3. **Power-Management mit unterbrechungsfreier 1000-mAh-USV (`U2`):**
   * **Texas Instruments BQ24075RGTR** mit Dynamic Power Path Management (DPPM).
   * Ermöglicht das **Laden während des Betriebs** über USB-C (5V Bordnetz / Powerbank) bei gleichzeitig stabiler 3.3V- und PA-Speisung.
   * Fällt die externe 5V-Versorgung ab (z. B. Zündung aus oder Kassettenwechsel), übernimmt der interne **1000-mAh-LiPo-Akku (`Typ 603040 / 602840`, $40 \times 28 \times 6{,}0\,\text{mm}$, $3{,}7\,\text{Wh}$)** unterbrechungsfrei in $< 10\,\mu\text{s}$ als USV (**13–18 Stunden** autarke Helmlaufzeit).
4. **Audio-Frontend Stereo Codec (`U4`):**
   * **Everest Semi ES8388**: Verarbeitet und mischt die Audio-Signale von 2.4 GHz Mesh (`U1` I2S), Bluetooth (`U6`) und DMR818S (`U3`: `RIN2` Pin 21 ← `LINE_OUT`, `ROUT2` Pin 14 → `MIC_IN`) vollduplex.
   * Stereo Headphone-Verstärker für Helm-Lautsprecher (`LOUT1` Pin 12 / `ROUT1` Pin 11).
   * Mikrofon-Eingang (`LIN1` Pin 24) mit zuschaltbarem Windgeräuschfilter und integriertem Noise-Gate.
5. **Tri-Band Antennensystem (Twin-SMA an $+X$-Stirnseite bei $Y=12{,}5\,\text{mm}$ & $Y=23{,}5\,\text{mm}$):**
   * **2.4 GHz OMM-Mesh-Pfad (`SMA_24G` bei $Y = 12{,}5\,\text{mm}$, $Z = 10{,}5\,\text{mm}$):** Nutzt den integrierten U.FL-Port auf dem `ESP32-C6-MINI-1U` (`U1`) über ein $50\,\text{mm}$ Koax-Pigtail zur ersten IP67 SMA-Bulkhead-Buchse in der Trennebene ($38\,\text{mm}$ 2.4-GHz-Stummelantenne am Helm bzw. Pod-Antenne).
   * **PMR/DMR 446-MHz-Pfad (`SMA_446` bei $Y = 23{,}5\,\text{mm}$, $Z = 10{,}5\,\text{mm}$):** Der HF-Ausgang (`U3.7 ANT`) des NiceRF DMR818S speist die direkt daneben platzierte U.FL-Buchse `J3` (`F.Cu`, $X = 115{,}5, Y = 86{,}5\,\text{mm}$). Ein zweites $50\,\text{mm}$ Koax-Pigtail führt ohne Leitungskreuzung zur zweiten IP67 SMA-Bulkhead-Buchse ($48\,\text{mm}$ 446-MHz-Stummelantenne am Helm bzw. 446-MHz-Pod-Antenne). Beide SMA-Buchsen sitzen fest in der Unterschale (100 % kabelloser Deckel beim Aufschrauben) und ragen bei $Z = 10{,}5\,\text{mm}$ frei über den UCS-Helmschachtrand ($Z = 5{,}2\,\text{mm}$) hinaus.
   * **Bluetooth Co-Prozessor (`U6` auf `F.Cu`):** Der `ESP32-PICO-V3-02` sitzt direkt neben seiner Johanson 2450AT Keramik-Chipantenne (`ANT1`) auf der Platinenoberseite für Nahfeld-Kopplungen und Cardo/Sena-Bridge.
6. **Bedienelemente & Symmetrische Steckverbinder-Anordnung (`B.Cu`):**
   * 4x taktile Mikrotaster (`SW1` bis `SW4`): PTT / MFB, Mode (Software-Umschaltung 2.4G / BT / Analog PMR / DMR / Kombi), Ch+/Vol+, Ch-/Vol-.
   * 1x WS2812B-2020 RGB Status-LED (`D1`, RX Grün, TX Rot, DMR Blau, Mesh Cyan, Chg Gelb).
   * `J1`: Wasserdichte IP67 USB-C Buchse (16-Pin, inkl. 2× 5.1 kΩ `Rd` `R1`/`R2`) auf `F.Cu` (`X=73.50, Y=100.00`) für 5V Laden, WebUSB DFU und Kassetten-Einschub.
   * **`BAT1`: 2-polige JST-SH Micro-Buchse (`BM02B-SRSS-TB` Vertikal) auf `B.Cu` direkt unterhalb des USB-C Ports `J1` (`KiCad X=73.45, Y=100.05 mm` / `Local X=3.45, Y=15.05 mm`, `rot = -90°`)** zum **1S LiPo Pouch-Akku (1000 mAh `Typ 603040 / 602840`, $40 \times 28 \times 6{,}0\,\text{mm}$ mit integriertem PCM)**.
   * **`J_HELMET`: 6-Pin JST-SH 1.0mm SMD Vertikal-Header (`BM06B-SRSS-TB`) auf `B.Cu` symmetrisch gegenüber am rechten Platinenrand (`KiCad X=127.05, Y=99.70 mm` / `Local X=57.05, Y=14.70 mm`, `rot = +90°`)** – identische Belegung und Platzierung wie PCBA 09. Beide Stecker auf `B.Cu` liegen außerhalb des $48{,}0 \times 30{,}0\,\text{mm}$ Zentralfachs (`Local X = 6.0 .. 54.0 mm`) und bleiben zu 100 % frei zugänglich.

### 12.3 Vollständige GPIO-Pinbelegung (ESP32-C6 zu DMR818S & Peripherie)

> 📋 **PCBA 10 MCU-Pinout-Matrix:** Siehe [Anhang A – PCBA 10](appendix/A_pcba_pinouts.md#pcba-10) *(auto-generiert aus `data/pcba_pinouts.json`)*.

### 12.3.1 Sub-Chips (NiceRF DMR818S & ES8388 Codec)

> 📋 **PCBA 10 Sub-Chip-Tabellen:** Siehe [Anhang A – PCBA 10](appendix/A_pcba_pinouts.md#pcba-10) *(auto-generiert aus `data/pcba_pinouts.json`)*.

### 12.4 Externe Steckverbinder (J1 USB-C & J2 Helm-Audio)

> 📋 **PCBA 10 Steckverbinder-Pinouts:** Siehe [Anhang A – PCBA 10](appendix/A_pcba_pinouts.md#pcba-10) *(auto-generiert aus `data/pcba_pinouts.json`)*.

#### 12.4.1 Detailbeschreibung Multi-Use USB-C (`J1`)

Identisch beschaltet wie bei PCBA 09: Dient als universelle Schnittstelle für **Laden (5V Bordnetz / Powerbank)**, **WebUSB/DFU-Flashing** und den **Kassetten-Einschubkontakt** im Smart Cartridge (`PCBA 03`).

### 12.5 Belegung des 6-Pin Internen Helm-Audio & PTT Steckverbinders (`J_HELMET`)

Der Header `J_HELMET` auf `B.Cu` ist **100 % anschlusskompatibel zu PCBA 09**:

| Pin # | Netzname (KiCad / Funktion) | Signal-Typ | Ziel / Helm-Headset Peripherie | Elektrische Spezifikation |
| :---: | :--- | :--- | :--- | :--- |
| **1** | **`AUDIO_OUT_L`** (`HP_OUT_L`) | Audio Out | Linker Helmlautsprecher (Tip 3.5mm Klinke) | ES8388 `LOUT1`, $45\,\text{mW}$ @ $16\,\Omega$, AC-gekoppelt |
| **2** | **`AUDIO_OUT_R`** (`HP_OUT_R`) | Audio Out | Rechter Helmlautsprecher (Ring 3.5mm Klinke) | ES8388 `ROUT1`, $45\,\text{mW}$ @ $16\,\Omega$, AC-gekoppelt |
| **3** | **`AGND_SPK`** | Audio Ground | Lautsprecher-Masse (Sleeve 3.5mm Klinke) | Stromlose Analogmasse ($I = 0\,\text{mA}$), kein Ladestrom |
| **4** | **`VOICE_IN`** (`MIC_IN+`) | Audio In | Mikrofon-Kapsel (2-Pin Micro-JST Pin 1) | ES8388 `MIC1P` mit programmierbarem `MICBIAS` (2.2V) |
| **5** | **`AGND_MIC`** | Mic Ground | Mikrofon-Rückleitung (2-Pin Micro-JST Pin 2) | Getrennte, rauscharme Vorverstärker-Masse |
| **6** | **`BTN_1`** (`BTN_PTT`) | Digital In | Helm-PTT-Taster / Kinn-Klicker | ESP32-C6 GPIO 2, interner $45\,\text{k}\Omega$ Pullup, schaltet gegen GND |
