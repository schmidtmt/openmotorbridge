# 01 - Systemarchitektur, Universelle Satelliten-Topologie & Akustik

Dieses Dokument spezifiziert die übergeordnete Gesamtsystem-Architektur der **OpenMotorBridge v10.0 (Native USB-PD & Edge-AI Generation)**, die universelle Satelliten-Topologie, die fahrzeugfesten Montagekonzepte (Koffer, Rahmen, Heck, Riser bei 100 % kabellosem Helm-Komfort), die HF-Koexistenz sowie die nahtlose Integration in moderne OEM-Motorrad-Infotainmentsysteme.

---

## 1. Problemstellung & Architekturphilosophie

Klassische Motorrad-Kommunikationssysteme sind historisch stark fragmentiert:
* **Inkompatible Mesh-Standards:** Sena Mesh 2.0/3.0, Cardo DMC Gen1/Gen2, Midland Wave Mesh und analoger PMR446-Funk können nicht direkt miteinander kommunizieren.
* **HF-Übersteuerungen & De-Sensing:** Der gleichzeitige Betrieb mehrerer 2,4-GHz-Mesh-Transceiver an einem einzigen Montagepunkt (z. B. am selben Helm oder in einer gemeinsamen Box) führt zu massiver Empfänger-Desensibilisierung (*De-Sensing*), Intermodulation und Reichweiteneinbrüchen von bis zu $80\,\%$.
* **Proprietäre Infotainment-Sperren & Überhitzung:** Systeme wie Harley-Davidson Boom! Box GTS / Skyline OS oder BMW ConnectedRide verlangen oft teure, herstellereigene Schnittstellenmodule (z. B. HD WHIM). Versuche, Video-Spiegelungen (Apple CarPlay / Android Auto) über externe Dongles im geschlossenen Handschuhfach zu erzwingen, führen bei Sommerhitze und gleichzeitiger Ladung reproduzierbar zu thermischen Notabschaltungen des Smartphones und instabilen Verbindungsabbrüchen.

**OpenMotorBridge v10.0** löst diese Probleme durch eine modular entkoppelte **Satelliten-Topologie**, angebunden über einen **robusten 4-Draht Automotive Systembus (`VBUS`, `GND`, `CAN_H`/`D+`, `CAN_L`/`D-`)**, kombiniert mit dem **ESP32-S31** (Edge-AI Audio DSP) und der **Feasycom FSC-BT802 Triple-Module Architektur** (3× identische `FSC-BT802` / Qualcomm CSR8670 Bluetooth 5.1 Module für Smartphone, Fahrerhelm und Soziushelm).

> [!IMPORTANT]
> **Verbindliche Systemarchitektur & Grundprinzipien:**  
> 1. **Triple-FSC-BT802 Audio-Hub (PCBA 01):** `U9` (Smartphone A2DP Sink + HFP 1.8 Low-Latency Voice-Rückkanal), `U13` (Fahrerhelm A2DP Source + Mic In), `U14` (Soziushelm A2DP Source + Mic In) nutzen Feasycom FSC-BT802 (Qualcomm CSR8670).  
> 2. **Front Node (PCBA 05):** ESP32-S31 Node-Controller mit Feasycom FSC-BT802 (Qualcomm CSR8670) für die Infotainment- und Bike-Bridge (Abgriff von Werksnavi-Sprachansagen), Knowles MEMS und Lenkertaster.  
> 3. **Modularer Radar-Knoten (PCBA 08):** Rein optionales Upgrade (Stufe 2). Beherbergt autarkes 77-GHz-mmWave-Radar (Wheeltec MR20), 36x Halo-RGB Brems-/Warn-LEDs und 5.9 GHz V2X C-ITS Modul – vollständig befreit von Audio-/BT-Chips.  
> 4. **Intercom-Pods (`PCBA 03`) Dual-Mode & Phone-1-Architektur:** Einheitliche Rolle als „1. Handy“ (Phone 1) für Sena und Cardo — **montageort-neutral** (z. B. im Touring-Koffer, am Rohr-Kofferträger/Sturzbügel bei Enduros oder an den Sonnenblenden im Begleitfahrzeug). Die Mechatronik (KL15-Kaltstartimpuls, 5s Auto-Pairing, universelle Schiebeschlitten — ohne Pogo-Pins und ohne modellspezifische Hartplastik-Kassetten) bleibt in allen Stufen 1:1 identisch und hands-free. Beherbergt auf der Unterseite (`B.Cu`) das Feasycom `FSC-BT802` Modul (`U8`) mit integriertem 6-Bit Digital Step Attenuator `pSemi PE4312` (`U9`, 0..31.5 dB SPI-Dämpfung) für die Nahfeld-Pegelanpassung sowie den `ES8388` Codec (`U3`) für latenzfreie Kabel-PTT / OMM.  
> 5. **Cockpit-/Handschuhfach-Ladeinfrastruktur & endgültiger Entfall von CarPlay/AA:** Handschuhfach-USB-Hub (`PCBA 05B`) und anfälliges Apple CarPlay / Android Auto Videostreaming sind vollständig gestrichen. Ersatz durch den automotiven 30W Dual-Mode Schnellladeregler (`SW3526` auf Front-Node `PCBA 05`), der wahlweise drahtloses Qi-Laden (15W QuadLock / MagSafe) oder kabelgebundenes USB-PD/5V-Laden speist.

```
                                  GESAMTSYSTEM-TOPOLOGIE (v10.1)
+---------------------------------------------------------------------------------------------+
| 1. COCKPIT / LENKER & KEYFOB:                                                               |
|    * Front-Node (PCBA 05): ESP32-S31, ESP32-C5 (5 GHz Wi-Fi 6 TCU), FSC-BT802 (Bike-Bridge) |
|    * Modularer Sensor-Puck (PCBA 05D): SAM-M10Q GNSS, TMP117, OPT3001, BMP390, Knowles MEMS |
|    * Symmetrische Dual Under-Perch Spiegel-Pods (PCBA 05C: Links PTT & BSD | Rechts Cam/BSD)|
|    * Ladeport (J4 / SW3526): 30W Dual-Mode Schnellladung (15W Qi-Puck oder USB-PD / 5V)     |
|    * Smart-Keyfob (PCBA 07): ESP32-C3FH4 + SX1262 LoRa CH3 868.000 MHz (24/7 Alarm-Pager)   |
|    * Cockpit-HUD: Dual OLEDs (0x3C/0x3D) & PWA / Companion-App via WebBLE (COMM_48)         |
+---------------------------------------------------------------------------------------------+
| 2. ZENTRALE STEUERBOX (Unter der Sitzbank auf Batteriebrücke, IP67):                        |
|    * ESP32-S31 Dual-Core RISC-V (320 MHz, rein digitaler Audio-DSP & Mischpult, kein ES8388)|
|    * Triple-Feasycom FSC-BT802 (BT 5.1): U9 Smartphone (HFP 1.8), U13 Helm 1, U14 Helm 2    |
|    * Semtech SX1262 LoRa (4-Kanal 868/869 MHz) an USV-Schiene * Taoglas FXP895 (ANT1)       |
|    * USB2517I 7-Port USB 2.0 Hub (U8) * Quad-eFuse TPS4H160-Q1 (U12) * 4-Bit SDIO (J2)      |
|    * Dual-Power Input: 12V Bordnetz OR 5V USB-C Service (J3 mit LM66100 für Werkbank-Desk)  |
|    * LM5164-Q1 72V Step-Down * BQ24075 USV & 2.200 mAh LiPo-Puffer * TCAN334G CAN Listen-Only|
|    * Zwei-Kabel-Architektur: 6-Pin DTM (Bordnetz/CAN) + 16-Pin Peripherie-Bus (4 Stränge)   |
+--+---------------------------------------------------------------------------------------+--+
   |                                                                                       |
   v 16-Pin Automotive Peripherie-Bus (Verzweigt extern sauber in 4 autarke 4-Ader-Stränge) |
+-----------------------------------------+-----------------------------------------------+
| 3. INTERCOM-POD 1 (PCBA 03, Flanke L):  | 4. INTERCOM-POD 2 (PCBA 03, Flanke R):        |
| * Montageort-neutral (Koffer / Rahmen / | * Montageort-neutral (Koffer / Rahmen /       |
|   Sonnenblende), universelle Schlitten  |   Sonnenblende), universelle Schlitten        |
| * Mechatronik (KL15-Kaltstart, 5s Pair) | * Mechatronik (KL15-Kaltstart, 5s Pair)       |
| * B.Cu: FSC-BT802 (U8) + PE4312 DSA (U9)| * B.Cu: FSC-BT802 (U8) + PE4312 DSA (U9)      |
| * ES8388 Codec (U3) für Kabel-PTT / OMM | * ES8388 Codec (U3) für Kabel-PTT / OMM       |
+-----------------------------------------+-----------------------------------------------+
   |                                                                                       |
   +-> 5. BORDNETZ & CAN (Kabel 1): 6-Pin Deutsch DTM (KL30, KL15, GND, CAN_H, CAN_L, Schirm)
   +-> 6. HECK-RADAR (Strang 4 - REIN OPTIONAL): 4-Draht 12V Power & USB 2.0 Backbone      |
   |      Wheeltec MR20 77-GHz Radar (PCBA 08, ESP32-C5) + 36x Halo-RGB + 5.9 GHz V2X RX   |
   |                                                                                       |
   v Strang 1: 4-Draht Automotive Backbone (12V Power & 480 Mbps USB 2.0 durch Rahmentunnel)
+-----------------------------------------------------------------------------------------+
| 7. FRONT-NODE (PCBA 05 am Lenker-Riser / Gabelbrücke):                                  |
| * ESP32-S31 (2.4 GHz Navi-SoftAP) + ESP32-C5 (U9, 5 GHz Wi-Fi 6 TCU-Uplink via SDIO)    |
| * FSC-BT802 (U2): Drahtlose Werksnavi-Audio-Bridge (SkylineOS / Boom! Box / BMW TFT)    |
| * SW3526 (U5): Autonome 30W USB-PD & 15W Qi-Schnellladung (kein USB-Hub, kein CarPlay)  |
| * Modularer Sensor-Puck (PCBA 05D), Dual Cockpit OLEDs (0x3C/0x3D) & Spiegel-Pods (05C) |
+-----------------------------------------------------------------------------------------+
| 8. BEGLEITFAHRZEUG- & KOLONNEN-TOPOLOGIE (Pkw / Support-Van / Rallye / Wohnmobil):      |
| * All-in-One Car Support Core Unit: Zentralbox (PCBA 01) & Front-Node (PCBA 05) vereint |
| * Absetzbarer Sensor-Puck (PCBA 05D) an Windschutzscheibe via 1,5m Kabel                |
| * 2 Intercom-Pods an den Sonnenblenden (Fahrer Pod 1, Beifahrer Pod 2: Sena/Cardo/OMM)  |
| * Pkw-OBD2 (Listen-Only): Flaches Winkelkabel unter Einstieg/Teppich ODER BLE-OBD2      |
| * Externe 868-MHz-Magnetfuß-Dachantenne als Standard (15-25 km LoRa-Reichweite)         |
+-----------------------------------------------------------------------------------------+
```

### 1.1 Das Leitmotiv: Den Lead unterstützen, nicht ersetzen

Klassische Telematik- und Assistenzsysteme neigen zum digitalen Paternalismus: Sie überfrachten das Cockpit mit Schaltempfehlungen, unaufgeforderten Stau-Warnungen und Navigations-Pop-ups. OpenMotorBridge folgt einer radikal gegensätzlichen Philosophie, die auf realer Gruppen-Fahrpraxis basiert:

* **Der Lead-Fahrer ist der beste Sensor der Welt:**
  * Kein Algorithmus und kein Satelliten-Uplink erkennt in Echtzeit Rollsplitt in der Kurve, eine unübersichtliche Baugrube, einen schleichenden Traktor oder Wildwechsel so präzise wie das geschulte Auge des vorausschauenden Tourguides.
  * Eine dreisekündige Ansage über die Intercom (*"Achtung, Baustelle rechts, wir fädeln links ein!"*) erreicht die gesamte Gruppe in Millisekunden, erfordert null Blickabwendung vom Asphalt und ermöglicht sofortige Anpassung von Tempo und Schräglage.
* **Primat der stabilen, markenübergreifenden Intercom:**
  * Die primäre Aufgabe von OpenMotorBridge ist es daher nicht, den Fahrer zu belehren, sondern die **unterbrechungsfreie Sprachkommunikation zwischen inkompatiblen Headset-Ökosystemen (Sena, Cardo, OMM)** felsenfest zu garantieren.
