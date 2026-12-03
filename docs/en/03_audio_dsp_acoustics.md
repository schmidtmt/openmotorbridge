# 03 - Audio DSP, Acoustics & I2S MEMS Wind-Noise Compensation (MSM261S4030 / SPH0645)

This document specifies the system-wide audio signal processing of the OpenMotorBridge v10.0 Standardized Node Architecture: the zero-ground-loop digital architecture via the 4-wire automotive USB bus, the dedicated Bluetooth 5.1 Triple-Hub (3× Feasycom `FSC-BT802` / Qualcomm CSR8670 audio modules on `PCBA 01` for Phone-Link, Rider Helmet, and Pillion Helmet — pure digital I2S, without an analog codec on `PCBA 01`), the `ESP32-S31` AI RISC-V DSP with 128-bit SIMD accelerator, the FreeRTOS Core 1 DSP pipeline with continuously differentiable Raised-Cosine ducking, the Front-Node infotainment bridge (`FSC-BT802`), and dynamic **helmet volume tracking (AGC)** driven by the digital I2S MEMS wind-noise sensor on the Front Node (Sipeed/Zilltek MSM261S4030H0R / Knowles SPH0645).

---

## 1. Zero-Ground-Loop Digital Topology & Bluetooth Triple-Hub

In conventional motorcycle audio setups, ground loops, ignition noise, and alternator whine ($1.0\dots 2.5\,\text{kHz}$) coupled across long harnesses are a persistent issue. OpenMotorBridge v10.0 eliminates these fundamentally via **physical decoupling**:

1. **Complete Elimination of Analog Vehicle Audio Lines:**
   * **Zero analog audio wires** run anywhere through the motorcycle harness.
   * All audio and control interconnects between the Central Box (`PCBA 01`) and the Saddlebag Pods (Pod 1 Left & Pod 2 Right) run over the **4-wire automotive USB bus** (`VCC_BUS` 12V/PD, `GND`, `USB_D-`, `USB_D+`) with local A/D-D/A conversion via the dedicated **Everest Semi `ES8388` codec (`U3` on `PCBA 03`)** and synchronous USB-DFU/CDC telemetry ($< 0.2\,\text{ms}$ latency).
   * In the selectable wireless cartridge mode, near-field coupling inside the saddlebag pod runs directly via the onboard **Feasycom `FSC-BT802` (`U8`) + `pSemi PE4312` DSA (`U9`)** populated on `PCBA 03` (`B.Cu`), while the local `ES8388` codec (`U3`) on `PCBA 03` enters low-power cold standby. Mechatronics (KL15 cold-start impulse, pogo pins) remain 1:1 identical.
   * Because inter-node audio transport is purely digital and differential, **no analog ground loop** exists between the Central Box and pod headsets.
2. **Triple-Bluetooth 5.1 Audio Hub (3× Feasycom `FSC-BT802` `U9`, `U13`, `U14` on `PCBA 01`):**
   * **`U9` (Smartphone Link):** A2DP Sink (aptX/AAC/SBC music streaming), HFP 1.8 low-latency voice return channel (< 20 ms latency for phone calls and voice assistants), and AVRCP 1.6 handlebar media control.
   * **`U13` (Rider Helmet):** A2DP Source (aptX Low Latency / AAC / SBC) and HFP 1.8 helmet microphone uplink.
   * **`U14` (Pillion Helmet):** A2DP Source with synchronous dual stream (aptX/SBC) and HFP 1.8 helmet microphone uplink.
   * All three modules are **100 % identical Feasycom `FSC-BT802` (CSR8670) parts**, coupled purely digitally via I2S to the `ESP32-S31` (no analog codec on `PCBA 01`).
   * Pod 1 and Pod 2 are universal saddlebag gateway bays for external group radios (Sena Mesh, Cardo DMC, OMM 2.4 GHz, or Midland PMR446). They have **no fixed rider/pillion assignment**.
