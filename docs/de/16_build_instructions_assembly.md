# 16 - Bauanleitung, Verkabelung & Fahrzeug-Installation

Dieses Dokument ist die vollständige, praxisorientierte Schritt-für-Schritt-Bauanleitung für den Zusammenbau und die fahrzeugspezifische Montage eines kompletten **OpenMotorBridge (v10.0 Native USB-PD & Edge-AI Generation)** Gesamtsystems.

---

## 1. Übersicht des Gesamtkits (Was wird gebaut?)

Ein vollständiges OpenMotorBridge-Fahrzeugkit der Generation v10.0 verzichtet vollständig auf fehleranfällige UWB-Nahbereichsfunkstrecken, Motorschlitten und Kassetten-Servos. Stattdessen setzt es auf die **Zwei-Kabel-Architektur der Zentralbox**, einen **robusten 4-Draht Automotive USB-PD & USB 2.0 Bus (`VBUS`, `GND`, `D+`, `D-`)** mit bis zu 60 W am Front-Knoten und 30 W je Koffer-Pod, kombiniert mit dem **ESP32-S31** (Dual-Core 320 MHz RISC-V mit 128-bit SIMD AI-Beschleuniger für On-Device Sprach-/Audioerkennung), den **3× Feasycom `FSC-BT802`** Bluetooth-5.1-Audio-Transceivern (Phone-Link `U9`, Fahrerhelm `U13`, Soziushelm `U14`) und **2 mechatronischen Kaltstart-Drückern** je Pod:

```text
                      +-------------------------------------------------------------+
                      |               1x ZENTRALE MAIN BOX (IP67)                   |
                      |            (Unter der Sitzbank / Batteriebrücke)            |
                      |    * Hauptrechner: ESP32-S31 (Dual-Core RISC-V @ 320 MHz,   |
                      |      128-bit SIMD AI-Audio-Engine, Native USB 2.0 480 Mbps) |
                      |    * 3x FSC-BT802: Phone (U9), Fahrer (U13), Sozius (U14)   |
                      |    * Notfunk/SOS: SX1262 LoRa 868/869 MHz (Taoglas FXP895)  |
                      |    * USV-Puffer: 2.200 mAh LiPo mit Molex Micro-Fit 3.0     |
                      +--+---------------------------------------+------------------+
                         |                                       |
                         | [J1]                                  | [J_PERIPH]
                         v                                       v
                KABEL 1 (Bordnetz & CAN)                KABEL 2 (OMB Peripherie-Bus)
                Deutsch DTM06-6S (IP68)                 16-Pin Automotive Header (IP68)
                * Pin 1: KL30 (+12V Dauerplus)          * Strang 1 (1.5 m): Front-Node (60W PD + USB 2.0)
                * Pin 2: KL15 (Zündungsplus)            * Strang 2 (1.0 m): Pod 1 Links (30W PD + USB 2.0)
                * Pin 3: GND (Masse)                    * Strang 3 (1.0 m): Pod 2 Rechts (30W PD + USB 2.0)
                * Pin 4..5: CAN_H / CAN_L               * Strang 4 (0.5 m): Heck-Radar MR20 (12V geschaltet)
                * Pin 6: SHIELD                         |
        +-----------------------+-----------------------+-----------------------+
        |                       |                       |                       |
        v Strang 2 (30W PD)     v Strang 3 (30W PD)     v Strang 4 (12V)        v Strang 1 (60W PD)
+-------------------+   +-------------------+   +-------------------+   +-------------------------------+
| 4-Pin Magnet-     |   | 4-Pin Magnet-     |   | 1x HECK-RADAR 2.0 |   | 1x FRONT-KNOTEN & COCKPIT-HUB |
| Abreißkupplung    |   | Abreißkupplung    |   | (Kennzeichenträger|   | (Handlebar Riser / Nacelle)   |
| (HytePro M411)    |   | (HytePro M411)    |   |  Wheeltec MR20    |   | * 60W USB-PD Engine (SC8721/  |
+---------+---------+   +---------+---------+   |  77 GHz Radar     |   |   SC8102, Phone, GPS, Cams)   |
          |                       |             |  PCBA 08 Sub-MCU  |   | * Schnapp-Sensor-Puck (SAM-   |
          v Koffer-Durchführung   v Koffer-Durchf.|  36x Warn-LEDs)   |   |   M10Q, TMP117, OPT3001,      |
+-------------------+   +-------------------+   +-------------------+   |   Knowles MEMS Wind-Mic)      |
| 1x POD 1 LINKS    |   | 1x POD 2 RECHTS   |                           +---------------+---------------+
| (Hartschalenkoffer|   | (Hartschalenkoffer|                                           |               |
|  Lid-Dock)        |   |  Lid-Dock)        |                           +---------------+               v
| * 2x Kaltstart-   |   | * 2x Kaltstart-   |                           | 2x UNDER-PERCH|   +---------------+
|   Hubmagnete JF-  |   |   Hubmagnete JF-  |                           | SPIEGEL-PODS  |   | 1x HANDSCHUH- |
|   0530B (15-85mm  |   |   0530B (15-85mm  |                           | (Li & Re)     |   | FACH LADEBUCHT|
|   Universalschl.) |   |   Universalschl.) |                           | * L: PTT      |   | * 15W Qi-Puck |
| * 30W Koffer-USB- |   | * 30W Koffer-USB- |                           | * R: Cam-Tag  |   | * 30W USB-C PD|
|   Ladedose PD     |   |   Ladedose PD     |                           | * Bilaterale  |   | * FSC-BT802   |
| * PCBA 03 Smart-  |   | * PCBA 03 Smart-  |                           |   BSD-LEDs    |   |   Audio-Bridge|
|   Gateway (Sena/  |   |   Gateway (Sena/  |                           +---------------+   | * Reine DC-   |
|   Cardo/OMM/Midl) |   |   Cardo/OMM/Midl) |                                               |   Speisung    |
+-------------------+   +-------------------+                                           +---------------+
```

---

## 2. Bereitstellung vor Montagebeginn (Pre-Assembly Checklist)

> [!TIP]
> **100 % lötkolbenfreie Montage (IKEA-Prinzip) & Native USB-DFU:**  
> Alle 3D-Druckteile (`.scad` / `.stl`) wurden mit definierten Toleranzen ($+0{,}15\,\text{mm}$ für HP MJF PA12 bzw. ASA/PET-CF) konstruiert. Auf das fehleranfällige Einschmelzen von Gewindebuchsen (Ruthex) wurde im gesamten System konsequent verzichtet: Alle Verschraubungen nutzen formschlüssige **DIN 934 Sechskant-Mutterntaschen** (einfach von Hand einlegen). Selbstschneidende Gewinde in Kunststoff sind verboten.  
> **Native USB-DFU & Dual-Power Input:** Alle Controller (`ESP32-S31`, `ESP32-C5`, `ESP32-C6`, `ESP32-C3`) werden zentral verwaltet. Die Zentralbox unterstützt **Dual-Power Input (`LM66100` Ideal-Diode OR-ing)**: Auf der Werkbank reicht für Logik, Konfiguration und das **Zentrale Bus-DFU (Firmware-Update aller Bus-Knoten)** ein normales **5V USB-C Kabel an `J3`** (PC USB-Port oder Smartphone-Netzteil). Für den 60W/30W Hochlast-Test der 12V-Buszweige und Hubmagnete wird zusätzlich 12V DC an `J1` angelegt.

Alle Einzelteile, Platinen-Bestelldaten und COTS-Zukauflisten sind detailliert in **[Kapitel 15: Stücklisten & SMT-Fertigungsdaten](15_bom_manufacturing.md)** aufgeführt. Vor Montagebeginn sicherstellen, dass folgende Baugruppen bereitliegen:

* [ ] **3D-Druckteile (MJF PA12 schwarz oder FDM ASA/PET-CF):**
  * **1x Main Box (v10 Dual-Rail Monocoque):** Monolithische Monocoque-Wanne mit Dämpferdomen ([`000_monocoque_tub.stl`](../../hardware/cad/stl/01_main_box/000_monocoque_tub.stl)), einschiebbarer Zwischenboden mit LiPo-Bett und Antennennestern ([`010_slide_tray.stl`](../../hardware/cad/stl/01_main_box/010_slide_tray.stl)), 100 % kabelfreier L-Schiebedeckel mit Slam-to-Shut Heckwand ([`020_slide_lid.stl`](../../hardware/cad/stl/01_main_box/020_slide_lid.stl)).
  * **2x Koffer-Pods v10.0:** Monocoque Pod-Wannen mit fester $14{,}0\,\text{mm}$ Rückwand und optionalem SMA-Antennendurchbruch ([`002_pod_housing_base.stl`](../../hardware/cad/stl/02_pod_base/002_pod_housing_base.stl)), 2x eingelegte TPU/EPDM Spritzschutzklappe / Dry-Flap ($48 \times 56\,\text{mm}$, [`011_pod_slide_tray.stl`](../../hardware/cad/stl/02_pod_base/011_pod_slide_tray.stl)), 2x L-förmiger Slide-in Deckel mit integrierter Deckelrückwand und PA12 U-Joch Verriegelung mit nach unten greifenden **PA12-Plastikkrallen** ([`021_pod_slide_lid.stl`](../../hardware/cad/stl/02_pod_base/021_pod_slide_lid.stl)).
  * **2x Universelle Aktuator-Querstreben (wandgeführt in `Rail 1`):** ([`012_universal_actuator_slide_bracket.stl`](../../hardware/cad/stl/02_pod_base/012_universal_actuator_slide_bracket.stl)) mit zwei unabhängigen, in den Seitenwand-C-Nuten (`Rail 1`, $Z = 21{,}5\dots 24{,}5\,\text{mm}$) geführten Querstreben (15–85 mm Einstellbereich), bündigen `DIN 7991` Senkkopfschrauben und hinteren EPDM-Dichtstopfen.
  * **1x Front-Knoten Riser-Gehäuse (v10 Monocoque):** Monocoque-Unterwanne ([`001_front_node_monocoque_tub.stl`](../../hardware/cad/stl/04_front_node/001_front_node_monocoque_tub.stl)) mit 4-in-1 Montageboden / Riser-Klemmschelle ([`front_node_fairing_tube_clamp.stl`](../../hardware/cad/stl/04_front_node/front_node_fairing_tube_clamp.stl)), L-Schiebedeckel mit 2.4/5 GHz Antennen-Clips und Sensor-Puck-Rastdock ([`020_front_node_slide_lid.stl`](../../hardware/cad/stl/04_front_node/020_front_node_slide_lid.stl)) sowie TPU-Kabeltüllen ([`front_node_cable_glands_tpu.stl`](../../hardware/cad/stl/04_front_node/front_node_cable_glands_tpu.stl)).
  * **1x Modulares Schnapp-Sensor-Puck ($38 \times 38 \times 15\,\text{mm}$ Gehäuse mit $\varnothing\,28 \times 14\,\text{mm}$ Dom):** ([`sensor_puck_environmental.stl`](../../hardware/cad/stl/04_front_node/sensor_puck_environmental.stl) / [`sensor_puck_top.stl`](../../hardware/cad/stl/05_accessories/sensor_puck_top.stl) & [`sensor_puck_bottom.stl`](../../hardware/cad/stl/05_accessories/sensor_puck_bottom.stl)) passgenau für `PCBA 05D` (34 x 34 mm, SAM-M10Q GNSS, TMP117, OPT3001).
  * **2x Symmetrische Under-Perch Spiegel-Pods (Links & Rechts):** Formschöne Halterungen zur Montage unter beiden Spiegelschrauben ([`under_perch_mirror_pod.stl`](../../hardware/cad/stl/05_accessories/under_perch_mirror_pod.stl)) mit Führung für taktilen Taster (`PCBA 05C`, Links: PTT; Rechts: Cam-Highlight) und LED-Linsentrichter für bilaterale Totwinkel-Warnanzeige (BSD).
  * **1x Universelle Cockpit-/Handschuhfach Schnellladung:** SW3526-gespeiste Ladeleitung (30W USB-PD / 5V BC1.2 Dual-Mode) vom Front-Node `J4`, wahlweise für den Quad Lock Wireless Head am Lenker (BMW), einen flachen Qi-Puck im Handschuhfach (Harley) oder direktes kabelgebundenes Schnellladen von Smartphones und 5V-Legacy-Zubehör.
  * **1x Heck-Radar Halterung & Dämpfung:** MR20 Radar-Gehäuse ([`radar_mr20_housing.stl`](../../hardware/cad/stl/05_accessories/radar_mr20_housing.stl)) mit Schwerlast-Neigegelenk ([`radar_swivel_tilt_cradle.stl`](../../hardware/cad/stl/02_pod_base/radar_swivel_tilt_cradle.stl)), 1x EPDM-Schwingungsdämpfer-Pad ([`radar_vibration_damping_pad.stl`](../../hardware/cad/stl/02_pod_base/radar_vibration_damping_pad.stl), $58 \times 40 \times 2{,}0\,\text{mm}$ Shore 60A/70A EPDM bzw. TPU 85A), Kennzeichenträger ([`radar_license_plate_bracket.stl`](../../hardware/cad/stl/02_pod_base/radar_license_plate_bracket.stl)) und integriertem Schmutzfänger (Roost-Deflector).
* [ ] **Vollautomatisch bestückte Platinen (SMT-gefertigt, alle 10 aktiven PCBAs):**
  * **1x PCBA 01 (Zentralbox):** Host-Platine mit **ESP32-S31-WROOM-1U**, **3× Feasycom `FSC-BT802`** (U9 Smartphone Link, U13 Fahrer-Audio, U14 Sozius-Audio), Microchip USB2517I Hub, SX1262 LoRa 868/869 MHz, vertikalen SMD-Steckverbindern (Bordnetz `J1` Molex Micro-Lock Plus 1.25mm 6P, OMB Peripherie-Bus `J6` Molex Picoflex 1.27mm 16P, USV `J5` 4P, Status-LED `J4` 3P, Reserve `J7` 4P), Dual-Power Input (12V Bordnetz & 5V USB-C Service-Port `J3` mit LM66100 Ideal-Diode OR-ing) und DM3D MicroSD-Slot `J2`. *(Historisches UWB ist ersatzlos entfallen).*
  * **2x PCBA 03 (Koffer-Pod Gateway):** Universal-Schnittstellenplatine mit ESP32-C6-WROOM-1, 30W USB-PD Sink/Buck-Regler, Koffer-USB-C Ladeport, Intercom-Audio-Routing (Sena / Cardo / OMM / Midland), PTT-Tastung und `J_ACT` Header mit AO3400A MOSFETs für 2,0 s Kaltstart-Tastendruck.
  * **1x PCBA 05 (Front-Knoten Riser-Hub):** 4-Layer Kompakt-Platine ($82 \times 50\,\text{mm}$) mit ESP32-S31-WROOM-1U + FSC-BT802 Headunit-Bridge, 60W USB-PD Engine (TPS54302 + SW3526), `J_SENSOR_EXT` 8-Pin JST-GH Port für den Sensor-Puck und Zubehörspeisung (30W Handschuhfach Fast Charge, 15W dediziertes Motorrad-GPS Nav, 10W Cam-Lead).
  * **Handschuhfach Schnellladung (Ersatz PCBA 05B):** Qi-Ladepuck & USB-C Buchse (historisches 5-Port Hub `PCBA 05B` und CarPlay-Dongles entfallen ersatzlos).
  * **2x PCBA 05C (All-in-One Under-Perch Spiegel-Pod Platine):** Baugleiche 2-Layer Mini-Platinen ($18{,}25 \times 14{,}0\,\text{mm}$) für linken und rechten Spiegelfuß mit hochpräzisem Mikrotaster (Links: PTT; Rechts: Cam-Highlight) und ultraheller Amber-LED (BSD).
  * **1x PCBA 05D (Environmental Sensor-Puck):** 4-Layer Platine ($34 \times 34\,\text{mm}$) für SAM-M10Q GNSS, TMP117, OPT3001 und Bosch BMP390 Barometer (Knowles MEMS-Mikrofon `MK1` sitzt im Boden des Front-Nodes).
  * **1x PCBA 07 (Smart-Keyfob & LoRa Pager):** 4-Layer Platine ($38 \times 19\,\text{mm}$) mit ESP32-C3FH4, SX1262 LoRa, BQ51050B Qi-Empfänger und CUI CPT-9019S Piezo-Summer.
  * **1x PCBA 08 (Heck-Radar Sub-MCU):** 4-Layer 77 GHz Radar-Controller ($68 \times 28\,\text{mm}$) mit ESP32-C5-WROOM-1, TPS54302 und 36x Strobe-Warn-LEDs.
  * **Optional 1x PCBA 09 (OMM 2.4 GHz Transceiver) / 1x PCBA 10 (Midland PMR446 Bridge):** 4-Layer Funk-Erweiterungsplatinen ($56 \times 32\,\text{mm}$).
* [ ] **V4A Edelstahl-Normteile, Magnete & Aktuatoren (100 % lötfrei & schraubenlose Deckel):**
  * **4x Mini-Hubmagnete:** JF-0530B (12V DC, 300 mA, 10 mm Hub) mit aufgesteckten weichen Shore A50 Silikonkappen (2x pro Pod).
  * 4x DIN 7991 V4A M2.5 x 8 mm Senkkopfschrauben mit Innensechskant/Torx (bündig versenkt für berührungsfreien Lauf der Aktuator-Traversen unter dem Schiebedeckel).
  * 8x DIN 934 / DIN 985 M2.5 / M3 Edelstahlmuttern (Platinen-Mutterntaschen)
  * 6x DIN 934 M4 Muttern (Radar- & Riser-Klemmung)
  * 2x DIN 912 M4 x 14 mm Schrauben mit EPDM-Dämpfungsscheiben (vibrationsentkoppelte Gehäusebefestigung an Cradle)
  * 1x DIN 912 M5 x 25 mm Schraube + DIN 934 M5 Mutter (Formschluss-Arretierung des Hirth-Neigegelenks)
  * 8x M2.5 x 6 mm Platinenschrauben (Zentralbox & Front-Node; Gehäusedeckel selbst sind 100 % schraubenlos!)
  * 4x N52 Neodym-Magnete ($\varnothing 6 \times 2\,\text{mm}$ / $\varnothing 8 \times 3\,\text{mm}$) für die L-Slide-in Deckelverriegelung
  * 1x OMB Smart Keyfob (`PCBA 07`) mit integriertem N52 Entriegelungs-Gegenmagneten
* [ ] **Dichtungen, Pufferakku & Antennen:**
  * Silikon-Rundschnur Ø 1,5 mm Shore 40A ($40\,\text{cm}$ Main Box, $25\,\text{cm}$ Front-Knoten)
  * 2x Silikon-Profildichtungen für die Koffer-Slide-in-Deckel
  * 2x EPDM/TPU Wanddurchführungs-Tüllen für die Koffer-Vorderwand
  * **1x 1S LiPo Flat-Pack 2.200 mAh** ($68 \times 39 \times 5{,}0\,\text{mm}$) mit Molex Micro-Lock Plus 1.25mm 4P Stecker (USV)
  * **1x Taoglas FXP895 LoRa 868 MHz Flex-Antenne** mit U.FL Kabel
  * **1x Taoglas FXP73 2.4/5 GHz Wi-Fi/BLE Flex-Antenne** mit U.FL Kabel
  * 2x Gore ePTFE Druckausgleichs- und Akustik-Membranpads