* **Respekt vor bewährten visuellen Signalen:**
  * Selbst bei einem unvorhergesehenen Funkausfall (z. B. leere Headset-Akkus) bricht eine gut geführte Gruppe nicht zusammen: Der aufmerksame Lead-Fahrer kontrolliert regelmäßig die Rückspiegel. Setzt ein Gruppenmitglied den rechten Blinker oder gibt Lichthupe, reagiert der Tourguide sofort und steuert die nächste Haltemöglichkeit an.
  * Digitale Systeme dürfen diese erprobten menschlichen Routinen niemals durch störende Cockpit-Menüs behindern.
* **Diskrete Signalisierung statt digitalem Paternalismus (Human-in-the-Loop):**
  * Das System unterlässt jegliche ungefragte Roboter-Sprachansagen in fremde Gruppen-Meshes (keine automatischen TTS-Durchsagen wie *"Achtung: Konvoi abgerissen!"* in den Sena/Cardo-Kanal).
  * Stattdessen informiert OpenMotorBridge den Fahrer **diskret und privat** (haptischer Alarm am Smart-Keyfob in der Jackentasche, dezenter Audio-Ping nur im eigenen Helm, optische Warn-LEDs an beiden Rückspiegeln).
  * Der menschliche Fahrer behält die volle Souveränität: Er prüft die Situation kurz im Rückspiegel oder auf dem Dashboard und entscheidet selbst, ob und wie er seine Mitfahrer mit eigener, natürlicher Stimme über die Intercom informiert. Das System stärkt die menschliche Führungskompetenz, anstatt sie zu bevormunden.

---

## 2. Modulare Systemphilosophie & Montagefreiheit (Die standardisierten Funktionsknoten)

OpenMotorBridge v10.0 definiert die Plattform über **standardisierte Funktionsknoten**:
1. **Zentralbox (Main ECU * PCBA 01):** Zentraler Rechenkern (**ESP32-S31** Dual-Core RISC-V @ 320 MHz, zentraler rein digitaler Audio-DSP und Mischpult mit deterministischem Raised-Cosine Ducking — ohne analogen ES8388 Codec), **Triple-Feasycom FSC-BT802 Bluetooth 5.1 Audio-Architektur** (drei identische `FSC-BT802` / CSR8670 Module: `U9` für Smartphone-Link mit A2DP Sink und HFP 1.8 Low-Latency Voice-Rückkanal; `U13` für Fahrerhelm A2DP Source + Mic In; `U14` für Soziushelm A2DP Source + Mic In), Multi-Port Automotive Power-Engine (`U12 TPS4H160-Q1`), 72V Automotive Step-Down (`LM5164-Q1`) und LiPo-USV (integrierter `BQ24075` PMIC mit 2.200 mAh Flachzelle an `J5`: puffert Startspannungseinbrüche beim Anlassen ab und versorgt Zentralbox & SX1262 LoRa beim sauberen Herunterfahren und im Standby). **Dual-Power Input:** Unterstützt neben dem 12V Bordnetz auch einen **USB-C Service-Eingang (`J3`)** mit Ideal-Diode OR-ing (`LM66100`) – ermöglicht Flashen, Testen und Kalibrieren auf der Werkbank mit jedem USB-C-Netzteil. **Zwei-Kabel-Architektur:** Kabel 1 (6-Pin Deutsch DTM) für Bordnetz & CAN; Kabel 2 (16-Pin Automotive Connector) für die 4 autarken Systemstränge (Front-Node, Pod 1, Pod 2, Radar MR20). Beherbergt den **Semtech SX1262 LoRa-Transceiver (868/869 MHz)** direkt an der USV-Schiene an Taoglas FXP895 im Deckel (`ANT1`) für Diebstahlschutz, Langzeit-Standzeit-Monitoring und Keyfob-Pager, sowie die Taoglas FXP73 Deckelantenne (`ANT2`) für maximale Smartphone-Reichweite. *(Montage mittig unter der Sitzbank auf der Batteriebrücke).*
2. **Intercom-Pod 1 & 2 (`PCBA 03`, linke & rechte Fahrzeugflanke):** Montageort-neutrale Universal-Intercom-Pods (z. B. im Touring-Koffer, am Rahmenrohr/Kofferträger einer Enduro oder an den Sonnenblenden im Begleitfahrzeug) mit Slide-in Deckel und wetterfester 4-Pin Magnet-Abreißkupplung (IP68). Beherbergt die Trägerplatine `PCBA 03` mit `ESP32-C6` (`U1`, natives USB 2.0 Backbone-Interface), Feasycom `FSC-BT802` (`U8`) + `pSemi PE4312` DSA (`U9`) auf der Unterseite (`B.Cu`) für drahtlose Nahfeld-BT-Kopplung an das OEM-Intercom sowie den lokalen `ES8388` Audio-Codec (`U3`, Kelvin-Masse) für latenzfreie Kabel-PTT / OMM.
   * **Einheitliche Identität („Phone 1“):** OpenMotorBridge tritt gegenüber beiden OEM-Systemen (Sena SPIDER X Slim und Cardo Packtalk Edge) ausnahmslos als „1. Handy“ (Phone 1) auf. Der Benutzer koppelt immer über das standardmäßige 5s-Phone-Pairing.
   * **Hands-Free Mechatronik (2 Hubmagnete auf Universalschlitten):** Zwei Mini-Hubmagnete (`ACT_1`, `ACT_2`) auf universeller Doppel-Schiebeschlitten-Schiene (`012_universal_actuator_slide_bracket.scad`) lösen prellfrei statische Halte-Impulse aus (Zündung-AN KL15 Kaltstart 1,5–2,0 s; automatisierter Koppelbefehl *Phone Pairing* 5,0 s; Cardo DMC-Grouping 5,0 s). Der Fahrer muss den Intercom-Pod zum Koppeln oder Einschalten nie öffnen.
   * **PWA-Profilauswahl & Audio-Routing-Modus:**
     * **Intercom-Profilauswahl:** In der PWA (`#select-pod1-profile` / `#select-pod2-profile`) wählt der Anwender das eingelegte Gerät (`sena_spider_x`, `cardo_dmc_gen2`, `omm_2g4`, `omm_446`). Die Mechatronik-Sequenzen und BLE-GATT-Treiber werden vollautomatisch konfiguriert.
     * **Wählbarer Audio-Modus:** Der Fahrer kann in der PWA jederzeit zwischen *„Hi-Fi Wireless (<20 ms FSC-BT802 A2DP Musik & Sprache)“* und *„Zero-Delay Kabel (<0,2 ms ES8388 reine PTT-Sprache)“* umschalten. Im Kabelmodus geht das `FSC-BT802` am Intercom-Pod in den Deep-Sleep (spart ca. 35 mA und schaltet 2,4 GHz HF aus). Die BLE-Steuerung über den `ESP32-S31` (Kanäle 1–9, Mute, Akku-Telemetrie) bleibt in beiden Modi zu 100 % identisch aktiv.
3. **Front-Node & Cockpit-Bedieneinheit (PCBA 05 am Lenker-Riser):** Am Lenker-Riser / oberen Gabelbrücke montiert. Ausgestattet mit **ESP32-S31** Node-Controller und **Feasycom FSC-BT802** (Qualcomm CSR8670, aptX Low Latency) als Bike- und Infotainment-Bridge (digitaler Abgriff von Navigationsansagen der Werks-Headunit wie Harley SkylineOS oder BMW Navigator). **Modularer Sensor-Puck ("Körbchen"):** Integriert u-blox SAM-M10Q Multi-GNSS, TI TMP117 Außenthermometer, OPT3001 Umgebungslicht und Knowles MEMS-Windmikrofon. Direkte Schnittstelle zu den symmetrischen Dual Under-Perch Spiegel-Pods und Lenkertastern.
4. **Symmetrische Dual Under-Perch Spiegel-Pods (Links & Rechts, PCBA 05C):** Formschön jeweils unter die Spiegelschrauben geklemmt.
   * **Linker Spiegel-Pod:** Taktiler Daumen-PTT-Taster (Funk/Intercom & Sprachassistent) + bernsteinfarbene Totwinkel-Warn-LEDs (BSD).
   * **Rechter Spiegel-Pod:** Taktiler Daumen-Taster für Action-Cam (Highlight-Tag via BLE / Video Start/Stopp) + bernsteinfarbene Totwinkel-Warn-LEDs (BSD).
5. **Handschuhfach Schnelllade-Einheit (Reines 30W Fast-Charging):** Im Medienfach der Touring-Verkleidung. Der historische USB-Hub (`PCBA 05B`) und fehleranfällige Display-Spiegelungs-Dongles entfallen vollständig.
   * **Reine 2-Draht DC-Speisung:** Keine störanfälligen USB-Datenleitungen ins Fach, keine EMV-Einkopplung.
   * **Echter Fast-Charger:** Automotive 30W–36W USB-PD 3.0 / QC 4.0 Buck-Engine.
   * **Magnetischer Qi-Ladepuck (15W induktiv):** Qi2 / MagSafe kompatibler Lade-Puck, auf dem das Smartphone im Fach magnetisch arretiert lädt. Da kein CarPlay-Videostreaming läuft, bleibt das Telefon thermisch vollkommen stabil.
   * **Zusatz-Ladeanschluss:** Parallele USB-C PD Buchse (bis 30 W) für Dashcam, Action-Cam, Powerbank oder Zweitgerät.
6. **Heck-Radar 2.0 Sub-MCU (PCBA 08 am Heck – REIN OPTIONAL):** 
   * **100 % Modulares Upgrade (Stufe 2):** Die Basis (Stufe 1) läuft autark ohne Radar.
   * **Reiner Radar- & Sicherheits-Knoten:** Autonomes 77-GHz Heck-Radar (Wheeltec MR20) mit 36 Strobe-Warn-LEDs (Halo-Wings) und 5.9 GHz V2X C-ITS Modul (ESP32-C5). Vollständig frei von Bluetooth-Chips (alle Pod-BT-Verbindungen liegen direkt auf PCBA 03).

```
                     DIE STANDARDISIERTEN FUNKTIONSKNOTEN (v10.0)
+-----------------------------------------------------------------------------+
| 1. FRONT-NODE (Am Lenker-Riser):  PCBA 05 (ESP32-S31 + FSC-BT802 Bike-Bridge)|
|    PCBA 05D Puck (SAM-M10Q GNSS, TMP117, OPT3001), Knowles Wind-MEMS        |
+-----------------------------------------------------------------------------+
| 2. SYMMETRISCHE DUAL UNDER-PERCH SPIEGEL-PODS (PCBA 05C Links & Rechts):    |
|    * Links:  Taktile PTT-Taste, Linke Totwinkel-Warn-LEDs (2x BSD Amber)    |
|    * Rechts: Taktile Action-Cam-Tag Taste, Rechte Totwinkel-LEDs (2x Amber) |
+-----------------------------------------------------------------------------+
| 3. HANDSCHUHFACH (Reines 30W Fast-Charging): Keine USB-Datenleitungen!      |
|    * Magnetischer Qi-Ladepuck (15W induktiv, Qi2/MagSafe)                   |
|    * Echter USB-C PD 3.0 Zusatz-Schnellladeport (bis 30W für Zubehör)        |
+-----------------------------------------------------------------------------+
| 4. ZENTRALBOX (Unter Sitz/Akku): ESP32-S31 AI-Host & DSP-Mischpult,         |
|    Triple-FSC-BT802 (U9 Phone mit HFP-Rückkanal, U13 Helm 1, U14 Helm 2),   |
|    SX1262 LoRa 868/869MHz, Multi-Port Power Engine, USV, Zwei-Kabel-Port    |
|    Dual-Power Input: 12V Bordnetz OR 5V USB-C Service (Werkbank/Desk)       |
+------------------------------+----------------------------------------------+
| 5. INTERCOM-POD 1 (Flanke L):  | 6. INTERCOM-POD 2 (Flanke R):                |
| * Mechatronik (KL15) 1:1     | * Mechatronik (KL15) 1:1                     |
| * Kabel-Audio: ES8388 + USB  | * Kabel-Audio: ES8388 + USB                  |
| * Wireless: FSC-BT802 + DSA  | * Wireless: FSC-BT802 + DSA                  |
+------------------------------+----------------------------------------------+
| 7. HECK-RADAR (PCBA 08 am Heck - REIN OPTIONAL): 77 GHz Radar, 36x Strobe,   |
|    ESP32-C5 passiver 5.9 GHz ITS-G5 V2X RX-Sniffer (keine BT-Audio-Chips)   |
+-----------------------------------------------------------------------------+
```