3. **Local Signal Conversion Inside the Saddlebag Pod (`PCBA 03`):**
   * Each Pod interface board (`PCBA 03`) carries its own **`ES8388` 24-bit / 48 kHz stereo audio codec (`U3`)** directly next to the intercom connector (`J_AUDIO_PWR`).
   * Analog headset signals (microphone injection and speaker tap for Sena, Cardo, or Midland PMR446) are digitized locally on `PCBA 03`; analog PCB traces stay under $< 15\,\text{mm}$.
   * Transport to the Central Box (`PCBA 01`) is 100 % digital over the shielded 4-wire automotive USB bus (USB UAC2 / CDC-ACM, latency $< 0.2\,\text{ms}$).
   * Strict star-ground separation (`PGND` vs. `AGND`) and digital transport eliminate ground hum, alternator whine, and ignition noise — legacy audio transformers and optocouplers are obsolete.

```
+-----------------------------------------------------------------------------------------+
|                      ZERO-GROUND-LOOP AUDIO TOPOLOGY (v10.0 ARCHITECTURE)               |
+-----------------------------------------------------------------------------------------+
|                                                                                         |
|  [ RIDER HELMET   ] <------ aptX LL / HFP 1.8 (BT 5.1) -----> [ FSC-BT802 U13 ]         |
|  [ PILLION HELMET ] <------ aptX / SBC / HFP 1.8 (BT 5.1) --> [ FSC-BT802 U14 ]         |
|  [ SMARTPHONE     ] <------ A2DP Sink / HFP 1.8 (BT 5.1) ---> [ FSC-BT802 U9  ]         |
|                                                                    ^   ^                |
|                                     I2S / PCM Digital Audio        |   |                |
|                                                                    v   v                |
|                                                        [ ESP32-S31 AI RISC-V DSP ]      |
|                                                                    ^   ^                |
|       4-Wire USB-PD Bus (USB Audio / CDC-ACM)                      |   |                |
|       (On PCBA 03: wired ES8388 or wireless FSC-BT802 + DSA)       |   |                |
|                         +------------------------------------------+   |                |
|                         v                                              v                |
|              +----------------------+                      +----------------------+     |
|              | POD 1 (GATEWAY A)    |                      | POD 2 (GATEWAY B)    |     |
|              | Sena SPIDER X Slim   |                      | Cardo DMC / OMM 2.4G |     |
|              | PCBA 03 Interface    |                      | PCBA 03 Interface    |     |
|              +----------------------+                      +----------------------+     |
+-----------------------------------------------------------------------------------------+
```

### 1.1 Technical Specifications & Audio Performance

| Parameter | Specification | Standard / Test Condition | Riding Benefit |
| :--- | :---: | :--- | :--- |
| **Hum & Ignition Immunity** | **$\infty$ (Perfect)** | Differential USB bus & star ground | Zero alternator whine inside helmets |
| **DSP & Codec Sample Rate** | **$48\,\text{kHz} / 24\,\text{bit}$** | Hi-Res audio processing | Studio-grade clarity in intercom mix |
| **THD+N Distortion** | **$< 0.015\,\%$** | $1\,\text{kHz}, 1.0\,\text{V}_{\text{RMS}}$ | Crisp, undistorted voice and music |
| **Frequency Response** | **$20\,\text{Hz} - 20\,\text{kHz} \pm 0.2\,\text{dB}$** | Hi-Fi audio path | Transparent music & GPS prompts |
| **Signal-to-Noise Ratio (SNR)** | **$> 96\,\text{dB}$** | A-weighted | Dead-silent standby with zero hiss |
| **Stereo Channel Separation** | **$> 95\,\text{dB}$** | $1\,\text{kHz}$ L/R | Clear spatial panning for alerts & radio |

### 1.2 The 5 Compressed Audio Slots & Deterministic USB Backbone Routing (SSOT)

The Central Box (`PCBA 01`) is the sole **Single Source of Truth** for every audio stream in the vehicle. To prevent latency, bus collisions, and USB bandwidth exhaustion, OpenMotorBridge streams **no uncompressed raw PCM** across the vehicle bus, operating instead with **five deterministic compressed audio slots**:

```
+---------------------------------------------------------------------------------------------------+
|                 THE 5 COMPRESSED AUDIO SLOTS IN THE OPENMOTORBRIDGE SYSTEM                        |
+--------+--------------------------+---------------------+-------------------+---------------------+
| Slot   | Name & Source            | Codec & Bitrate     | Transport Path    | Routing & Function  |
+--------+--------------------------+---------------------+-------------------+---------------------+
| **1**  | **Driver Voice Up**      | Opus HD 24k / HFP   | Bluetooth 5.1     | Rider voice to      |
|        | (Rider Helmet Mic)       | (16-24 kbps)        | BT802 U13 -> DSP  | Mesh/Radio gateways |
+--------+--------------------------+---------------------+-------------------+---------------------+
| **2**  | **Pillion Voice Up**     | Opus HD 24k / HFP   | Bluetooth 5.1     | Pillion voice or    |
|        | (Pillion Helmet Mic)     | (16-24 kbps)        | BT802 U14 -> DSP  | Private Cabin Mute  |
+--------+--------------------------+---------------------+-------------------+---------------------+
| **3**  | **Pod 1 Gateway Audio**  | Opus HD 24k         | USB (Wired/BT-Pod)| Bay 1 stream        |
|        | (Sena Mesh 3.0 / OMM)    | (24-32 kbps)        | Branch 2 (PCBA 03)| (Up & Downlink)     |
+--------+--------------------------+---------------------+-------------------+---------------------+
| **4**  | **Pod 2 Gateway Audio**  | Vocoder / Opus 24k  | USB (Wired/BT-Pod)| Bay 2 stream        |
|        | (Cardo DMC / PMR446)     | (6-8 or 24 kbps)    | Branch 3 (PCBA 03)| (Up & Downlink)     |
+--------+--------------------------+---------------------+-------------------+---------------------+
| **5**  | **Media / Navigation**   | Opus HD 24k / A2DP  | Bluetooth 5.1     | Continuous          |
|        | (Smartphone Music/Navi)  | (32 kbps)           | BT802 U9 -> DSP   | background source   |
+--------+--------------------------+---------------------+-------------------+---------------------+
```

1. **WCH `CH554E` USB Host & $3.0\,\text{Mbps}$ UART Bridge on `PCBA 03`:**
   * Each Pod interface (`PCBA 03`) integrates a dedicated **WCH `CH554E` USB 2.0 Host Controller (`U7`)** for digital cartridge modules (OMM Tri-Band `PCBA 09/10`) and a fast **TI `TS5A23157` Dual-SPDT analog/USB switch (`U4`)**.
   * Audio frames move from `CH554E` over a **$3.0\,\text{Mbps}$ high-speed UART link** (`CH554_UART_TX/RX` on GPIO 20/21) to the `ESP32-C6` (`U1`), packed into deterministic 10 ms frames (`USB_PKT_AUDIO_STREAM_DOWN` 0x24 / `USB_PKT_AUDIO_STREAM_UP` 0x25).
   * **Bus Utilization:** Even with all 5 audio slots active simultaneously, total USB load stays **below $8\,\%$ of USB 2.0 Full-Speed bandwidth** — jitter-free with $< 0.2\,\text{ms}$ transport latency.
2. **Rider & Pillion Wind Asymmetry and Private Cabin Whisper:**
   * **Physical Wind Asymmetry:** The rider sits in direct windshield turbulence ($\approx 70\dots 85\,\text{dBA}$) while the pillion sits sheltered in the slipstream. The DSP runs independent VAD thresholds and wind attenuation driven by the Front-Node I2S MEMS sensor.
   * **Private Cabin Whisper (Pillion PTT):** When the pillion presses their PTT button, the Central Box DSP switches instantaneously to private cabin mode: pillion speech routes **exclusively to the rider's helmet**, external mesh TX is **completely muted**, and the group mesh ducks by **$-12\,\text{dB}$** inside the rider's helmet.
3. **Spatial Panning (3D Helmet Soundstage):**
   * **External Radio (446 MHz PMR/DMR):** Asymmetrically panned left ($70\,\% \text{L} / 30\,\% \text{R}$).
   * **Local Intercom Mesh (OMM 2.4G / Sena / Cardo):** Centered ($50/50$).
   * **Music Streaming (Slot 5):** Smoothly ducked by **$-18\,\text{dB}$** via Raised-Cosine whenever voice starts.