* [ ] **Vorkonfektionierte Automotive-Kabelbäume (Zwei-Kabel-Architektur):**
  * **1x Kabel 1 (Bordnetz & CAN):** 6-Pin Deutsch DTM06-6S COTS Fertigkabelbaum mit Raychem DR-25 (KL30, KL15, GND, CAN_H, CAN_L, Schirm) auf internen Molex Micro-Lock Plus 6-Pin Stecker `J1`.
  * **1x Kabel 2 (OMB Peripherie-Bus):** 16-Pin Automotive COTS Kabelbaum auf internen Molex Picoflex 16-Pin Stecker `J6` (4 Stränge: Front 60W, Pod 1 30W, Pod 2 30W, Heck-Radar 12V).
  * **2x HytePro 4-Pin Magnet-Abreißkupplungen (IP67)** mit 4-adrigem Silikon-Flachbandkabel ($V_{\text{BUS}}$, `GND`, `D+`, `D-`).
  * **1x 4-adriges hochflexibles geschirmtes Automotive-Kabel (AWG22/28)** für den Backbone-Zug (Länge ca. $1{,}5\,\text{m}$).
  * **1x Nylon-Einziehfeder (Fish-Tape, Ø 3 mm, Länge 2 m)** zum Durchziehen des Kabels durch den Rahmentunnel.
* [ ] **Werkzeuge:**
  * Innensechskantschlüsselsatz (1.5 / 2.0 / 2.5 / 3.0 / 4.0 mm), Torx TX10 / TX25, Gabelschlüssel SW 7 / 8 / 10 mm, Cuttermesser, dielektrisches Silikonfett.

---

## 3. Montage der Baugruppen (Schritt-für-Schritt)

### Schritt 1: Zentralbox (Main Box v10 Dual-Rail Monocoque) montieren
1. **Muttern einlegen:** 4x DIN 934 M2.5/M3 Edelstahlmuttern von unten in die formschlüssigen Sechskant-Mutterntaschen der Monocoque-Wanne ([`000_monocoque_tub.stl`](../../hardware/cad/stl/01_main_box/000_monocoque_tub.stl)) eindrücken.
2. **Hauptplatine einsetzen:**
   * Fertig bestückte `PCBA 01` (mit ESP32-S31-WROOM-1U, Microchip USB2517I Hub, 3× Feasycom `FSC-BT802` und Quad-eFuse) von oben auf die integrierten Dome setzen.
   * Platine mit 4x M2.5 $\times 6\,\text{mm}$ Schrauben handfest fixieren.
3. **Kabelstränge vorverlegen & Zwischenboden einschieben (Rail 1 bei $Z = 18{,}0\,\text{mm}$):**
   * Interne Silikon-Kabelpeitschen von der vorderen Stirnwand an die vertikalen Header auf `PCBA 01` anstecken: Bordnetz/CAN an `J1` (Molex Micro-Lock Plus 6P) und 4-Kanal Peripherie-Bus an `J6` (Molex Picoflex 16P). USV-Kabel an `J5`/`J7` vorverlegen.
   * U.FL-Koaxialkabel der LoRa-Antenne (`ANT1`, FXP895) und der Wi-Fi-Antenne (`FXP73`) anstecken.
   * Den Zwischenboden ([`010_slide_tray.stl`](../../hardware/cad/stl/01_main_box/010_slide_tray.stl)) horizontal von hinten in die unteren C-Führungsnuten (Rail 1) einschieben. Alle Leitungen gleiten quetschfrei durch die vordere Kabelbucht und die Kabeldurchführungen in die obere Kammer.
4. **2.200 mAh LiPo-Akku & Flex-Antennen auf dem Zwischenboden montieren:**
   * Den 2.200 mAh LiPo-Flachakku auf dem $1{,}0\,\text{mm}$ EPDM-Moosgummipad in die ausgeformte Akkutasche des Zwischenbodens einlegen, mit dem EPDM-Spannband sichern und den Stecker anstecken.
   * Beide Flexantennen (Taoglas FXP895 LoRa und Taoglas FXP73 2.4 GHz) in die vertieften Klebenester auf der Oberseite des Zwischenbodens (`010_slide_tray.stl`) einkleben.
5. **L-Schiebedeckel einschieben (Rail 2 bei $Z = 33{,}0\,\text{mm}$, 100 % schraubenlos):**
   * Silikon-Rundschnur (Ø 1,5 mm, $40\,\text{cm}$) dünn mit Silikonfett benetzen und in die Dichtnut einlegen.
   * Den L-Schiebedeckel ([`020_slide_lid.stl`](../../hardware/cad/stl/01_main_box/020_slide_lid.stl)) von hinten in die oberen C-Führungsnuten (Rail 2) einschieben, bis die 15°-Keilnase vorne einspurt und die beiden Slam-to-Shut PA12-Schnappriegel der integrierten Heckwand hörbar in die untere Wannenschwelle einrasten. Der Deckel ist zu 100 % kabelfrei und kommt ohne eine einzige Schraube aus.

---

### Schritt 2: Koffer-Pods v10.0 montieren (L-Slide-Deckel mit Plastikkrallen, Wandgeführte Aktuator-Streben & 30W Koffer-Lader)
1. **Das v10.0 Pod-Konzept verstehen (100 % servicefreundlich & mechatronisch automatisiert):**
   * Der Pod sitzt dauerhaft geschützt im vorderen Innenbereich des Hartschalenkoffers (bzw. im GSA Cage Dock / Transition Dock).
   * **L-förmiger Slide-in Deckel (`021_pod_slide_lid.stl` / `013_pod_slide_lid.scad`) & Feste $14{,}0\,\text{mm}$ Rückwand:** Die horizontale Deckelplatte läuft in den oberen Seitenwand-C-Nuten (`Rail 2`, $Z = 32{,}0\dots 35{,}2\,\text{mm}$) und geht hinten monolithisch in die vertikale Deckelrückwand (`Heckwand`) über. Die untere Rückwand der Monocoque-Wanne (`002_pod_housing_base.stl`) ist $14{,}0\,\text{mm}$ hoch ($Z = 0\dots 14{,}0\,\text{mm}$), sodass der **optionale SMA-Antennendurchbruch ($Z = 7{,}5\,\text{mm}$, $Y = 35{,}0\,\text{mm}$) fest in der Wanne verbleibt** und beim Öffnen des Deckels nicht mitbewegt wird.
   * **PA12 U-Joch Schließmechanismus mit nach unten greifenden „Plastikkrallen“ (`016_fob_magnetic_lock_mechanism.scad`):** In der Deckelrückwand sitzt ein metallfreies, federbelastetes PA12 U-Joch mit einem kleinen N52-Münzmagneten ($\varnothing\,6 \times 2\,\text{mm}$). Zwei äußere **PA12-Plastikkrallen** ($Y = 8{,}5\,\text{mm}$ und $Y = 55{,}5\,\text{mm}$) greifen von der Deckelrückwand beidseitig um den zentralen SMA-Freischnitt herum nach unten in die Hinterschnitt-Taschen ($Z = 9{,}8\dots 14{,}2\,\text{mm}$) der niedrigen festen Rückwand.
   * **Öffnen per FOB:** Zur Entnahme des Kommunikationsmoduls wird der magnetische OMB Smart Keyfob (`PCBA 07`) außen an die Markierung der Deckelrückwand gehalten. Das Magnetfeld zieht das PA12 U-Joch samt Plastikkrallen um $3{,}2\,\text{mm}$ nach oben aus der unteren Rückwand, und der L-Deckel gleitet frei nach hinten heraus.
   * **Eingelegte TPU-Spritzschutzklappe (Dry-Flap, `011_pod_slide_tray.stl` / `014_pod_dry_flap.scad`):** Im vorderen Elektronikbereich ($X = 8\dots 56\,\text{mm}$) liegt die $48 \times 56\,\text{mm}$ große TPU-Abdeckung auf der umlaufenden Wannenschulter ($Z = 14{,}5\,\text{mm}$) über `PCBA 03` auf und lässt die oberen Seitenwand-Nuten vollständig frei.
   * **Chassis-montierte Buchsen an der kurzen Gehäusestirnwand (Port A & Port B):** Beide Schnittstellen sitzen horizontal exakt mittig ($Y = 35{,}0\,\text{mm}$) auf der kurzen vorderen Stirnwand und sind vertikal übereinander angeordnet:
     * **Port A (oben, $Z = 26{,}5\,\text{mm}$):** Wettergeschützte Bus-Buchse (4-Draht Backbone `VCC_BUS`, `GND`, `USB_D+`, `USB_D-`), angebunden über ein kurzes internes 4-adriges Silikonkabel an den Header `J_BUS` auf `PCBA 03`.
     * **Port B (unten, $Z = 11{,}5\,\text{mm}$):** Wettergeschützte USB-C Ladedose (30W USB-PD), angebunden über ein internes hochflexibles 4-adriges Silikonkabel an den Header `J_USB_OUT` auf `PCBA 03`.
2. **Platinen-, Stecker- & Dry-Flap-Montage:**
   * Platine `PCBA 03` ($42 \times 48\,\text{mm}$) mit 4x M2.5 Schrauben auf den vorderen Boden-Domen montieren ($36 \times 42\,\text{mm}$ Lochraster).
   * 4-Draht internes Silikonkabel von Port A (oben, $Z = 26{,}5\,\text{mm}$) an `J_BUS` und 4-adriges Silikonkabel von Port B (unten, $Z = 11{,}5\,\text{mm}$) an `J_USB_OUT` anstecken.
   * Rückwärtige Schnittstellen verbinden: Intercom-Kabelpeitsche an `J_AUDIO_PWR` (8-Pin JST-SH oben rechts) und Aktuator-Kabel an `J_ACT` (8-Pin JST-SH unten rechts) anstecken.
   * Die TPU-Spritzschutzklappe (`011_pod_slide_tray.stl`) von oben auf die $Z = 14{,}5\,\text{mm}$ Schulter über `PCBA 03` auflegen; die Kabel treten sauber durch den hinteren Durchlassschlitz in die Gerätekammer.