> [!NOTE]
> **Montagefreiheit - *Your Vehicle, Your Choice*:**  
> Wo und wie ihr diese Module an eurem Fahrzeug platziert, ist bewusst **völlig euch überlassen**! OpenMotorBridge stellt die standardisierten Elektronik- und Gehäuse-Dimensionen sowie die Schnittstellen bereit.  
> Für ausgewählte Plattformen liefern wir in **[Kapitel 08 (Mechanik & Gehäuse)](08_enclosures_mechanics_cad.md)** komplett durchentwickelte, 100 % schraub- und klebefreie **Referenz-Montagekits** mit:
> * **Referenz-Kit 1 (Harley-Davidson CVO Road Glide ST & New Touring FLTRX/FLHX):**
>   - **ZERO OUTER FAIRING REMOVAL:** Niemals die lackierte Sharknose-Außenhaut oder Lautsprechergitter abhebeln! Die Außenverkleidung bleibt unangetastet.
>   - **ZERO FUEL TANK LIFTING:** 4-Draht Backbone-Kabel wird per Nylon-Einziehfeder in 5 Minuten durch den offenen Harley-Kabelkanal im Rahmentunnel gezogen. Tank bleibt montiert.
>   - **Front-Node am Riser / Gabelbrücke:** Perfekte Fahrtwindkühlung ($< 35^\circ\text{C}$), beste GNSS-Sicht.
>   - **Symmetrische Dual Under-Perch Spiegel-Pods:** Links PTT & BSD-LED; Rechts Action-Cam-Tag & BSD-LED unter den Spiegelschrauben.
>   - **Handschuhfach von unten:** Durch OEM-Gummitülle erschlossen (keine Kabel über Türdichtungen!).
>   - **Pod 1 & 2 in den Koffer-Innenwänden:** Slide-in Deckel mit FOB-Magnetriegel, Zwischendeckel und interner USB-Ladedose; 4-Pin Magnet-Abreißkupplung am Rahmen.
>   - **Zentralbox:** Im Batteriefach unter dem Sitz. Dual-Power Input für Schreibtisch-Tests. Heck-Radar an Kennzeichenbrücke.
> * **Referenz-Kit 2 (Harley-Davidson Road King Special / FLHRXS):** Pod 1 & 2 in den Hartschalenkoffern, Front-Node an der Riser-Klemme / Scheinwerfer-Nacelle, Zentralbox unter der Sitzbank.
> * **Referenz-Kit 3 (Classic Bagger & Cruiser - Street Glide / Electra Glide):** Pod 1 & 2 in den Koffern, Front-Node am Riser / Batwing-Lenkeraufnahme, Zentralbox unter dem Sitz, optionales Radar unter dem Kennzeichen.
> * **Referenz-Kit 4 (Adventure & Touring Enduros - BMW GS, KTM Adventure, Africa Twin):** Pod 1 & 2 werden **strikt fahrzeugfest am Motorrad** montiert (am Rohr-Kofferträger oder in der Sitzbank-Bügelfalte; nicht im Inneren von Aluminiumkoffern!). Front-Node an der Navigationsstrebe über dem TFT. Radar am Heck-Gepäckträger.
> * **Referenz-Kit 5 (Pkw / Support-Van / Rallye-Begleitfahrzeug / Wohnmobil):** All-in-One Car Support Core Unit (Zentralbox + Front-Node vereint), 2 Intercom-Pods an den Sonnenblenden via Schnellwechsel-Clips, Pkw-OBD2 Listen-Only (flaches Winkel-Verlängerungskabel unter Einstiegsleiste/Teppich ODER optionaler BLE-OBD2-Dongle), externe LoRa-Magnetfuß-Dachantenne.


### 2.1 Whitepaper-Entwurfsentscheidung: Dezentrale Satelliten-Topologie vs. Monolithische Single-Box

In der frühen Konzeptphase wurde intensiv evaluiert, ob das gesamte System in einem einzigen, großen Zentralgehäuse (z. B. unter der Sitzbank oder hinter der Frontverkleidung) untergebracht werden sollte. Der monolithische Ansatz wurde nach physikalischen und messtechnischen Voruntersuchungen einstimmig verworfen:

#### Evaluierungsmatrix: Monolithische Zentralbox vs. OpenMotorBridge Satelliten-Architektur

| Bewertungskriterium | Option A: Monolithische Single-Box | Option B: Reine Lenker/Cockpit-Box | **Option C: OMB Dezentrale Satelliten (Gewählt)** |
| :--- | :--- | :--- | :--- |
| **HF-Selbststörung (Desensing)**| **Kritisch:** 2.4 GHz BLE, Wi-Fi, 868 MHz LoRa, GNSS L1/L5 & 72V Buck-Regler auf engstem Raum | **Kritisch:** Starkes Übersprechen auf Cockpit-TFT und Radio-Antenne | **Optimal (> 45 dB Isolation):** GNSS im Cockpit, Intercoms an den Heckflanken (Pod 1 & 2), geschirmter 4-Draht Bus |
| **Kabelbaum-Durchmesser** | **Massiv:** 26+ Einzelleitungen müssen quer durch das gesamte Motorrad gezogen werden | **Schlecht:** 18 Leitungen über den schwenkenden Lenkkopf (Kabelbruch-Risiko) | **Ultra-Schlank:** Zwei-Kabel-Architektur mit 4-Draht USB-PD/Daten-Strängen; ZERO Tank-Lifting im Rahmentunnel |
| **Thermische Verlustleistung** | **Hot-Spot (> 18 W):** 72V DC/DC + Audio-Endstufen + Akkuladung unter der Sitzbank | **Thermischer Hitzetod (> 85 °C):** Stauwärme direkt hinter der Scheinwerfermaske | **Perfekt verteilt:** Max. 3-4 W pro Gehäuse; passive Wärmeabfuhr ohne Hotspots |
| **GNSS-Zenitsicht & Radar** | **Verschattet:** Sitzbank und Fahrer-Körper blockieren Satelliten & Heck-Sichtfeld | **Schlecht:** Heck-Radar vom Lenker aus physikalisch unmöglich | **Ideal:** SAM-M10Q hat freie Sicht durch Windschild; Radar hat freie Sicht nach hinten an Peitsche 3 |
| **Fahrtwind-Abtastung (AGC)** | **Physikalisch unmöglich:** Unter der Sitzbank herrscht kein dynamischer Staudruck | **Möglich:** Windmessung direkt am Lenker | **Exzellent:** Knowles I2S MEMS direkt an der Frontscheibe im Front-Node |

1. **Die Physik der HF-Koexistenz (Vermeidung von Receiver Desensitization):**
   * GNSS-Signale treffen die Erde mit extrem schwachen Pegeln von ca. **$-130\,\text{dBm}$ bis $-160\,\text{dBm}$**.
   * Die Auslagerung von Multi-GNSS in das Cockpit (Front-Node) platziert den Empfänger direkt unter die dielektrische Kunststoff-Scheibe mit ungetrübtem $180^\circ$-Blickwinkel zum Himmel.
   * Durch die Verbannung von OMM 2.4 GHz aus dem Cockpit und den Einsatz des geschirmten **4-Draht Automotive-Busses** herrscht im Cockpit vollkommene Ruhe im 2.4-GHz-Spektrum. Das GNSS leidet unter null Anhebung des Grundrauschens (*Noise Floor Lift*).
   * Die räumliche Trennung zwischen Front-Cockpit und den Heck-Pods (Pod 1 links, Pod 2 rechts) garantiert physikalisch über **$46\,\text{dB}$ Freiraumdämpfung** zwischen den 2.4-GHz-Mesh-Stufen und der Cockpit-Elektronik.
2. **Kabelbaum-Zuverlässigkeit über den Lenkkopf:**
   * Jedes Kabel, das über den beweglichen Lenkkopf geführt wird, unterliegt während der Fahrzeuglebensdauer Millionen von Biegewechseln.
   * Durch die Auslagerung der Cockpit-, Display- und PTT-Funktionen in den **Front-Node (PCBA 05)**, der über das hochzuverlässige **4-Draht Automotive Backbone-Kabel** (durch den Harley-Rahmentunnel ohne Tank-Demontage) mit der Zentralbox verbunden ist, entfallen empfindliche HF-Funkstrecken und bruchgefährdete Einzelleitungen über die Lenkachse.
3. **Ergebnis:** Höchste Signalintegrität, null Hotspots, maximale Langlebigkeit und unübertroffene Montageflexibilität auf jedem Motorradtyp.

### 2.2 Universelle Gehäuse-Grundformen & Rohrbett-Option (Universal-V-Nut)
Für Naked Bikes, Enduros und klassische Rahmenrohre verfügen die Universal-Pod-Gehäuse (Typ B) an der Unterseite über eine integrierte $120^\circ$-Prismenkehle ($R = 15\,\text{mm}$):
* Passend für alle typischen Rohre von $\varnothing 18\,\text{mm}$ bis $\varnothing 35\,\text{mm}$ ($7/8"$, $1"$, $1\,1/8"$, $1\,1/4"$).
* 4 Einhängenasen für wetterfeste EPDM-Spannringe zur werkzeuglosen Schnellmontage ohne Lackkontakt.
* Durchgangsschlitze ($5{,}0 \times 2{,}5\,\text{mm}$) für Kabelbinder oder Schellen bei dauerhafter Diebstahlsicherung.

### 2.3 Kabelloser Helm-Komfort
* Die schweren Intercom-Geräte (Sena 50S / Cardo Edge) verbleiben wetter- und diebstahlgeschützt an den Motorrad-Pods (z. B. im Kofferdeckel oder unter der Abdeckung).
* Die Helme von Fahrer und Sozius bleiben zu $100\,\%$ leicht, aerodynamisch original und frei von Kabeln. Die Audio-Ein- und Ausgabe erfolgt vollkommen drahtlos über die integrierte Bluetooth-Schnittstelle der Zentralbox.

### 2.4 Universelle OEM-Adapter-Kompatibilität (Off-the-Shelf)
Die universellen Monocoque-Pods ($150 \times 70 \times 38\,\text{mm}$ mit werkzeuglosem Slide-in Deckel, Trockenklappe und $124 \times 53 \times 28\,\text{mm}$ Innenraum) nehmen alle handelsüblichen OEM-Geräte im ungeöffneten Originalzustand direkt in der oberen Bucht auf:
* **Klasse S (Direkte Pod-Aufnahme * OMB-Referenz):** z. B. Sena SPIDER X Slim (Primärempfehlung), Cardo Packtalk Edge (Air-Mount), OMM UCS 2.4 GHz - 100 % ungeöffnetes Originalgerät im universellen TPU-Elastomerbett auf dem `011_pod_slide_tray` gegen $20\,\text{g}$ Vibration, direkt an `PCBA 03` angebunden (USB-PD Ladeversorgung bis 30W, dedizierter ES8388 Audio-Codec, direkte elektrische PTT-Tastung oder BLE-Steuerung plus 2x mechatronische Kaltstart-Drücker auf `012_universal_actuator_slide_bracket` für automatisches Aufwecken bei KL15), null Pogo-Pins, null Löten am Headset, 100 % Erhalt von Werksgarantie & IP67-Schutz. Modellspezifische Hartplastik-Wechselkassetten sind vollständig eliminiert.
* **Klasse A (Drahtlos-Bridges & USB-Speisung):** z. B. Sena +Mesh (B2M-01), Sena MeshPort Blue/Red - versorgt über flaches 90° Micro-USB/USB-C Kabel, drahtlose Audioübertragung zum Helm, externe SMA-Bulkhead-Doppelbuchse mit Schutzkappe an der Frontblende.
* **Klasse B (Pogo-Pin Federkontakt-Cradles):** z. B. Sena 50S/60S/30K/20S EVO - vollwertiges analoges Audio (ES8388 Codec auf PCBA 03) und PTT-Tastung via AO3400A MOSFETs.
* **Klasse C (Magnetischer Air-Mount):** z. B. Cardo Packtalk Edge / Pro (Hinweis: Packtalk Neo unterstützt kein Laden während der Fahrt und ist ausgeschlossen) - werkzeugloses magnetisches Andocken über 2x N52 Neodym-Magnete.
* **Klasse D (Schiebe-Cradles):** z. B. Cardo Packtalk Bold/Black, Freecom-Serie - mechanische Gleitschiene mit Arretierfeder.
* **Klasse E (Analoger PMR446 Funk):** z. B. Midland G7/G9 Pro, XT30, Kenwood - 2-Pin Doppelklinkenanschluss mit PhotoMOS-PTT-Tastung.
*(Detaillierte Verkabelungsmatrix siehe [Spezifikation 02](02_intercom_matrix_profiles.md)).*

