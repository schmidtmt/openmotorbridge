# 02 - Intercom Matrix, PTT Control & Dynamic Pod Profiles

This document specifies the universal **Intercom Routing Matrix**, the ultra-low-latency **Handlebar PTT Control** (< 0.5 ms), and the class-based **Hardware Profile System** of OpenMotorBridge v10.0 Standardized Node Architecture based on v10.0 4-Wire Bus Pod Identification (`USB_DESC_POD_ANNOUNCE`), staggered power sequencing, and the LittleFS profile engine.

---

## 1. Intercom Routing Matrix & Bridge Architecture

OpenMotorBridge operates as an active audio crossbar and bridge gateway between two physical intercom units (Bay 1 and Bay 2), external audio sources (Navigation / Boom! Box), and the rider and passenger Bluetooth helmets:

```
                                INTERCOM ROUTING MATRIX (v10.0 4-WIRE BUS)
+----------------------------------------------------------------------------------------+
|                                                                                        |
|   SATELLITE BAY 1 (Gateway A * Sena)          SATELLITE BAY 2 (Gateway B * Cardo/OMM)  |
|   +--------------------------+                +--------------------------+             |
|   | * Sena SPIDER X Slim     |                | * Cardo Packtalk Edge    |             |
|   | * PCBA 03 Gateway Board  |                | * PCBA 03 Gateway Board  |             |
|   | * In-Bag USB-PD Port 30W |                | * In-Bag USB-PD Port 30W |             |
|   +------------+-------------+                +------------+-------------+             |
|                |                                           |                           |
|                | 4-Wire Automotive Bus (VBUS, GND, D+, D-) Branches 2 & 3              |
|                | Staggered: T=200ms (USB-PD Sink)          | Staggered: T=350ms        |
|                |                                           |                           |
|                +-------------+-----------------------------+                           |
|                              | High-Speed USB 2.0 Audio Class & Control Streams        |
|                              | (Automotive USB 2.0 / Latency < 0.2 ms / Full Duplex)   |
|                              v                                                         |
|       +------------------------------------------------------------+                   |
|       |     ESP32-S31 CORE 1 DSP & ES8388 24-BIT / 48 kHz AUDIO     |                   |
|       |  * Raised-Cosine Ducking (Prio: Radar > Nav > Intercom)    |                   |
|       |  * Symmetrical Intercom Cross-Mix (Bay 1 <-> Bay 2)        |                   |
|       |  * Knowles MEMS Wind Noise Adaptive Gain Control (AGC)     |                   |
|       +-----------------------------+------------------------------+                   |
|                                     | Synchronous I2S Digital Bus (48 kHz / 24-Bit PCM)|
|                                     v                                                  |
|       +------------------------------------------------------------+                   |
|       |     3x FEASYCOM FSC-BT802 BLUETOOTH 5.1 TRANSCEIVERS (CSR8670)       |                   |
|       |  * U9 (Phone): A2DP Sink, HFP 1.8 Low-Latency Voice Return           |                   |
|       |  * U13 (Helmet 1): Rider Audio & Helmet Mic Uplink                   |                   |
|       |  * U14 (Helmet 2): Pillion Audio & Helmet Mic Uplink                 |                   |
|       |  * Triple-Uniform: 100% Identical FSC-BT802 Module Footprint         |                   |
|       +-----------------------------+------------------------------+                   |
|                                     |                                                  |
|              +----------------------+----------------------+                           |
|              | RF Stream 1 (aptX LL / AAC)                 | RF Stream 2 (aptX / SBC)  |
|              v                                             v                           |
|   +----------------------------+              +----------------------------+           |
|   | RIDER HELMET (Bluetooth)   |              | PASSENGER HELMET (BT)      |           |
|   | * FSC-BT802 U13 (< 20 ms)  |              | * FSC-BT802 U14 (< 20 ms)  |           |
|   | * aptX LL / AAC Hi-Fi      |              | * Synchronous A2DP Mix     |           |
|   | * HFP 1.8 Microphone Uplink|              | * Independent AVRCP Volume |           |
|   +----------------------------+              +----------------------------+           |
+----------------------------------------------------------------------------------------+
```

### 1.1 The 3 Standard Operating Modes
1. **Mode 0: Standard Mode (Full Mesh Bridge):**  
   Bay 1 (e.g., Sena Mesh 3.0) and Bay 2 (e.g., Cardo DMC Gen2) are simultaneously active. Voice traffic from Sena riders is translated within milliseconds into the Cardo mesh and vice versa. Rider and passenger hear both conversation groups symmetrically mixed inside their Bluetooth helmets.
2. **Mode 1: Single Rider Mode (Focus Mode):**  
   Bay 2 is software-muted (`-96 dB`). Full DSP and routing focus shifts to the primary gateway (Bay 1), GPS navigation directions, and smartphone A2DP streaming.
3. **Mode 2: Cruise Mode (Onboard Speaker Output):**  
   Intercom signals are attenuated by $-6\,\text{dB}$ and routed together with smartphone music / GPS directions to the onboard speakers (Harley-Davidson Boom! Box GTS / SkylineOS / BMW sound system via `U2` Feasycom `FSC-BT802` Bluetooth audio bridge on `PCBA 05`) (`speakers_active = true`). When Cruise Mode is inactive (Mode 0 / Mode 1), onboard speakers are completely muted (`speakers_active = false`), and audio playback remains strictly inside the helmets (Bluetooth 5.1 via `FSC-BT802` `U13`/`U14`).

### 1.1b The 5 Compressed Audio Slots, Private Cabin Whisper & Spatial Panning
OpenMotorBridge transmits **zero uncompressed raw PCM** across the vehicle bus, operating instead on **five dedicated compressed audio slots** (Opus HD 24k for mesh/music and AMBE+2 / Codec2 / Opus Voice for PMR/DMR radio):
* **The 5 Audio Slots:**
  1. `Slot 1: Driver Voice Up` (Rider helmet via Bluetooth 5.1 HFP 1.8 to `FSC-BT802 U13`)
  2. `Slot 2: Pillion Voice Up` (Pillion helmet via Bluetooth 5.1 HFP 1.8 to `FSC-BT802 U14`)
  3. `Slot 3: Pod 1 Gateway Audio Down/Up` (Sena Mesh 3.0 / OMM 2.4G via USB backbone Branch 2)
  4. `Slot 4: Pod 2 Gateway Audio Down/Up` (Cardo DMC / 446 MHz PMR/DMR via USB backbone Branch 3)
  5. `Slot 5: Media / Navigation Down` (Smartphone music & navigation via `FSC-BT802 U9`)
* **Bus Performance:** Over the $3.0\,\text{Mbps}$ UART bridge to the WCH `CH554E` USB host on `PCBA 03`, all 5 streams combined consume **under $8\,\%$ of USB bandwidth** ($< 0.2\,\text{ms}$ latency).
* **Private Cabin Whisper (Pillion PTT):** When the pillion presses their PTT switch, the Central Box DSP switches instantaneously into private cabin mode: pillion voice routes **exclusively to the rider's helmet**, external mesh TX is **muted**, and the group mesh ducks by **$-12\,\text{dB}$** inside the rider's helmet.
* **Spatial Panning (3D Helmet Soundstage):** External radio (PMR446/DMR) pans left ($70\,\% \text{L} / 30\,\% \text{R}$), local mesh stays centered ($50/50$), and Slot 5 music smoothly ducks by $-18\,\text{dB}$ during speech.
* **Acoustic Wind Asymmetry:** Separate VAD instances compensate the rider's turbulent slipstream ($\approx 70\dots 85\,\text{dBA}$) vs. the pillion's sheltered slipstream using the Front-Node MEMS wind sensor.