3. **Wandgeführte Aktuator-Querstreben (`Rail 1`) & Kaltstart-Drücker kalibrieren:**
   * Die beiden Mini-Hubmagnete JF-0530B (mit aufgesteckten weichen Shore A50 Silikonkappen) in die untergehängten Z-Käfige der beiden unabhängigen Querstreben ([`012_universal_actuator_slide_bracket.stl`](../../hardware/cad/stl/02_pod_base/012_universal_actuator_slide_bracket.stl)) einsetzen.
   * **Wichtig (100 % freier Wannenboden):** Die Streben werden **nicht** am Wannenboden verschraubt, sondern von hinten horizontal in die mittleren Seitenwand-C-Nuten (**`Rail 1` bei $Z = 21{,}5\dots 24{,}5\,\text{mm}$**) eingeschoben! Dadurch bleibt der gesamte Wannenboden zu 100 % glatt und frei für das OEM-Intercom (Cardo Air-Mount, Sena Klemmhalterung oder OMM).
   * Die Streben in X-Richtung (entlang der Seitenwand-C-Nut), die Schlitten in Y-Richtung ($Y = 16\dots 54\,\text{mm}$) und die Stößelhöhe in Z-Richtung ($8\,\text{mm}$ Langloch) exakt über den Tasten des eingesetzten Headsets ausrichten und mit den **bündig versenkten `DIN 7991` M2.5 Senkkopfschrauben** in den eingelegten `DIN 934` Sechskantmuttern festklemmen (über $8\,\text{mm}$ Kopffreiheit zur Deckelunterseite!).
   * Die beiden **EPDM-Klemmstopfen** hinten in die `Rail 1`-Einschuböffnungen eindrücken, um die Streben axial zu fixieren und abzudichten.
   * **Funktion des Mechatronik-Kaltstarts:** Beim Einschalten der Zündung (KL15) bestromen die `AO3400A`-MOSFETs auf `PCBA 03` die Hubmagnete für exakt 2,0 s und booten das ausgeschaltete Headset automatisch.
4. **L-Slide-in Deckel & Plastikkrallen-Magnetverriegelung komplettieren:**
   * Das PA12 U-Joch (`016_fob_magnetic_lock_mechanism.scad`) mit eingelegtem $\varnothing\,6 \times 2\,\text{mm}$ N52-Münzmagneten und den beiden Druckfedern in die Führungstasche der Deckelrückwand einsetzen, sodass die beiden unteren **PA12-Plastikkrallen** nach unten vorstehen.
   * Silikon-Rundschnur in die Deckelnut einlegen. Den L-Deckel von hinten in die oberen C-Nuten (`Rail 2`) einschieben: Am Anschlag schnappen die beiden **Plastikkrallen** von oben hörbar in die feste $14{,}0\,\text{mm}$ Rückwand ein (Slam-to-Shut). Bei Annäherung des Smart Keyfobs an die Rückwand hebt das Magnetfeld die Krallen an und gibt den Deckel sofort frei.

---

### Schritt 3: Multi-Protokoll Gateway-Inlays anschließen
1. **Sena SPIDER X Slim / 50S (Referenz K2a):**
   * Vorkonfektioniertes Adapterkabel von `PCBA 03` anstecken (Audio In, Audio Out, PTT, 5V Speisung).
   * Sena-Modul in das formschlüssige PA12-Nest einsetzen. Stromversorgung erfolgt direkt über den verlustarmen Onboard-Step-Down von `PCBA 03` (kein separater Akku nötig).
2. **Cardo Packtalk Edge / Pro (Klasse 1d DMC Gen2):**
   * Audio- und Ladekabel an die Cardo Air-Mount Docking-Kabelpeitsche anstecken.
   * Cardo-Einheit in die Halterung einklicken. Dauerladung während des aktiven Betriebs wird über die getrennte `PGND`-Masseleitung brummfrei unterstützt.
3. **OpenMotorMesh (OMM) 2.4 GHz & 446 PMR Module (Klasse 4 / 3b UCS):**
   * Direkt über USB-C Digital-Audio mit nativer digitaler Übertragung an `PCBA 03` angebunden.
   * Maximale Audioqualität ohne analoge Doppelwandlung.
4. **Midland PMR446 Analogfunk:**
   * Anbindung über die galvanisch getrennten Audio-Trafos und Optokoppler-PTT von `PCBA 03`.

---

### Schritt 4: Front-Knoten am Riser, Modulares Sensor-Puck & Symmetrische Dual Under-Perch Spiegel-Pods montieren
1. **Front-Knoten Riser-Montage & Modulares Sensor-Puck:**
   * Der Front-Knoten (`PCBA 05`) mit **ESP32-S31-WROOM-1U + ESP32-C5-WROOM-1U** (5 GHz Wi-Fi 6) und integrierter **60W USB-PD Engine** (TPS54302 + SW3526) wird im kompakten Dual-Rail Monocoque-Gehäuse (`001_front_node_monocoque_tub.stl`) direkt am Lenker-Riser oder der oberen Gabelbrücke montiert (mittels beiliegender Riser-Klemmschelle).
   * **Modulares Schnapp-Sensor-Puck ("Körbchen", `PCBA 05D`):** Das hermetische Sensor-Puck ([`sensor_puck_top.stl`](../../hardware/cad/stl/05_accessories/sensor_puck_top.stl) / [`sensor_puck_bottom.stl`](../../hardware/cad/stl/05_accessories/sensor_puck_bottom.stl)) wird formschlüssig von oben auf den Front-Knoten aufgeklickt. Es kontaktiert über `J1` (8-Pin JST-GH) und beherbergt u-blox SAM-M10Q GNSS, TI TMP117 Präzisionsthermometer, TI OPT3001 Umgebungslichtsensor und Bosch BMP390 Barometer (das Knowles MEMS-Mikrofon `MK1` sitzt im Gehäuseboden des Front-Nodes). (Im Pkw/Van lässt sich das Körbchen mit einem Klick lösen und über ein 1,5 m Kabel im Scheibenkeil platzieren!).
2. **Symmetrische Dual Under-Perch Spiegel-Pods montieren (Links & Rechts, `PCBA 05C`):**
   * Die linke und rechte Spiegelschraube unter den beiden Lenkerarmaturen kurz lösen.
   * Die beiden ergonomischen Spiegel-Pods ([`under_perch_mirror_pod.stl`](../../hardware/cad/stl/05_accessories/under_perch_mirror_pod.stl)) formschlüssig unter die Spiegelfüße stecken und die Schrauben mit $15\,\text{Nm}$ vorschriftsmäßig festziehen.
   * **Symmetrische Ergonomie & Sicherheitsgewinn:**
     * **Linker Pod:** Taktiler PTT-Taster liegt perfekt am linken Daumen (Intercom-Funk & Sprachassistent); Amber-LED strahlt blendfrei in den linken Rückspiegel (Überholverkehr links).
     * **Rechter Pod:** Taktiler Action-Cam-Tag Taster am rechten Daumen setzt sofortige Highlights/Bookmarks im Video; Amber-LED strahlt in den rechten Rückspiegel (Verkehr rechts beim Einscheren).
     * **Bilateral:** Echte 360° Totwinkel-Überwachung direkt im peripheren Blickfeld des jeweils relevanten Spiegels!
   * Die beiden dünnen, mattschwarzen PUR-Kabel werden unauffällig an den OEM-Kabelbäumen entlang nach unten zum Front-Knoten am Riser geführt und an `J_POD_L` bzw. `J_POD_R` angesteckt.

---

## 4. Erstinbetriebnahme, Flashen & Dry-Run (Tisch-Testaufbau)

> [!IMPORTANT]
> **Native USB-DFU, Zentrales Bus-OTA & Schreibtisch-Betrieb (`J3` 5V Service-Input vs. `J1` 12V Voll-Last):**  
> Bei OpenMotorBridge v10.0 entfällt jegliches Hantieren mit externen USB-UART-Wandlern oder ein Einzel-Zerlegen der Knoten zum Flashen:  
> * **5V USB-C Service- & Bench-Input (`J3` mit `LM66100` Ideal-Diode OR-ing):** Auf der Werkbank kann die Zentralbox für Ersteinrichtung, Logik-Tests, LiPo-Ladung (`BQ24075`), Batterie-Monitoring (`J5`) und das **Zentrale Bus-DFU aller Knoten** direkt über ein normales **5V USB-C Kabel an `J3`** (PC/Mac USB-Port oder 5V/3A USB-C Netzteil) versorgt werden – die `LM66100` Ideal-Diode speist rückstromfrei `VCC_5V_MAIN`, ohne die 12V-Schiene rückwärts aufzuladen.
> * **12V Voll-Last-Test (`J1` KL30/KL15):** Für den Hochlast-Test des 12V-Peripherie-Switches (`TPS4H160-Q1` `U12`), der 60W/30W Abwärtswandler in Front-Node/Pods und der Kaltstart-Hubmagnete wird 12V DC an den Bordnetzstecker `J1` angelegt.
> * **Native USB-DFU & Bus-Bootloader:** Der **ESP32-S31** der Zentralbox meldet sich über `J3` direkt als `ESP32-S31 USB JTAG/serial debug unit` am PC/Mac an und flasht über den internen `USB2517I` Hub bzw. den RS-485 Bus-Bootloader auch Front-Node (`PCBA 05`), beide Koffer-Pods (`PCBA 03`) und das Heck-Radar (`PCBA 08`) vollautomatisch.