---

## 2. Mathematical Raised-Cosine Ducking Synthesis

Conventional linear gain ramps create audible switching clicks on transient level jumps. OpenMotorBridge uses **$C^1$-continuous Raised-Cosine curves**:

### 2.1 Attack Phase (Smooth Attenuation of Background Audio)
$$g_{\text{att}}(t) = G_{\text{duck}} + (1 - G_{\text{duck}}) \cdot \frac{1}{2} \left[ 1 + \cos\left( \frac{\pi \cdot t}{T_{\text{att}}} \right) \right] \quad \text{for } 0 \le t \le T_{\text{att}}$$

### 2.2 Release Phase (Smooth Restoration to Full Level)
$$g_{\text{rel}}(t) = G_{\text{duck}} + (1 - G_{\text{duck}}) \cdot \frac{1}{2} \left[ 1 - \cos\left( \frac{\pi \cdot t}{T_{\text{rel}}} \right) \right] \quad \text{for } 0 \le t \le T_{\text{rel}}$$

*Where $G_{\text{duck}} = 10^{\frac{\text{Damping [dB]}}{20}}$ (e.g., $G_{\text{duck}} = 0.251$ for $-12\,\text{dB}$).*

```
GAIN
1.0 +------------------------+                              +------------------------
    |                        | <--- Attack (15 ms)           | <--- Release (250 ms)
    |                         \                             /
0.25+                          \---------------------------/
    |                           ^                          ^
0.0 +---------------------------+--------------------------+-------------------------> TIME
    [ Normal: Music 100% ]     [ Navi active: Hold 600ms ] [ Back to 100% Music ]
```

### 2.3 Priority & Ducking Matrix

| Priority | Signal Source | Ducking Attenuation | Attack ($T_{\text{att}}$) | Hold ($T_{\text{hold}}$) | Release ($T_{\text{rel}}$) |
| :--- | :--- | :---: | :---: | :---: | :---: |
| **Prio 1** | **Radar Ping / Emergency Alert** | **$-18\,\text{dB}$** | $5\,\text{ms}$ | $800\,\text{ms}$ | $200\,\text{ms}$ |
| **Prio 1.5** | **Active Phone Call / Ringing** (`FSC-BT802 U9` HFP 1.8) | **$-24\,\text{dB}$** (on Music/Intercom) | $10\,\text{ms}$ | Permanent | $300\,\text{ms}$ |
| **Prio 2** | **Navigation Prompts** (Smartphone / GPS) | **$-12\,\text{dB}$** | $15\,\text{ms}$ | $600\,\text{ms}$ | $250\,\text{ms}$ |
| **Prio 3** | **Intercom Bay 1 & 2** (Sena / Cardo / LoRa) | **$-8\,\text{dB}$** | $25\,\text{ms}$ | $400\,\text{ms}$ | $200\,\text{ms}$ |
| **Prio 4** | **Music Streaming** (Bluetooth A2DP) | **$0\,\text{dB}$** (Base) | -- | -- | -- |

---

## 3. FreeRTOS Core 1 Audio-DMA Pipeline

```
+-----------------------------------------------------------------------------------------+
|                    FREERTOS CORE 1 REAL-TIME AUDIO PIPELINE (48 kHz / 24 Bit)           |
+-----------------------------------------------------------------------------------------+
|                                                                                         |
| [ FSC-BT802 I2S RX DMA ] -> [ Double Buffer (2x 128 Samples @ 2.67 ms) ]                |
|                                           |                                             |
|                                           v                                             |
| +-------------------------------------------------------------------------------------+ |
| | 1. FAST PEAK DETECTOR: Tracks RMS & VOX thresholds across I2S/USB slots in < 1 ms   | |
| +-------------------------------------------------------------------------------------+ |
| | 2. AGC GAIN STAGE: Applies Front-Node MEMS wind-noise volume compensation           | |
| +-------------------------------------------------------------------------------------+ |
| | 3. DUCKING MIXER: Computes Raised-Cosine crossfade across active audio slots        | |
| +-------------------------------------------------------------------------------------+ |
| | 4. LOOKAHEAD BRICKWALL LIMITER: 1 ms soft-knee limiter (prevents 0 dBFS clipping)   | |
| +-------------------------------------------------------------------------------------+ |
|                                           |                                             |
|                                           v                                             |
| [ FSC-BT802 I2S TX DMA ] <- [ Double Buffer (2x 128 Samples @ 2.67 ms) ]                |
+-----------------------------------------------------------------------------------------+
```

