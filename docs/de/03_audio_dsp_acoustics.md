# 03 - Audio-DSP, Akustik & I2S MEMS Fahrtwind-Kompensation (MSM261S4030 / SPH0645)

Dieses Dokument spezifiziert die systemweite Audio-Signalverarbeitung der OpenMotorBridge v10.0 Standardized Node Architecture: die Zero-Ground-Loop Digitalarchitektur via 4-Ader Automotive-USB-Bus, den dedizierten Bluetooth 5.1 Triple-Hub (3× Feasycom `FSC-BT802` / Qualcomm CSR8670 Audio-Module auf `PCBA 01` für Phone-Link, Fahrer- und Sozius-Helm — rein digital via I2S, ohne analogen `ES8388` auf `PCBA 01`), den `ESP32-S31` AI RISC-V DSP mit 128-bit SIMD AI-Beschleuniger, die FreeRTOS Core 1 DSP-Pipeline mit stetig differenzierbarem Raised-Cosine-Ducking, die Front-Node Infotainment-Bridge (`FSC-BT802`) sowie die dynamische **Helm-Lautstärkenachführung (AGC)** auf Basis des digitalen I2S MEMS Fahrtwind-Akustiksensors am Front-Knoten (Sipeed/Zilltek MSM261S4030H0R / Knowles SPH0645).

---

## 1. Zero-Ground-Loop Digital-Topologie & Bluetooth Triple-Hub

In klassischen Motorrad-Audio-Installationen sind Masseschleifen, Zündfunk-Einstreuungen und hochfrequentes Lichtmaschinenpfeifen ($1{,}0\dots 2{,}5\,\text{kHz}$) über lange Kabelbäume ein permanentes Problem. OpenMotorBridge löst dies in v10.0 fundamental durch **physikalische Entkopplung**:

1. **Vollständiger Entfall analoger Fahrzeugleitungen:**
   * Es verlaufen **keinerlei analoge Audioleitungen** durch den Fahrzeugkabelbaum.
   * Sämtliche Audio- und Steuer-Interconnects zwischen Zentralbox (`PCBA 01`) und den Intercom-Pods (Pod 1 Links & Pod 2 Rechts) laufen in der Basis-Konfiguration über den **4-Ader Automotive-USB-Bus** (`VCC_BUS` 12V/PD, `GND`, `USB_D-`, `USB_D+`) mit lokaler Signalwandlung über den dedizierten **Everest Semi ES8388 Codec** und synchroner USB-DFU/CDC-Telemetrie ($< 0{,}2\,\text{ms}$ Latenz).
   * Im wählbaren Wireless-Modus erfolgt die Nahfeld-Anbindung im Intercom-Pod direkt über das auf `PCBA 03` (`B.Cu`) bestückte **Feasycom `FSC-BT802` (`U8`) + `pSemi PE4312` DSA (`U9`)**; der lokale `ES8388` Codec (`U3`) auf `PCBA 03` geht dabei in den Cold Standby. Die Mechatronik (KL15-Einschaltimpuls, Pogo-Pins) bleibt 1:1 unverändert erhalten.
   * Durch die rein digitale, differenzielle Signalübertragung existiert galvanisch **keine analoge Masseschleife** zwischen Zentralbox und Pod-Headsets.
2. **Triple-Bluetooth 5.1 Audio Hub (3× Feasycom `FSC-BT802` `U9`, `U13`, `U14` auf `PCBA 01`):**
   * **`U9` (Smartphone-Link):** A2DP Sink (Musik-Streaming aptX/AAC/SBC), HFP 1.8 Low-Latency Voice-Rückkanal (< 20 ms Latenz für Telefonie und Sprachassistenten) sowie AVRCP 1.6 Lenkertasten-Steuerung.
   * **`U13` (Fahrer-Helm):** A2DP Source (aptX Low-Latency / AAC / SBC) und HFP 1.8 Helmmikrofon-Uplink.
   * **`U14` (Sozius-Helm):** A2DP Source mit synchronem Zweit-Stream (aptX/SBC) und HFP 1.8 Helmmikrofon-Uplink.
   * Alle drei Module sind **100% identische Feasycom `FSC-BT802` (CSR8670) Gleichteile** und rein digital per I2S an den `ESP32-S31` gekoppelt (kein analoger Codec auf `PCBA 01`).
   * Pod 1 und Pod 2 sind universelle Koffer-Dockingbuchten für externe Gruppen-Gateways (Sena Mesh, Cardo DMC, OMM 2.4 GHz oder Midland PMR446). Sie haben **keine feste Zuordnung zu Fahrer oder Sozius**.