```text
+-------------------------------------------------------------------------------------------------+
                      OPENMOTORBRIDGE v10.0 TISCH-TESTAUFBAU (BENCH-DRY-RUN)
+-------------------------------------------------------------------------------------------------+
|                                                                                                 |
|   [ USB-C NETZTEIL (5V-20V PD) ODER 12V DC LABORNETZTEIL ]                                      |
|        |                                                                                        |
|        | USB-C PD Sink (5V-20V bis 60W) ODER 12V DTM-6 Kabel 1 (Dual Ideal-Diode OR-ing)        |
|        v                                                                                        |
|   +---------------+   Kabel 2 Strang 1: 4-Draht (60W PD / USB 2.0)   +---------------+          |
|   |  ZENTRALBOX   |=================================================>|  FRONT-KNOTEN |          |
|   |  (PCBA 01)    |   (VBUS, GND, D+, D-)                            |  (PCBA 05)    |          |
|   |  ESP32-S31    |                                                  +-------+-------+          |
|   |  3x FSC-BT802 |                                                          |                  |
|   |  4-Zweig Bus  |                                                          v                  |
|   +-------+-------+                                             +-------------------------+     |
|           |                                                     | 2x SYMMETRISCHE SPIEGEL-|     |
|           | Kabel 2: 16-Pin Automotive Header                   | PODS (Links PTT /       |     |
|           |                                                     | Rechts Cam-Tag & BSD)   |     |
|           +-------------------------------+                     +-------------------------+     |
|           | Strang 2 (30W PD)             | Strang 3 (30W PD)                                   |
|           v                               v                                                     |
|   +---------------+               +---------------+                                             |
|   | KOFFER-POD 1  | (Links)       | KOFFER-POD 2  | (Rechts)                                    |
|   | PCBA 03 Smart |               | PCBA 03 Smart |                                             |
|   | 2x Hubmagnete |               | 2x Hubmagnete |                                             |
|   | 30W Koffer-USB|               | 30W Koffer-USB|                                             |
|   +---------------+               +---------------+                                             |
|                                                                                                 |
|   USB-C DFU-Port an PCBA 01                                                                     |
|        |                                                                                        |
|        v Standard USB-C Kabel (WebSerial / DFU)                                                 |
|   [ LAPTOP / WORKBENCH MIT OMB-PWA ]                                                            |
|                                                                                                 |
+-------------------------------------------------------------------------------------------------+
```

### Der geführte 4-Punkte v10.0 Smoke-Test
1. [x] **Stromversorgung, USV & USB-PD (Check 1):** Zentralbox über USB-C Netzteil (oder 12V Labornetzteil) verbinden. Interne 5.0 V und 3.3 V Schienen stabil, USV-LiPo (2.200 mAh) lädt mit 4.18 V. USB-PD Power Negotiation versorgt alle Stränge sauber (60W Front-Knoten, 30W je Pod).
2. [x] **Koffer-Pods, Mechatronik & Intercom (Check 2):** Beide Pods melden sich über den USB-2.0-Bus fehlerfrei an. Bei KL15 Zündung EIN ziehen die beiden Mini-Hubmagnete auf der Schlittenschiene für exakt 2,0 s synchron an (Kaltstart-Impuls). Intercom-Audio (Sena/Cardo/OMM) wird erkannt; PTT-Schaltung reagiert verzögerungsfrei. Integrierter 30W Koffer-USB-Port liefert volle Ladespannung.
3. [x] **Front-Knoten & Cockpit-Bedienung (Check 3):** SAM-M10Q im Sensor-Puck liefert 3D-GNSS-Fix, TMP117 liefert Umgebungstemperatur, Knowles MEMS reagiert auf Schnipsen. Betätigung der linken PTT-Taste schaltet Funk/Intercom, linke Spiegel-LED leuchtet bernsteinfarben auf. Betätigung der rechten Action-Cam Taste setzt einen Highlight-Marker, rechte Spiegel-LED leuchtet bernsteinfarben auf.
4. [x] **LoRa Notfunk & 77 GHz Heck-Radar (Check 4):** SX1262 LoRa 868 MHz Ping-Echo erfolgreich; Wheeltec MR20 Radar meldet Zielerkennung und steuert die 36 Heck-Strobe-LEDs an.

---

## 5. Fahrzeugspezifische Montage & Verkabelung am Motorrad

### 5.1 Montage Harley-Davidson Bagger-Plattform (FL Touring: Street Glide, Road Glide, CVO, CVO ST, Road King Special RKS)

> [!NOTE]
> **HARLEY-DAVIDSON TOURING-PLATTFORM-VEREINHEITLICHUNG:**  
> Alle FL Touring-Bagger teilen sich dieselben Hartschalenkoffer, dieselbe OEM Ø 19 mm Kofferwand-Durchführung ([`010_saddlebag_hole_grommet_split.scad`](../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad)), dieselbe unter der Fahrersitzbank montierte Zentralbox und denselben offenen Rahmen-Backbone-Kabelkanal:  
> * **Verkleidete Bagger (Road Glide / Street Glide / CVO / CVO ST):** Nutzen die Sharknose- bzw. Batwing-Verkleidung mit symmetrischen Rockford Fosgate Lautsprecher-Eckdisplay-Pods ([`cockpit_speaker_corner_pod.scad`](../../hardware/cad/scad/04_front_node/cockpit_speaker_corner_pod.scad)) und dem 5-Port Handschuhfach-Hub im rechten Media-Fach.  
> * **Unverkleidete Bagger (Road King Special RKS):** Smartphone/Garmin wird direkt am Lenker montiert; der Front-Node wird im "Front-to-Back Flip" geschützt unter der Lampen-Nacelle platziert (ohne Handschuhfach-Hub).

> [!CAUTION]
> **GARANTIE- & LACKSCHUTZ: DIE DREI EISERNEN BAGGER-REGELN:**  
> 1. **ZERO OUTER FAIRING REMOVAL (Niemals die Außenverkleidung abnehmen!):**  
>    Die Lautsprechergitter und Luftführungsschlitze besitzen extrem bruchgefährdete Druckclips. **Die Außenverkleidung bleibt für den gesamten OMB-Einbau zu 100 % unangetastet!**  
> 2. **ZERO FUEL TANK LIFTING (Niemals den Benzintank anheben oder abbauen!):**  
>    Der Touring-Rahmen besitzt einen offenen Kunststoff-Kabelkanal ("Backbone Wire Caddy") oben auf dem Hauptrohr. Mit einer Nylon-Einziehfeder wird das 4-Draht-Kabel in 5 Minuten hindurchgezogen – ohne Schrauben am Tank zu lösen!  
> 3. **HERMETISCHES HANDSCHUHFACH (Niemals Kabel über Türdichtungen quetschen!):**  
>    Das rechte Handschuhfach wird ausschließlich von *unten* durch die werkseitige Gummitülle angefahren. Die Deckeldichtung bleibt zu 100 % unversehrt und absolut wasserdicht.

#### Schritt 5.1.1: Zentralbox unter der Sitzbank montieren
1. Fahrersitzbank abnehmen (hintere Rändelschraube lösen, Sitz nach hinten abziehen).
2. Die Zentralbox auf der Rahmenbrücke direkt vor/über der Starterbatterie platzieren.
3. Mit 4x M4 Silentblöcken oder hochfestem 3M Dual-Lock Klettband vibrationsfest fixieren.
4. **Zwei-Kabel-Architektur anschließen:**
   * **Kabel 1 (Deutsch DTM-6 `J1`):** Pluskabel (mit 7.5A COTS-Sicherung) an Klemme 30 (Dauerplus) bzw. Klemme 15 (geschaltetes Zündungsplus am OEM-Diagnosestecker) anschließen; Massekabel an den zentralen Rahmenmassepunkt legen; CAN-Bus (Pins 4/5) an den Bordnetz-CAN führen.
   * **Kabel 2 (16-Pin Automotive `J_PERIPH`):** Verriegeln und die 4 Stränge zu den jeweiligen Zielorten führen (Strang 1 Front-Knoten, Strang 2 Pod 1, Strang 3 Pod 2, Strang 4 Radar).

#### Schritt 5.1.2: 5-Minuten Backbone-Kabelzug (Zero Tank-Demontage)
1. Die vordere Sitzzungen-Halterung am Rahmentunnel lokalisieren. Genau dort beginnt der offene OEM-Kabelkanal unter der Tankmittelkonsole.
2. Die flexible Nylon-Einziehfeder (Fish-Tape, Ø 3 mm) von unter der Sitzbank vorsichtig in den Kanal einschieben und nach vorne führen, bis die Spitze am Lenkkopf austritt.
3. Das 4-adrige geschirmte Automotive-Kabel (AWG22/28, Strang 1) mit Textilband an der Einzugsfederspitze fixieren.
4. Einzugsfeder nach vorne durchziehen. Das Kabel liegt nun perfekt geschützt, unsichtbar und scheuerfrei im originalen Kabelkanal.
5. Das hintere Kabelende am 16-Pin Peripherie-Kabelbaum anschließen; das vordere Kabelende am Lenkkopf zur oberen Gabelbrücke führen.

#### Schritt 5.1.3: Front-Knoten & Symmetrische Dual Under-Perch Spiegel-Pods
1. **Front-Knoten:** Mit der Halterung formschön an den Lenker-Risern oder der oberen Gabelbrücke (bei RKS: unter der Nacelle) verschrauben. Das aus dem Rahmentunnel austretende 4-Draht-Kabel (60W) anstecken.
2. **Symmetrische Under-Perch Spiegel-Pods (Links & Rechts):**
   * Die linke und rechte Spiegelschraube unter den Armaturen lösen.
   * Die beiden baugleichen Pods aufstecken und Spiegelschrauben mit je $15\,\text{Nm}$ vorschriftsmäßig festziehen.
   * Die dünnen 3-Draht-Kabel entlang der Armaturenkabelbäume zum Front-Knoten führen und an `J_POD_L` bzw. `J_POD_R` einstecken.
   * **Ergebnis:** Symmetrische Optik am Lenker, linker Daumen bedient PTT, rechter Daumen markiert Action-Cam Highlights, beidseitige bernsteinfarbene Totwinkelwarnung direkt in beiden Rückspiegeln!