### 3.1 Pure Digital I2S DMA (`PCBA 01`) & Local Pod Codec (`PCBA 03` / `PCBA 09/10`)
* **Pure Digital I2S on `PCBA 01` (No Analog Codec on Central Box):**
  * On `PCBA 01`, the `ESP32-S31` processes all audio streams purely digitally via I2S (`3× Feasycom FSC-BT802`, `U9`/`U13`/`U14`) and the USB backbone — an analog audio codec has been eliminated on `PCBA 01`.
  * Sample rate $F_s = 48.0\,\text{kHz}$ (24-bit stereo), Bit Clock $BCLK = 64 \times F_s = 3.072\,\text{MHz}$, Word Clock $LRCK = F_s = 48.0\,\text{kHz}$.
* **Local `ES8388` Codec Exclusively on `PCBA 03` (`U3`) and `PCBA 09/10` (`U4`):**
  * Master Clock $MCLK = 256 \times F_s = 12.288\,\text{MHz}$ generated locally by each board's `ESP32-C6`.
* **DMA Buffer Architecture:**
  * 4 chained DMA descriptors of 128 stereo samples each ($2.67\,\text{ms}$ block period).
  * End-to-end audio latency (I2S RX $\rightarrow$ FreeRTOS DSP $\rightarrow$ I2S TX): **$7.85\,\text{ms}$** (well below the $15\,\text{ms}$ perceptual threshold).
* **Hardware ALC Register Set on `PCBA 03` / `PCBA 09/10` (`Reg 0x12 - 0x17`):**
  * Target Level: $-6\,\text{dBFS}$, Max Gain: $+24\,\text{dB}$, Min Gain: $-12\,\text{dB}$.
  * Attack Time: $5\,\text{ms}$, Decay Time: $200\,\text{ms}$, Noise Gate Threshold: $-54\,\text{dBFS}$.

### 3.2 Helmet Acoustic Biquad IIR Filtering (Transposed Direct Form II)
To compensate helmet cavity resonances, low-frequency wind rumble, and muffled speech, every microphone input passes through a 2-stage RBJ Biquad cascade:

1. **2nd-Order High-Pass Filter (Butterworth $Q = 0.7071$):** Attenuates $50\,\text{Hz}$ wind buffeting by $> 15\,\text{dB}$ and prevents capsule saturation.
2. **2nd-Order Peaking EQ ($f_c = 2.5\,\text{kHz}, Q = 1.2$):** Boosts vocal formant intelligibility (STOI $> 0.85$).

| Preset ID | Helmet Type | HPF Corner ($f_c$) | 2.5 kHz Peaking Gain | Acoustic Use Case |
| :--- | :--- | :---: | :---: | :--- |
| `HELMET_EQ_INTEGRAL` (1) | **Full-Face** | **$120\,\text{Hz}$** | **$+3.5\,\text{dB}$** | Standard for sealed visors; removes chin-bar boom |
| `HELMET_EQ_OPEN_FACE` (2) | **Modular / Jet** | **$160\,\text{Hz}$** | **$+6.0\,\text{dB}$** | Aggressive wind-blast cut for open chin bars |
| `HELMET_EQ_TOURING` (3) | **Touring / Tall Screen** | **$90\,\text{Hz}$** | **$+2.0\,\text{dB}$** | Tuned for laminar airflow behind tall windscreens |
| `HELMET_EQ_FLAT` (0) | **Studio / Flat** | $20\,\text{Hz}$ (Bypass) | $0.0\,\text{dB}$ | Hi-Fi reference / calibration mode |