---

## 3. HF-Koexistenz & Raumdiversität ($> 35\,\text{dB}$ Entkopplung)

Werden Sena- und Cardo-Mesh-Geräte gleichzeitig betrieben, muss eine gegenseitige Blockade der 2,4-GHz-Empfänger zuverlässig verhindert werden:

1. **Räumliche Distanzierung ($d \ge 45\,\text{cm}$ durch Fahrzeug-Flankentrennung):**
   * **Keine Pod-Montage am Helm:** Die wetterfesten Monocoque-Pods ($150 \times 70 \times 38\,\text{mm}$) verbleiben grundsätzlich fest am Fahrzeug (z. B. linker und rechter Kofferdeckel, Rahmenrohre oder Sturzbügel). Die Helme von Fahrer und Sozius bleiben zu 100 % kabel- und pod-frei.
   * **Physische & metallische Barriere:** Pod 1 (linke Fahrzeugflanke / linker Koffer) und Pod 2 (rechte Fahrzeugflanke / rechter Koffer) nutzen den massiven Motorradrahmen, den Kraftstofftank, den Motorblock und die Heckstruktur als natürliche metallische HF-Abschirmung.
2. **Schirmdämpfung:**
   * Die Freiraumdämpfung über $> 50\,\text{cm}$ in Kombination mit der massiven metallischen Abschirmung durch die Fahrzeugstruktur erzielt eine **HF-Entkopplung von $> 35\,\text{dB}$**.
   * Damit sinkt der Einkopplungspegel des Nachbarsenders unter $-15\,\text{dBm}$, wodurch die Eingangs-LNAs beider Headsets im linearen Bereich arbeiten und kein *De-Sensing* auftritt.
3. **Klare Frequenzzonen & Entlastung des 2.4-GHz-Spektrums:**
   * Durch die Verbannung von OMM 2.4 GHz aus dem Cockpit und den Entfall von Funk-Backbones zugunsten des geschirmten 4-Draht Busses ist das Motorrad in absolut saubere Funkzonen gegliedert:
     * **Heckflanken (2.4 GHz):** Pod 1 (Sena) und Pod 2 (Cardo) sind durch Rahmen und Tank gegeneinander $> 35\,\text{dB}$ und zum Cockpit $> 46\,\text{dB}$ isoliert.
     * **Zentralbox (868 MHz LoRa):** Sitzt geschützt unter der Sitzbank an der USV-Schiene für 24/7 Diebstahlschutz und PTT-Backbone via 4-Draht Bus.
     * **Cockpit (1.575 GHz GNSS & 5 GHz Wi-Fi 6 TCU-Uplink via `ESP32-C5`):** Völlig frei von störendem 2.4-GHz-Dauerfeuer (nur gedrosselter `+2 dBm` SoftAP bei aktivem Cockpit-Navi).

---

## 4. Physische Schnittstellen & Signalmatrix

### 4.1 Zentralbox Zwei-Kabel-Architektur (Bordnetz, CAN & 16-Pin Peripherie-Bus)
Um unübersichtliches Kabelchaos und unlösbare Steckerbelegungen zu verhindern, trennt OpenMotorBridge v10.0 das fahrzeugseitige Bordnetz strikt vom modularen OMB-Peripheriebus über **zwei getrennte, wasserdichte Automotive-Industriestecker (IP67/IP69K)** an der Gehäusefront der Zentralbox:

#### A. Kabel 1: Fahrzeug-Bordnetz & CAN-Bus (6-Pin Deutsch DTM06-6S)
Direkte Anbindung an Batterie, Zündschloss und Fahrzeug-CAN:
* **Pin 1:** `KL30_IN` (+12V Dauerplus abgesichert, AWG20 0.5 mm²)
* **Pin 2:** `KL15_IGN` (+12V Zündungsplus Messung & Weckimpuls, AWG22 0.34 mm²)
* **Pin 3:** `VEHICLE_GND` (Fahrzeugmasse Batterie-Minus, AWG20 0.5 mm²)
* **Pin 4:** `CAN_H` (High-Speed CAN nach ISO 11898-2, AWG24 0.22 mm²)
* **Pin 5:** `CAN_L` (Low-Speed / Dominant CAN nach ISO 11898-2, AWG24 0.22 mm²)
* **Pin 6:** `CHASSIS_SHIELD` (Rahmen-Masse / EMV-Schirmgeflecht)

#### B. Kabel 2: OMB Peripherie-Bus (16-Pin Automotive Connector, z. B. TE Superseal / Deutsch DTM 16-Pin)
Führt 4 autarke Systemzweige (jeweils 4 Adern: `VCC`, `GND`, `D+`, `D-`) und verzweigt sich außerhalb der Zentralbox im geschützten Kabelbaum in 4 separate Peitschen:

| Strang / Peitsche | Anschlusstyp | Zielkomponente | Leistung & Übertragene Signale |
| :--- | :--- | :--- | :--- |
| **Strang 1 (Front-Backbone)** | 4-Pin Automotive Sealed | **Front-Node & Cockpit** (PCBA 05) | **60W Power-Budget** (`VBUS_60W`, AWG18), `GND` (AWG18), `CAN_H` / `CAN_L` bzw. USB (AWG26 verdrillt) |
| **Strang 2 (Intercom-Pod 1)** | 4-Pin Magnet-Abreißkupplung IP68 | **Intercom-Pod 1** (`PCBA 03`: Sena / Cardo / OMM) | **30W Power** (`POD1_VBUS`, AWG20), `POD1_GND` (AWG20), USB-Daten (AWG28 verdrillt) |
| **Strang 3 (Intercom-Pod 2)** | 4-Pin Magnet-Abreißkupplung IP68 | **Intercom-Pod 2** (`PCBA 03`: Cardo / Sena / OMM) | **30W Power** (`POD2_VBUS`, AWG20), `POD2_GND` (AWG20), USB-Daten (AWG28 verdrillt) |
| **Strang 4 (Heck-Radar - OPTIONAL)** | Binder M5 4-Pin IP67 / JST-GH | **Heck-Radar MR20 & V2X** (`PCBA 08`, keine BT-Audio-Chips) | **12V geschaltet** (`RADAR_12V`, AWG22), `RADAR_GND` (AWG22), USB 2.0 Telemetrie |

### 4.2 Universal Front-Node (PCBA 05) Cockpit-Schnittstellen (60W Power Budget)
Der Front-Node bündelt sämtliche Front-, Cockpit- und Sensorschnittstellen und wird über Strang 1 des Backbone-Kabels mit bis zu **60W Leistung** versorgt:
* **Modularer Sensor-Puck ("Körbchen"):** Integriert u-blox SAM-M10Q Multi-GNSS (Zenitsicht), TI TMP117 NIST-Thermometer, OPT3001 Lichtsensor und Knowles I2S MEMS. Rastet werkzeuglos direkt oben auf den Front-Node ein.
* **Cockpit-Displays & Anzeigen:** Speist optionale Cockpit-Displays (Turn-by-Turn Pfeilnavigation via BLE GATT `COMM_48`, TPMS, Radar-Warnanzeige).
* **Bedienelemente & Totwinkel-LEDs:** Direkte Anbindung an symmetrische Dual Under-Perch Spiegel-Pods (JST-GH) und diskrete Lenkertaster.
* **Dediziertes Motorrad-Navi (15W - Power-Only):** Speist Garmin Zūmo XT2 / Tread / Chigee AIO-5 / Carpuride direkt am Front-Node über eine 12V/1.25A bzw. 5V/3A DC-Leitung (reine Stromversorgung ohne störenden USB-Massenspeicher-Modus).
* **Action-Cam Dauerstrom (10W - Power-Only / BC 1.2 DCP):** Wetterfeste USB-C Zuleitung direkt am Front-Node (`PCBA 05`, `J8`) für GoPro Hero oder Insta360.
* **Handschuhfach Schnellladung (30W Fast-Charging):** Reine 2-adrige DC-Speisung (ohne Datenleitungen) für den magnetischen Qi-Ladepuck (15W induktiv) und den USB-C PD 3.0 Zusatz-Schnellladeport. Der historische 5-Port-Hub (`PCBA 05B`) entfällt ersatzlos.

---

## 5. Integration in OEM-Infotainmentsysteme

### 5.1 Harley-Davidson Boom! Box GTS & Skyline OS

#### 5.1.1 Audio-Integration & Werks-Bordnavi (FSC-BT802 Bike-Bridge)
* **Digitaler Sprachabgriff:** Die Frontnode (`PCBA 05`) nutzt das Feasycom FSC-BT802 Modul (Qualcomm CSR8670, aptX Low Latency), um sich per Bluetooth mit der Harley Boom! Box GTS oder Skyline OS zu koppeln.
* **Bordnavi-Sprachführung:** Verwendet der Fahrer das in der Harley integrierte Werksnavi auf dem großen Bildschirm, werden die Navigationsansagen vom FSC-BT802 abgegriffen, digital an den ESP32-S31 DSP der Zentralbox übertragen und mit **-12 dB Raised-Cosine Musik-Ducking** glasklar in die Helme eingespielt.
* **Cruise Mode (Lautsprecher-Umschaltung):** Bei aktiviertem Cruise Mode deaktiviert OMB das A2DP-Sink-Profil zur Headunit; die Harley schaltet die Musikwiedergabe automatisch auf die Verkleidungslautsprecher um, während Navi und Intercom privat im Helm verbleiben.

#### 5.1.2 Bewusster Entfall von Apple CarPlay / Android Auto Display-Spiegelung
* **Verlässlichkeit statt instabiler Hacks:** In früheren Konzepten wurde versucht, Apple CarPlay / Android Auto über USB-Dongles und Headset-Emulationen auf das Harley-Display zu erzwingen. Die Praxis zeigt jedoch: Diese Lösungen sind notorisch anfällig für Verbindungsabbrüche, scheitern an proprietären Firmware-Sperren und führen im geschlossenen Handschuhfach bei gleichzeitiger Ladung unweigerlich zur **thermischen Notabschaltung** des Smartphones.
* **Konsequente Bereinigung:** Display-Spiegelung (CarPlay/AA) ist vollständig aus der Systemarchitektur gestrichen. 
* **Ergonomie- & Display-Realität (Road Glide vs. BMW GS):**
  * **BMW GS / Adventure:** Das Smartphone hängt sichtbar am Lenker (QuadLock/SP Connect) ➔ Die OMB Companion App (Live-Schräglage, TPMS, Radar) oder Kurviger/Calimoto sind direkt im Sichtfeld.
  * **Harley Touring (Road Glide / Street Glide):** Am Lenker ist kaum Platz für eine Halterung, das Bike besitzt bereits ein großes Werksdisplay (6.5" bzw. 12.3"), und das Handy liegt unsichtbar im Handschuhfach auf dem Qi-Puck.
  * **Der ehrliche Kompromiss:** Die OMB-App wird auf der Harley nicht auf den Bildschirm gespiegelt. Der Fahrer nutzt für die Sicht das **Harley-Werksnavi auf dem Screen**, während das Smartphone im Handschuhfach als robuster Medien- und Telefon-Server arbeitet (oder Kurviger als Audio-Tourenführung im Helm).

#### 5.1.3 Werks-Lenkertasten-Bedienung (CAN-Bus Integration)
* **Harley CAN-Bus (LHCM / RHCM):** Die Zentralbox liest über den automotiven CAN-Transceiver (`TCAN334G U6`) die Tastendrücke der originalen Harley-Lenkerarmaturen in Echtzeit mit:
  * **Mediensteuerung:** Lautstärke (`Vol+` / `Vol-`), Track Vor / Zurück, Play / Pause werden direkt in **AVRCP 1.6** Befehle an das Feasycom `FSC-BT802` (`U9`) übersetzt. *(Hinweis: CAN-Decodierung aktiv, LHCM/RHCM→AVRCP/HFP-Mapping im RTM als `REQ-34` getrackt.)*
  * **Telefonie-Steuerung:** Eingehende Anrufe klingeln im Helm. Ein Druck auf die Werks-Taste am Lenker sendet `ATA` (Anruf annehmen). Langer Druck sendet `AT+CHUP` (Auflegen/Ablehnen). Das Gespräch wird dank HFP 1.8 mit Mikrofon-Rückkanal (< 20 ms Latenz) direkt über das Helm-Mikrofon geführt.