3. **Direkte Cockpit-Peripherie (Navi & Action-Cam Stromversorgung):**
   * **Dediziertes Motorrad-Navi (15W an `J10`):** Garmin Zūmo XT2 / Tread / Chigee AIO-5 mit der 2-poligen Zuleitung von `J10` verbinden.
   * **Action-Cam (10W an `J8`):** Wetterfeste USB-C Zuleitung direkt von `J8` am Front-Node zur Kamera am Lenker oder Scheibenhalter führen.
   > [!IMPORTANT]
   > **USB-DATENLEITUNGS-ISOLATION FÜR NAVI & ACTION-CAM (POWER-ONLY / BC 1.2 DCP):**  
   > Beide Cockpit-Leitungen sind **strikt Power-Only**! Sie besitzen keinerlei Datenverbindung zum `USB2517I` Host-Hub. Am Stecker der Action-Cam sind die Datenleitungen nach **USB BC 1.2 DCP** ($R < 200\,\Omega$) gebrückt. Dadurch erkennen Navi und Action-Cam ein reines Bordnetz-Ladegerät, starten bei Zündung-AN sofort in die Routenführung bzw. Loop-Aufnahme und schalten **niemals** in den PC-Verbindungs- oder Webcam-Modus! Die direkte Anbindung am Front-Node erspart zudem das Verlegen von Kamerakabeln durch das Handschuhfach.

#### Schritt 5.1.3b: Symmetrische Cockpit-Displays (Dual Speaker Corner-Pods)
1. **Ergonomisches Grundprinzip (Bagger & Touring):**
   * Das Fahrer-Smartphone lädt wetter- und vibrationsgeschützt im rechten Handschuhfach (Media-Compartment) via USB-PD.
   * Für fahrrelevante Blicke (Glanceable Telemetry) werden zwei kompakte Miniatur-Displays symmetrisch im primären Sichtfeld des Fahrers platziert.
2. **Montageort an den Rockford Fosgate Stage II Lautsprechern:**
   * Die beiden Display-Pods ([`cockpit_speaker_corner_pod.scad`](../../hardware/cad/scad/04_front_node/cockpit_speaker_corner_pod.scad)) clipsen formschlüssig an die **unteren inneren Ecken** der Lautsprechergitter beidseits des 12.3" Skyline OS Displays.
   * **Markenschutz & Ästhetik:** Die oberen Rockford Fosgate Schriftzüge und das Harley-Davidson Bar & Shield Emblem bleiben zu 100 % sichtbar und unberührt. Die Riser-Abdeckung mit der gefrästen "CVO ST"-Plakette bleibt frei.
3. **Unsichtbare Kabelführung (Zero Fairing Disassembly):**
   * Das Kabel taucht an der unteren Kante direkt in die natürliche Schattenfuge der Lautsprechereinfassung ein und verläuft verdeckt nach unten in den Lenkkopf-/Gabelbrückenbereich zum Front-Node (`PCBA 05`).
   * **0 cm sichtbares Kabel, 0 Schrauben an der Außenverkleidung lösen!**
4. **Funktion:** Der `ESP32-S31` auf `PCBA 05` treibt die Displays per SPI/QSPI (links: Heckradar-Abstandsbalken & Totwinkel; rechts: Turn-by-Turn Pfeile, TPMS-Drücke, Intercom-Sprechstatus und Smartphone-Akkustand).

#### Schritt 5.1.4: Cockpit- & Handschuhfach-Schnellladung (Dual-Mode: Qi vs. Kabel)
1. Bei Montage im Verkleidungsfach (z. B. rechtes Handschuhfach der Harley Touring) das Fach öffnen.
2. An der Unterseite des Handschuhfachs befindet sich die originale Gummitülle für Zubehörverkabelung.
3. Die fertig ausgeregelte Ladeleitung vom Front-Knoten (`PCBA 05` `J4`, SW3526 30W USB-PD / 5V BC1.2 Dual-Mode) nach oben in das Fach führen (bzw. bei Adventure-Bikes zum Lenker/QuadLock führen).
4. Das Ladesystem nach Bedarf anschließen:
   * **Modus A (Kabelloses Qi-Laden):** Das USB-C-Kabel an den flachen COTS-Qi-/MagSafe-Puck (im Fach) bzw. den wetterfesten QuadLock Wireless Charging Head (am Lenker) anschließen.
   * **Modus B (Direktes Kabel-Laden):** Bei Zubehör ohne Qi (z. B. Helmlampen, Funkfernbedienungen, Powerbanks) oder wenn maximale Ladegeschwindigkeit ohne Hitzestau gefordert ist, das Kabel direkt in das Endgerät stecken. Der SW3526 erkennt automatisch, ob USB-PD verhandelt wird oder auf den 5V-BC1.2-Standard zurückgeschaltet werden muss.
   * *(Hinweis: Der historische 5-Port Hub `PCBA 05B` und externe CarPlay-Dongles entfallen vollständig; die Audioanbindung des Bordnavis erfolgt drahtlos über die FSC-BT802 Headunit-Bridge des Front-Knotens).*
5. Alle angeschlossenen Geräte und Kabel verbleiben vollständig im Handschuhfach. Null externe Kabeldurchzüge! Die Handschuhfachtür schließt hermetisch dicht – kein Kabel wird über die weiche Dichtlippe gequetscht!

#### Schritt 5.1.5: Koffer-Pods & 100 % Zero-Drill Kofferwand-Durchführung (OEM Ø 19 mm)
1. **Magnet-Abreißkupplung am Rahmenrohr:**
   * Die 2-Pin/4-Pin HytePro Magnet-Pogo Buchse (`cots_pogo_magnetic_2pin`, IP68) mit Klemmschelle am hinteren Rahmenrohr unter dem Sitzbanküberhang befestigen.
2. **100 % Zero-Drill Kofferwand-Durchführung (OEM Ø 19,0 mm Bohrung):**
   * **Kein Bohren im Koffer:** Weder Kofferboden noch Kofferwände werden angebohrt (absolutes Tabu bei CVO ST).
   * Die vordere OEM-Kofferverschraubung (silberner Spannhebel & Unterlegscheibe) lösen und die werkseitige OEM-Vollgummitülle nach innen herausdrücken. Die freiliegende ABS-Bohrung der Kofferwanne besitzt einen Durchmesser von **$\varnothing 19{,}0\,\text{mm}$**.
   * **Stecker-Durchführung ohne Werkzeug:** Das fertig konfektionierte OMB-Kabel samt Stecker (USB-C / JST-GH, Außenmaß max. $\approx 12 \times 7\,\text{mm}$) wird berührungsfrei durch das freie $\varnothing 19\,\text{mm}$ Loch in den Koffer geschoben (kein Auspinnen, kein Zerschneiden, kein Löten!).
   * **Geteilte TPU-Dichtung einsetzen:** Die zweischalige EPDM/TPU-Dichtung ([`010_saddlebag_hole_grommet_split.scad`](../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad), Halbschale A & B) von beiden Seiten um das Kabel und die OEM-M8-Stahlhülse legen und formschlüssig in die $\varnothing 19\,\text{mm}$ Bohrung einpressen (IP67).
   * **U-förmige Tunnel-Distanzscheibe aufschieben:** Die C-förmig geschlitzte 4 mm PA12-CF/Alu Distanzscheibe seitlich über das Kabel unter die OEM-$\varnothing 25\,\text{mm}$-Stahlscheibe schieben.
   * **OEM-Spannhebel festziehen:** Der OEM-Spannhebel wird eingedreht. Die $\varnothing 25\,\text{mm}$ OEM-Stahlscheibe liegt plan auf der Distanzscheibe auf; der Anzugsdruck wird zu 100 % metallisch auf die Stahlhülse übertragen. Das Kabel läuft völlig druck- und klemmfrei durch den 4 mm hohen Tunnel an der Innenwand nach oben. Der Hebel dreht beim Festspannen 360° frei über dem Kabelausgang!
3. **Koffer-Pod montieren:**
   * Pod-Gehäuse im Kofferinneren (vorzugsweise im Kofferdeckel via [`saddlebag_lid_dock.scad`](../../hardware/cad/scad/02_pod_base/saddlebag_lid_dock.scad) an den Scharnierschrauben) montieren.
   * 4-Draht-Kabel an `PCBA 03` anstecken.
   * Intercom-Modul einsetzen und Slide-in Deckel einschieben, bis er magnetisch verriegelt.
4. **Bedienung im Alltag (100 % Breakaway):** Beim Abnehmen der Koffer (z. B. für Hotel, Reifenwechsel, Wäsche) werden **nur die beiden OEM-Spannhebel gelöst** und der Koffer angehoben. Die externe Magnetkupplung am Rahmen trennt sich bei $10\dots 15\,\text{N}$ völlig selbsttätig und zerstörungsfrei ("MagSafe-Prinzip"). Im Kofferinneren wird kein Stecker berührt! Beim Wiederaufsetzen zieht sich die Kupplung magnetisch zentriert zusammen.