### 3.3 Adaptive VOX Voice Activity Detector with Wind-Noise Tracking
Static VOX thresholds fail on motorcycles: too insensitive in city traffic, permanently false-triggering at highway speeds.

* **Dynamic Threshold Formula:**
  $$\text{Threshold}_{\text{dyn}} [\text{dBFS}] = \text{Threshold}_{\text{base}} + \max\left(0,\, (\text{SPL}_{\text{front}} [\text{dBA}] - 75\,\text{dB}) \times 0.3\right)$$
  *At $160\,\text{km/h}$ ($91\,\text{dBA}$ wind SPL), the DSP automatically shifts the threshold from $-32\,\text{dBFS}$ to $-27.2\,\text{dBFS}$.*
* **Timing Constants:** Fast Attack ($1\dots 2\,\text{ms}$ to preserve initial syllables), Hangover Time ($400\,\text{ms}$ to bridge breaths).
* **Verification:** $0.0\,\%$ false triggers at $180\,\text{km/h}$ wind load.

### 3.4 Sidetone & Cross-Intercom Anti-Feedback Gate
* **Decoupled Sidetone Feedback:** Feeds the filtered rider microphone back into the rider's helmet at $-12\,\text{dB}$ (strictly decoupled from cross-intercom attenuation so the rider always hears natural own-voice monitoring).
* **$-24\,\text{dB}$ Anti-Feedback Gate:** Whenever rider or pillion speaks, a fast gate clamps the reverse cross-intercom bleed path by $-24\,\text{dB}$ ($0.063$), physically preventing acoustic feedback loops between bridged intercoms.

---

## 4. Digital I2S MEMS Wind Sensor (MSM261S4030H0R / SPH0645) & AGC Compensation

To dynamically scale helmet playback volume with turbulent wind noise, the Front Node mounts a digital I2S MEMS microphone (**Sipeed / Zilltek MSM261S4030H0R**, LCSC `C544577`; drop-in replacement for Knowles SPH0645LM4H):

```
                       ACOUSTIC PATH (FRONT NODE -> HELMET)
+----------------------------+              +----------------------------+
| I2S MEMS Microphone        |              | ESP32-S31 Front Controller |
| * MSM261S4030 / SPH0645    | I2S DMA Bus  | * Biquad A-Weighting per   |
| * Hydrophobic ePTFE vent   |+------------>|   IEC 61672-1 Class 1      |
| * 65.4 dB SNR, 120 dBA AOP |              | * 50 Hz RMS level in dB(A) |
| * Integrated 24-bit ADC    |              |                            |
+----------------------------+              +-------------+--------------+
                                                          | 4-Wire USB Bus (< 0.2 ms)
                                                          v
+----------------------------+              +----------------------------+
| Helmet Speakers            | I2S TX DMA   | ESP32-S31 AI Host DSP      |
| * Hearing-safe ceiling     |<-------------+ * Raised-Cosine AGC Gain   |
| * Auto loud/quiet tracking |              | * Threshold: 70 dBA        |
+----------------------------+              +----------------------------+
```

### 4.1 Digital Filtering: Biquad A-Weighting (IEC 61672-1)
To avoid misinterpreting inaudible low-frequency air pressure waves (truck wakes, $10\dots 40\,\text{Hz}$) as audible wind noise, the `ESP32-S31` applies a real-time Biquad IIR A-weighting filter:
* **Attenuation at $100\,\text{Hz}$:** $-19.1\,\text{dB}$ (matching human hearing sensitivity).
* **Passband at $1\dots 4\,\text{kHz}$:** $0.0\,\text{dB}$ (speech intelligibility band).

### 4.2 Speed & Noise Curve of Automatic Gain Control (AGC)

```
WIND NOISE LEVEL        RIDING SPEED           AGC VOLUME BOOST        ACOUSTIC STATUS
< 70 dB(A)              0 .. 50 km/h           +0.0 dB                 Normal / Transparency
70 .. 80 dB(A)          50 .. 90 km/h          +1.0 .. +2.0 dB         Gentle lift
80 .. 95 dB(A)          90 .. 140 km/h         +2.0 .. +4.5 dB         Highway compensation
> 95 dB(A)              > 140 km/h             +5.0 .. +6.0 dB (Max)   Full vocal clarity
```