* **Dedizierter Action-Cam BLE Shutter-Bridge:**
  * Steuert GoPro, Insta360 und DJI direkt über BLE in direkter Sichtlinie ($< 0{,}5\,\text{m}$) via Lenker-PTT Doppel-Klick.
* **Intelligente Tankpausen-Automatik & KL15-Pufferkondensator (`C_BUF`):**
  * Pufferkondensator ($470\dots 1000\,\mu\text{F}$) hält den Controller bei Zündungsaus für $\approx 1\dots 2\,\text{s}$ am Leben, sendet *"Stop Recording"* an die Kamera und sichert die Datei.
* **Automotive Stromversorgung:** Vollständig gespeist über Strang 1 des OMB-Peripheriebusses (60W USB-PD); integrierter TI TPS63070 Buck-Boost Wandler garantiert Kaltstart-Stabilität nach ISO 7637-2 Pulse 4.

### 5.2 BMW Motorrad ConnectedRide & CAN-Bus Integration (Strikt Listen-Only)
* **Echtzeit-Telemetrie (100 % passiv):** Über den integrierten `TCAN334G` CAN-Transceiver (`U6`) lauscht die Zentralbox **strikt im Listen-Only-Modus** (kein aktives CAN-TX, kein Eingriff in Fahrzeug-Steuergeräte oder das Werks-TFT) auf dem Fahrzeugbus und erfasst Raddrehzahlen, Schräglage, Blinkersignale und Multi-Controller/Wonderwheel-Impulse.
* **Anzeige von Warnmeldungen:** Alle OMB-Status- und Warnmeldungen erfolgen rückwirkungsfrei über Helm-Audio-Pings, die Cockpit-OLEDs (`PCBA 05`), Spiegel-LEDs (`PCBA 05C`) und die PWA / Companion-App — niemals durch aktives Schreiben auf den Fahrzeug-CAN.

### 5.3 Heck-Radar 2.0 & Totwinkel-Assistent (Wheeltec MR20 77 GHz mmWave & Garmin Varia) an dediziertem Heck-Träger
* **Heck-Montage & Justage (Ohne Pod 3):** Das Heck-Radar wird vollkommen autark und ohne zusätzliches Gehäuse direkt über einen dedizierten, minimalen Halter (z. B. [`adventure_rack_radar_mount.stl`](../../hardware/cad/stl/02_pod_base/adventure_rack_radar_mount.stl) unter der Gepäckbrücke oder modellspezifische Adapter) montiert. Die Anbindung erfolgt über Strang 4 des 16-Pin Automotive Kabelbaums (Pins: 12V geschaltet, GND); die 20 Hz Radar-Zieltelemetrie wird über die geschirmte High-Speed Datenleitung (CAN/UART) an die Zentralbox übertragen. Eine bionische Hirth-Verzahnung ermöglicht eine verzugsfreie 100% waagerechte Ausrichtung.
* **Dual-Radar-Architektur (Zwei austauschbare Radar-Engines):**
  * **Radar 2.0 (Wheeltec MR20 77 GHz mmWave - Standard):**
    - Integriert in IP67-Flügel-Gehäuse ([`radar_mr20_housing.scad`](../../hardware/cad/scad/05_accessories/radar_mr20_housing.scad)) mit PCBA 08 (ESP32-C5 Dual-Band Sub-MCU).
    - 77 GHz FMCW Horn-Array mit $\pm 60^\circ$ ($120^\circ$) horizontaler Erfassung und bis zu $90\,\text{m}$ Reichweite.
    - 36-LED Neopixel-Doppel-Warnflügel (18 links, 18 rechts): Richtungsbezogene Totwinkel-Warnung, Bremslicht-Strobe bei Verzögerung $> 0{,}4\,g$, dynamisch expandierender Annäherungs-Halo bei herannahendem Verkehr ($TTC < 2{,}5\,\text{s}$).
    - Autarke 5.9 GHz ITS-G5 (V2X) Keramik-Patchantennenkammer im linken Flügel für Car-to-X Sicherheitswarnungen.
    - Binder Serie 707 M5 4-Pin IP67 Schnittstelle (Power + Macro-UART), mechanisch entkoppelt.
  * **Radar 1.0 (Garmin Varia RTL515 / eRTL615 - Legacy):**
    - 24 GHz Doppler-Streaming (0xAA Preamble, $140\,\text{m}$ Erfassung, $20\,\text{Hz}$ Update) über GoPro Lock Dock.
* **Dynamische Bedrohungs-Klassifikation & Time-To-Collision (TTC):**
  * $\text{TTC} = \frac{d}{v_{\text{rel}}}$.
  * **Grün (Clear):** Kein Fahrzeug im Gefahrenbereich oder $v_{\text{rel}} \le 10\,\text{km/h}$.
  * **Gelb (Annäherung):** $d \le 80\,\text{m}$ und $v_{\text{rel}} > 15\,\text{km/h}$ (Fahrzeug nähert sich normal).
  * **Rot (Kollisionsrisiko):** $\text{TTC} < 3{,}5\,\text{s}$ oder ($d \le 35\,\text{m}$ und $v_{\text{rel}} > 25\,\text{km/h}$).
* **Akustische Helm-Warnung (Prio-1 Ducking):** Bei Bedrohung (Gelb/Rot) senkt die Audio-DSP-Pipeline Musik und Intercom sofort auf **$-18\,\text{dB}$** ab ($< 15\,\text{ms}$ Attack) und spielt einen prägnanten **synthetisierten Doppelton-Ping** ($880\,\text{Hz} \rightarrow 1760\,\text{Hz}$ bei Gelb bzw. $988\,\text{Hz} \rightarrow 1976\,\text{Hz}$ bei Rot) ins Fahrer-Headset.
* **Astronomische Dimmung & Tunnel-Erkennung:**
  * Berechnung des Sonnenstandswinkels $\alpha_{\text{sun}}$ aus GNSS-Koordinaten und UTC-Zeit: Dimm-Level von 100 % (Tag) über Dämmerung bis 18 % (Nacht).
  * **Tunnel-Detektor:** Abriss des GNSS-Signals ($Fix = 0$ für $> 1{,}5\,\text{s}$) bei $v > 30\,\text{km/h}$ schaltet die Totwinkel-LEDs sofort auf Nacht-Dimmung (18 %), um Blendung im Rückspiegel zu verhindern.
* **Blinker-Kopplung:** Bei Rechtsblinken Überwachung der linken Vorfahrtsspur; bei Linksblinken zwingende Überwachung beider Spuren.

#### 5.3.1 Autarke Wettertrend-Engine (BMP390 mit GNSS-Höhenkompensation)
* **Physikalischer Luftdruck-Trend:** Normierung des gemessenen Absolutdrucks über die GNSS-Ellipsoidhöhe ($P_0 = P \cdot (1 - h / 44330)^{-5.255}$).
* **Trend-Klassifikation:** Erkennt barometrische Druckabfälle $> 2{,}0\,\text{hPa/h}$ oder Temperaturstürze $> 3\,^\circ\text{C}/15\,\text{min}$ als herannahende Unwetterfront - autark ohne Mobilfunk-Uplink.
* **Fahrsicherheits-Anzeige:** Warnmeldung erfolgt im Stillstand ($v = 0\,\text{km/h}$) oder bei Rastpausen.

#### 5.3.2 Notbremsblinken (Emergency Stop Signal - ESS) über das Heck-Radar & Power-Port
* **Funktionsweise (100% CAN Listen-Only konform):**
  * Erkennt die 6-Achsen-IMU der Zentralbox eine massive Gefahrenbremsung ($a_x < -6{,}0\,\text{m/s}^2$ bzw. $> 0{,}6\,\text{g}$ Verzögerung aus hohem Tempo):
  * Sendet OpenMotorBridge über den 4-Draht USB-Backbone Makrobefehle an das Heck-Radar 2.0 (`PCBA 08` / Wheeltec MR20):
    - Triggert die beiden 18-LED Neopixel-Warnflügel (36 LEDs gesamt) in einen ultrahellen, synchron pulsierenden $4{,}5\,\text{Hz}$ Bremslicht-Stroboskop-Blitz.
  * **Ergebnis:** Höchste Warnwirkung für nachfolgende Fahrzeuge, **völlig ohne Eingriff in die originale Fahrzeug-Bremsleitung oder den CAN-Bus**.

#### 5.3.3 TI TMP117 Hochpräzisions-Außentemperatur & Glatteis-Wächter (Port J12 an Front Node)
* **Messort & Cockpit-Integration:**
  * Der digitale Temperatursensor **TI TMP117** ($\pm 0{,}1\,^\circ\text{C}$ Laborpräzision nach NIST, 16-Bit I2C) ist direkt über den Qwiic-Port `J12` des Front Nodes (PCBA 05) angebunden.
  * Er sitzt geschützt im laminaren Kühlluft-Einlass (Cold Air Scoop) der Frontverkleidung - thermisch vollständig entkoppelt von Motorabwärme und direkter Sonnenbestrahlung.
* **I2C Busprotokoll & Auflösung:**
  * 16-Bit Auflösung ($0{,}0078\,^\circ\text{C}$ LSB, Messintervall 1,0 s).
* **Glatteis-Frühwarnung (Black Ice Guard):**
  * Sinkt die gemessene Temperatur auf $T \le +3{,}0\,^\circ\text{C}$ (Gefahr von überfrierender Nässe und Reifglätte auf Brücken und Pässen), triggert OMB eine zweistufige Sicherheitsreaktion:
    1. **Akustischer Warnton:** Ein diskreter, tiefer Doppelton-Ping ($440\,\text{Hz} \rightarrow 330\,\text{Hz}$) wird einmalig ins Headset eingespielt.
    2. **Visuelles Glatteis-Symbol:** Im PWA Ride HUD und auf den Spiegel-LEDs (`J9`) wird das blaue Eiskristall-Warnsymbol aktiv, bis die Temperatur dauerhaft $+4{,}5\,^\circ\text{C}$ überschreitet (Hysterese gegen Flackern).

### 5.4 LoRa 868 MHz Alarmanlagen-Pager & Parkplatzwächter (Werks-BCM + Autonom)
* **Das Problem herkömmlicher Alarmanlagen:** Geht an der Passhöhe oder am Hotel die Alarmanlage des Motorrads los, ist der Fahrer oft zu weit entfernt ($> 50\dots 100\,\text{m}$) und hört die Hupe nicht.
* **OpenMotorBridge als intelligenter LoRa-Pager:**
  1. **Werksalarmanlagen-Integration (z. B. Harley Smart Security / BMW DWA):**
     * OpenMotorBridge lauscht im Standby (versorgt über die interne `2.200 mAh` LiPo-USV-Zelle an `J5`) strikt Listen-Only auf dem CAN-Bus.
     * Schlägt die Werksalarmanlage an (`bcm_alarm_triggered == 1`), erkennt OMB dies sofort.
  2. **Autonome Überwachung (für Bikes ohne Werksalarm oder bei Intercom-Pod-Diebstahl):**
     * Die interne 6-Achsen IMU (`BMI270 U5`) erkennt Lageänderungen (Aufrichten vom Seitenständer, Erschütterung).
     * Die Reed-Kontakte an den Intercom-Pod-Slide-in-Deckeln erkennen das unbefugte Öffnen der Intercom-Pods.
  3. **Fernmelde-Alarm via LoRa CH3 `868.000 MHz` (`0xAB` Header, `PKT_BIKE_ALARM = 0x32`, AES-128-GCM):**
     * OMB sendet blitzschnell ein verschlüsseltes LoRa-Notfallpaket (max. `+14 dBm` ETSI `h1.4`, $1\dots 4{,}5\,\text{km}$ Reichweite, durchdringt Hotelbetonwände) an den Smart-Keyfob (`PCBA 07`) des Fahrers sowie optional ans Smart-Home-Gateway:
       > *"🚨 DIEBSTAHLWARNUNG: Dein Motorrad wird bewegt! (Distanz: 180 m)"*