#### Schritt 5.1.6: 77 GHz Heck-Radar am Kennzeichenträger (Zwei-Ebenen-Montage)
1. **Hirth-Neigegelenk montieren:** Die 3D-gedruckte Adapterplatte ([`radar_swivel_tilt_cradle.stl`](../../hardware/cad/stl/02_pod_base/radar_swivel_tilt_cradle.stl)) mit der 36-Zahn Hirth-Zunge in die Gabel des Kennzeichenträgers ([`radar_license_plate_bracket.stl`](../../hardware/cad/stl/02_pod_base/radar_license_plate_bracket.stl)) einsetzen. Die DIN 912 M5 $\times$ 25 mm Schraube durchstecken und mit DIN 934 M5 Mutter handfest ansetzen (noch nicht festziehen).
2. **EPDM-Schwingungsdämpfer-Pad einlegen:** Das elastische **$58 \times 40 \times 2{,}0\,\text{mm}$ Dämpferpad** ([`radar_vibration_damping_pad.stl`](../../hardware/cad/stl/02_pod_base/radar_vibration_damping_pad.stl), Shore 60A/70A EPDM Zellkautschuk oder TPU 85A) passgenau auf die Vorderseite der Adapterplatte auflegen. Die beiden M4-Schraubendurchbrüche und die zentrale Ø 34 mm Garmin-Freimachung müssen sauber fluchten.
3. **Radar 2.0 Gehäuse verschrauben (Vibrationsentkopplung & Pigtail-Verkabelung):**
   * **Internes Pigtail-Adapterkabel anstecken:** Das ca. 8–10 cm kurze, flexible Y-Adapterkabel verbindet `PCBA 08` (Header `J2`, JST-SH 4-Pin) schwingungsentkoppelt mit dem Wheeltec MR20 Sensorkopf:
     - Der flache $90^\circ$ DC-Hohlstecker ($5{,}5 / 2{,}1\,\text{mm}$) wird in die Strombuchse des MR20 gesteckt (+12V geschaltetes Bordnetz, ca. 200 mA).
     - Die 6-polige JST-PH Buchse nimmt den weißen Original-Sensorstecker des Radars auf (Pin 1=TX, Pin 2=RX, Pin 5=GND). Das werksseitige Radarkabel bleibt 100 % ungeschnitten und intakt.
   * Das vormontierte, abgedichtete Radar 2.0 Gehäuse auf das Dämpferpad aufsetzen. Von der Rückseite der Adapterplatte her zwei **DIN 912 M4 $\times$ 14 mm Schrauben** (jeweils mit einer EPDM-Dämpfungsscheibe unter dem Schraubenkopf) durch die Cradle und das Dämpferpad direkt in die innenliegenden DIN 934 M4 Muttern des Gehäuses einschrauben.  
   > [!IMPORTANT]
   > **Drehmoment beachten:** Die M4-Schrauben handfest mit ca. **$1{,}0\dots 1{,}2\,\text{Nm}$** anziehen. Das EPDM-Pad muss elastisch komprimiert werden, darf aber nicht "auf Block" totgequetscht werden. Nur so kann die Gummilage die hochfrequenten Motorvibrationen ($50\dots 250\,\text{Hz}$) absorbieren, bevor sie die 77-GHz-Antennen des MR20 Sensorkopfs erreichen!
4. **Nickwinkel horizontal kalibrieren & Hirth-Gelenk arretieren:** Motorrad mit Fahrer auf ebener Fläche belasten (bzw. Federungs-Negativfederweg berücksichtigen). Das Radargehäuse horizontal ausrichten ($\pm 2^\circ$ zur Fahrbahnebene). Anschließend die **M5-Klemmschraube mit ca. $4{,}0\,\text{Nm}$ fest anziehen**: Die 36-Zahn Hirth-Rosetten greifen voll formschlüssig ineinander und verhindern jegliches Verkippen des Nickwinkels unter Fahrtwinddruck ($130+\,\text{km/h}$) oder Schlaglochstößen.
5. **Verkabelung & Abtropfschlaufe (Drip-Loop):** Das 4-adrige Kabel von Strang 4 am Heckrahmen verdeckt nach unten führen. Vor dem Eintritt in die M8-Kabelverschraubung zwingend eine **Abtropfschlaufe (Drip-Loop)** von ca. $30\,\text{mm}$ Radius vorsehen, damit Spritz- und Regenwasser an der tiefsten Stelle abtropft und nicht zur Dichtung kriecht. Die Leitung mit einem UV-stabilen Mini-Kabelbinder an der integrierten Zugentlastungs-Lasche am Cradle-Boden fixieren.
6. **Roost-Deflector prüfen:** Sicherstellen, dass die untere monolithische PA12-Schutzschürze (Roost-Deflector) bündig vor der Kabelverschraubung steht, um direkt vom Hinterrad aufgewirbelte Steinchen und Gischt mechanisch abzufangen.

---

### 5.2 Montage Adventure-Plattform (BMW R 1200 / 1250 / 1300 GS & GSA)

> [!IMPORTANT]
> **KABELFÜHRUNG BEI DER GS/GSA (Die Realität im Vergleich zur Harley):**  
> Die v10.0 Bus-Architektur (4-Draht Automotive USB-PD) funktioniert auf einer Reiseenduro exakt genauso zuverlässig wie auf der Harley. **Der entscheidende mechanische Unterschied ist jedoch die Verlegung des Verbindungskabels:**  
> Während die Harley Touring einen offenen, geraden Rahmentunnel besitzt (durch den ein Kabel in 5 Minuten per Nylon-Einzugsfeder geschoben werden kann), besitzt die BMW GS einen voluminösen 20-Liter- (bzw. 30-Liter bei der GSA) Tank, geschachtelte Seitenverkleidungen und vor allem die **BMW Telelever-Vorderradführung (Längslenker)**:  
> * **Achtung vor Blindverlegung:** Ein blind oder lose eingezogenes Kabel kann sich bei starkem Einfedern im Telelever-Dreieck verfangen oder beim Lenkanschlag schlagartig auf Zug geraten und abscheren.  
> * **Die saubere Praxis-Verlegung (ca. 20–25 Minuten):**  
>   1. Die linke oder rechte obere Tankseitenblende mit 3–4 Schrauben (Torx T25) lösen und leicht anheben.  
>   2. Das 4-adrige geschirmte Automotive-Kabel (`VBUS`, `GND`, `D+`, `D-`) von der Zentralbox (unter der Sitzbank) parallel zum werksseitigen BMW-Hauptkabelbaum an den oberen Rahmenrohren entlang nach vorne führen und mit UV-stabilen Kabelbindern locker fixieren.  
>   3. **Der Telelever-Bogen am Lenkkopf:** Das Kabel muss am Steuerkopf **exakt der natürlichen Biegung der originalen Bremsleitungen und Kabelstränge** folgen! Eine großzügige Bewegungsschlaufe vorsehen und vor dem finalen Festziehen der Kabelbinder die Gabel mehrmals von vollem Links- bis vollem Rechtsanschlag drehen sowie die Front einmal tief einfedern: Es darf in keiner Position Zugspannung oder Scheuerung an scharfen Kanten entstehen.  
>   4. Das Kabelende an die Ø 12 mm Navigationsstrebe über dem TFT führen und am Front-Node anstecken.

* **Zentralbox & 12V-Bordnetzanbindung (100 % unter der Fahrersitzbank!):**
  * Im Rahmendreieck oder Werkzeugfach unter der Fahrersitzbank auf 4x M4 Silentblöcken montieren.
  * **Kabel 1 (Deutsch DTM-6 `J1`):** Wird unmittelbar unter der Sitzbank im Batterieraum angeschlossen:
    * **Dauerplus (KL30) & Masse (GND):** Mit beiliegender 7,5A COTS-Flachsicherung direkt an den Batterie-Pluspol (bzw. Fremdstartstützpunkt) und den zentralen Rahmenmassebolzen (Leitungslänge $< 15\,\text{cm}$).
    * **Zündungsplus (KL15) & K-CAN Bus:** Werden direkt neben der Batterie über den werksseitigen BMW 16-Pin OBD-2 Diagnosestecker (Pin 1/16 geschaltetes Plus, Pin 6/14 K-CAN High/Low) oder die werksseitige 12V-Bordnetzsteckdose (DIN ISO 4165, ZFE/BCO-Abschaltung nach 60 s) abgegriffen.
  > [!CAUTION]
  > **Kein Stromkabel vom Lenkkopf unter die Sitzbank ziehen!**  
  > Der originale 3-Pin Cartool-Zubehörstecker am Lenkkopf/Steuerkopf bleibt für die OMB-Gesamtinstallation **vollständig unangetastet** (Werksreserve für separates Zubehör)! Es wird niemals ein Stromkabel von ganz vorne oben am Lenker nach hinten unter die Sitzbank gelegt. Die Zentralbox speist das gesamte System direkt aus dem unter der Sitzbank liegenden Bordnetz und versorgt den Front-Node über das geschirmte 4-Draht Automotive-Kabel (Kabel 2, Strang 1) mit vollen 60 W USB-PD nach vorne.
* **Front-Knoten:** Direkt an der Ø 12 mm GPS-Querstrebe über dem 6.5" TFT-Display mit der 2-teiligen Klemmschelle fixieren. Wird über Strang 1 des 4-Draht-Busses von der Zentralbox versorgt; liefert Kaltluft-Sensorik, ungestörten GNSS-Empfang und 60W USB-PD Ladeleistung für Smartphones und Navigationsgeräte (Garmin Zūmo XT2 / Tread / Chigee AIO-5 / Carpuride).
* **All-in-One Under-Perch Spiegel-Pod:** An der linken Spiegelaufnahme montieren (Daumen-PTT + bernsteinfarbene BSD-Radar-Warn-LED).
* **Koffer-Pods:** Strikt **fahrzeugfest** am Motorrad montieren – entweder am Rohr-Kofferträger über das geschützte [GSA Cage Dock](../../hardware/cad/scad/02_pod_base/adventure_gsa_cage_dock.scad) im 45 mm Totraum zwischen Alukoffer und Radkasten oder in der Sitzbank-Bügelfalte über das [Transition Dock](../../hardware/cad/scad/02_pod_base/adventure_transition_dock.scad). *(Wichtig: Pods niemals im Inneren von Aluminiumkoffern montieren, da Aluminium 2,4-GHz-Signale wie ein Faradayscher Käfig abschirmt!).*
* **Heck-Radar:** Über den minimalen [Adventure Rack Radar Mount](../../hardware/cad/scad/02_pod_base/adventure_rack_radar_mount.scad) direkt an das hintere Ø 18 mm Rohr der Gepäckbrücke klemmen. Der $45^\circ$-Abweiserkeil schützt vor Steinschlag grobstolliger Enduroreifen; Topcases bleiben dank Montage von unten voll zugänglich und per Schnellverschluss abnehmbar.