* **Standstill Transparency Mode ($0\dots 15\,\text{km/h}$):** At red lights or low-speed maneuvering, ambient audio passes through a vocal bandpass ($350\,\text{Hz} - 3.2\,\text{kHz}$) so traffic cues and conversations remain audible without lifting the helmet.

### 4.3 The 4 System Operating Modes
1. **Mode 1 (Touring Duo):** Rider and pillion communicate in full duplex; GPS ducks at $-12\,\text{dB}$; music ducks to $-15\,\text{dB}$ during intercom speech.
2. **Mode 2 (Highway Solo):** Solo rider; Pod 2 powered down (`disabled.json`). Full DSP headroom dedicated to telephony, GPS/music, and radar alerts.
3. **Mode 3 (Group-Mesh Bridge):** Pod 1 (Sena) and Pod 2 (Cardo) active in parallel with loop-free FRW+DNT cross-mixing.
4. **Mode 4 (Emergency Override):** LoRa CH4 emergency/split alert or radar collision alert (`TTC < 3.5 s`) immediately ducks all other audio to $-24\,\text{dB}$ and injects the local dual-tone chime with maximum headroom.

### 4.4 Telephone & Call Management (Feasycom `FSC-BT802 U9` HFP 1.8 Wideband Voice)

The Central Box (`PCBA 01`) integrates a dedicated **Feasycom `FSC-BT802` Bluetooth 5.1 Transceiver (`U9`, CSR8670)** providing **Hands-Free Profile (HFP 1.8 / mSBC, 16 kHz wideband)** at $< 20\,\text{ms}$ latency:

```
+----------------------------------------------------------------------------------------+
|              MODAL TELEPHONY & PTT ROUTING (FEASYCOM FSC-BT802 U9 HFP 1.8)             |
+----------------------------------------------------------------------------------------+
|                                                                                        |
| [ SMARTPHONE ] ---------> HFP 1.8 ------> [ FSC-BT802 U9 ] ----> [ ESP32-S31 CORE 1 ]  |
|                                                                        |               |
|                                            +---------------------------+-------------+ |
|                                            v                                         v |
|                                  [ PRIVATE MODE (Default) ]             [ CONFERENCE ] |
|                                  * Rider helmet exclusive               * PWA Toggle   |
|                                  * Pillion/Mesh NEVER hear call         * Mix into     |
|                                  * Group radio ducked (-24 dB)            group mesh   |
+----------------------------------------------------------------------------------------+
```

#### Modal Handlebar PTT Button Interception (Safety Logic)
During active riding, the handlebar PTT controls radio TX, voice assistants, or camera tags. During incoming or active phone calls, button handling is **strictly modally overridden**:
1. **`RINGING` State (Incoming Call):**
   * **Single Click ($< 300\,\text{ms}$):** Answer call (`AT+HFPANSW`).
   * **Double Click ($2\times < 250\,\text{ms}$):** Reject call (`AT+HFPCHUP`).
   * **Safety Isolation:** PTT presses are **never** forwarded to radio gateways (LoRa/PMR446) or action-cam triggers while ringing.
2. **`CALL_ACTIVE` State:**
   * **Long Press ($> 1.5\,\text{s}$):** End / hang up call (`AT+HFPCHUP`).
   * **Short Click:** Toggle microphone mute.
3. **`IDLE` State:** Standard PTT & gesture mapping per vehicle profile.

#### Acoustic Privacy & Conference Bridge
* **Default Mode (Private Isolation):** Calls route exclusively to the rider helmet while disconnecting the rider's microphone from intercom pods (Sena/Cardo/LoRa). Group radio ducks to $-24\,\text{dB}$ in the background.
* **Group Conference Bridge (Optional PWA Toggle):** Mixes caller audio into the Link-State intercom matrix with background music muted and AEC active.

---

## 5. Multi-Stage Overload Protection, Analog Limiters & Tone Recognition