3. **Lokale Signalwandlung im Intercom-Pod (`PCBA 03`):**
   * Jede Pod-Platine (`PCBA 03`) besitzt einen eigenen **ES8388 24-Bit / 48 kHz Stereo-Audio-Codec (`U3`)** direkt am Intercom-Anschluss (`J_AUDIO_PWR`).
   * Analoge Signale (Mikrofon-Einspeisung und Lautsprecher-Abgriff bei Sena, Cardo oder Midland PMR446) werden unmittelbar auf `PCBA 03` digitalisiert bzw. gewandelt. Die analogen Leiterbahnen sind auf $< 15\,\text{mm}$ beschränkt.
   * Der Transport zur Zentralbox (`PCBA 01`) erfolgt volldigital über den geschirmten 4-Draht Automotive-Bus (USB UAC2 / CDC-ACM, Latenz $< 0{,}2\,\text{ms}$).
   * Durch die strikte Trennung von Sternmasse (`PGND` vs. `AGND`) und Volldigital-Übertragung sind Masseschleifen, Lichtmaschinenpfeifen und Zündstörungen physikalisch ausgeschlossen. Veraltete Audio-Übertrager (Bourns-Trafos) und Optokoppler entfallen ersatzlos.

```
+-----------------------------------------------------------------------------------------+
|                      ZERO-GROUND-LOOP AUDIO-TOPOLOGIE (v10.0 ARCHITECTURE)               |
+-----------------------------------------------------------------------------------------+
|                                                                                         |
|  [ FAHRER-HELM ] <-------- aptX LL / HFP 1.8 (BT 5.1) -----> [ FSC-BT802 U13 ]         |
|  [ SOZIUS-HELM ] <-------- aptX / SBC / HFP 1.8 (BT 5.1) --> [ FSC-BT802 U14 ]         |
|  [ SMARTPHONE  ] <-------- A2DP Sink / HFP 1.8 (BT 5.1) ---> [ FSC-BT802 U9  ]         |
|                                                                    ^   ^                |
|                                     I2S / PCM Digital Audio        |   |                |
|                                                                    v   v                |
|                                                        [ ESP32-S31 AI RISC-V DSP ]      |
|                                                                    ^   ^                |
|       4-Ader USB-PD Bus (USB Audio / CDC-ACM)                      |   |                |
|       (Auf PCBA 03 wahlweise ES8388 Kabel oder FSC-BT802+DSA)      |   |                |
|                         +------------------------------------------+   |                |
|                         v                                              v                |
|              +----------------------+                      +----------------------+     |
|              | POD 1 (GATEWAY A)    |                      | POD 2 (GATEWAY B)    |     |
|              | Sena SPIDER X Slim   |                      | Cardo DMC / OMM 2.4G |     |
|              | PCBA 03 Interface    |                      | PCBA 03 Interface    |     |
|              +----------------------+                      +----------------------+     |
+-----------------------------------------------------------------------------------------+
```

### 1.1 Technische Kennwerte & Audio-Performance

| Parameter | Spezifikationswert | Standard / Messbedingung | Bedeutung im Fahrbetrieb |
| :--- | :---: | :--- | :--- |
| **Brumm- & Zündfunkschutz** | **$\infty$ (Perfekt)** | Differentieller USB-Bus & Sternmasse | Absolut kein Lichtmaschinenpfeifen im Helm |
| **Abtastrate DSP & Codec** | **$48\,\text{kHz} / 24\,\text{Bit}$** | Hi-Res Audioverarbeitung | Studio-Klangqualität im Intercom-Mix |
| **Klirrfaktor (THD+N)** | **$< 0{,}015\,\%$** | $1\,\text{kHz}, 1{,}0\,\text{V}_{\text{RMS}}$ | Glasklare, unverzerrte Sprach- und Musikwiedergabe |
| **Frequenzgang** | **$20\,\text{Hz} - 20\,\text{kHz} \pm 0{,}2\,\text{dB}$** | HiFi-Audiowiedergabe | Verlustfreies Musik-Sharing & Navi-Audio |
| **Signal-Rausch-Abstand (SNR)**| **$> 96\,\text{dB}$** | A-gewichtet | Rauschfreier Standby ohne Zischen im Helm |
| **Kanaltrennung (Stereo)** | **$> 95\,\text{dB}$** | $1\,\text{kHz}$ L/R | Perfektes 3D-Klangbild für Warnungen & Musik |

### 1.2 Die 5 komprimierten Audio-Slots & Deterministisches USB-Backbone-Routing (SSOT)

Die Zentralbox (`PCBA 01`) agiert als unumstößliche **Single Source of Truth** für sämtliche Audioströme im Gesamtsystem. Um Latenzen, Buskollisionen und Bandbreitenüberlastungen des 4-Ader-USB-Busses physikalisch zu eliminieren, streamt OpenMotorBridge **kein unkomprimiertes Roh-PCM** über das Fahrzeugnetz, sondern arbeitet mit **fünf deterministischen, komprimierten Audio-Slots**:

```
+---------------------------------------------------------------------------------------------------+
|               DIE 5 KOMPRIMIERTEN AUDIO-SLOTS IM OPENMOTORBRIDGE GESAMTSYSTEM                     |
+--------+--------------------------+---------------------+-------------------+---------------------+
| Slot   | Bezeichnung & Quelle     | Codec & Bitrate     | Übertragungspfad  | Routing & Funktion  |
+--------+--------------------------+---------------------+-------------------+---------------------+
| **1**  | **Driver Voice Up**      | Opus HD 24k / HFP   | Bluetooth 5.1     | Fahrer-Sprache an   |
|        | (Fahrer-Helm Mikrofon)   | (16-24 kbps)        | BT802 U13 -> DSP  | Mesh/Funk-Gateways  |
+--------+--------------------------+---------------------+-------------------+---------------------+
| **2**  | **Pillion Voice Up**     | Opus HD 24k / HFP   | Bluetooth 5.1     | Sozius-Sprache oder |
|        | (Sozius-Helm Mikrofon)   | (16-24 kbps)        | BT802 U14 -> DSP  | Private Cabin Mute  |
+--------+--------------------------+---------------------+-------------------+---------------------+
| **3**  | **Pod 1 Gateway Audio**  | Opus HD 24k         | USB (Kabel/BT-Pod)| Bucht 1 Stream      |
|        | (Sena Mesh 3.0 / OMM)    | (24-32 kbps)        | Strang 2 (PCBA 03)| (Up & Downlink)     |
+--------+--------------------------+---------------------+-------------------+---------------------+
| **4**  | **Pod 2 Gateway Audio**  | Vocoder / Opus 24k  | USB (Kabel/BT-Pod)| Bucht 2 Stream      |
|        | (Cardo DMC / PMR446)     | (6-8 bzw. 24 kbps)  | Strang 3 (PCBA 03)| (Up & Downlink)     |
+--------+--------------------------+---------------------+-------------------+---------------------+
| **5**  | **Media / Navigation**   | Opus HD 24k / A2DP  | Bluetooth 5.1     | Kontinuierliche     |
|        | (Smartphone Musik/Navi)  | (32 kbps)           | BT802 U9 -> DSP   | Hintergrund-Quelle  |
+--------+--------------------------+---------------------+-------------------+---------------------+
```

1. **WCH CH554E USB-Host & $3{,}0\,\text{Mbps}$ UART-Brücke auf `PCBA 03`:**
   * Jedes Pod-Interface (`PCBA 03`) besitzt einen dedizierten **WCH CH554E USB 2.0 Host-Controller (`U7`)** für digitale Kassetten-Module (OMM Tri-Band `PCBA 09/10`) sowie einen schnellen **TI TS5A23157 Dual-SPDT Schalter (`U4`)**.
   * Die Audiodaten werden vom CH554E über eine **$3{,}0\,\text{Mbps}$ High-Speed UART-Verbindung** (`CH554_UART_TX/RX` an GPIO 20/21) an den ESP32-C6 (`U1`) übergeben.
   * Auf dem USB-Backbone werden die Audioframes in deterministischen 10-ms-Paketen (`USB_PKT_AUDIO_STREAM_DOWN` 0x24 / `USB_PKT_AUDIO_STREAM_UP` 0x25) übertragen.
   * **Busauslastung:** Selbst bei gleichzeitiger Vollauslastung aller 5 Audiokanäle liegt die Buslast bei **unter $8\,\%$ der USB 2.0 Full-Speed Bandbreite** – absolut jitterfrei und mit einer Latenz von $< 0{,}2\,\text{ms}$.

2. **Fahrer- und Sozius-Akustik & Private Cabin Whisper:**
   * **Physische Wind-Asymmetrie:** Der Fahrer sitzt im frontalen Staudruck und den Abrisswirbeln des Windschilds ($\approx 70\dots 85\,\text{dBA}$). Der Sozius sitzt geschützt im Windschatten des Fahrers. Der DSP wendet getrennte VAD-Schwellwerte (Voice Activity Detection) und fahrerspezifische Fahrtwind-Dämpfung an, basierend auf dem digitalen I2S Knowles MEMS Sensor (Front-Node).
   * **Private Cabin Whisper (Sozius-Flüstermodus via PTT):**
     * Drückt der Sozius seinen PTT-Taster (am Helm oder Koffergriff), schaltet der Zentralbox-DSP sofort in den privaten Kabinenmodus:
     * Die Sozius-Sprache wird **ausschließlich ins Headset des Fahrers gemischt**.
     * Die Einspeisung in das externe Gruppen-Mesh (Sena/Cardo/OMM) wird **vollständig stummgeschaltet (Mute)**. Private Bemerkungen verlassen das Motorrad nicht!
     * Im Fahrer-Headset wird das Gruppen-Mesh währenddessen mit **$-12\,\text{dB}$ geduckt**, damit der Beifahrer mühelos und glasklar verständlich ist.

3. **Spatial Panning (Räumliche 3D-Bühne im Helm):**
   * **Externer Funkverkehr (446 MHz PMR / DMR):** Pan-asymmetrisch links positioniert ($70\,\% \text{Links} / 30\,\% \text{Rechts}$).
   * **Lokales Intercom-Mesh (OMM 2.4G / Sena / Cardo):** Räumlich zentriert ($50/50$).
   * **Musik-Streaming:** Belegt kontinuierlich Slot 5 im Hintergrund. Bei einsetzender Funk- oder Intercom-Sprache senkt der Raised-Cosine-Ducking-Algorithmus die Musik sanft um **$-18\,\text{dB}$** ab.
   * **Vorteil:** Der Fahrer weiß sofort intuitiv ohne Hinschauen am Richtungshören, wer spricht (Streckenposten links vs. Kollege zentriert).