### 5.5 Universelles BLE-Reifendruckkontrollsystem (TPMS) für Bikes ohne CAN-RDKS
* **Einsatzbereich:** Für alle Maschinen ohne werkseitigen CAN-Reifendruck (Naked Bikes, Sportler, Enduros wie Yamaha Tenere 700, KTM Adventure).
* **Funktion:**
  * Der integrierte Bluetooth 5.0 Controller der Zentralbox scannt passiv die Standard-Advertisement-Frames handelsüblicher BLE-Ventilkappen (z. B. FOBO Bike / Deelife).
  * Kein Kabelaufwand, Ventilkappen werden einfach aufgeschraubt und in der WebApp PWA angelernt.
  * **Anzeige & Warnung:** Reifendruck und Reifentemperatur werden live im Ride HUD dargestellt. Bei plötzlichem Druckverlust in Schräglage ertönt sofort ein akustischer Prioritäts-Warnton im Helm.

### 5.6 Proximity & Standstill Privacy Mute (Lokal-Gesprächsmodus)
* **Problemstellung:** Halten zwei Gruppenfahrer an einer Ampel oder am Straßenrand nebeneinander an und unterhalten sich bei offenem Visier, entstehen im Mesh-Intercom störende Echos und die restliche Gruppe wird mit privaten Absprachen beschallt.
* **Automatische Nahbereichs-Stummschaltung:**
  * **Bedingung:** Fahrzeugstillstand ($v = 0\,\text{km/h}$) UND Erkennung von extremem Nahbereich ($< 3\,\text{m}$, 2.4 GHz RSSI $> -45\,\text{dBm}$ zum Partner-Bike).
  * OMB schaltet das Helmmikrofon für das Weitverkehrs-Mesh automatisch stumm (leiser Quittungston im Helm: *"Lokal-Modus"*).
  * Beide Fahrer unterhalten sich ganz natürlich durch die offenen Visiere.
  * Sobald wieder angefahren wird ($v > 8\,\text{km/h}$) oder der PTT kurz gedrückt wird, öffnet sich das Gruppen-Mesh automatisch wieder.

### 5.7 Action-Cam Event-Tagging & Video-Telemetrie (.srt / .csv)
* **Automatisches Bookmarken von Schrecksekunden:**
  * Neben der manuellen PTT-Geste (1x lang für landschaftliche Highlights) setzt der Front-Node bei Sicherheitsereignissen automatisch einen BLE-Bookmark im Video:
    * Notbremsung ($a_x < -6{,}0\,\text{m/s}^2$)
    * Radar-Kollisionsgefahr ROT ($\text{TTC} < 2{,}5\,\text{s}$)
    * eCall-Sturzerkennung ($> 6{,}5\,\text{g}$)
  * Verhindert das zeitraubende Suchen nach heiklen Verkehrssituationen beim abendlichen Video-Schnitt.
* **Video-Telemetrie-Export:**
  * Die PWA exportiert passend zum GPX-Track eine zeitsynchronisierte `.srt`- oder `.csv`-Telemetriedatei.
  * Ermöglicht das pixelgenaue Einblenden von Tacho, Schräglage und Radar-Gefahrenbalken in Programmen wie Dashware oder Insta360 Studio.

### 5.8 2-in-1 LoRa Smart-Keyfob (Alarm-Pager, N52 Magnetschlüssel & MagSafe Qi Dock)
* **All-in-One Schlüsselanhänger:**
  * Kombiniert den $20 \times 10 \times 5\,\text{mm}$ N52-Neodym-Magnetschlüssel für die berührungslose Entriegelung des Pod-Slide-in-Deckels mit einem stummen LoRa 868 MHz Silent Alarm Pager in einem kompakten PA12-MJF Gehäuse ($58 \times 34 \times 13\,\text{mm}$).
  * Ein integriertes $0{,}5\,\text{mm}$ Weicheisen-Abschirmblech schützt interne Elektronik und Akku vor Magnetfeldsättigung.
* **Kryptografische Absicherung & Selektivität:**
  * Verschlüsselt mit AES-128 GCM und 32-Bit Monotonic Nonce (Anti-Replay). Nur der autorisierte Pager des Besitzers schlägt an; unbefugtes Abhören oder Auslösen von Fehlalarmen ist ausgeschlossen.
* **Zero-False-Alarm & Anti-Theft:**
  * Bei anwesendem BLE-Token des Fahrers ($< 1{,}5\,\text{m}$) wird das Öffnen des Pod-Deckels als legitim erkannt. Unbefugtes Aufhebeln ohne Keyfob löst sofort einen lautlosen Pager-Notruf mit bis zu 4,5 km Reichweite aus.
* **Cockpit-Docking & Induktivladung:**
  * Auf dem Motorrad rastet der Keyfob magnetisch am Cockpit-Dock ein und wird über die integrierte Qi-Ladespule während der Fahrt 100 % kabellos nachgeladen.

### 5.9 Aktives Sicherheits-Lichtmanagement (ESS Notbremsblinken & Front-Zusatzlicht J11)
* **ESS Notbremsblinken (Emergency Stop Signal):**
  * Überwacht die Längsverzögerung $a_x$ über die 6-Achs IMU (Standard-Schwelle $a_x < -0{,}60\,\text{g}$, konfigurierbar auf $-0{,}45\,\text{g}$ oder $-0{,}75\,\text{g}$).
  * Bei einer Gefahrenbremsung taktet OMB die 36× Halo-Warn-LEDs des Heck-Radars (`PCBA 08`) über den USB-Backbone sowie optional den Front-Zusatzscheinwerfer (`PCBA 05` `Q2` `TPS1H100`) mit einem hochfrequenten **4,5 Hz Stroboskop-Warnblinken**, um den nachfolgenden Verkehr vor Auffahrunfällen zu schützen.
* **Front-Zusatzscheinwerfer (Front-Node J11 via TPS1H100):**
  * Der 4,5A Smart High-Side Switch auf dem Universal Front-Node steuert LED-Zusatzscheinwerfer in drei wählbaren Betriebsmodi: `[AUS]`, `[DAUER-EIN]` (Tagfahrlicht/Nebel) oder `[AUTO-STROBE BEI ESS]` (visuelles Warnsignal nach vorne bei Vollbremsung).

### 5.10 Apple Find My & Google Find My Device Schwarmortung (Dual-Beaconing)
* **Globale Ortung ohne SIM-Karte & laufende Gebühren:**
  * Im Standby / Deep Sleep sendet der ESP32-S31 im Zeitmultiplex abwechselnd **Apple Find My (FMNP)** und **Google Find My Device (FMDN)** BLE-Werbepakete (alle 2,0 Sekunden, Sendedauer ca. $2{,}5\,\text{ms}$).
  * Über **~1,5 Mrd. iPhones und ~3 Mrd. Android-Smartphones** weltweit wird das Motorrad bei Diebstahl selbst in Tiefgaragen und fremden Städten anonym und hochpräzise geortet.
* **Autarkes USV-Powermanagement:**
  * Der mittlere Ruhestrom des Dual-Beaconings liegt bei nur ca. **$15\,\mu\text{A}$**.
  * Zusammen mit der IMU-Erschütterungsüberwachung ($6\,\mu\text{A}$) liefert der interne **2.200 mAh LiPo-Pufferakku** eine autarke Ortungs- und Alarmbereitschaft von **3 bis 4 Jahren** - selbst wenn Diebe die 12V-Bordbatterie trennen.

### 5.11 Smart Docking Telemetrie & "Handy vergessen"-Alarmierung
* **Ablaufunabhängige Korrelationslogik (Fahrer-Alltag):**
  * Biker starten häufig erst das Motorrad (Handy noch in der Jackentasche) und docken das Smartphone erst nach dem Warmlaufen am Lenker (Qi `J10` / USB `J5`) oder im Handschuhfach (`J5_MP3`) an.
  * Das Smartphone ist bereits per Bluetooth LE mit OMB gekoppelt. Sobald der Ladevorgang startet, meldet das Smartphone über das OS-Event `chargingchange` seinen Ladezustand per BLE $\rightarrow$ OMB korreliert Ladelast und BLE-Identität verlässlich.
* **3-Stufen-Geräteerkennung:**
  * *USB-Stick / MP3-Player (Klasse `0x08`):* Minimaler Strom ($< 0{,}5\,\text{W}$), lokale Musikwiedergabe, **kein Fehlalarm** beim Verlassen des Fahrzeugs.
  * *Fahrer-Handy:* USB-PD ($> 15\,\text{W}$) oder Qi ($10\dots 15\,\text{W}$) mit aktivem BLE-Handshake.
  * *Gast-Gerät:* Neutrales Laden ohne Profilwechsel.
* **Flankengetriggerter Wechsel & "Handy vergessen"-Alarm:**
  * Der automatische Wechsel in die Cockpit-Ansicht erfolgt **strikt einmalig auf der steigenden Flanke** des Ladebeginns. Manuelle Navigationen zu anderen Tabs werden respektiert (User Override Protection).
* **Systemweite Hochfrequenz-Architektur (Die Funkbänder der OpenMotorBridge):**
  1. **Automotive 4-Draht Backbone (Kabelgebunden):** Hochrobuster physischer Bus (`VBUS`, `GND`, `D+`, `D-`) zwischen Zentralbox, Front-Node, Heck-Radar und den Intercom-Pods. Keine instabilen Funkstrecken für Kernfunktionen: zuverlässige Stromversorgung, latenzfreie Audio- und Steuerdaten, 100 % immun gegen Funkschatten durch Regenkombis, nasses Gepäck oder Alukoffer.
  2. **Heck 5.9 GHz V2X (RX-only) & 77 GHz mmWave (Radar PCBA 08 - OPTIONAL):** `ESP32-C5` mit passivem 5.9 GHz ETSI ITS-G5 (`802.11p` OCB) Promiscuous-Empfang für Car-to-X Warnmeldungen (CAM / DENM / SPATEM — rein passiver Empfang, kein TX) plus Wheeltec MR20 mmWave Radar für Rückraum-Überwachung und Notfall-Kollisionsstrobe. Vollständig frei von Bluetooth-Audio-Chips.
  3. **Front Bluetooth 5.1 (PCBA 05):** `FSC-BT802` Modul (Qualcomm CSR8670) für die Infotainment-Bridge zur Werks-Headunit (Abgriff von SkylineOS / BMW Navigator Sprachansagen) sowie `ESP32-C5` (`U9`) 2.4/5 GHz Wi-Fi 6 TCU-Uplink.
  4. **2.4 GHz Audio & BLE-Master (Zentralbox PCBA 01):** Triple-Feasycom `FSC-BT802` Bluetooth 5.1 Audio-Architektur (`U9` Smartphone mit HFP 1.8 Voice-Rückkanal, `U13` Fahrerhelm, `U14` Soziushelm). Der **ESP32-S31 fungiert als rein digitaler Audio-DSP und BLE-Master** für Telemetrie (TPMS, IMU, Actioncam, Keyfob, BLE-Pfeilnavigation).
  5. **LoRa 868/869 MHz (Semtech SX1262):** 4-Kanal-Langstrecken-Backbone (CH1 `868.200` Discovery/ECDH/SOS, CH2 `868.450` Group Telemetry/FRW, CH3 `868.000` Private Sentry/Keyfob/Langzeit-Standzeit, CH4 `869.525` `+22 dBm` Split-Rescue & Codec2 PTT Voice) direkt an der USV-Schiene an Taoglas FXP895 im Deckel (`ANT1`).

### 5.12 Kognitive Cockpit-Entlastung & Stille Absicherung im Hintergrund
* **Strikte Grenzziehung: Wann Automatisierung eingreift - und wann sie schweigt:**
  * Digitale Telemetrie und Sensorik greifen ausschließlich dort ein, wo die menschliche Sprache oder Wahrnehmung physikalisch versagt:
    1. **Sturz & eCall bei Handlungsunfähigkeit:** Liegt ein Fahrer nach einem Unfall mit $> 6{,}5\,\text{g}$ und $> 70^\circ$ Schräglage regungslos im Graben, ist er oft bewusstlos oder das Headset-Kabel ist abgerissen. Hier alarmiert die automatische LoRa-Notrufflut (868 MHz) mit GPS-Koordinaten autonom die Gruppe.
    2. **Gruppen-Abriss über Funkdistanz (Lost-Rider Tracking):** Überschreitet der Abstand zum Schlusslicht im Gebirge die 2,4-GHz-Audio-Reichweite ($> 1{,}5\,\text{km}$), meldet das 868-MHz-LoRa-Paket dem Guide lautlos und dezent die Distanz zum Zurückgefallenen.
    3. **Unsichtbare Gefahrenzonen:** Ein sich mit $+60\,\text{km/h}$ im toten Winkel näherndes Fahrzeug (Heck-Radar Garmin Varia) oder ein schleichender Druckabfall im Reifen (TPMS) werden frühzeitig erkannt, bevor das Motorrad instabil wird.
    4. **Parkplatzwächter (Zündung AUS):** Erschütterungen des abgestellten Motorrads werden lautlos an den 2-in-1 LoRa Smart-Keyfob (LRA-Pager) in der Jackentasche des Fahrers gemeldet.