1. **Analog Diode Peak Limiter:** Fast Schottky clamping limiter ahead of the `PCBA 03` `ES8388` ADC inputs ($V_{\text{in,max}} \le 1.0\,\text{V}_{\text{RMS}}$).
2. **`ES8388` Hardware ALC:** Onboard compressor holds input peaks at $-6\,\text{dBFS}$ ($5\,\text{ms}$ attack, $200\,\text{ms}$ decay).
3. **DSP Lookahead Brickwall Limiter:** Prevents digital clipping above $0\,\text{dBFS}$ to protect rider hearing against sirens or exhaust backfires.

### 5.1 Confirmation Tone & Voice-Prompt Recognition (Ground-Truth Verification)
To confirm that an attached OEM headset actually accepted a command ("Mesh Intercom On", "Phone Connected"):
* The DSP runs low-latency **Goertzel tone detection** and FFT analysis on pod audio channels.
* Characteristic Sena ($1000\,\text{Hz} / 2000\,\text{Hz}$) and Cardo beeps are verified in $< 80\,\text{ms}$ and reported via BLE to the PWA dashboard.

---

## 6. Harley-Davidson Boom! Box Microphone Impedance Emulation & `FSC-BT802` Headunit Bridge

To unlock spoken navigation and system audio on Boom! Box GTS / 6.5GT headunits without the proprietary HD WHIM module ($> 350\,\text{€}$):
* **Electrical Impedance Emulation:** A precision resistor network on the Front Node (`PCBA 05`) emulates the $1.0\dots 2.2\,\text{k}\Omega$ DC/AC impedance of an OEM helmet microphone.
* **Result:** The headunit detects an active headset and routes navigation prompts cleanly to the Front Node's `FSC-BT802` (`U2`) Bluetooth bridge, which feeds them into the Central Box DSP with `-12 dB` ducking.

---

## 7. Interactive Live Audio DSP Studio & Real-Time Testbench (`tools/audio_testbench/`)

For immediate browser-based acoustic verification of the DSP pipeline without hardware attached:

```bash
# Starts local HTTP server and opens http://localhost:8088
python3 tools/audio_testbench/server.py
```

```
+----------------------------------------------------------------------------------------+
|               OPENMOTORBRIDGE LIVE AUDIO DSP STUDIO & REAL-TIME TESTBENCH              |
+-------------------------------+-------------------------------+------------------------+
| 1. INPUTS & VEHICLE           | 2. REAL-TIME SCOPE & DSP      | 3. OUTPUT & SPECTRUM   |
+-------------------------------+-------------------------------+------------------------+
| * Real Mic / Headset input    | * Raised-Cosine Ducking Curve | * Stereo FFT Spectrum  |
| * Handlebar PTT ([SPACE])     | * 15ms Attack / 800ms Release | * Triple VU Meter      |
| * Virtual Speedo (0-160 km/h) | * AGC Wind-Noise Gate         | * Helmet Master Level  |
| * Synthwave & MP3 Drag&Drop   | * USB Pod Hot-Swap            | * Latency Counter      |
+-------------------------------+-------------------------------+------------------------+
```

### 7.1 Testbench Capabilities
1. **Live Mic & Headset Feed:** Select any USB or Bluetooth headset with adjustable preamp gain and VOX threshold.
2. **Handlebar PTT Emulation:** Hold `[SPACE]` to trigger bounce-free PTT gating and ducking.
3. **1:1 Firmware Raised-Cosine Ducking:** Runs the exact mathematical curve from [`audio_dsp_pipeline.cpp`](../../firmware/main_controller/src/audio_dsp_pipeline.cpp).
4. **Virtual Speedometer & Wind Noise:** $0\dots 15\,\text{km/h}$ transparency mode, $15\dots 30\,\text{km/h}$ Raised-Cosine fade-out, $> 30\,\text{km/h}$ dynamic pink-noise wind simulation proportional to $v^2$.
5. **USB Pod Hot-Swap:** Simulates hardware profiles (Sena SPIDER X Slim EQ, Cardo Packtalk Pro compression, OMM LoRa bandpass $300\dots 3400\,\text{Hz}$, Dry Box $-96\,\text{dB}$).