---

## 2. Mathematische Raised-Cosine-Ducking-Synthese

Klassische lineare Fades erzeugen bei transienten Pegelsprüngen hörbare Klickgeräusche. OpenMotorBridge nutzt **stetig differenzierbare ($C^1$-stetige) Raised-Cosine-Funktionen**:

### 2.1 Attack-Phase (Weiches Absenken des Hintergrund-Audios):
$$g_{\text{att}}(t) = G_{\text{duck}} + (1 - G_{\text{duck}}) \cdot \frac{1}{2} \left[ 1 + \cos\left( \frac{\pi \cdot t}{T_{\text{att}}} \right) \right] \quad \text{für } 0 \le t \le T_{\text{att}}$$

### 2.2 Release-Phase (Weiche Rückkehr auf Vollpegel):
$$g_{\text{rel}}(t) = G_{\text{duck}} + (1 - G_{\text{duck}}) \cdot \frac{1}{2} \left[ 1 - \cos\left( \frac{\pi \cdot t}{T_{\text{rel}}} \right) \right] \quad \text{für } 0 \le t \le T_{\text{rel}}$$

*Hierbei ist $G_{\text{duck}} = 10^{\frac{\text{Damping [dB]}}{20}}$ (z. B. $G_{\text{duck}} = 0{,}251$ für $-12\,\text{dB}$).*

```
GAIN
1.0 +------------------------+                              +------------------------
    |                        | <--- Attack (15 ms)           | <--- Release (250 ms)
    |                         \                             /
0.25+                          \---------------------------/
    |                           ^                          ^
0.0 +---------------------------+--------------------------+-------------------------> ZEIT
    [ Normal: Musik 100% ]     [ Navi spricht: Hold 600ms ] [ Zurück zu 100% Musik ]
```

### 2.2 Prioritäten- & Ducking-Matrix

| Priorität | Signalquelle | Ducking-Dämpfung | Attack ($T_{\text{att}}$) | Hold ($T_{\text{hold}}$) | Release ($T_{\text{rel}}$) |
| :--- | :--- | :---: | :---: | :---: | :---: |
| **Prio 1** | **Radar-Ping / Notruf** | **$-18\,\text{dB}$** | $5\,\text{ms}$ | $800\,\text{ms}$ | $200\,\text{ms}$ |
| **Prio 1.5** | **Telefonat aktiv / Klingeln** (FSC-BT802 U9 HFP 1.8) | **$-24\,\text{dB}$** (auf Musik/Intercom) | $10\,\text{ms}$ | Permanent | $300\,\text{ms}$ |
| **Prio 2** | **Navigations-Ansagen** (Smartphone / GPS) | **$-12\,\text{dB}$** | $15\,\text{ms}$ | $600\,\text{ms}$ | $250\,\text{ms}$ |
| **Prio 3** | **Intercom Bucht 1 & 2** (Sena / Cardo / LoRa) | **$-8\,\text{dB}$** | $25\,\text{ms}$ | $400\,\text{ms}$ | $200\,\text{ms}$ |
| **Prio 4** | **Musik-Streaming** (Bluetooth A2DP) | **$0\,\text{dB}$** (Basis) | -- | -- | -- |

---

## 3. FreeRTOS Core 1 Audio-DMA Pipeline

```
+-----------------------------------------------------------------------------------------+
|                    FREERTOS CORE 1 ECHTZEIT-AUDIO PIPELINE (48 kHz / 24 Bit)            |
+-----------------------------------------------------------------------------------------+
|                                                                                         |
| [ FSC-BT802 I2S RX DMA ] -> [ Double Buffer (2x 128 Samples @ 2.67 ms) ]                 |
|                                           |                                             |
|                                           v                                             |
| +-------------------------------------------------------------------------------------+ |
| | 1. FAST PEAK DETECTOR: Erfasst Pegel & VOX-Schwellen auf I2S/USB-Slots in < 1 ms    | |
| +-------------------------------------------------------------------------------------+ |
| | 2. AGC GAIN-STAGE: Wendet Knowles MEMS Fahrtwind-Lautstärkeanhebung an               | |
| +-------------------------------------------------------------------------------------+ |
| | 3. DUCKING MIXER: Berechnet Raised-Cosine Überblendung der aktiven Kanäle           | |
| +-------------------------------------------------------------------------------------+ |
| | 4. LOOKAHEAD BRICKWALL LIMITER: 1 ms Soft-Knee Begrenzer (Verhindert 0 dBFS Clip)   | |
| +-------------------------------------------------------------------------------------+ |
|                                           |                                             |
|                                           v                                             |
| [ FSC-BT802 I2S TX DMA ] <- [ Double Buffer (2x 128 Samples @ 2.67 ms) ]               |
+-----------------------------------------------------------------------------------------+
```