### 1.2 Cross-Intercom Bridge (Bay 1 ↔ Bay 2) with Anti-Feedback Loopback Gate
* **Bidirectional Bridging:** Provides a seamless audio bridge between incompatible brands (e.g., Sena Spider X Slim Mesh 3.0 in Bay 1 and Cardo DMC Gen2 in Bay 2).
* **Adjustable Bleed Level:** Bleed attenuation continuously configurable from $-18\,\text{dB}$ to $0\,\text{dB}$ (default: $-6\,\text{dB}$) in the WebApp.
* **Anti-Feedback Loopback Gate ($-24\,\text{dB}$ Protection Circuit):**  
  As soon as voice activity is detected on Bay 1 (VOX active or PTT pressed), the DSP instantly clamps the return path from Bay 2 to Bay 1 by $-24\,\text{dB}$. This prevents the rider's voice exiting passenger helmet speakers from looping back into the opposite microphone (eliminating acoustic howl and flutter echoes).

### 1.3 Sidetone Voice Feedback
* **Natural Voice Sensation:** Inside sealed, noise-isolated full-face helmets, riders instinctively raise their voices at highway speeds.
* **Zero-Latency Monitoring:** The DSP feeds the filtered microphone signal back into helmet speakers with $< 2.7\,\text{ms}$ delay and configurable attenuation ($-40\,\text{dB}$ to $0\,\text{dB}$, default: $-12\,\text{dB}$, $< -35\,\text{dB} = \text{Mute}$).
* **VOX Coupling:** Sidetone engages only when VOX or PTT is active.

### 1.4 Intelligent GPS Auto-Sensing (Level-Controlled Ducking)
* **Hardware-Agnostic Ducking:** Operates seamlessly with analog line-level navigation units (e.g., Garmin Zūmo XT2 or BMW Motorrad Navigator) without requiring discrete trigger leads.
* **Threshold Detection:** When incoming GPS audio exceeds $-36\,\text{dBFS}$ for longer than $50\,\text{ms}$, the ducking engine executes smooth raised-cosine ducking ($-12\,\text{dB}$) across music and intercom channels.
* **Hold & Release:** Following the prompt (signal $< -42\,\text{dBFS}$), ducking holds for $800\,\text{ms}$ before executing a smooth $250\,\text{ms}$ release ramp.

### 1.5 Physical Triple-Bluetooth Architecture via 3× Feasycom `FSC-BT802` (`U9`, `U13`, `U14`)

Unlike compromised software-emulated A2DP stacks, OpenMotorBridge handles all wireless audio and telephony on the Central Box (`PCBA 01`) via **three dedicated Feasycom `FSC-BT802` (Qualcomm CSR8670, Bluetooth 5.1) audio modules** connected over pure digital I2S (no analog codec on `PCBA 01`):

1. **Complete RF & CPU Decoupling:**
   * The `ESP32-S31` internal radio handles BLE telemetry and stays free of A2DP streaming jitter.
   * By offloading to three independent `FSC-BT802` modules, each Bluetooth link operates autonomously on its own CSR8670 Kalimba DSP without TDM starvation or latency spikes.
2. **Role Allocation of the 3× `FSC-BT802` on `PCBA 01` (100% Identical Module Footprint):**
   * **`U9` (Smartphone Link):** A2DP Sink (aptX/AAC/SBC music streaming), HFP 1.8 Wideband Voice return channel (< 20 ms latency for phone calls and Siri/Google Assistant), and AVRCP 1.6 handlebar media control.
   * **`U13` (Rider Helmet):** A2DP Source (aptX Low Latency / AAC / SBC) and HFP 1.8 helmet mic uplink.
   * **`U14` (Passenger Helmet):** A2DP Source with synchronous A2DP mix (aptX/SBC), independent AVRCP volume control, and HFP 1.8 mic uplink.
3. **HFP 1.8 Wideband Speech & Microphone Uplink:**
   * The `FSC-BT802` transceivers handle full Hands-Free Profile (HFP 1.8 with mSBC, $16\,\text{kHz}$ wideband speech).
   * Helmet microphone audio from rider and passenger is digitally decoded by `U13` and `U14` and fed jitter-free into the `ESP32-S31` DSP pipeline over synchronous `I2S_DIN` lines.
4. **Saddlebag Pod Audio (`PCBA 03`): Selectable Wired AD/DA vs. Onboard Wireless BT:**
   * **Wired Zero-Delay Mode:** Audio connections to Sena/Cardo/PMR in the saddlebags run via the local 24-bit/48-kHz `ES8388` codec (`U3`) on `PCBA 03`.
   * **Wireless Near-Field Mode:** Directly uses the onboard `FSC-BT802` (`U8`) + `pSemi PE4312` 6-bit DSA (`U9`, 0..31.5 dB SPI attenuation) on the bottom layer (`B.Cu`) of `PCBA 03`, placing the local `ES8388` into low-power cold standby. Mechatronics (KL15 pulse, pogo pins, cradle) remain 1:1 identical in both modes, and `PCBA 08` (optional Radar) remains 100 % free of Bluetooth audio chips.
5. **Onboard Ceramic Chip Antennas (Zero Coaxial Overhead):**
   * Each `FSC-BT802` module integrates a miniaturized $2.4\,\text{GHz}$ ceramic antenna directly on its substrate, radiating cleanly through the PA12 enclosure toward rider and pillion helmets.

---

### 1.6 Strategic Guide: The "Bridge-the-Gap" Principle & Helmet Battery Conservation

> [!IMPORTANT]
> **Defeating the €2,000 Hardware Trap:**
> OpenMotorBridge never forces riders to duplicate expensive hardware. If you already own a premium helmet with an integrated OEM system (e.g., Schuberth C5 + SC2 or Shoei Neotec 3 + SRL3 costing 800–1200 €), you continue to use it. On the motorcycle, you equip **only the missing counterpart brand (Bridge-the-Gap)**. This cuts equipment acquisition costs by more than 50%!

#### The Two Clear User Profiles:
1. **Profile A: "Bridge-the-Gap" (Rider Already Owns a Premium OEM Helmet):**
   * *Helmet features Sena (e.g., SC2 / SRL3):* Install **only Cardo (Packtalk Edge/Neo)** into Bay 1. Bay 2 remains available for **OMM 446 (PMR446 two-way radio)** or a waterproof storage dry-box.
   * *Helmet features Cardo (e.g., Beyond GTS / Edge):* Install **only Sena (Spider X Slim)** into Bay 1.
   * *Universal Bridging:* Through the Central Box DSP, the rider speaks to both worlds; OMB bridges seamlessly between Sena and Cardo mesh groups on demand.
2. **Profile B: "Helmet-Agnostic" (Dumb Helmet / Universal Helmet):**
   * The rider uses a budget standard helmet or ECE 22.06 UCS unit with OMM 2.4.
   * Both bike bays are populated (Sena + Cardo).
   * *Benefit:* Changing helmets anytime is 100% cost-free and brand-independent.
3. **Profile C: "Autonomous OMB Lite" (Dual-Engine UCS Helmet & Standalone Intercom):**
   * The rider utilizes the autonomous **OMM UCS module (`PCBA 09` or `PCBA 10`)** directly in the helmet or jacket pocket.
   * **Dual-Engine:** The `ESP32-C6` handles pure OMM Mesh (Wi-Fi 6) or DMR radio, while the `ESP32-PICO-V3-02` simultaneously delivers Bluetooth Classic (Universal Intercom, A2DP, OMI) and BLE.
   * **Fully Autonomous (USA Rental Tours, Buggies, Bicycles):** Functions completely without a vehicle Central Box thanks to its onboard LiPo battery and PMIC.
   * **Universal Gateway:** Connects into external Cardo groups via **Cardo DMC-Bluetooth Bridge** or integrates non-mesh guest riders into OpenMotorMesh.