* **Absolutes Push-Verbot für allgemeine Verkehrs- & Wettertexte während der Fahrt ($v > 0$):**
  * Weder Staumeldungen noch Wettertexte oder CAN-Spritstand-Broadcasts werden während der Fahrt auf das Display gepusht. Die kognitive Last des Fahrers bleibt zu 100 % für die Fahrzeugbeherrschung und die Blickführung frei.

### 5.13 Begleitfahrzeug- & Support-Van-Architektur (Rallye, Besenfahrzeug, Tour-Orga)
* **Rolle des Begleitfahrzeugs in organisierten Gruppen:**
  * Bei Alpentouren, geführten Gruppenreisen, Wüstenrallyes oder Fahrsicherheitstrainings fährt häufig ein Begleitfahrzeug (Kastenwagen, Van, Wohnmobil) mit Ersatzteilen, Werkzeug, Reisegepäck und Erste-Hilfe-Ausrüstung im Konvoi oder als Besenfahrzeug hinterher.
  * Herkömmliche Systeme scheitern im Pkw daran, dass die geschlossene Blechkarosserie als stark dämpfender Faradayscher Käfig wirkt und Motorrad-Intercoms keine Reichweite in ein geschlossenes Fahrzeug besitzen.
* **OpenMotorBridge Support-Van Kit (Referenz-Kit 5):**
  * **2 Intercom-Pods an 2 Sonnenblenden (Fahrer- & Beifahrerseite):**
    * Intercom-Pod 1 (Fahrerseite) und Intercom-Pod 2 (Beifahrerseite) werden mit werkzeuglosen Sonnenblenden-Clips ([`car_sun_visor_pod_clip.stl`](../../hardware/cad/stl/05_accessories/car_sun_visor_pod_clip.stl)) an den beiden Sonnenblenden montiert.
    * **Physikalischer Vorteil:** Die Antennen strahlen ungehindert durch die Glas-Windschutzscheibe nach vorn und zur Seite ab - **100 % frei von metallischer Karosserie-Abschattung**, absolut verdeckt und ohne abstehende externe Antennen.
    * **Flexible Konvoi-Modi:**
      - **Modus A (Begleitfahrzeug für gemischte Motorradgruppe):** Intercom-Pod 1 mit Sena SPIDER X Slim (Mesh 3.0/2.0), Intercom-Pod 2 mit Cardo Packtalk Edge (DMC Gen 2). Ermöglicht gleichzeitige Vollduplex-Verbindung in beide großen Motorrad-Mesh-Welten!
      - **Modus B (Reiner Pkw-/Camper-Konvoi & Rallye-Orga):** Intercom-Pod 1 mit OMM 2.4 GHz Modul (OpenMotorMesh), Intercom-Pod 2 mit Midland PMR446 Funkgerät für universellen Jedermannfunk.
      - **Modus C (Hybrid-Lead & OMM-Anchor):** Intercom-Pod 1 mit OMM 2.4 GHz Modul (verbindet alle OMB-Bikes im Konvoi), Intercom-Pod 2 wahlweise Sena oder Cardo für Gastfahrer.
    * **Audio-Integration & Akustik-Realität im Pkw (PTT-Pflicht):**
      - **Das fundamentale Audio-Dilemma:** Läuft im Pkw das eigene Radio oder Mediensystem über die Autolautsprecher, würde ein offenes Raummikrofon oder automatisches VOX zwangsläufig Fahrgeräusche und Musik aufnehmen und in die Motorrad-Gruppe senden.
      - **Die verbindliche Praxis-Lösung (PTT-Pflicht):** Im Begleitfahrzeug ist für den Sprach-Uplink **zwingend ein physischer PTT-Taster** (Push-to-Talk am Schalthebel, Mittelkonsole oder Handmikrofon) erforderlich. Das Mikrofon öffnet exklusiv bei gedrückter Taste. Die Funk-Ausgabe der Motorradgruppe erfolgt autark über einen separaten 12V-Bordnetzlautsprecher, ein PTT-Speaker-Mic oder ein autarkes OMM-Handgerät auf der Mittelkonsole.
  * **All-in-One Car Support Core Unit (Kompakt vereint & Thermoschutz):**
    * **Zentralbox (`PCBA 01`) und Front-Node (`PCBA 05`) vereint:** Da UWB in v10.0 vollständig durch den drahtgebundenen 4-Draht Automotive-Bus ersetzt wurde, entfällt jegliches HF-De-Sensing. Beide Platinen werden kompakt als gemeinsame Doppel-Einheit („All-in-One Car Support Core Unit“) im thermisch kühlen Fußraum unter dem Beifahrersitz oder im Mitteltunnel montiert.
    * **Nur EIN Stromkabel nötig:** Ein einziges 12V-Kabel zur Zigarettenanzünderdose oder zum Sicherungskasten versorgt die gesamte Einheit – kein Y-Kabel-Wirrwarr quer durch den Fahrzeuginnenraum mehr nötig!
    * **SAM-M10Q GNSS-Puck:** Unauffällig an der Windschutzscheibenecke über ein dünnes Sensorkabel angebunden.
  * **Externe 868-MHz-Magnetfuß-Dachantenne als Default (15–25 km LoRa-Reichweite):**
    * Im geschlossenen Stahlblech-Pkw dämpft die Karosserie Funkwellen im Innenraum um $20\dots 30\,\text{dB}$ (Faradayscher Käfig).
    * Referenz-Kit 5 beinhaltet daher standardmäßig einen kompakten $\varnothing 30\,\text{mm}$ Mini-Magnetfuß auf dem Dach mit $2{,}5\,\text{m}$ dünnem RG-174 Koaxialkabel, das verdeckt durch die elastische Gummidichtung der Heckklappe geführt wird.
    * Das Metalldach dient als $360^\circ$ Groundplane ($+3\,\text{dBi}$ Gewinn) und garantiert $15\dots 25\,\text{km}$ echte LoRa-Reichweite zur Motorradgruppe über Täler und Pässe hinweg.
  * **Verdeckte Kabelverlegung:**
    * Flache USB-C Kabel zu den Sonnenblenden-Pods verlaufen unsichtbar hinter den Gummidichtungen der A-Säulen.
  * **Pkw-OBD2-Telemetrie (Strikt Listen-Only & sicherer Pedalraum):**
    * Da die OBD2-Buchse im Pkw meist links im Fahrer-Fußraum sitzt, dürfen **niemals lose Kabel im Bereich der Pedale (Kupplung, Bremse, Gas)** verlaufen! Es stehen zwei sichere, strikt passive Optionen zur Wahl:
      1. **Kabelgebunden (Standard, sofort mit `PCBA 01` `TCAN334G` nutzbar):** Ultradünner, flacher **90°-OBD2-Winkelstecker mit langem Flachband-Verlängerungskabel**, das direkt links hinter der A-Säulen-Verkleidung unter der Einstiegsleiste und unter dem Teppich völlig außerhalb des Pedalraums bis unter den Sitz an `PCBA 01` `J1` (`CAN_H`/`CAN_L`, Listen-Only) geführt wird.
      2. **Drahtlos (Optional, im RTM als `REQ-37` geplant):** Kompakter **BLE-OBD2-Dongle** (z. B. vGate / OBDLink CX) direkt in der OBD2-Buchse ohne jede Leitung im Fußraum, gekoppelt über den `ESP32-S31` NimBLE-Client der Zentralbox.
    * Pkw-Daten (Geschwindigkeit, Drehzahl, Tankfüllstand, Kühlmitteltemperatur) werden autark ins 868-MHz-LoRa-Mesh übertragen – ohne Smartphone-Abhängigkeit.
* **Live-Gruppenüberwachung ohne Mobilfunknetz (PWA Fleet Dashboard):**
  * Auf einem im Pkw montierten iPad oder Android-Tablet läuft das PWA-Dashboard im Offline-Kartenmodus.
  * Über das 868 MHz LoRa-Mesh empfängt das Begleitfahrzeug im Sekundentakt Telemetriedaten (Position, Geschwindigkeit, SOS-/Sturzalarm, Reifendruck, Außentemperatur) aller Motorräder im Umkreis von bis zu $15\,\text{km}$ - autark, robust und vollkommen unabhängig von Mobilfunkmasten.

---

## 6. Internet-Uplink, V2X-Schwarmdaten & Waze "Auto-Klick" (Android Companion)

OpenMotorBridge besitzt für erweiterte Telematik- und Community-Funktionen einen dedizierten **Internet-Uplink über die Android Companion-App** (`bar.f0o.omb`), während das Gesamtsystem für alle fahr- und sicherheitskritischen Funktionen 100 % autark und offline-fähig bleibt:

### 6.1 Der physische Übertragungsweg: BLE für Steuerung & 5 GHz Wi-Fi 6 für High-Speed-Sync
* **Störungsfreie Trennung von Steuerung & Bulk-Daten:** Die dauerhafte Live-Telemetrie, PWA-/Companion-Steuerung und Event-Trigger zwischen Zentralbox (`ESP32-S31`) und Smartphone laufen **stromsparend und deterministisch über Bluetooth Low Energy (WebBLE / NimBLE)**. Das schont den Smartphone-Akku und hält die WLAN-Schnittstelle des Telefons frei.
* **5 GHz Wi-Fi 6 TCU-Uplink bei Bedarf (`PCBA 05` `ESP32-C5`):** Nur für größere Datentransfers (Post-Ride WebDAV GPX-Sync, AssistNow A-GPS, NAPT-Traffic-Routing zum Cockpit-Navi) nutzt der Front-Node bei Bedarf den 5-GHz-Hotspot des Smartphones oder das heimische Garagen-WLAN.

### 6.2 Der Android Internet-Uplink: Layer-5 SOCKS5-Relay, OpenTrafficMap & Waze "Auto-Klick"
Auf Android-Geräten bietet die Companion-App (`bar.f0o.omb`) im Hintergrund mächtige Integrationsmöglichkeiten, die auf iOS durch Apples Sandbox-Richtlinien blockiert werden:
1. **Layer-5 SOCKS5 / Stream-Relay mit Mobilfunk-Bindung:**
   * Die Android-App bindet ihre ausgehenden Sockets explizit an die Mobilfunk-Schnittstelle (`NetworkCapabilities.TRANSPORT_CELLULAR`).
   * **Kein VPN-Konflikt mit Tailscale:** Da das Relay rein auf Anwendungsebene (L5) als unprivilegierter TCP/UDP-Stream arbeitet und **keinen** Android `VpnService`-Slot belegt, bleibt ein parallel genutztes **Tailscale** oder WireGuard (z. B. für Home Assistant / Smart-Home) zu 100 % ungestört aktiv.