---

### 5.3 Begleitfahrzeug- & Autokolonnen-Installation (Support-Car / Van / Wohnmobil)

> [!TIP]
> **DIE v10.0 REVOLUTION IM BEGLEITFAHRZEUG: ZENTRALBOX & FRONT-NODE WIEDER VEREINT!**  
> In den früheren Generationen (v8.0/v9.0) mussten Zentralbox und Front-Node im Auto zwingend getrennt werden (Fahrersitz vs. Beifahrersitz), um extreme Nahfeld-Kopplung und De-Sensing der beiden 6.5-GHz-UWB-Antennen zu verhindern.  
> **Mit dem vollständigen Entfall von UWB in v10.0 gibt es keinerlei Funkkonflikt mehr:**  
> Im Begleitfahrzeug können **Zentralbox (`PCBA 01`) und Front-Node (`PCBA 05`) ab sofort wieder direkt zusammen montiert werden** (als kompakte, gestackte oder nebeneinander montierte „All-in-One Car Support Core Unit“)!

```
                v10.0 ALL-IN-ONE CAR SUPPORT TOPOLOGIE (10-MINUTEN-SETUP)
+-----------------------------------------------------------------------------------------+
| WINDSCHUTZSCHEIBE / A-SÄULE:                   SONNENBLENDEN:                           |
| [ SAM-M10Q GNSS-Puck an Scheibenbasis ]        [ Pod 1 (Fahrer) & Pod 2 (Beifahrer) ]   |
| (Im unbedampften Mautbox-Scheibenfenster)      (2.4 GHz strahlt frei durch Frontscheibe)|
+-----------------------------------------------------------------------------------------+
       ^                                                        ^
       | Dünnes I2C-Sensorkabel                                 | 2x 4-Draht USB-PD Zuleitungen
+---------------------------------------------------------------+-------------------------+
| ZENTRALE "CAR SUPPORT CORE UNIT" (Kompakt unter Beifahrersitz oder Mittelkonsole):       |
| +------------------------------------+     +------------------------------------------+ |
| |        FRONT-NODE (PCBA 05)        |<===>|           ZENTRALBOX (PCBA 01)           | |
| | * 4-Port USB-Hub für Infotainment  | 10cm| * ESP32-S31 AI-Host & 3x FSC-BT802 Audio | |
| | * 20W USB-PD Lade-Bypass Ottocast  | Bus | * SX1262 LoRa Notfunk & Diebstahl-Sentry | |
| +------------------------------------+     +--------------------+---------------------+ |
+-----------------------------------------------------------------|-----------------------+
       |                                                          |
       | USB-Kabel & PTT                                          | Koaxialkabel (RG-174)
       v                                                          v
+--------------------------------------+      +-------------------------------------------+
| MITTELKONSOLE (Bedienbereich):       |      | EXTERNE 868-MHz-MAGNETFUSS-DACHANTENNE:   |
| * OEM Media-USB (Nur Daten D+/D-)    |      | * Haftet kratzfrei auf dem Autodach       |
| * AAWireless/Ottocast an OMB (5V/3A) |      | * Dach als HF-Groundplane liefert         |
| * PTT-Taster an Schalthebel/Handbremse|      |   15–25 km echte LoRa-Reichweite zur Gruppe|
+--------------------------------------+      +-------------------------------------------+
```

1. **Platzierung der vereinten Core Unit:**
   * Zentralbox und Front-Node werden als Doppel-Einheit im thermisch kühlen Fußraum unter dem Beifahrersitz oder im Mitteltunnel platziert.
   * **Stromversorgung mit nur EINEM Kabel:** Ein einziges 12V-Automotive-Kabel führt zur 12V-Zigarettenanzünderdose (Fond oder Mittelkonsole) – kein Y-Kabel-Wirrwarr quer durch den Fahrzeuginnenraum mehr nötig!
2. **Kabelausgänge der vereinten Einheit:**
   * **Nach oben zum Dach:** Ein $2{,}5\,\text{m}$ langes RG-174 Koaxialkabel führt unter dem Teppich nach hinten durch die Heckklappendichtung zur externen $\varnothing 30\,\text{mm}$ Magnetfuß-Dachantenne. Garantiert $15\dots 25\,\text{km}$ LoRa-Reichweite zur Motorradgruppe über Berge hinweg (überwindet die Faradaysche Dämpfung der Blechkarosserie).
   * **Zur Frontscheibe:** Ein dünnes 4-adriges Sensorkabel führt zur Scheibenbasis (Mautbox-Fenster) zum SAM-M10Q GNSS-Puck.
   * **Zu den Sonnenblenden:** Zwei 4-adrige Flachbandkabel führen verdeckt entlang der A-Säulen-Dichtungen zu Pod 1 (Fahrer: Sena/OMM) und Pod 2 (Beifahrer: Cardo/Midland).
   * **Zur Mittelkonsole (AAWireless Clean Power-Injection & VBUS-Isolierung):**
     * Der AAWireless- oder Ottocast-Adapter wird für die Stromversorgung direkt an den $5\,\text{V}\,/\,3\,\text{A}$ ($15\,\text{W}$) Port `J4` der Front-Node angeschlossen.
     * Ein reines High-Speed Datenkabel führt in den OEM-Media-USB-Port des Autos – **wichtig: Pin 1 (`VBUS`) muss zwingend isoliert sein** (z. B. mit einem schmalen Streifen Kapton-Band auf dem USB-A-Stecker oder einem Data-Only-Blocker). Werkseitige Y-Kabel mancher Dongles schalten VBUS oft hart parallel, was bei Zündung-Aus durch Phantomspannungen des Autos die Starterbatterie leersaugen würde!
     * **Effekt:** Das Auto-Radio empfängt sofort stabiles Android Auto / Apple CarPlay ohne Bootloops. Das Auto liefert 0,00 mA Strom, und OMB schaltet den Dongle bei Zündung AUS (`KL15 = OFF`) automatisch komplett stromlos. Ein manueller Wippschalter entfällt!
     * **PTT-Pflicht für Sprache:** Da die Auto-Headunit Musik/Hörbücher abspielt und OMB nicht die Single Source im Audiopfad ist, ist ein physischer PTT-Taster (mit Klett am Schalthebel oder Handbremse) zwingend erforderlich, um ein Einsprechen der Pkw-Innenraummusik in den Motorradfunk sicher zu verhindern. Reines VOX ist im Pkw ungeeignet.
3. **Mietwagen- & Rallye-Tauglichkeit:** Das gesamte Setup ist in weniger als 10 Minuten in jedem beliebigen Begleitfahrzeug einsatzbereit und hinterlässt beim Ausbau null Montagespuren.

---

## 6. Endabnahme, Probefahrt & Sign-Off Checkliste

1. **Zündungs-Check (KL15):**
   * Zündung EIN: Zentralbox und Front-Node erwachen synchron in $< 500\,\text{ms}$.
   * USB-PD Schienen stabil; grüne Status-LED an `PCBA 01` leuchtet permanent.
   * Spiegel-LEDs quittieren für 1,0 s (Amber Selbsttest).
2. **Koffer-Pods & Ladefunktion:**
   * Slide-in Deckel mit Smart-Keyfob entriegeln und prüfen: Schnappt weich ein und aus.
   * Smartphone / Action-Cam an den Koffer-USB-Port anstecken: Lädt zuverlässig mit vollem PD-Ladestrom.
   * Intercom-Kommunikation prüfen: Audio wird verlustfrei und brummfrei über das Headset übertragen.
3. **Totwinkel-Radar Test:**
   * Eine Person nähert sich von hinten dem stehenden Motorrad: Die Amber-LED am linken Under-Perch Spiegel-Pod leuchtet ab 25 m Entfernung kontinuierlich auf.
   * Linken Blinker setzen, während sich die Person im Erfassungsbereich befindet: Warn-LED blitzt mit 8 Hz Rot/Amber; Heck-Radar Strobe-LEDs warnen nach hinten.
4. **Infotainment & Headunit (CVO Road Glide ST):**
   * 12.3" Skyline OS Display verbindet sich binnen 15 Sekunden drahtlos mit Apple CarPlay / Android Auto über den Dongle im Handschuhfach.
   * Sprachbedienung über den PTT-Taster am Spiegelfuß startet die Siri / Google Assistant Navigation ohne Fehltrigger.
5. **Probefahrt & Dynamik:**
   * Knowles Fahrtwind-Mikrofon regelt die Lautstärke des Helmsystems bei steigender Geschwindigkeit harmonisch nach.
   * Raised-Cosine Ducking senkt Musik bei Funksprüchen weich um $-18\,\text{dB}$ ab.
6. **Zündung AUS:**
   * Zündung ausschalten: Zentralbox meldet sauberen Shutdown; USV sichert alle Logdaten.
   * Diebstahl-Sentry auf LoRa 868 MHz bleibt im Ultra-Low-Power-Modus 24/7 aktiv.