#### Massive Battery Savings: Standard Bluetooth on Helmet:
* Operating an active Mesh transceiver on the helmet (Sena Mesh or Cardo DMC) draws **$80\dots 130\,\text{mA}$**, depleting the 1,000 mAh helmet battery within **7 to 9 hours** (often before the tour ends!).
* When the helmet connects **strictly via low-power Bluetooth (HFP/A2DP)** to the OMB Central Box (while Mesh traffic is handled by the 12V bike-fed pod), current draw drops to **$15\dots 22\,\text{mA}$**.
* **Result:** Helmet battery runtime increases to **18 to 24+ hours** -- easily lasting an entire weekend tour without intermediate charging!

#### Mechatronic Advantage: Dedicated Pushbuttons vs. Jog Dials:
* For linear direct digital controls and micro-plungers, **flat, clearly defined discrete pushbuttons** (as on the Sena Spider X Slim, Spider RT1, 50R, or Cardo Packtalk Edge) are mechanically ideal with crisp tactile snap domes.
* Large rotary dials (jog dials as on the Sena 50S, 60S, or Spider ST1) feature angular play, soft stops, and require rotational torque -- making them poison for mechatronic actuation reliability.

---

## 2. Zero-Latency PTT Control & Digital USB Trigger (< 0.2 ms)

Classic handlebar Bluetooth remotes suffer from high latency ($80 \dots 250\,\text{ms}$) and connection dropouts. OpenMotorBridge resolves this with an ultra-low-latency **v10.0 4-Wire Bus PTT Signal Chain**:

```
               HANDLEBAR PTT SIGNAL CHAIN (GLASS-TO-GLASS < 0.54 ms)
+----------------------------------------------------------------------------------------+
| 1. HANDLEBAR SWITCH (Wired to Front Node PCBA 05):                                     |
|    * Mechanical gold-contact pushbutton on handlebar (IP67, 100% battery-free)         |
|    * Hardware Schmitt-trigger debouncing (12 µs latency)                               |
|    * GPIO level interrupt on ESP32-S31 host controller                                  |
+----------------------------------------------------------------------------------------+
|                                        v                                               |
| 2. ULTRA-LOW-LATENCY WIRELESS BRIDGE 1: FRONT NODE -> CENTRAL BOX                      |
|    * High-Speed USB 2.0 Interrupt Transfer (< 60 µs Bus Transit Time)   |
|    * 100% compliant with ETSI EN 302 065-1/3 & EU Decision 2019/785 (Zero duty cycle)  |
|    * Zero collision with 2.4 GHz Bluetooth, Wi-Fi, or Sena/Cardo Mesh (PDR: 99.99%)    |
+----------------------------------------------------------------------------------------+
|                                        v                                               |
| 3. CENTRAL BOX DISPATCHER & USB ROUTING: CENTRAL BOX -> POD 1 / POD 2                |
|    * ESP32-S31 Core 0 ISR decodes PTT event (< 35 µs) & generates opcode (< 10 µs)      |
|    * Dispatches USB_CMD_POD_CONTROL wirelessly to Bay 1 or Bay 2 (< 180 µs)       |
+----------------------------------------------------------------------------------------+
|                                        v                                               |
| 4. INTERFACE TRIGGER (PCBA 03 in Satellite Pod):                               |
|    * Host MCU on PCBA 03 switches AO3400A N-MOSFET (< 1 µs)                            |
|    * Direct OptoMOS PTT keying (< 10 µs) or digital ES8388 Codec Audio           |
|    * Total glass-to-glass latency from switch press to physical button actuation: ~0.54|
+----------------------------------------------------------------------------------------+
```

### 2.1 Digital Direct Control, Mechatronic Cold-Start & Monocoque Enclosure Concept (v10.0)

In OpenMotorBridge v10.0, the legacy dual-wall cassette sliding system has been superseded by the streamlined **monocoque pod enclosure with form-fitting cradles**. Operation and control are structured into two distinct operational phases:

* **1. Cold-Boot on Ignition ON (`KL15` Wake-Up):**
  * Commercial OEM communicators (Cardo Packtalk Edge/Pro, Sena SPIDER X Slim/50S) feature **no Bluetooth wake-up when powered off** (internal processor is unpowered).
  * To wake the headset reliably from its zero-watt dormant state upon ignition ON, the modular **dual-strut actuator system** ([`012_universal_actuator_slide_bracket.scad`](../../hardware/cad/scad/02_pod_base/parts/012_universal_actuator_slide_bracket.scad)) applies a single, calibrated $2.0$-second actuation pulse via soft Shore-A50 silicone plunger tips to the power keys.
* **2. Ride-Time Operation (100% Digital & Wear-Free):**
  * Once the communicator has booted, all operational functions (Mesh on/off, channel switching, volume, PTT, mute) are handled **100% digitally over BLE GATT and the digital audio path** via the programmable under-perch mirror pod switches.
  * During the ride, **zero mechanical plunger actuations take place** -- zero wear and tear during continuous operation.
* **100% Preservation of Factory Warranty & IP67 Rating:** The communicator rests factory-sealed in the upper chamber of the monocoque pod.
* **OptoMOS PTT Keying (`CPC1017N`):** Switches PTT to ground in $< 10\,\mu\text{s}$ with galvanic isolation for PMR446 radios or analog intercom bridges.
* **Native OMB Transceiver (OMM 2.4 GHz UCS):** Features native **USB-Power-On** and boots automatically whenever 5V power is applied, requiring no mechanical plunger pulses whatsoever.

### 2.2 Symmetrical Dual Under-Perch 5-Gesture Engine

```
+----------------------------------------------------------------------------------------+
|        SYMMETRICAL UNDER-PERCH SWITCH GESTURE MATRIX (PCBA 05C)                |
+----------------------+-----------------------+-----------------+-----------------------+
| Function / Opcode    | Active Actuators      | Pulse / Timing  | Sena Reaction         |
+----------------------+-----------------------+-----------------+-----------------------+
| **`0x01` Power Boot**| **ACT_CENTER + PLUS** | **1,000 ms**    | Cold boot from sleep  |
|                      |                       |                 | ("Hello")             |
+----------------------+-----------------------+-----------------+-----------------------+
| **`0x02` Power Off** | **ACT_CENTER + PLUS** | **200 ms**      | Clean power down      |
+----------------------+-----------------------+-----------------+-----------------------+
| **`0x03` Volume Up** | **ACT_PLUS** (solo)   | **100 ms**      | Volume step +1        |
+----------------------+-----------------------+-----------------+-----------------------+
| **`0x04` Vol Down**  | **ACT_MINUS** (solo)  | **100 ms**      | Volume step -1        |
+----------------------+-----------------------+-----------------+-----------------------+
| **`0x05` Mesh Toggle** **ACT_MESH** (solo)   | **200 ms**      | Mesh Intercom Toggle  |
+----------------------+-----------------------+-----------------+-----------------------+
| **`0x06` Group Mesh**| **ACT_MESH** (solo)   | **3,000 ms**    | Open ↔ Group Mesh     |
+----------------------+-----------------------+-----------------+-----------------------+
| **`0x07` Channel +1**| **1. ACT_MESH (2x)**  | **2x 150 ms**   | "Channel settings, #" |
| *(Autonomous Macro)* | **2. Pause 200 ms**   |                 |                       |
|                      | **3. ACT_PLUS (1x)**  | **150 ms**      | Next channel (1..6)   |
+----------------------+-----------------------+-----------------+-----------------------+
| **`0x08` Channel -1**| **1. ACT_MESH (2x)**  | **2x 150 ms**   | "Channel settings, #" |
| *(Autonomous Macro)* | **2. Pause 200 ms**   |                 |                       |
|                      | **3. ACT_MINUS (1x)** | **150 ms**      | Previous channel      |
+----------------------+-----------------------+-----------------+-----------------------+
```