2. **V2X Car-to-X Vernetzung (C-ITS / ITS-G5), Ampel-Countdown (SPaT/GLOSA) & OpenTrafficMap:**
   * **Hardware & RF-Architektur (ESP32-C5 im 802.11p OCB-Modus):**
     - Auf dem Heck-Knoten (PCBA 08) fungiert der **ESP32-C5** als autarker C-ITS / ITS-G5 Empfänger. Über modifizierte PHY-Promiscuous-Funktionen im 802.11p OCB-Modus (*Outside the Context of a BSS*) fängt der C5 unverschlüsselte Car-to-X Broadcasts im europäischen 5,9-GHz-ITS-Band (5855–5925 MHz, vorrangig Kanal 180 / 5900 MHz und Kanal 176 / 5880 MHz) direkt aus der Luft ab.
     - Dieses Verfahren nutzt dieselbe quelloffene Empfänger-Architektur, wie sie durch die Open-Source-Initiative **OpenTrafficMap** und das Community-Projekt **`cits-to-go`** (Codeberg `sascha8a/cits-to-go`, u. a. dokumentiert im c't Magazin 23/2026 bzw. heise+ Ratgeber) etabliert wurde.
   * **Empfangene Nachrichtenformate & Cockpit-Funktionen:**
     - **SPATEM / SPaT (*Signal Phase and Timing*):** Liefert den sekundengenauen Ampelphasen-Countdown (Restrot / Restgrün) sowie **GLOSA** (*Green Light Optimal Speed Advisory* – Geschwindigkeitsempfehlung für die „Grüne Welle“, z. B. *„Auf 42 km/h reduzieren für unterbrechungsfreie Grün-Durchfahrt“*). Die Visualisierung erfolgt wahlweise auf den OLEDs der Cockpit Speaker Corner Pods, im Head-Up-Display (HUD) der PWA oder in der OMB Companion-App.
     - **MAPEM / MAP (*Intersection Topology*):** Fahrstreifengenaue Kreuzungstopologie. Ermöglicht präzise spurbezogene Filterung, sodass dem Motorradfahrer ausschließlich die Ampelphase seiner aktuell befahrenen Richtungsspur (z. B. Linksabbieger vs. Geradeaus) signalisiert wird.
     - **CAM (*Cooperative Awareness Messages*):** Echtzeit-Positions- und Telemetriedaten benachbarter Fahrzeuge. Warnt frühzeitig vor herannahenden Einsatzfahrzeugen (Feuerwehr, Notarzt, Polizei mit Blaulichtvorrang), ÖPNV-Fahrzeugen (Bus/Tram) oder vernetzten Serienfahrzeugen (z. B. Volkswagen Car2X).
     - **DENM (*Decentralized Environmental Notification Messages*):** Dezentrale Gefahrenmeldungen direkt aus dem Straßenverkehr (Stauende hinter unübersichtlicher Kurve, Pannen- oder Unfallfahrzeuge auf der Fahrspur, Notbremsung vorausfahrender Fahrzeuge, Glatteis/Aquaplaning, Geisterfahrer).
     - **IVIM (*Infrastructure to Vehicle Information Messages*):** Dynamische Schilderbrücken, temporäre Geschwindigkeitsbegrenzungen und Fahrstreifen-Freigaben.
   * **In-Vehicle Datenpipeline & Akustische Helmcues:**
     - Die Rohdaten werden von PCBA 08 zu 100 % kabelgebunden über **Kabel 2 Strang 4 (Picoflex High-Speed USB 2.0 @ 480 Mbps)** zur Zentralbox (PCBA 01) übertragen.
     - Der **ESP32-S31** parst die Pakete latenzfrei im FreeRTOS-Task und routet sie:
       1. **Optisch:** An die Cockpit-Displays (Speaker Corner Pod OLEDs / PWA Dashboard).
       2. **Akustisch via Feasycom FSC-BT802 (`U13`):** Diskreter Audio-Chime im Helm 3 Sekunden vor Umschalten auf Grün (Startvorbereitung ohne starren Blick auf die Ampel) sowie akustische Vorwarnung bei Annäherung von Einsatzfahrzeugen.
       3. **Schwarm-Uplink:** Über BLE / USB an die Android Companion-App (`bar.f0o.omb`), welche die Daten analog zu `CITS-to-go` ins dezentrale OpenTrafficMap-Netzwerk einspeist und lokale Gefahren-Tiles (GeoJSON) nachlädt.
3. **Waze "Auto-Klick" & Schwarm-Automatisierung:**
   * Um die Community-Warnungen von Waze während der Fahrt ohne gefährliche Touchscreen-Bedienung zu nutzen:
   * Erkennt OMB über V2X ein relevantes Ereignis (Ampel rot, Baustelle, Unfall) oder über die 6-Achs-IMU eine Gefahrensituation (Vollbremsung $> 0{,}6\,\text{g}$, Notbremsstrobe, Sturz):
     - Sendet OMB ein Trigger-Telegramm an die Android Companion-App.
     - Die App feuert daraufhin einen standardisierten Android-Broadcast-Intent (`bar.f0o.omb.ACTION_WAZE_REPORT` inkl. Gefahrentyp & GNSS-Koordinaten), der über Play-Store-vertraute Automatisierungs-Apps (**Tasker + AutoInput**, **MacroDroid**) oder eine optionale separate Helper-APK das automatische Absetzen der Gefahrenmeldung in Waze (**„Auto-Klick“**) auslöst – bewusst **ohne** `BIND_ACCESSIBILITY_SERVICE` in der Haupt-APK `bar.f0o.omb`, damit Sideload-Installationen und In-App-Updates nicht durch Google Play Protect blockiert werden.
     - Der Fahrer behält beide Hände am Lenker; die Waze-Community wird in Echtzeit gewarnt und die Route bei Bedarf dynamisch angepasst.
4. **A-GPS Kaltstart-Beschleunigung (u-blox AssistNow Online):**
   * **Das Problem beim Kaltstart:** Nach längerer Standzeit oder beim Start in der Garage muss der GNSS-Chip die Satellitenbahnen (Ephemeriden) mit extrem langsamen $50\,\text{Bit/s}$ direkt aus dem Satellitensignal empfangen. Bei freiem Himmel dauert dieser Kaltstart mindestens $28\dots 36\,\text{Sekunden}$, unter Carports, Vordächern oder Bäumen oft $45\dots 90\,\text{Sekunden}$ (Time-To-First-Fix / TTFF).
   * **Lösung über den Internet-Uplink:** Beim Einschalten der Zündung (KL15) ruft die Companion-App über Mobilfunk ein kompaktes u-blox **AssistNow Online** Datenpaket ($\approx 3\dots 8\,\text{kB}$) ab.
   * **UBX-MGA Injektion in den SAM-M10Q:** Die App überträgt die Ephemeriden, den präzisen UTC-Zeitstempel und die grobe Position über BLE/USB an den Front-Knoten (PCBA 05), der sie über den Qwiic I2C-Port `J12` direkt in den u-blox SAM-M10Q injiziert.
   * **Ergebnis:** Der TTFF fällt von $\sim 30\,\text{s}$ auf **$< 1\dots 1{,}5\,\text{Sekunden}$** (Instant-3D-Fix), und die Empfindlichkeit beim Kaltstart verbessert sich um bis zu **$+15\,\text{dB}$** (Erfassung bis $-158\,\text{dBm}$). Das Bike hat bereits vollen Satelliten-Lock, bevor der Fahrer den Helm aufsetzt.
   * **Offline-Fallback:** Startet das Motorrad im tiefsten Funkloch, schaltet der SAM-M10Q nahtlos auf *AssistNow Autonomous* (on-chip Bahnextrapolation) oder greift bei kurzen Tankpausen ($< 4\,\text{h}$) auf den LiPo-gepufferten RTC-Speicher zurück (Hot Start: $< 1\,\text{s}$).

### 6.3 Die 100 % Offline-First Garantie (Safety First)
Sollte die Mobilfunkverbindung auf Pässen oder in Tälern abreißen:
* Sämtliche fahr- und sicherheitskritischen Funktionen – das 77-GHz-Radar ($< 15\,\text{ms}$), der 4-Draht USB-Backbone ($< 0{,}2\,\text{ms}$), die Intercom-Mesh-Matrix (Sena/Cardo/OMM), die IMU-Sturzerkennung und das Notbremsblinken – arbeiten zu **100 % offline und autark** auf der Motorrad-Hardware.
* Im tiefsten Funkloch auf abgelegenen Pässen funktioniert OpenMotorBridge mit identischer Präzision und Schutzwirkung wie im Stadtzentrum.

---

## 7. Dokumentations-Architektur & Kapitel-Wegweiser (Single Source of Truth)

Zur Vermeidung von Redundanzen und zur Gewährleistung klarer Zuständigkeiten ist die Dokumentation modular gegliedert. Jedes Fachthema besitzt eine verbindliche **Single Source of Truth (SSOT)**:

| Themenbereich | Verbindliches Referenzdokument | Inhalt & Fokus |
| :--- | :--- | :--- |
| **Intercom-Profile & Matrix** | **[Kapitel 02](02_intercom_matrix_profiles.md)** | Sena Mesh 2.0/3.0, Cardo DMC Gen1/2, Midland PMR, Audio-Routing & Pegelanpassung |
| **Akustik, DSP & Ducking** | **[Kapitel 03](03_audio_dsp_acoustics.md)** | Raised-Cosine Filter, Ducking (-12 dB / -18 dB), Wind-AGC, Latenzbudgets |
| **Mesh, LoRa & Navigation** | **[Kapitel 04](04_mesh_lora_navigation.md)** | SX1262 LoRa-Mesh, Dynamisches Routing, Notfall-SOS, Cluster-Merging |
| **OMM Intercom-Module (2.4G & 446M)** | **[Kapitel 04b](04b_omm_intercom_module.md)** | PCBA 09 (2.4 GHz HD-Mesh) & PCBA 10 (446 MHz PMR/DMR), ECE 22.06 UCS |
| **Power Management & USV** | **[Kapitel 05](05_power_management_ups.md)** | LM5164 Step-Down, BQ24075 USV, Dual-Batterie Kaltstart, JEITA-Thermomanagement |
| **Telemetrie & Blackbox** | **[Kapitel 06](06_telemetry_blackbox_webdav.md)** | MicroSD-FAT32 Ringpuffer, 15-State EKF Schräglage, WebDAV / Nextcloud Sync |
| **PCBA Hardware-Architektur (SSOT)**| **[Kapitel 07](07_pcba_hardware_architecture.md)** | **Alle 9 aktiven Platinen**, 4-Lagen-Stackup, 3D-Renderings, Funktionszonen |
| **Gehäuse, Mechanik & CAD (SSOT)**| **[Kapitel 08](08_enclosures_mechanics_cad.md)** | **Alle Gehäuse-Typen A–D**, OpenSCAD Parameter, ECE-Normen, Fertigung |
| **Firmware-Architektur** | **[Kapitel 09](09_firmware_architecture.md)** | FreeRTOS Task-Matrix, 4-Draht USB-PD & USB 2.0 Protokoll, 5-Gesten-Engine |
| **WebApp PWA & Companion** | **[Kapitel 10](10_webapp_pwa_dashboard.md)** | Ride HUD, WebBLE Protokoll, Android Companion (`bar.f0o.omb`), Offline-OSM |
| **Smartphone-Integration & Laden** | **[Kapitel 11](11_smartphone_integration_charging_navigation.md)**| FSC-BT802 Audio/HFP 1.8, 30W Fast-Charging Qi-Puck, Werks-Bordnavi, Lenkertasten |
| **CAN-Bus Fahrzeugprofile** | **[Kapitel 12](12_can_bus_vehicle_profiles.md)** | BMW, KTM, Ducati, Harley CAN-Matrizen, LIN/K-Line Interfaces |
| **Simulation & Testbench (HIL/SIL)**| **[Kapitel 13](13_simulation_testbench.md)** | Python Netlist Validator, FreeRTOS Timing-Verifikation, Signalintegrität |
| **EMV & HF-Hardening** | **[Kapitel 14](14_emv_rf_hardening.md)** | CISPR 25 Class 5, 8-Band HF-Matrix, ESD-Schutznetzwerke, Koexistenz |
| **BOM, Beschaffung & Fertigung**| **[Kapitel 15](15_bom_manufacturing.md)** | **Vollständige Bauteillisten**, JLCPCB SMT-Daten, Zukaufteile, COTS-Docks, Kabelbäume |
| **Bauanleitung & Montage** | **[Kapitel 16](16_build_instructions_assembly.md)** | Schritt-für-Schritt Aufbau, Kabelkonfektionierung, Drehmomente, Inbetriebnahmetests |
| **Normen & Referenzen** | **[Kapitel 17](17_standards_references.md)** | ECE 22.06, DIN/ISO-Normen, IEEE 802.11, Bluetooth SIG, USB-IF Spezifikationen |
| **Rechtliche Konformität & Datenschutz** | **[Kapitel 18](18_legal_compliance_dsgvo.md)** | RED 2014/53/EU, FCC Part 15, CE-Kennzeichnung, DSGVO Telemetrie-Konformität |
| **Anhang A: PCBA Pinouts (SSOT)** | **[Anhang A](appendix/A_pcba_pinouts.md)** | Auto-generierte MCU-, Sub-Chip- & Stecker-Tabellen aus `data/pcba_pinouts.json` |
| **Anhang B: Kommunikationsmatrix (SSOT)** | **[Anhang B](appendix/B_system_communication_matrix.md)** | Auto-generierte Bus- & Kanalmatrix (79 Kanäle) aus `data/system_communication_matrix.json` |
| **Anhang C: Montagekits & STL-Katalog** | **[Anhang C](appendix/C_vehicle_mounting_kits_cad.md)** | Fahrzeugspezifische Zero-Drill Montagekits & OpenSCAD/STL-Bibliothek |