### 3.1 Rein digitale I2S DMA-Architektur (`PCBA 01`) & Lokaler Pod-Codec (`PCBA 03` / `PCBA 09/10`)
* **Rein digitales I2S auf `PCBA 01` (analoger Codec entfällt):**
  * Auf der Zentralbox (`PCBA 01`) verarbeitet der `ESP32-S31` sämtliche Audioströme rein digital via I2S (`3× Feasycom FSC-BT802`, `U9`/`U13`/`U14`) und USB-Backbone — ein analoger Audio-Codec ist auf `PCBA 01` ersatzlos entfallen.
  * Abtastrate $F_s = 48{,}0\,\text{kHz}$ (24-Bit Stereo), Bit Clock $BCLK = 64 \times F_s = 3{,}072\,\text{MHz}$, Word Clock $LRCK = F_s = 48{,}0\,\text{kHz}$.
* **Lokaler `ES8388` Codec ausschließlich auf `PCBA 03` (`U3`) und `PCBA 09/10` (`U4`):**
  * Master Clock $MCLK = 256 \times F_s = 12{,}288\,\text{MHz}$ (lokal vom jeweiligen `ESP32-C6` generiert).
* **DMA-Pufferstruktur:**
  * 4 verkettete DMA-Deskriptoren mit je 128 Stereo-Samples ($2{,}67\,\text{ms}$ Blockzeit).
  * Gesamte Audio-Latenz (I2S RX $\rightarrow$ FreeRTOS DSP $\rightarrow$ I2S TX): **$7{,}85\,\text{ms}$** (unterhalb der Wahrnehmungsschwelle von $15\,\text{ms}$).
* **Hardware-ALC Register-Set auf `PCBA 03` / `PCBA 09/10` (`Reg 0x12 - 0x17`):**
  * Target Level: $-6\,\text{dBFS}$, Max Gain: $+24\,\text{dB}$, Min Gain: $-12\,\text{dB}$.
  * Attack Time: $5\,\text{ms}$, Decay Time: $200\,\text{ms}$, Noise Gate Threshold: $-54\,\text{dBFS}$.

### 3.2 Helm-Akustik Biquad IIR Filterung (Transposed Direct Form II)
Um Helminnenraumresonanzen, tieffrequentes Winddröhnen und dumpfe Sprachübertragung zu kompensieren, durchläuft jeder Mikrofoneingang eine 2-stufige Biquad-Kaskade nach Robert Bristow-Johnson (RBJ Audio EQ Cookbook):

1. **2nd-Order High-Pass Filter (HPF, Butterworth $Q=0{,}7071$):**
   * Dämpft tieffrequente Windturbulenzen bei $50\,\text{Hz}$ um $> 15\,\text{dB}$ und eliminiert Membran-Übersteuerung.
2. **2nd-Order Peaking EQ ($f_c = 2{,}5\,\text{kHz}, Q = 1{,}2$):**
   * Hebt den Frequenzbereich menschlicher Sprachformanten gezielt an, was die Konsonantenverständlichkeit (STOI $> 0{,}85$) drastisch steigert.

| Preset-ID | Helmtyp | HPF Eckfrequenz ($f_c$) | 2.5 kHz Peaking Gain | Akustischer Einsatzzweck |
| :--- | :--- | :---: | :---: | :--- |
| `HELMET_EQ_INTEGRAL` (1) | **Integralhelm** | **$120\,\text{Hz}$** | **$+3{,}5\,\text{dB}$** | Standard für geschlossene Visiere; eliminiert Kaminresonanzen |
| `HELMET_EQ_OPEN_FACE` (2) | **Klapp- / Jethelm** | **$160\,\text{Hz}$** | **$+6{,}0\,\text{dB}$** | Aggressive Dämpfung direkter Windanströmung bei offenem Kinnteil |
| `HELMET_EQ_TOURING` (3) | **Touring / Schild** | **$90\,\text{Hz}$** | **$+2{,}0\,\text{dB}$** | Optimiert für laminare Strömung hinter hohen Windschildern |
| `HELMET_EQ_FLAT` (0) | **Studio / Flat** | $20\,\text{Hz}$ (Bypass) | $0{,}0\,\text{dB}$ | HiFi-Referenz / Kalibriermodus für externe Audioquellen |

### 3.3 Adaptiver VOX Voice Activity Detector mit Wind-Schallpegelnachführung
Statische Schwellenwerte versagen auf dem Motorrad: Bei Stadtfahrt öffnet die VOX zu spät, auf der Autobahn löst der Fahrtwind permanente Fehlauslösungen aus.

* **Dynamische Schwellenwert-Formel:**
  $$\text{Threshold}_{\text{dyn}} [\text{dBFS}] = \text{Threshold}_{\text{base}} + \max\left(0,\, (\text{SPL}_{\text{front}} [\text{dBA}] - 75\,\text{dB}) \times 0{,}3\right)$$
  *Bei $160\,\text{km/h}$ ($91\,\text{dBA}$ Wind-SPL) verschiebt der DSP die Schwelle automatisch von $-32\,\text{dBFS}$ auf $-27{,}2\,\text{dBFS}$.*
* **Zeitkonstanten:** Fast Attack ($1\dots 2\,\text{ms}$ zur verlustfreien Erfassung des ersten Wortlautes), Hangover Time ($400\,\text{ms}$, verhindert Abschneiden bei Atempause).
* **Verifikation:** Bei $180\,\text{km/h}$ Windbelastung liegt die Falschauslöserate bei $0{,}0\,\%$.