---

## 3. Class-Based Hardware Profile Matrix & Device Hierarchy

All supported intercom and two-way radio pods are categorized into clearly segregated hardware classes:

```
+-----------------------------------------------------------------------------------------+
|                  CLASS-BASED HARDWARE PROFILE MATRIX (v10.0 STANDARD)                   |
+----------+-------------------------------------+-----------------------+----------------+
| Class    | Device Families                     | Radio Protocol        | DLE Score Bonus|
+----------+-------------------------------------+-----------------------+----------------+
| **K1a**  | Sena 60S, 60R, 60X, Spider X Slim,  | Sena Mesh 3.0 & Wave  | **+60 Points** |
|          | Sena MeshON (Adapter, 800 m)        | (Next-Gen Dual Mesh)  |                |
+----------+-------------------------------------+-----------------------+----------------+
| **K1b**  | Sena 50S, 50R, 50C, Spider ST1/RT1, | Sena Mesh 2.0         | **+40 Points** |
|          | Sena +Mesh Adapter, SRL-Mesh, SC2   | (Preceding Standard)  |                |
+----------+-------------------------------------+-----------------------+----------------+
| **K1c**  | Sena 30K, +Mesh 1.0 (Legacy / EOL)  | Sena Mesh 1.0         | **+20 Points** |
+----------+-------------------------------------+-----------------------+----------------+
| **K1d**  | Cardo Packtalk Edge, Pro, Neo,      | Cardo DMC Gen2        | **+60 Points** |
|          | Cardo Packtalk Custom               | (Dynamic Mesh 2.0)    |                |
+----------+-------------------------------------+-----------------------+----------------+
| **K1e**  | Cardo Packtalk Bold, Black, Slim    | Cardo DMC Gen1 Legacy | **+30 Points** |
+----------+-------------------------------------+-----------------------+----------------+
| **K2**   | Sena Apex, Apex Plus (BT 6.0),      | Bluetooth Intercom    | **+30 Points** |
|          | Sena Vertex, 10R, 20S EVO, 5R,      | (Point-to-Point &     |                |
|          | Cardo Freecom 4x/2x, Spirit HD      | Daisy-Chain Multi-Hop)|                |
+----------+-------------------------------------+-----------------------+----------------+
| **K3a**  | Midland G7 Pro to G18 Pro, XT Series| PMR446 Analog (FM)    | **+15 Points** |
+----------+-------------------------------------+-----------------------+----------------+
| **K3b**  | OMM 446 (PCBA 10), Midland D-10,    | Digital DMR Tier I    | **+45 Points** |
|          | NiceRF DMR818S Transceiver          | & PMR446 Dual-Mode    |                |
+----------+-------------------------------------+-----------------------+----------------+
| **K4**   | OMM 2.4 GHz Universal (PCBA 09 UCS) | OMM TDMA / IPv6 Mesh  | **+55 Points** |
+----------+-------------------------------------+-----------------------+----------------+
| **K0**   | Disabled / Empty Pod Slot     | None (eFuse OFF)      | **0 Points**   |
+----------+-------------------------------------+-----------------------+----------------+
```

### 3.1 Detailed Device Classification & Filesystem Profiles (`/data/profiles/`)

#### Class 1a: Sena Mesh 3.0 & Wave (`sena_60_series.json`, `sena_spider_x.json`, `sena_meshon.json`, `schuberth_sc2.json`):
* **Sena 60 Series (60S, 60R, 60X):** Next-Gen flagships featuring Mesh 3.0 and Wave cellular fallback. While the 60S relies on a bulky jog dial, the **Sena 60X** is designed as a modular, flat pushbutton system.
* **Sena SPIDER X Slim (`sena_spider_x.json` - Top Reference Recommendation):**
  * *100% Battery-Free from Factory:* Powered directly via 2-wire battery leads at $3.85\,\text{V}$ regulated DC from PCBA 03. Zero fire hazard, zero LiPo swelling in hot pods, zero battery degradation.
  * *Full Mesh 3.0 & Wave Parity:* Full $2.0\,\text{km}$ range in an ultra-compact package ($74.5 \times 31 \times 16\,\text{mm}$, $23.2\,\text{g}$).
  * *Mechatronic Advantage:* Flat, clearly defined discrete buttons (Center, Plus, Minus, Mesh) -- ideal for linear plungers. DLE Score: **+60 pts.**
* **Schuberth SC2 (with Firmware Mesh 3.0):**
  * *Autonomous Bike Gateway Upcycling (0 €):* Sena OEM hardware inside Schuberth helmets. Upgradable via *SCHUBERTH Bluetooth Device Manager* to full **Sena Mesh 3.0** (with fallback to Mesh 2.0).
  * Ideal for bike pod installation: separate wireless BLE remote control (zero wires to handlebar), external micro-coaxial antenna leads (connectable to high-gain bike antenna), and fits directly into Base Sled Bay 1 with Battery-Eliminator mod. DLE Score: **+60 pts.**
* **Sena MeshON (`sena_meshon.json`):**
  * Ultra-lightweight ($22.5\,\text{g}$) Mesh 3.0 adapter (with Mesh 2.0 fallback).
  * *Limitation:* Range is approx. $800\,\text{m}$ (half that of full units) and contains an internal battery. DLE Score: **+45 pts.**

#### Class 1b: Sena Mesh 2.0 (`sena_50_series.json`, `sena_spider.json`):
* *Sena 50S, 50R, 50C, SRL-Mesh:* Standard Mesh 2.0 (24–32 nodes). Compatibility with Mesh 3.0 requires switching to legacy mode.
* *Sena Spider ST1 vs. Spider RT1:*
  * *Spider ST1:* Utilizes a large rotary jog dial (mechatronic hazard).
  * *Spider RT1:* Utilizes 3 ergonomic pushbuttons (far more reliable for linear actuation). DLE Score: **+40 pts.**

#### Class 1d: Cardo Dynamic Mesh Communications Gen2 (`cardo_packtalk_edge.json`):
* *Cardo Packtalk Edge / Pro:* DMC Gen2 reference unit with magnetic Air-Mount, continuous USB-C fast charging ("Charge while Riding"), and 4-actuator control. DLE Score: **+60 pts.**
* *Cardo Packtalk Neo:* Same DMC Gen2 chip, but fixed clamp cradle and lacks continuous ride charging support.

#### Class 2: Bluetooth Intercoms & Bluetooth 6.0 (`sena_apex.json`, `cardo_freecom_live.json`):
* **Sena Apex & Apex Plus (`sena_apex.json`):**
  * **Clarification:** The Sena Apex is **NOT a mesh system**, but a modern **Bluetooth 6.0 Intercom** (2-way for Apex, 4-way for Apex Plus).
  * Leverages BT 6.0 Core for long range and HD voice. Configuration via Sena App uses BLE GATT.

#### Class 3: PMR446 Two-Way Radio & Digital DMR Tier I (`pmr446_gateway.json` / `omm_446.json`):
* **Class 3a (Analog FM):** 16 channels (446.0–446.2 MHz, CTCSS/DCS) for 100% interoperability with handheld units (Midland G7 Pro, G9 Pro, G11, G13, G15, G18).
* **Class 3b (Digital DMR Tier I & OMM 446 `PCBA 10`):**
  * **OMM 446 ECE 22.06 UCS Module:** Digital DMR Tier I/II + Analog FM transceiver based on NiceRF DMR818S (0.5 W / 2 W).
  * 100% compatible with digital units like the **Midland D-10** (crystal clear, crackle-free digital voice up to range limits).
  * Form-fit integrated 446-MHz helical antenna.

#### Class 4: OpenMotorMesh 2.4 GHz Universal Module (UCS) (`omm_2_4ghz.json`):
* Open-source TDMA / IPv6 multicast mesh module based on the **ESP32-C6 (`PCBA 09`)**.
* Native Bluetooth 5.3 LE Audio (LC3 Codec) with $< 30\,\text{ms}$ latency. DLE Score: **+55 pts.**

---

### 3.2 Practical Guide: Universal OEM Intercom Upcycling for Helmet Switchers (Schuberth SC2, Shoei SRL Series, HJC Smart 50B)

> [!TIP]
> **Sustainable Gateway Recycling for Helmet Switchers:**
> Motorcycle helmets reach their safety-mandated expiration after 5 to 7 years (material fatigue of the interior EPS impact liner per ECE 22.05/22.06) and must be retired. Riders switching from **Schuberth** (C5/E2/S3 with SC2), **Shoei** (Neotec 2/3 or GT-Air 2/3 with SRL2/SRL-Mesh/SRL3), or **HJC** (RPHA 71/91 with Smart HJC 50B) to a new helmet or another brand face a notorious dilemma:  
> Their expensive existing communication units (€300–€450 MSRP) are **mechanically molded to fit a specific helmet shell** and will not mount onto any other helmet. On the second-hand market, degraded batteries mean they fetch very little.
> 
> **The OpenMotorBridge Solution:** Internally, virtually all of these premium integrated systems are based on high-grade **Sena OEM hardware** (Sena 50 / Spider architecture with native Mesh 2.0 and official Mesh 3.0 firmware support). As long as you can access the wiring leads, these retired systems can be upcycled with minimal effort into **100% maintenance-free, autonomous Mesh gateways for €0 new investment** in Bay 1 of the OMB satellite pod!

#### The 4 Universal Upcycling Pillars ("Universal Gateway Blueprint"):

```
+-----------------------------------------------------------------------------------------+
|             UNIVERSAL OEM INTERCOM "BATTERY ELIMINATOR" CONTINUOUS POWER CIRCUIT        |
+-----------------------------------------------------------------------------------------+
|                                                                                         |
|  [ OMB Pod 5V Rail: PCBA 03 ]                                                           |
|        |                                                                                |
|        +---> VCC_5V (Pin 2)  -------> [ Miniature Step-Down DC-DC / LDO ]               |
|        |                                 (e.g., MP2315 or TPS62840)                     |
|        |                                          |                                     |
|        |                                          v +3.75 V DC Constant                 |
|        |                                          |                                     |
|        |                              +-----------+-----------+                         |
|        |                              |                       |                         |
|        |                              v                       v                         |
|        |                          [ BAT+ ]                 [ NTC ]                      |
|        |                              |                       |                         |
|        |                              | OEM Main PCB          +--- [ 10 kOhm NTC ]      |
|        |                              | (Battery desoldered)  |    (Simulates 22 °C)    |
|        |                              v                       v                         |
|        +---> PGND (Pin 1)  ---------> [ BAT- / GND ] <--------+                         |
|                                                                                         |
|  => Unit continuously sees a healthy 3.7V cell; USB-C remains disconnected (no shutdown)|
+-----------------------------------------------------------------------------------------+
```

1. **Pillar 1: The "Battery Eliminator" (Continuous Power without Shutdown or Fire Hazard):**
   * *The Charging Lockout:* Nearly all Sena OEM systems (SC2, SRL, Smart HJC) shut down immediately when 5V is applied to the charging port (*Shutdown on Charge*), designed as an anti-overheating measure inside helmets.
   * *The Thermal Hazard:* An aging LiPo pouch cell sealed inside an enclosed motorcycle pod on a hot summer tour ($> 60^\circ\text{C}$) poses a safety risk (swelling, thermal degradation).
   * *The Solution:* Desolder the battery tabs, remove the pouch cell, and discard it safely. Solder a regulated $3.75\dots 3.85\,\text{V}$ DC supply (stepped down from PCBA 03 5V via a miniature buck converter like MP2315) directly to the `BAT+` and `BAT-` pads.
   * *The $10\,\text{k}\Omega$ NTC Dummy Resistor (Crucial):* The integrated Sena power management IC interrogates the battery thermistor at boot. If absent, the MCU halts boot on a "cold sensor fault". Solder a standard **$10\,\text{k}\Omega$ resistor between the NTC pad and `GND`**. The firmware reads a constant, ideal 22°C ambient temperature and boots cleanly every time.

2. **Pillar 2: Hum-Free Audio Interfacing (`J_AUDIO_PWR` on `PCBA 03`):**
   * Speaker (L/R) and microphone lines emerge as standard copper conductors on all OEM systems.
   * These route directly to the 8-pin JST-SH connector on `PCBA 03`.
   * **Kelvin Ground Isolation:** Because audio grounds (`AGND_SPK` Pin 3 and `AGND_MIC` Pin 6) are completely isolated from high-current power ground (`PGND` Pin 1), voice channels remain 100% free of alternator whine and TDMA radio packet hum.

3. **Pillar 3: External Coaxial Vehicle Antenna (Substantial Range Gain):**
   * Helmet-integrated systems route their 2.4 GHz RF feed via micro-coaxial leads (U.FL / Hirose IPEX or soldered pigtails) to internal helmet shell antennas.
   * Inside the OMB base sled, this cable adapts via an RG-178 pigtail directly to the front SMA bulkhead port (`has_sma_port = true`).
   * An external 2.4 GHz omnidirectional bike antenna on the motorcycle luggage rack connects here.
   * **Advantage:** RF signals radiate freely in $360^\circ$ without attenuation from helmet EPS foam, face shields, or rider and passenger bodies. Real-world group range significantly exceeds helmet-mounted performance!

4. **Pillar 4: Wireless BLE Remote vs. Mechatronic Control:**
   * **Schuberth SC2:** Includes a standalone **Bluetooth Low Energy (BLE) handlebar remote** out of the box. Simply clip/Velcro it to the left handlebar cluster. **Zero control wires** are required between handlebar and pod!
   * **Shoei SRL-Mesh / SRL3 & HJC Smart 50B:**
     * *Wireless BLE Remote:* Fully compatible with official **Sena RC3 / RC4 handlebar remotes** (BLE) for wireless cockpit control.
     * *Mechatronic Guide Bridge:* Alternatively, seat the compact OEM button module into the sled and actuate buttons automatically using the 4 linear plungers on `PCBA 03`.
     * *Hardwired Switches:* Button traces can be wired in parallel to auxiliary handlebar pushbuttons.

#### Specific OEM Model Upcycling Reference:

| OEM Model | Helmet Compatibility | Sena Architecture | Mesh Support | Antenna Connection | OMB Pod Integration Notes |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Schuberth SC2** | Schuberth C5, E2, S3 | Sena 50 / Spider | **Mesh 3.0** (official FW) & Mesh 2.0 | Micro-coax pigtail | Monolithic main unit ($75 \times 40 \times 12\,\text{mm}$); BLE handlebar remote included from factory! |
| **Shoei SRL-Mesh** | Shoei Neotec 2, GT-Air 2, J-Cruise 2 | Sena 50S/50R | **Mesh 3.0** & Mesh 2.0 | U.FL / Coax plug | 3-part harness; neck main unit and button strip fit flat side-by-side in base sled. |
| **Shoei SRL3** | Shoei Neotec 3, GT-Air 3 | Sena 50 Next-Gen | **Mesh 3.0** & Mesh 2.0 | Integrated coax feed | More compact enclosure; identical 3.75V Battery-Eliminator circuit. |
| **Shoei SRL / SRL2** | Shoei Neotec 2, GT-Air 2 | Sena 20S Platform | Bluetooth 4.1 Only | Fixed wire antenna | Pure Bluetooth gateway (Class 2); ideal for pillion link or smartphone GPS audio. |
| **Smart HJC 50B** | HJC RPHA 71/91, i71, i91, F71 | Sena 50-Series | **Mesh 3.0** & Mesh 2.0 | U.FL Coax socket | Ultra-compact slot-in module; cleanly grouped factory wire leads. |
| **Smart HJC 21B / 20B**| HJC Helmets (ECE 22.06) | Sena Bluetooth | Bluetooth 5.1 Only | Fixed antenna | Low-cost secondary gateway for telephony and navigation audio. |