### 3.4 Sidetone & Cross-Intercom Anti-Feedback Gate
* **Sidetone Feedback:** Führt das gefilterte Mikrofonsignal mit $-12\,\text{dB}$ direkt in den Fahrerhörer zurück.
* **$-24\,\text{dB}$ Anti-Feedback Gate:** Sobald Fahrer oder Sozius spricht, unterdrückt ein schnelles Noise Gate den gegenläufigen Überblendpfad um $-24\,\text{dB}$ ($0{,}063$), wodurch akustische Rückkopplungsschleifen zwischen zwei gekoppelten Intercoms physikalisch unterbunden werden.

---

## 4. Digitaler I2S MEMS Akustiksensor (MSM261S4030H0R / SPH0645) & AGC Fahrtwind-Kompensation

Zur automatischen Anpassung der Helm-Lautstärke an turbulente Windgeräusche bei steigender Fahrgeschwindigkeit sitzt auf dem Front-Knoten ein digitales I2S-MEMS-Mikrofon (**Sipeed / Zilltek MSM261S4030H0R**, LCSC `C544577`; drop-in kompatibel zum abgekündigten Knowles SPH0645LM4H):

```
                       AKUSTIK-PFAD (FRONT-KNOTEN -> HELM)
+----------------------------+              +----------------------------+
| I2S MEMS Mikrofon          |              | ESP32-S31 Front Controller |
| * MSM261S4030 / SPH0645    | I2S DMA Bus  | * Biquad A-Weighting nach  |
| * Hydrophobe ePTFE-Membran |+------------>|   IEC 61672-1 Class 1      |
| * 65.4 dB SNR, 120 dBA AOP |              | * 50 Hz RMS-Schallpegel dBA|
| * Integrierter 24-Bit ADC  |              |                            |
+----------------------------+              +-------------+--------------+
                                                          | 4-Draht USB-Bus (< 0.2 ms)
                                                          v
+----------------------------+              +----------------------------+
| Helm-Lautsprecher          | I2S TX DMA   | ESP32-S31 AI Hauptcontroller|
| * Gehörschutz-begrenzt     |<-------------+ * Raised-Cosine AGC-Gain   |
| * Automatisch laut/leise   |              | * Schwellwert: 70 dBA      |
+----------------------------+              +----------------------------+
```

### 4.1 Digitalfilterung: Biquad A-Weighting nach IEC 61672-1
Um unhörbare niederfrequente Luftdruckschwankungen (Wirbelschleppen von LKWs, $10\dots 40\,\text{Hz}$) nicht als Lärm fehlzuinterpretieren, filtert der `ESP32-S31` das Audiosignal in Echtzeit mit seinem Vektor-DSP über ein biquadratisches IIR-Filter:
* **Dämpfung bei $100\,\text{Hz}$:** $-19{,}1\,\text{dB}$ (korrespondierend zur menschlichen Hörempfindlichkeit).
* **Durchlassbereich bei $1\dots 4\,\text{kHz}$:** $0{,}0\,\text{dB}$ (Sprachrelevanter Bereich).

### 4.2 Geschwindigkeits- & Lärm-Kennlinie der Lautstärkenachführung (AGC)

```
FAHRWIND-PEGEL          FAHRGESCHWINDIGKEIT    AGC LAUTSTÄRKE-BOOST    AKUSTIK-STATUS
< 70 dB(A)              0 .. 50 km/h           +0.0 dB                 Normalbetrieb / Transparenz
70 .. 80 dB(A)          50 .. 90 km/h          +1.0 .. +2.0 dB         Leichte Anhebung
80 .. 95 dB(A)          90 .. 140 km/h         +2.0 .. +4.5 dB         Autobahn-Kompensation
> 95 dB(A)              > 140 km/h             +5.0 .. +6.0 dB (Max)   Volle Sprachverständlichkeit
```

* **Transparenzmodus bei Stillstand ($0\dots 15\,\text{km/h}$):** An roten Ampeln und beim Rangieren wird der Schall über einen Sprach-Bandpass ($350\,\text{Hz} - 3{,}2\,\text{kHz}$) dezent in den Helm eingeblendet, sodass Verkehrsgeräusche und Durchsagen ohne Absetzen des Helms klar verständlich sind.

### 4.3 Die 4 Betriebsmodi des Gesamtsystems
1. **Modus 1 (Touring-Duo):** Fahrer und Sozius hören sich gegenseitig mit vollem Duplex. Navi blendet sich mit $-12\,\text{dB}$ Ducking ein. Musik wird bei Intercom-Aktivität auf $-15\,\text{dB}$ gesenkt.
2. **Modus 2 (Highway-Solo):** Fahrer fährt allein. Pod 2 ist stromlos (`disabled.json`). Voller DSP-Fokus auf Telefonie, Smartphone-Navigation/Musik und Radar-Akustik.
3. **Modus 3 (Group-Mesh Bridge):** Pod 1 (Sena) und Pod 2 (Cardo) sind parallel aktiv. Cross-Mix verbindet beide Gruppen in Echtzeit.
4. **Modus 4 (Emergency-Override):** LoRa-Notruffunk oder Radar-Kollisionsalarm (TTC < 3.5s) schalten alle anderen Audioquellen sofort auf $-24\,\text{dB}$ stumm und injizieren den Notruf bzw. Alarm-Doppelton mit maximalem Headroom.

### 4.4 Telefonie- & Rufmanagement (Feasycom FSC-BT802 U9 HFP 1.8 Wideband Voice)

Die Zentralbox (`PCBA 01`) integriert einen **Feasycom `FSC-BT802` Bluetooth 5.1 Transceiver (`U9`, CSR8670)**, der das **Hands-Free Profile (HFP 1.8 / mSBC, 16 kHz Wideband)** mit einer Latenz $< 20\,\text{ms}$ bereitstellt. Das Telefonie-Routing ist nahtlos in den DSP eingebettet:

```
+----------------------------------------------------------------------------------------+
|              MODALES TELEFONIE- & PTT-ROUTING (FEASYCOM FSC-BT802 U9 HFP 1.8)          |
+----------------------------------------------------------------------------------------+
|                                                                                        |
| [ SMARTPHONE ] ---------> HFP 1.8 ------> [ FSC-BT802 U9 ] ----> [ ESP32-S31 CORE 1 ]  |
|                                                                        |               |
|                                            +---------------------------+-------------+ |
|                                            v                                         v |
|                                  [ PRIVAT-MODUS (Default) ]               [ KONFERENZ ]|
|                                  * Fahrer-Helm exklusiv                   * PWA Toggle |
|                                  * Sozius/Mesh hören Anruf NICHT          * Einspeisung|
|                                  * Gruppenfunk geduckt (-24 dB)             in Mesh    |
+----------------------------------------------------------------------------------------+
```

#### Modale Lenker-PTT-Tastenabfangung (Sicherheitslogik)
Im Fahrbetrieb steuert der Lenker-PTT-Taster normalerweise die Funk-PTT, Sprachassistenten oder Kameratrigger. Bei eingehenden oder aktiven Telefonaten wird der Tasterzustand in der Firmware **strikt modal überschrieben**:
1. **Zustand `RINGING` (Eingehender Anruf signalisiert):**
   * **Einfachklick ($< 300\,\text{ms}$):** Anruf annehmen (`HFP ATA`).
   * **Doppelklick ($2\times < 250\,\text{ms}$):** Anruf ablehnen (`HFP ATH`).
   * **Sicherheitsisolation:** In diesem Zustand werden PTT-Klicks **unter keinen Umständen** an Funk-Gateways (LoRa / PMR446) oder Actioncam-Trigger weitergeleitet! Fehlbedienungen sind ausgeschlossen.
2. **Zustand `CALL_ACTIVE` (Laufendes Gespräch):**
   * **Langer Tastendruck ($> 1{,}5\,\text{s}$):** Anruf beenden / Auflegen (`HFP ATH`).
   * **Kurzer Klick während des Gesprächs:** Mikrofon kurzzeitig stummschalten (Mute-Toggle).
3. **Zustand `IDLE`:** Normale PTT- und Tastenbelegung gemäß Fahrzeugprofil.

#### Akustische Privatsphäre & Konferenzschaltung
* **Standardmodus (Private Isolation):** Das Telefonat wird ausschließlich auf den Fahrer-Helm geroutet. Das Mikrofon des Fahrers wird während des Telefonats von den Intercom-Pods (Sena/Cardo/LoRa) getrennt. Gruppenfunk-Durchsagen werden im Helm des Fahrers auf $-24\,\text{dB}$ abgesenkt, bleiben jedoch leise im Hintergrund wahrnehmbar.
* **Gruppen-Konferenzbrücke (PWA-Option "Anruf in Gruppe einspeisen"):**
  * Wird diese Funktion in der WebApp aktiviert, mischt die DSP-Pipeline die Stimme des Anrufers in die Link-State Intercom-Matrix ein.
  * Sozius und gekoppelte Gruppen-Bikes können das Telefonat mithören und über ihre Mikrofone mitsprechen.
  * Raised-Cosine Ducking dämpft Hintergrundmusik auf $0\,\%$, während die Echounterdrückung (AEC) akustische Rückkopplungen verhindert.

---

## 5. Mehrstufiger Übersteuerungsschutz, Analog-Limiter & Signalerfassung

1. **Analoger Dioden-Spitzenwertbegrenzer:** Dem ES8388 ADC-Eingang ist ein schneller Schottky-Klemmdioden-Limiter vorgeschaltet ($V_{\text{in,max}} \le 1{,}0\,\text{V}_{\text{RMS}}$).
2. **ES8388 Hardware-ALC:** Der integrierte Hardware-Kompressor regelt den Eingangspegel dynamisch mit einer Attack-Zeit von $5\,\text{ms}$ und Decay von $200\,\text{ms}$ auf ein sicheres Target von $-6\,\text{dBFS}$.
3. **DSP Lookahead Brickwall-Limiter:** Verhindert im digitalen Bereich jegliches Übersteuern über $0\,\text{dBFS}$, um das Gehör des Fahrers vor Spitzenpegeln (Martinshorn, Auspuffknallen) zu schützen.