#### Mechanical Installation in Universal Base Sled (`00_base_sled.scad`):
* The internal cavity of the base sled ($124 \times 53 \times 28\,\text{mm}$ with $130 \times 58 \times 28\,\text{mm}$ outer dimensions) provides generous room for all aforementioned OEM mainboards (rarely exceeding $75 \times 40 \times 12\,\text{mm}$).
* The remaining $35\,\text{mm}$ of longitudinal space houses the step-down buck converter, NTC resistor, audio isolation transformers, and silicone strain reliefs.
* The unit is sealed using the solid **Dry-Box Cover ([`03_insert_blindkassette.scad`](../../hardware/cad/scad/03_pod_cartridges/parts/03_insert_blindkassette.scad))** with 4x M2 countersunk screws—100% waterproof and clean (or an optional 3D printed cover with button apertures).

---

### 3.3 JSON Profile Schema Specification
Each hardware profile is stored as an independent JSON file in the ESP32-S31 internal LittleFS flash filesystem (`/data/profiles/*.json`), defining audio gain levels, ducking curves, mechatronic pulse mappings, and BLE remote control parameters:

```json
{
  "id": "sena_spider_x",
  "name": "Sena Spider X Slim (Smart Pod 4-Actuator)",
  "vendor": "Sena Technologies",
  "hardware_tier": 1,
  "vcc_enabled": true,
  "direct_dc_supported": true,
  "direct_dc_voltage_v": 3.85,
  "soft_start_ms": 80,
  "input_gain_db": 1.5,
  "output_gain_db": 0.0,
  "noise_gate_threshold_db": -44,
  "control_mode": "smart_pod_mechatronic",
  "smart_pod": {
    "controller_type": "ESP32C6_RISCV",
    "onewire_emulation": true,
    "protocol": "usb_cdc_or_uart",
    "num_actuators": 4,
    "command_table": {
      "0x01": { "name": "POWER_BOOT", "actuators": [1, 3], "duration_ms": 1000 },
      "0x02": { "name": "POWER_OFF", "actuators": [1, 3], "duration_ms": 200 },
      "0x03": { "name": "VOL_PLUS", "actuators": [1], "duration_ms": 100 },
      "0x04": { "name": "VOL_MINUS", "actuators": [2], "duration_ms": 100 },
      "0x05": { "name": "MESH_TOGGLE", "actuators": [4], "duration_ms": 200 },
      "0x06": { "name": "GROUP_MESH_TOGGLE", "actuators": [4], "duration_ms": 3000 }
    }
  },
  "ble_control": {
    "supported": true,
    "flavor": "sena_rc_gatt",
    "service_uuid": "0xFFE0",
    "device_name_prefix": "SPIDER-X",
    "capabilities": {
      "power_boot": false,
      "power_off": true,
      "mesh_toggle": true,
      "group_toggle": true,
      "volume_control": true,
      "channel_select": true,
      "mic_mute": true,
      "telemetry": true,
      "le_audio_lc3": false
    },
    "command_mapping": {
      "0x03": { "name": "VOL_PLUS", "ble_cmd": "0xAA550301" },
      "0x04": { "name": "VOL_MINUS", "ble_cmd": "0xAA550302" },
      "0x05": { "name": "MESH_TOGGLE", "ble_cmd": "0xAA550501" },
      "0x06": { "name": "GROUP_MESH_TOGGLE", "ble_cmd": "0xAA550601" }
    },
    "fallback_to_mechatronics_on_disconnect": true
  },
  "mesh_capabilities": {
    "protocol": "Sena_Mesh_3.0_Wave",
    "generation": 3,
    "max_nodes": 32,
    "open_mesh": true,
    "preconfig_channels": 6,
    "dle_bonus_score": 60
  }
}
```

#### The 5 BLE Flavors (`flavor`) in the Profile Schema:
1. **`omm_native` (`0x00MB`):**  
   Native OpenMotorMesh BLE 5.3 GATT Server (for `omm_ucs.json` / `PCBA 09` and Gateway Pods). Provides discrete 16-bit characteristics (`0x0001` PTT, `0x0002` Mesh Mode, `0x0003` Channel, `0x0004` Volume, `0x0005` Telemetry, `0x0006` LE Audio LC3 Configuration). Full bi-directional stereo with $< 25\,\text{ms}$ latency.
2. **`sena_rc_gatt` (`0xFFE0`):**  
   Sena Remote Control GATT protocol (compatible with Sena RC3, RC4, Handlebar Remote). Commands Mesh On/Off, Group Mesh, Volume, and Channel changes without physical actuator movements.
3. **`cardo_ble_v2` (`0xFE59`):**  
   Cardo Connect / Packtalk Edge/Pro Remote BLE API. Supports DMC Mute/Unmute, volume increments, and group reconnects.
4. **`hid_consumer_control` (`0x0C`):**  
   Standard Bluetooth Human Interface Device Consumer Control for legacy headsets and Midland BTR1 (Volume, Play/Pause).
5. **`none`:**  
   No BLE interface available (pure analog radios like Midland G9 Pro PMR446, `omm_pmr446.json`, or disabled pods). All commands are dispatched directly via hardware PTT lines or direct digital & OptoMOS interfaces.

> [!NOTE]
> **Architectural Rule:** In the `ble_control` object, `power_boot` is by principle **always `false`**, because unpowered intercom devices in cold-off state cannot receive Bluetooth packets. Powering on is handled exclusively via the initial physical mechatronic plunger pulse (`0x01`). Once booted, runtime operation is 100% wear-free digital BLE. If the BLE link drops or desynchronizes, `fallback_to_mechatronics_on_disconnect` immediately engages.

---

## 4. v10.0 4-Wire Bus Pod Recognition, Staggered Power Sequencing & Plug-and-Play

Every pod carrier board (`PCBA 03`) connects via the shielded 4-wire Automotive Bus, broadcasting its unique 64-bit chip UID and hardware descriptor natively over High-Speed USB 2.0 (CDC-ACM / HID):

```
+-------------------------------------------------------------+
|        4-WIRE USB-PD PLUG-AND-PLAY & SEQUENCING FLOW        |
+-------------------------------------------------------------+
| 1. STAGGERED POWER-UP (Sequencer via eFuse):                |
|    * T=0ms: Central Box & Front Node boot on KL15 ignition  |
|    * T=200ms: Bay 1 eFuse closes (+5V rail active)          |
|    * T=350ms: Bay 2 eFuse closes (+5V rail active)          |
|    * Avoids battery voltage drops during starter cranking   |
+-------------------------------------------------------------+
|                                v                            |
| 2. HIGH-SPEED USB 2.0 ENUMERATION & DESCRIPTOR HANDSHAKE:            |
|    * Pod boots; transmits USB_DESC_POD_ANNOUNCE  |
|    * Payload: 64-bit UID, hardware class, battery status    |
|    * Central Box loads /data/profiles/<profile_id>.json     |
+-------------------------------------------------------------+
```

### 4.1 Control Hierarchy: Digital BLE Primary Path vs. Mechatronic Fallback

To maximize component lifespan and eliminate mechanical wear, OpenMotorBridge enforces a strict two-tier control hierarchy:

1. **Digital BLE GATT Primary Path (Zero-Wear):**
   * Once the intercom device is powered on and connected via Bluetooth Low Energy, all **runtime commands** (Mesh activation, group toggles, volume +/-, channel selection, mic mute) are dispatched **strictly digitally via BLE GATT**.
   * Latency: **$< 5\,\text{ms}$** (compared to $100\dots 300\,\text{ms}$ mechanical actuator travel).
   * For `PCBA 09` (OMM 2.4 GHz), the native service `0x00MB` manages all parameters directly. For Sena and Cardo, the pod BLE client commands the corresponding vendor GATT characteristics.

2. **Physical Mechatronics (Plungers / MOSFETs) for Cold-Boot & Fallback Only:**
   * **Power ON (Cold-Boot):** Essential because when an intercom is powered off, its Bluetooth radio is completely unpowered. Only a physical mechatronic press (e.g., Center + Plus for $1.0\,\text{s}$ on Sena Spider X Slim) can boot the unit.
   * **Power OFF (Shutdown):** Reliable mechatronic power-down upon vehicle ignition cut (KL15).
   * **Failsafe Fallback:** If the BLE link drops or a vendor changes their proprietary BLE handshake via firmware update, the pod firmware immediately falls back to the physical 4x AO3400A MOSFET actuator gates.

---

## 5. Pod Interface Pinout (`J_AUDIO_PWR` / 8-Pin JST-SH 1.0mm)

### 5.1 Detailed Pinout of Pod Header (`J_AUDIO_PWR`) with Kelvin Grounding

To physically eliminate **common-impedance ground coupling (charging ripple & Mesh TDMA transmit buzzing)**, the `J_AUDIO_PWR` header on `PCBA 03` is designed as an **8-pin JST-SH connector** with complete Kelvin ground isolation:

| Pin | Signal | Class 1a/1b (Sena SPIDER X Slim) | Class 1d (Cardo Packtalk Edge) | Class 3a (Midland PMR446) | Class 4 (OMM 2.4/446 UCS) |
| :---: | :--- | :--- | :--- | :--- | :--- |
| **1** | `PGND` | 2-Pin DC Return (Power Ground) | USB-C Charge Ground (Return) | DC Battery Dummy GND | USB-C Power Return |
| **2** | `VCC_HEADSET` | +3.85V Regulated Direct-DC | +5V VBUS Fast Charging | +5V VBUS Battery Dummy | +5V VBUS Power-Path |
| **3** | `AGND_SPK` | 3.5mm Spk Sleeve (Audio GND, $I=0$) | 3.5mm Spk Sleeve (Audio GND, $I=0$) | 3.5mm Spk Sleeve (Audio GND, $I=0$) | Clean Audio GND (DAC/ADC, $I=0$)|
| **4** | `AUDIO_L_IN` | 3.5mm Jack Tip (Spk In L $\leftarrow$) | 3.5mm Jack Tip (Spk In L $\leftarrow$) | 3.5mm Jack Mono Tip ($\leftarrow$) | I2S / Line-In Left ($\leftarrow$) |
| **5** | `AUDIO_R_IN` | 3.5mm Jack Ring (Spk In R $\leftarrow$)| 3.5mm Jack Ring (Spk In R $\leftarrow$)| 3.5mm Jack Bridged ($\leftarrow$) | I2S / Line-In Right ($\leftarrow$) |
| **6** | `AGND_MIC` | 2.5mm Mic Sleeve (Audio GND, $I=0$) | Cardo 2-Pin Mic- (Audio GND, $I=0$) | 2.5mm Mic Sleeve (Audio GND, $I=0$) | Mic Ground ($I=0$) |
| **7** | `MIC_OUT` | 2.5mm Mic Tip (Voice Out $\rightarrow$) | Cardo 2-Pin Mic+ (Voice Out $\rightarrow$) | 2.5mm Mic Tip (Voice Out $\rightarrow$) | Mic Signal (Voice Out $\rightarrow$)|
| **8** | `PTT_IO` | N/C (Mechatronics active) | N/C (Mechatronics active) | PTT Keying to GND (MOSFET `Q4`) | Digital PTT / Config IO |

> [!IMPORTANT]
> **Complete Ground-Hum Elimination via Kelvin Grounding:**
> Dedicated audio ground pins 3 (`AGND_SPK`) and 6 (`AGND_MIC`) carry **zero DC supply or charging current** ($I = 0\,\text{A} \implies \Delta V = 0\,\text{mV}$). The heavy $300\dots 600\,\text{mA}$ charging and Mesh RF transmit current returns exclusively over Pin 1 (`PGND`) directly to the carrier PCB power filter. This keeps the microvolt-level microphone line ($5\dots 15\,\text{mV}$) 100% immune to TDMA buzz and charger whine!

---

## 6. Safety Fallback: `disabled.json` & Zero-Trust Quarantine

When a pod bay is empty, contains a blank dummy pod (Dry-Box), or is shut down via the WebApp, the `ESP32-S31` immediately loads the `disabled.json` profile:

```json
{
  "id": "disabled",
  "name": "Disabled / Unoccupied Slot",
  "vendor": "OpenMotorBridge System",
  "hardware_tier": 0,
  "vcc_enabled": false,
  "soft_start_ms": 0,
  "input_gain_db": -96.0,
  "output_gain_db": -96.0,
  "ducking_attenuation_db": 0.0,
  "ducking_attack_ms": 0,
  "ducking_release_ms": 0,
  "noise_gate_threshold_db": -96,
  "control_mode": "disabled",
  "opto_trigger_duration_ms": 0,
  "opto_trigger_hold_ms": 0,
  "mesh_capabilities": {
    "protocol": "None",
    "max_group_nodes": 0,
    "dle_bonus_score": 0
  },
  "audio_routing": {
    "intercom_bridge": false,
    "rider_headset": false,
    "pillion_headset": false,
    "boombox_lineout": false
  }
}
```

### 6.1 Protective Effects of the `disabled.json` Profile
1. **Hard Power Isolation (`vcc_enabled: false`):** The electronic fuse (`U12` `TPS4H160-Q1` eFuse) on `PCBA 01` disconnects the bay immediately → $0.0\,\text{mA}$ parasitic current draw.
2. **Hermetic Audio Mute:** Input and output gains of the pod's `ES8388` codec (`PCBA 03` `U3`) are set to $-96.0\,\text{dB}$ to eliminate any noise floor or crosstalk.
3. **Actuator Lockout:** All `AO3400A` MOSFETs on `PCBA 03` remain de-energized so no unintended button pulse can occur.
4. **Capability Cleanup:** The slot's capability-score contribution to the routing graph immediately drops to `0` points.

### 6.2 Zero-Trust Hardware Quarantine (Fail-Safe Protection)
As long as a newly connected pod hardware (64-bit Pod Hardware UID) has not been assigned to a verified profile, the bay is **strictly treated like an empty or faulted slot**:
* **5V / 12V Power-Gate OFF (`0.0 mA`):** The eFuse to the OEM device stays disabled.
* **Audio DSP Mute (`-96 dB`):** Both audio paths remain muted to prevent pops, hiss, or ground-loop hum.
* **Actuators Locked:** Zero uncontrolled button pulses to the OEM headset.
* **Routing Bonus = `0`:** No impact on group mesh election.
* **Explicit Confirmation Required:** Only once the user confirms the profile in the WebApp (or the UID already exists in LittleFS flash mapping) does the controller execute a controlled soft-start sequence (`50 ms` inrush limiting) and unmute the audio paths.

---

## 7. WebApp Workflow: Automatic Pod Detection & Profile Assignment

```
+-------------------------------------------------------------+
| 🧩 NEW POD DETECTED!                                        |
+-------------------------------------------------------------+
| Detected Bay:          Pod 1 (Left Bay)                     |
| Pod Hardware UID:      02:A2:3B:4C:5D:6E:7F:8A              |
+-------------------------------------------------------------+
| No profile has been assigned to this pod hardware yet.      |
| Which intercom or radio module is installed?                |
|                                                             |
| Hardware Profile: [ 🔵 Sena 50S / 50R / SRL3 (K1)      v ]  |
+-------------------------------------------------------------+
| [ Assign Later ]            [ Assign & Save Profile ]       |
|                                                             |
| *For pure BT adapters (e.g. Sena Mesh+):                    |
| [ 🔍 Pair Bluetooth Device ]                                |
+-------------------------------------------------------------+
```

1. **Automatic USB Handshake:** Upon staggered power sequencing, the pod announces its 64-bit hardware UID via `USB_DESC_POD_ANNOUNCE`. The Central Box forwards the UID via BLE to the WebApp.
2. **Assignment Dialog:** The WebApp compares the UID against `/profiles/mapping.json` / browser `localStorage` and opens `#uuid-detect-modal` automatically for new hardware.
3. **Profile Selection & Persistence:** The rider picks the installed model; the mapping `{"<UID>": "<profile_id>"}` is persisted in `ESP32-S31` LittleFS and the browser.
4. **Instant Recognition:** Future boots automatically configure this pod in whichever bay it is docked.

### 7.1 Dynamic Profile Updates & JSON Merge Pipeline
When an intercom vendor updates firmware (e.g., Sena Mesh 2.0 → 3.0 or Cardo DMC Gen 2), OpenMotorBridge updates profiles cleanly via a **JSON Merge Pipeline**:

```
+-------------------------------------------------------------+
|                   JSON PROFILE MERGE PIPELINE               |
+------------------------------+------------------------------+
| 1. Base Vendor Profile       | 2. Personal User Offsets     |
|    (e.g. sena_apex_v3.json)  |    (Ducking & Audio Gains)   |
+------------------------------+------------------------------+
|                             v                               |
| 3. Merged Live Profile in LittleFS Flash                    |
|    (Updated Mechatronic Timings + Personal Audio Gains)     |
+-------------------------------------------------------------+
```

* **Phase 1 (Base Parameters):** New actuator pulse widths (e.g. `ptt_pulse_ms: 180`), channel patterns, and capability scores load from the updated vendor JSON.
* **Phase 2 (User-Settings Preservation):** Personal rider trims (e.g. $+2.0\,\text{dB}$ mic gain, $-12\,\text{dB}$ navi ducking) are preserved and layered on top.
* **Phase 3 (Hot-Reload):** The Central Box applies the merged profile live without rebooting to the DSP, pod codecs (`PCBA 03` `ES8388`), and mechatronics engine.

### 7.2 Hardware Upgrade & OEM Adapter Swap (Keeping the Existing Pod PCB)
When upgrading the headset inside an existing pod (e.g. Sena 20S → Sena 60S Mesh 3.0 Wave):
1. The 64-bit pod controller UID stays unchanged.
2. In the WebApp **"🧩 Pods & DLE"** tab, select the newly installed model from the slot dropdown.
3. `/profiles/mapping.json` updates synchronously in browser and LittleFS; the next boot loads the new timings and capability score (`+60 pts`).
4. **Ground-Truth Re-Sync (`🔄 Sync`):** Verifies at any time which profile is bound in flash to the physically connected pod UID.

---

## 8. Recommended Pod Configuration Scenarios

```
+-----------------------------------------------------------------------------+
|                   RECOMMENDED POD CONFIGURATION SCENARIOS                   |
+-----------------------+-------------------------+---------------------------+
| Setup Category        | Pod 1 (Left Frame)      | Pod 2 (Right Frame)       |
+-----------------------+-------------------------+---------------------------+
| ⭐ **OMB Reference**   | **Sena SPIDER X Slim**  | **Cardo Packtalk Edge**   |
|   (Price-Performance  | (Mesh 3.0 Direct-DC,K1a)| (DMC Gen2 Air-Mount, K1d) |
|    Leader & Standard) | (DLE +60 pts, ~210 €)   | (DLE +60 pts, ~260 €)     |
+-----------------------+-------------------------+---------------------------+
| 🌐 **Universal Mesh** | **Sena SPIDER X Slim**  | **OMM 446 UCS (PCBA 10)** |
|   (Dual-World Bridge) | (Mesh 3.0 Wave, K1a)    | (DMR Tier I + PMR, K3b)   |
+-----------------------+-------------------------+---------------------------+
| 🛡️ **Autonomous Open**| **OMM 2.4 GHz (PCBA 09)**| **OMM 446 UCS (PCBA 10)** |
|   (100% Open Source)  | (Open TDMA Mesh, K4)    | (DMR Tier I + PMR, K3b)   |
+-----------------------+-------------------------+---------------------------+
| 💰 **Budget Entry**   | **Sena SPIDER X Slim**  | **IP67 Blank Dry-Box**    |
|   (Lean & Reliable)   | (Direct-DC, K1a)        | (Storage Bay, Slot OFF)   |
+-----------------------+-------------------------+---------------------------+
```

### 8.1 Why the Sena SPIDER X Slim is Our Official Reference Recommendation for Pod 1
1. **Full Mesh 3.0 & Wave Parity:** Delivers identical mesh performance to the €500 flagship Sena 60S (+60 capability points).
2. **Lean Transceiver Form Factor:** Zero useless helmet bloat (no jog dials, no helmet spotlights, no integrated bulky wire looms).
3. **Direct-DC & Factory 3-Port Cable Whip:** Powered directly via 2-wire battery leads from `PCBA 03` ($3.85\,\text{V}$) without an internal LiPo battery. Connects directly to `J_AUDIO_PWR` over the 8-pin Kelvin harness — zero pogo pins, zero warranty loss!
4. **Dedicated Tactile Pushbuttons:** Crisp snap domes provide 100% reliable mechatronic actuation compared to rotary dials.

---

## 9. Proximity & Standstill Privacy Mute (Local Conversation Mode at Stops)

### Problem in Group Meshes
When two riders in a group pull up side-by-side at a traffic light, toll booth, or roadside stop and flip up their visors to talk face-to-face:
1. **Acoustic Echoes & Feedback Loops:** Rider A's microphone picks up Rider B's voice with $15\dots 30\,\text{ms}$ delay, creating distracting slapback echo inside both helmets.
2. **Channel Clutter for the Rest of the Group:** The other 6–10 riders 500 m ahead or behind are forced to overhear private roadside logistics.

### Intelligent Near-Field Muting
OpenMotorBridge resolves this with automatic **Proximity Mute Logic**:

```
+----------------------------------------------------------------------------------------+
|                  PROXIMITY & STANDSTILL PRIVACY MUTE LOGIC                             |
+----------------------------------------------------------------------------------------+

  [1. REAL-TIME SENSOR EVALUATION]
  +-- Condition 1: Vehicle is stationary (CAN speed v = 0.0 km/h)
  +-- Condition 2: Peer motorcycle in immediate proximity (< 3.0 m)
                   Detected via OMM 2.4 GHz RSSI (> -45 dBm)

  [2. AUTOMATIC ACOUSTIC TRANSITION]
  +-- OpenMotorBridge MUTES microphone uplink into the long-range group mesh
  +-- Subtle dual-tone confirmation chime in helmet ("Local Mode active")
  +-- Riders converse naturally face-to-face through open visors!

  [3. AUTOMATIC MESH REACTIVATION]
  +-- Option A: Motorcycle rolls away (v > 8.0 km/h)
  +-- Option B: Rider briefly taps handlebar PTT (< 400 ms) -> Mesh re-opens immediately!
```