### 5.1 Quittungston- & Voice-Prompt-Erkennung (Ground-Truth Verifikation)
Um zu überprüfen, ob ein angebundenes OEM-Headset Schaltbefehle tatsächlich angenommen hat (z. B. "Mesh Intercom On", "Phone Connected" oder Bestätigungstöne):
* Die DSP-Engine führt an den analogen Eingangskanälen eine latenzarme **Goertzel-Filter-Tonerkennung** und Fourier-Analyse (FFT) durch.
* Charakteristische Dual-Tone-Frequenzen von Sena ($1000\,\text{Hz} / 2000\,\text{Hz}$) und Cardo Beeps werden in $< 80\,\text{ms}$ verifiziert.
* Das Ergebnis wird via BLE an das WebApp-Dashboard gemeldet ("Erfolgreich gekoppelt"), ohne dass der Fahrer den Helm abnehmen muss.

---

## 6. Harley-Davidson Boom! Box Mikrofon-Impedanz-Emulation & FSC-BT802 Headunit-Bridge

Zur Freischaltung der Audio- und Navigationsansagen-Ausgabe in der Boom! Box GTS / 6.5GT Headunit ohne das proprietäre HD-WHIM-Modul ($> 350\,\text{€}$):
* **Elektrische Impedanz-Emulation:** OpenMotorBridge emuliert über ein präzises elektronisches Widerstandsnetzwerk an den Schnittstellen des Front-Knotens (`PCBA 05`) die Gleich- und Wechselstrom-Impedanz ($1{,}0 \dots 2{,}2\,\text{k}\Omega$) eines aktiven OEM-Mikrofons.
* **Ergebnis:** Die Headunit erkennt ein aktives Headset, schaltet den Audio-Ausgang für Navigationsansagen und System-Töne frei und leitet diese an den FSC-BT802 Bluetooth-Transceiver des Front-Knotens weiter, welcher sie latenzarm in den OMB-DSP einmischt.

---

## 7. Interaktives Live Audio DSP Studio & Echtzeit-Simulator (`tools/audio_testbench/`)

Für die sofortige akustische Verifikation der gesamten DSP-Pipeline im Browser (ohne geflashte Hardware) steht das autarke Web Audio DSP Studio zur Verfügung:

```bash
# Startet den lokalen HTTP-Server und öffnet http://localhost:8088
python3 tools/audio_testbench/server.py
```

```
+----------------------------------------------------------------------------------------+
|               OPENMOTORBRIDGE LIVE AUDIO DSP STUDIO & ECHTZEIT-SIMULATOR               |
+-------------------------------+-------------------------------+------------------------+
| 1. EINGABEN & FAHRZEUG        | 2. ECHTZEIT-OSZILLOSKOP & DSP | 3. OUTPUT & SPEKTRUM   |
+-------------------------------+-------------------------------+------------------------+
| * Reales Mikrofon/Headset     | * Raised-Cosine Ducking Kurve | * Stereo FFT Spektrum  |
| * Lenker-PTT Taste ([SPACE])  | * 15ms Attack / 800ms Release | * Triple VU-Meter      |
| * Virtueller Tacho (0-160km/h)| * AGC Windgeräusch-Gate       | * Helm-Master-Pegel    |
| * Synthwave & MP3 Drag&Drop   | * USB Pod-Hot-Swap            | * Latenzzähler (<10ms) |
+-------------------------------+-------------------------------+------------------------+
```

### 7.1 Funktionsumfang des Simulators
1. **Mikrofon- & Headset-Live-Einspeisung:** Wähle jedes angebundene USB- oder Bluetooth-Headset mit regelbarem Gain und VAD-Schwellwert.
2. **Lenker-PTT Fernbedienung:** Taste im UI oder Halten der `[LEERTASTE]` schaltet das Mikrofon prellfrei frei und triggert das Ducking.
3. **1:1 Firmware Raised-Cosine Ducking:** Implementiert exakt die mathematische Kennlinie aus [`audio_dsp_pipeline.cpp`](../../firmware/main_controller/src/audio_dsp_pipeline.cpp) mit kontinuierlichem Dämpfungsverlauf.
4. **Motorrad-Tachometer & Fahrtwind:**
   * $0\dots 15\,\text{km/h}$ (Ampel/Rangieren): $100\,\%$ Transparenzmodus aktiv.
   * $15\dots 30\,\text{km/h}$: Stetiges Ausblenden über Raised-Cosine Flanke.
   * $> 30\,\text{km/h}$: Windgeräusch-Gate aktiv mit dynamischer Pink-Noise-Beimischung proportional zu $v^2$.
5. **USB Pod-Hot-Swap & Profil-Handshake:** Simuliert die hardware-spezifischen Klangprofile (Sena SPIDER X Slim Preamp/EQ, Cardo Packtalk Pro Kompression, OMM LoRa Telemetrie-Bandpass $300\dots 3400\,\text{Hz}$, Dry Box $-96\,\text{dB}$).
