# 04b - OpenMotorMesh (OMM) Universal Tri-Band Intercom Module & Pod Cartridges (`PCBA 09/10`): 2.4 GHz HD-Mesh, BT-Mesh/Bridge & 446 MHz PMR/DMR Tier I

This document serves as the binding architectural specification for the unified, open-source **OpenMotorMesh (OMM) Universal Tri-Band Intercom & Radio Module (`PCBA 09 / PCBA 10`)**. Because every component of the 2.4 GHz mesh module (`PCBA 09`) sits at the exact same X/Y coordinate as on the 446 MHz board (`PCBA 10`), the **Universal PCB (`PCBA 09/10`)** permanently integrates **all three independent radio engines on a single $60.0 \times 30.0 \times 1.0\,\text{mm}$ 4-layer board**:

1. **Engine 1 – OMM 2.4 GHz HD-Mesh (`U1`, `ESP32-C6-MINI-1U`):** High-Definition ad-hoc mesh over 2.4 GHz Wi-Fi 6 / 802.15.4 TDMA with 6LoWPAN/IPv6 multicast and Opus audio for up to 32 riders (via the internal FPC antenna on the `U1` U.FL port).
2. **Engine 2 – Bluetooth Classic BR/EDR & BLE Co-Processor (`U6`, `ESP32-PICO-V3-02`):** Native dual-core co-processor for Bluetooth Classic HFP 1.7 mSBC (Universal Intercom, Cardo DMC-Bridge, Sena Mesh-Bridge), A2DP stereo audio, and BLE 5.x (via the dedicated ceramic chip antenna `ANT1`).
3. **Engine 3 – 446 MHz Analog PMR446 & Digital DMR Tier I/II (`U3`, `NiceRF DMR818S`):** Universal two-way radio transceiver ($0.5\,\text{W}$ Low / $2.0\,\text{W}$ High via binary CMD `0x17`, $3.3\text{–}5.0\,\text{V}$ directly on `SYS_PWR`) for 100% interoperability with analog handheld radios (Midland G7/G9 Pro) and digital DMR handhelds (Midland D-10) via U.FL jack `J3` to the external SMA bulkhead.

Switching between single modes (**OMM 2.4 GHz Mesh**, **BT-Mesh / Universal Bridge**, **446 MHz Analog PMR446**, **446 MHz Digital DMR Tier I**) as well as simultaneous **Multi-Radio Combo Modes** is performed **100% in software** (via helmet buttons, PWA app, or Central Box). The module uses the standardized **ECE 22.06 UCS form factor** ($68.0 \times 36.0 \times 16.0\,\text{mm}$) with an integrated **1000 mAh LiPo battery (`Type 603040 / 602840`, $3.7\,\text{Wh}$)** delivering **13–18 hours** of standalone helmet runtime, and fits both inside the **ECE 22.06 helmet slot** and form-fit docked inside **Pod 1 or Pod 2 (`PCBA 03`)**.

---

# PART A: System Overview & The Unified Universal Tri-Band Hardware (`PCBA 09/10`)

## 1. Module Concept, ECE 22.06 UCS Form Factor & Subsystem Decoupling

To prevent architectural confusion between motorcycle carrier mechatronics and the universal intercom module, OpenMotorBridge v10.0 strictly decouples **two physical functional tiers**:

```
+---------------------------------------------------------------------------------------------------+
|                   ARCHITECTURAL DECOUPLING: CARRIER BOARD VS. UNIVERSAL OMM MODULE                |
+----------------------------------------------------+----------------------------------------------+
| 1. POD INTERFACE BOARD (PCBA 03 in Saddlebag Pod)  | 2. UNIVERSAL OMM TRI-BAND MODULE (PCBA 09/10)|
+----------------------------------------------------+----------------------------------------------+
| * Remains permanently on pod enclosure floor       | * Detachable ECE 22.06 UCS module            |
| * 4-Wire Automotive USB Bus (12V/PD, USB 2.0)      | * Enclosure dimensions: 68.0 x 36.0 x 16.0 mm|
| * Dedicated Audio Signal Path & CDC/DFU Link        | * Integrated 1000 mAh LiPo battery (3.7 Wh)  |
|   (latency < 0.2 ms, jitter-free)                  | * BAT1 on B.Cu directly under USB-C port (J1)|
| * Everest Semi ES8388 24-Bit / 48 kHz Audio Codec  | * 4x tactile IP67 pushbuttons on top face    |
| * Zero mechatronic wear (no solenoids!)            | * Waterproof front USB-C interface port      |
| * Internal 30W/60W USB-PD fast-charge port         | * 3 Radio Engines: OMM 2.4G + BT + 446 MHz   |
| * 8-Pin Kelvin Audio & Power Interface (J_AUDIO)   | * 100% Software Mode Switching & Combo Modes |
| * Zero 2.4-GHz/446-MHz RF on carrier board!        | * Hardware-Codec Audio (ES8388) & USB DFU     |
+----------------------------------------------------+----------------------------------------------+
```

### 1.1 Comparison of Assembly Variants & 100% Software-Defined Radio Modes

Because `PCBA 09` and `PCBA 10` share the exact same 4-layer PCB layout, **`PCBA 10` (`Universal OMM Tri-Band UCS`) is the universal single-board platform** uniting all radio standards in hardware (`PCBA 09` represents the same board with optional 2.4 GHz-only population where `U3`/`J3` are DNP):

| Specification | Universal Tri-Band OMM UCS (`PCBA 10` Full Assembly) | Optional 2.4G-Only Assembly (`PCBA 09` DNP `U3`/`J3`) |
| :--- | :--- | :--- |
| **Architecture** | **Tri-Band / Triple-Engine ("OMB Universal")** | **Dual-Engine ("OMB Lite 2.4G")** |
| **Engine 1 (2.4 GHz Mesh)** | **Espressif ESP32-C6-MINI-1U (`U1`)**: Wi-Fi 6 / 802.15.4 TDMA Mesh | **Espressif ESP32-C6-MINI-1U (`U1`)**: Wi-Fi 6 / 802.15.4 TDMA Mesh |
| **Engine 2 (BT Classic & BLE)** | **ESP32-PICO-V3-02 (`U6`, `F.Cu`)**: BT Classic BR/EDR (HFP 1.7, A2DP, Bridge) + BLE | **ESP32-PICO-V3-02 (`U6`, `F.Cu`)**: BT Classic BR/EDR (HFP 1.7, A2DP, Bridge) + BLE |
| **Engine 3 (446 MHz UHF)** | **NiceRF DMR818S (`U3`)**: Analog PMR446 FM + Digital DMR Tier I/II | Unpopulated (DNP `U3` / `J3`), identical bare PCB |
| **Mode Switching** | **100% Software-Defined** (OMM 2.4G, BT-Mesh/Bridge, PMR446, DMR Tier I/II & Combo Modes) | **100% Software-Defined** (OMM 2.4G, BT-Mesh/Bridge & Combo Mode) |
| **Simultaneous Combo Mode** | **Tri-Band Conference & Cross-Band Relay** (2.4G Mesh $\leftrightarrow$ BT $\leftrightarrow$ 446 MHz) | **Dual-Band Conference** (2.4G Mesh $\leftrightarrow$ BT-Bridge) |
| **RF Power Output** | $+20\,\text{dBm}$ (2.4G) + **$0.5\,\text{W}$ (Low / PMR446) / $2.0\,\text{W}$ (High, CMD `0x17`)** | $+20\,\text{dBm}$ ($100\,\text{mW}$ EIRP 2.4 GHz) |
| **Antenna System** | 1) Internal 2.4G FPC on `U1` U.FL, 2) `ANT1` Ceramic (BT), 3) `J3` U.FL $\to$ SMA (446 MHz) | 1) 2.4G on `U1` U.FL, 2) `ANT1` Ceramic (BT) |
| **Battery & Runtime** | **1000 mAh LiPo (`Type 603040 / 602840`, $40 \times 28 \times 6.0\,\text{mm}$, $3.7\,\text{Wh}$): 13–18 h** | **1000 mAh LiPo (`Type 603040 / 602840`, $40 \times 28 \times 6.0\,\text{mm}$, $3.7\,\text{Wh}$): 16–18 h** |
| **Connector Geometry (`B.Cu`)** | **`BAT1` under `J1` USB-C** (`Local X=3.45, Y=15.05`), **`J_HELMET` right** (`Local X=57.05, Y=14.70`) | **`BAT1` under `J1` USB-C** (`Local X=3.45, Y=15.05`), **`J_HELMET` right** (`Local X=57.05, Y=14.70`) |
| **Enclosure (ECE 22.06 UCS)** | **$68.0 \times 36.0 \times 16.0\,\text{mm}$** (`UCS_H_BOT = 10.5 mm`, `UCS_H_TOP = 5.5 mm`) | **$68.0 \times 36.0 \times 16.0\,\text{mm}$** (`UCS_H_BOT = 10.5 mm`, `UCS_H_TOP = 5.5 mm`) |

### 1.2 Pure Software Mode Switching & Simultaneous Multi-Radio Combo Modes

Because all three RF frontends use independent antennas and interface concurrently with the `ES8388` (`U4`) stereo audio codec and `ESP32-C6` (`U1`) host MCU, the active operating mode is selected 100% in software:

* **Single Mode 1 – OMM 2.4 GHz HD-Mesh:** Full-duplex Opus wideband mesh ($24\,\text{kHz}$, $< 18\,\text{ms}$) via `U1`, while `U3` (`DMR818S`) is held in hardware sleep via pin `CS` (`SA818_PWR_HL = LOW`, ~16–18 h runtime on 1000 mAh).
* **Single Mode 2 – BT-Mesh / Universal Intercom Bridge:** Direct pairing with Cardo DMC-Bridge, Sena Mesh-Bridge, or Universal HFP headsets via `U6` (`ESP32-PICO-V3-02`) plus smartphone A2DP/BLE.
* **Single Mode 3 – 446 MHz Analog PMR446:** 16 channels + 38 CTCSS / 83 DCS subtones via `U3` (`DMR818S`), interoperable with any analog walkie-talkie (Midland G7/G9 Pro).
* **Single Mode 4 – 446 MHz Digital DMR Tier I:** Crystal-clear noise-free digital radio (4FSK TDMA, AMBE+2, Color Code 1–16) via `U3`, interoperable with Midland D-10 & Retevis RT3S.
* **Combo Mode A (`OMM 2.4 GHz + BT-Bridge`):** Simultaneous full-duplex voice in the OMM 2.4 GHz mesh and across the Bluetooth bridge to Cardo/Sena riders.
* **Combo Mode B (`OMM 2.4 GHz + 446 MHz Cross-Band Relay`):** Keeps the 2.4 GHz full-duplex mesh active while monitoring channels 1–16 on 446 MHz (Analog PMR446 or DMR Tier I). When squelch (`SA818_SQL`) opens, the 446 MHz transmission is mixed live into the 2.4 GHz mesh; pressing PTT transmits back on 446 MHz.
* **Combo Mode C (`Full Tri-Band Gateway`):** Simultaneous conference bridge linking OMM 2.4 GHz Mesh (`U1`), Bluetooth Intercom/Phone (`U6`), and 446 MHz PMR/DMR (`U3`) via the `ES8388` digital audio matrix.

---

## 2. Mechanical Design, 1000 mAh Battery Integration & ECE 22.06 UCS Enclosure ($68 \times 36 \times 16\,\text{mm}$)

The mechanical enclosure of the Universal OMM module fulfills the international **Universal Communication Solution (UCS) specification** under **ECE 22.06**, and at **$16.0\,\text{mm}$ total height** is just as slim as a Sena 50R Slim ($16\,\text{mm}$) and $7\dots 11\,\text{mm}$ slimmer than a Cardo Packtalk Edge ($23\,\text{mm}$) or Sena 50S ($27\,\text{mm}$).

![OMM UCS Intercom Module CAD](../images/cad/omm_ucs_module_cad.png)

```
+-----------------------------------------------------------------------------------------+
|          UCS ENCLOSURE ENVELOPE (68 x 36 x 16 mm) & BOTTOM CONNECTOR LAYOUT (B.Cu)      |
+-----------------------------------------------------------------------------------------+
|                                                                                         |
|       |<--------------------------- 68.0 mm -------------------------->|                |
|       +----------------------------------------------------------------+  ^             |
|       | [Claw L]                                          [Claw R]     |  |             |
|       |   |   |<----- 48.0 mm Unobstructed Center Bay ->|    |         |  |             |
|       |   v   |       (X_local = 6.0 .. 54.0 mm)        |    v         |  | 36.0 mm     |
|   (=) | [BAT1]|   +-----------------------------------+ | [J_HELMET]   |  |             |
|   USB |  2-Pin|   | NiceRF DMR818S (3.5 mm) +         | |   6-Pin      |  |             |
|   -C  | JST-SH|   | 1000 mAh LiPo 603040 (40x28x6 mm) | |  JST-SH      |  v             |
|       +----------------------------------------------------------------+                |
|         X=3.45                                              X=57.05                     |
|                                                                                         |
|       |<------------- 16.0 mm Total Height (10.5 mm Bot + 5.5 mm Top) ->|               |
|       +----------------------------------------------------------------+                |
|       | 1. TOP SHELL (5.5 mm, PA12 MJF, Seal Groove & 4x DIN 934 M2 Nut Pockets)        |
|       | ~~~~~~~~~~~~~~~~~ Shore 40A Silicone Gasket Bead (IP67) ~~~~~~~~                |
|       | 2. PCBA 09/10 (1.0 mm) + DMR818S (3.5 mm) + 1000 mAh LiPo (6.0 mm, 3.7 Wh)      |
|       | 3. BOTTOM SHELL (10.5 mm, PA12 MJF, 0.0 mm Protrusion & ECE 22.06 Claws)        |
|       +----------------------------------------------------------------+                |
+-----------------------------------------------------------------------------------------+
```

### 2.0 Symmetrical Connector Placement on `B.Cu` (`BAT1` Under `J1` USB-C & `J_HELMET` Right)
To ensure that the **1000 mAh LiPo pouch cell (`Type 603040 / 602840`, $40 \times 28 \times 6.0\,\text{mm}$)** never covers or obstructs either connector on the bottom of the PCB (`B.Cu`), both SMD headers are positioned at the opposite outer flanks outside the $48.0\,\text{mm}$ central bay:
* **`BAT1` (2-Pin JST-SH Battery Header on `B.Cu`):** Placed at **`KiCad (73.45, 100.05)` (`Local X = 3.45 mm, Y = 15.05 mm`, `rot = -90°`)** directly underneath the SMD USB-C receptacle `J1` (`F.Cu`), right next to the `U2` (`BQ24075`) charger IC.
* **`J_HELMET` (6-Pin JST-SH Helmet Audio/PTT Header on `B.Cu`):** Placed symmetrically opposite at the right board edge at **`KiCad (127.05, 99.70)` (`Local X = 57.05 mm, Y = 14.70 mm`, `rot = +90°`)**.
* **Unobstructed Central Bay (`Local X = 6.0 .. 54.0 mm`):** Between `BAT1` (ending at $X = 5.6\,\text{mm}$) and `J_HELMET` (starting at $X = 54.2\,\text{mm}$), a full **$48.0 \times 30.0\,\text{mm}$** central bay houses the `NiceRF DMR818S` ($39.5 \times 24.0 \times 3.5\,\text{mm}$) and the `1000 mAh LiPo` cell ($40 \times 28 \times 6.0\,\text{mm}$), leaving both `BAT1` and `J_HELMET` 100% uncovered and freely accessible.
* **Vertical Stack-Up ($16.0\,\text{mm}$ Total Enclosure):** With `UCS_H_BOT = 10.5 mm` ($9.5\,\text{mm}$ internal clearance below `B.Cu`), the stacked `NiceRF DMR818S` ($3.5\,\text{mm}$) + `1000 mAh LiPo` ($6.0\,\text{mm}$) = $9.5\,\text{mm}$ fit completely flush inside the bottom shell with $0.0\,\text{mm}$ bottom protrusion!

### 2.1 Fastener Integrity: Form-Fitting DIN 934 Nut Pockets
> [!IMPORTANT]
> **Strict Prohibition of Self-Tapping Screws:**
> Self-tapping screws in plastic bosses inevitably strip threads after minimal maintenance cycles, causing fatal IP67 seal failure.
> 
> Both OMM enclosures exclusively use **form-fitting DIN 934 M2 captive hex nut pockets** inside the top shell. The module can be disassembled and reassembled infinitely without thread degradation (ideal for battery replacements or hardware servicing).

### 2.2 Interface Architecture: Clean Separation of Helmet Audio (`J_HELMET`) and USB-C (`J1`)

The ECE 22.06 UCS standard specifies the mechanical envelope, while intentionally leaving the electrical connector open. To completely eliminate charging hum, aerodynamic wind flutter, and external cable clutter, OpenMotorBridge implements a **strict separation of two dedicated interfaces**:

1. **`J_HELMET` (Bottom Shell / B.Cu):** Internal 6-pin JST-SH header delivering speaker, microphone, and PTT lines directly through the housing floor into the helmet interior.
2. **`J1` (Front Face):** Universal IP67-sealed 16-pin USB-C receptacle – remains 100% unoccupied on the helmet for uninterrupted on-the-go charging and WebUSB maintenance.

```
+-----------------------------------------------------------------------------------------+
|             OMM DUAL-INTERFACE ARCHITECTURE (J_HELMET & USB-C J1)                       |
+-----------------------------------------------------------------------------------------+
|                                                                                         |
|  [ OMM UCS Module: PCBA 09 or PCBA 10 ]                                                 |
|        |                                                                                |
|        +---> 1x Internal 6-Pin JST-SH Header (J_HELMET, Bottom Shell / B.Cu)            |
|        |           |                                                                    |
|        |           +--- STANDALONE HELMET OPERATION (AUDIO & PTT):                      |
|        |                Directly through housing floor (7 x 9 mm slot) into interior:   |
|        |                * Pin 1: HP_OUT_L (Speaker Left, ES8388 LOUT1)                  |
|        |                * Pin 2: HP_OUT_R (Speaker Right, ES8388 ROUT1)                 |
|        |                * Pin 3: AGND_SPK (Zero-current audio ground, I = 0 mA)         |
|        |                * Pin 4: MIC_IN+ (Electret/MEMS mic signal, ES8388 MIC1P)       |
|        |                * Pin 5: AGND_MIC (Zero-current microphone ground, I = 0 mA)    |
|        |                * Pin 6: BTN_PTT (Hardware PTT keying to GND)                   |
|        |                => Zero cables in wind buffet, zero hum (pure 0V DC audio)      |
|        |                                                                                |
|        +---> 1x IP67-Sealed 16-Pin USB-C Receptacle (J1, Device Front)                  |
|                    |                                                                    |
|                    +--- MODE 1: ON-THE-FLY CHARGING WHILE RIDING                        |
|                    |    Remains fully accessible on helmet (with silicone cap):         |
|                    |    * Powerbank in jacket pocket or 20W port on Front-Node          |
|                    |    * Simultaneous operation: Charge + mesh intercom / music        |
|                    |      thanks to TI BQ24075 Dynamic Power-Path Management!           |
|                    |                                                                    |
|                    +--- MODE 2: BIKE POD OPERATION (SMART CARTRIDGE PCBA 03)            |
|                    |    USB-C to 8-Pin JST-SH Adapter Cable (5 cm length, 90° angle):   |
|                    |    * Pin 1: PGND (High-current return, up to 600 mA RF burst)      |
|                    |    * Pin 2: VCC_5V (Vehicle DC power & BQ24075 UPS charging)       |
|                    |    * Pin 3 & 6: AGND_SPK (Audio ground reference, zero-current)    |
|                    |    * Pin 4 & 5: Stereo Audio Line-In Left / Right (CC1 & CC2)      |
|                    |    * Pin 7: MIC_OUT (Rider voice signal into module < 1 ms, SBU1)  |
|                    |    * Pin 8: PTT_IO (Hardware PTT keying to GND / UART Config)      |
|                    |                                                                    |
|                    +--- MODE 3: FLASHING, DFU & MAINTENANCE (SERVICE)                   |
|                         Standard USB-C Data Cable to PC / Web Browser (WebUSB):         |
|                         * VBUS & GND: 5V Power and battery charging                     |
|                         * D+ & D-: ESP32-C6 Native USB PHY (GPIO 13/12)                 |
|                           Full WebUSB / DFU firmware flashing, logging & debug updates! |
+-----------------------------------------------------------------------------------------+
```

---

# PART B: OMM 2.4 GHz HD-Mesh Intercom (`PCBA 09`)

## 3. OMM 2.4 GHz Hardware & Protocol Architecture (`PCBA 09`)

The digital 2.4 GHz mesh node is driven by `openmotorbridge_omm_ucs` (**`PCBA 09`**):

![PCBA 09 OMM 2.4 GHz Intercom & UCS Module Top 3D](../images/pcba/pcba09_omm_intercom_top_3d.png)
*Figure 4.1a: PCBA 09 Top 3D (Current Routing & Placement) -- ESP32-C6 Host MCU (U1), ES8388 Audio Codec (U4), BQ24075 PMIC (U2), ME6211 3.3V LDO (U3), IP67 USB-C (J1), and 4-Button Inline Array.*

![PCBA 09 OMM 2.4 GHz Intercom & UCS Module Bottom 3D (Dual-Engine)](../images/pcba/pcba09_omm_intercom_bottom_3d.png)
*Figure 4.1b: PCBA 09 Bottom 3D (Dual-Engine OMB Lite) -- Dedicated ESP32-PICO-V3-02 Bluetooth Classic/BLE Co-Processor (U5) and Johanson 2450AT Chip Antenna (ANT1) for CoEx-free RF separation.*

* **Microcontroller (`U1`):** Espressif ESP32-C6-MINI-1U (RISC-V @ 160 MHz, Wi-Fi 6 / 802.15.4 / BLE 5.3).
* **Audio Codec (`U4`):** Everest Semi ES8388 (24-bit 96 kHz stereo codec with $2 \times 45\,\text{mW}$ headphone amp).
* **Power Management (`U2`):** Texas Instruments BQ24075 dynamic power-path manager ($500\,\text{mA}$ charging, zero-reboot battery switchover in $< 10\,\mu\text{s}$).
* **Battery (`BAT1` on `B.Cu` under `J1` USB-C):** **1000 mAh LiPo (`Type 603040 / 602840`, $3.7\,\text{V}$, $3.7\,\text{Wh}$)** delivering **13–18 hours** of continuous full-duplex operation.
* **TDMA Protocol Stack:** 10 ms Superframe cycle with collision-free audio slots for up to 6 concurrent full-duplex speakers, 802.11s L2 duplicate filtering, 6LoWPAN/IPv6 multicast, and Opus HD voice streaming ($< 18\,\text{ms}$ overall latency).

### 3.1 Battery Health Monitoring & Autonomous In-Helmet Voice Prompts
In standalone helmet mode (away from luggage pod docking), the `ESP32-C6` continuously monitors the terminal voltage of the internal 1,000 mAh LiPo cell (`BAT1` via `BQ24075`). When capacity drops below defined thresholds, the `ES8388` stereo audio codec (`U4`) injects multi-stage, distraction-free voice prompts directly into the helmet speakers via `J_HELMET`:
* **20 % SoC:** Gentle chime + voice prompt: *“Battery low – 20 percent remaining”*.
* **10 % SoC:** Urgent double-beep + voice prompt: *“Battery critical – please recharge”*.
* **5 % SoC:** Voice prompt: *“Battery empty – shutting down”* followed by graceful shutdown into ULP deep sleep to prevent cell damage from over-discharge.
* **Bike Docking & Cockpit Display:** When within range of the motorcycle, the helmet state is transmitted over the 2.4 GHz OMM mesh; the Cockpit OLEDs pop up `OMM BATT: 18% [!]`.

### 3.2 Bluetooth 5.3 LE Audio (LC3 Codec) & BLE GATT Remote Control

Beyond its 2.4 GHz IEEE 802.15.4 mesh engine, the ESP32-C6 features a complete Bluetooth 5.3 subsystem that handles two vital functions:

1. **Digital BLE GATT Control (Primary Path vs. Mechatronic Fallback):**
   * The module exposes the native **OpenMotorMesh GATT Service** (`0x00MB`). Handlebar controls, Central Box, or Smart Cartridge issue runtime commands with sub-$5\,\text{ms}$ latency:
     - `PTT_CONTROL` (Char `0x0001`): Push-to-Talk and VOX triggering.
     - `MESH_MODE` (Char `0x0002`): Open Convoy vs. Private Group switching.
     - `CHANNEL_SELECT` (Char `0x0003`): Mesh channels 1 through 16.
     - `VOLUME_LEVEL` (Char `0x0004`): Master playback volume 0 to 100%.
     - `TELEMETRY` (Char `0x0005`): Live state reporting (battery %, VBUS mV, charging bit, RSSI).
   * **Mechatronics as Boot & Fallback Only:** The 4 physical button actuators on `PCBA 03` are strictly reserved for unpowered cold boots (**Power ON / Power OFF**) or as emergency fallbacks if BLE disconnects. During standard operation, 100% of controls are wear-free digital BLE commands!

### 3.2 The Dual-Engine Architecture: Eliminating Shared Radio Contention ("OMB Lite")

> [!IMPORTANT]
> **The Single-Chip "Shared Radio" Bottleneck:**
> The ESP32-C6 possesses only **one physical 2.4 GHz RF transceiver (LNA/PA/mixer)**, which must time-slice between Wi-Fi 6 (ESP-NOW Mesh) and Bluetooth Low Energy (BLE 5.3). Furthermore, the ESP32-C6 hardware **does not support Bluetooth Classic (BR/EDR)**.
> 
> When a single chip handles both real-time voice mesh (Opus frames every 10–20 ms) and BLE (companion phone PWA, telemetry, scanning), the internal coexistence arbiter forces antenna time-slicing. In real-world mesh networks, this produces **micro-jitter, buffer under-runs, and audio clicks/dropouts**.

To eliminate this bottleneck completely, OpenMotorBridge v10.0 implements an uncompromising **Dual-Engine Architecture** across both modules (`PCBA 09` and `PCBA 10`):

```
+---------------------------------------------------------------------------------------------------+
|                        DUAL-ENGINE ARCHITECTURE: OMM 2.4 GHz & OMM 446 ("OMB LITE")                |
+----------------------------------------------------+----------------------------------------------+
| 1. HOST / MESH ENGINE: ESP32-C6-MINI-1U            | 2. BLUETOOTH CO-PROCESSOR: ESP32-PICO-V3-02  |
+----------------------------------------------------+----------------------------------------------+
| * 100% dedicated Wi-Fi 6 / ESP-NOW Mesh (PCBA 09)  | * Dual-Core 240 MHz Xtensa LX6 MCU           |
| * Or DMR Tier I / PMR446 Controller (PCBA 10)      | * Integrated: 8 MB SPI Flash + 2 MB PSRAM    |
| * Bluetooth in C6 firmware COMPLETELY disabled     | * Bluetooth Classic (BR/EDR) + BLE 4.2 / 5.x |
|   (`CONFIG_BT_ENABLED=0`)                          | * Universal Intercom (HFP 1.7 mSBC HD Voice) |
| * Transceiver permanently locked to mesh channel   | * Cardo DMC-Bluetooth Bridge & Sena Bridge   |
| * Zero radio contention, zero CoEx time-slicing    | * A2DP HiFi Stereo Streaming (Music/Nav)     |
| * Guaranteed voice audio latency < 15 ms           | * Smartphone PWA Companion App (BLE GATT)    |
| * External U.FL dipole antenna (Taoglas Flex)      | * Dedicated 2.45 GHz ceramic chip antenna    |
+----------------------------------------------------+----------------------------------------------+
                         |                                          |
                         +------------ High-Speed UART (3 Mbps) ----+
                         |             (Hardware Flow Control)      |
                         v                                          v
                   +------------------------------------------------------+
                   | Everest Semi ES8388 HiFi Stereo Audio Codec (U4)     |
                   | * Hardware & Digital Audio Mixing                    |
                   | * Full-Duplex Stereo Headset & Mic Preamp            |
                   +------------------------------------------------------+
```

### 3.3 Simultaneous Dual-Radio Operation & Cross-Over Bridge (Cardo DMC / Sena)

Because the ESP32-C6 and ESP32-PICO-V3-02 utilize **two completely separate physical RF frontends and antennas**, the system achieves true **Dual-Radio Full-Duplex operation**:

1. **Simultaneous Conversation Without Switching:**
   * The rider communicates continuously in the OpenMotorMesh group (2.4 GHz ESP-NOW or 446 MHz DMR).
   * **Simultaneously**, the Bluetooth Universal Intercom link to an external headset (e.g., Sena or non-mesh Cardo) remains active. Both audio streams are mixed distortion-free in the codec/DSP.

2. **OpenMotorBridge as a Universal Mesh Gateway:**
   * **Cardo DMC-Bluetooth Bridge Integration:** A Cardo Packtalk rider taps *"DMC-Bluetooth Bridge"* in the Cardo Connect app. The OMB Lite module pairs via Bluetooth with that Packtalk. The audio stream of the entire Cardo DMC mesh is routed live into OpenMotorMesh—and the OMM mesh back into Cardo!
   * **Sena Mesh Intercom Bridge:** The exact same principle connects Sena Mesh groups via a bridged Bluetooth connection into OpenMotorMesh.
   * **Native OMM Bridge for Guest Riders:** Any rider with a standard Bluetooth headset is paired to the helmet module via Bluetooth Classic Universal Intercom and broadcast to all OMM mesh participants.

3. **Autonomous "OMB Universal" for Travel & Rental Bikes (e.g., USA Tour):**
   * The helmet module requires **no motorcycle and no Central Box** to operate.
   * With its integrated **1000 mAh LiPo battery (`Type 603040 / 602840`, $3.7\,\text{Wh}$)**, BQ24075 PMIC, ES8388 codec, and triple RF stages, the helmet module functions as a standalone, pocket-sized high-end intercom (**13–18 h runtime**) for rental bikes, bicycles, or cars.

### 3.4 Inter-MCU Pinout (ESP32-C6 <-> ESP32-PICO-V3-02)

| Signal | ESP32-C6 (`U1`) | ESP32-PICO-V3-02 (`U5/U6`) | Function |
| :--- | :--- | :--- | :--- |
| `BT_UART_TX` | GPIO 16 (Pad 18) | IO1 / U0TXD (Pad 41) | Serial telemetry & audio data stream (PICO -> C6) |
| `BT_UART_RX` | GPIO 17 (Pad 19) | IO3 / U0RXD (Pad 40) | Serial telemetry & audio data stream (C6 -> PICO) |
| `BT_UART_RTS` | GPIO 15 (Pad 17) | IO15 / MTDO (Pad 21) | Hardware Flow Control RTS |
| `BT_UART_CTS` | GPIO 14 (Pad 16) | IO13 / MTCK (Pad 20) | Hardware Flow Control CTS |
| `BT_RESET` | GPIO 18 (Pad 20) | EN / CHIP_PU (Pad 9) | Hardware reset & co-processor wakeup |
| `BT_BOOT` | GPIO 2 (Pad 8) | IO0 (Pad 23) | Boot-strap for WebUSB DFU in-circuit flashing |
| `BT_ANT` | – | LNA_IN (Pad 2) | $50\,\Omega$ RF feed to Johanson 2450AT18 chip antenna |

---

# PART C: OMM 446 MHz Analog & Digital PMR/DMR Module (`PCBA 10`)

## 4. OMM 446 Motivation & System Architecture

The **OMM 446 MHz Intercom Module (`PCBA 10`)** eliminates the dilemma of bulky handheld two-way radios on motorcycles:

```
+-----------------------------------------------------------------------------------------+
|                  THE HANDHELD TWO-WAY RADIO MOTORCYCLE DILEMMA                          |
+----------------------------------------------------+------------------------------------+
| CONVENTIONAL HAND RADIOS (Midland G9 / D-10)       | OPENMOTORBRIDGE SOLUTION: PCBA 10  |
+----------------------------------------------------+------------------------------------+
| * Bulky brick enclosure (122 x 58 x 34 mm)         | * Ultra-slim UCS form: 68 x 36 mm  |
| * Protruding knobs, dials & belt clips             | * Fits inside standard helmet slot |
| * Cannot physically fit into cartridge sleds!      | * Form-fit docks into Bay 1/Bay 2  |
| * Awkward 12 to 24 cm whip antennas                |   cartridge sleds on bike          |
| * Teardown destroys warranty, IP seals & value     | * Dual-Mode: Analog FM + DMR Tier I|
| * Zero integration with motorcycle cockpit display | * 100% digital control via UART    |
+----------------------------------------------------+------------------------------------+
```

![PCBA 10 OMM 446 PMR446 Intercom Module Top 3D](../images/pcba/pcba10_omm446_intercom_top_3d.png)
*Figure 4.2a: PCBA 10 Top 3D (Current Routing & Placement) -- ESP32-C6 Host MCU (U1), ES8388 Audio Codec (U4), BQ24075 PMIC (U2), ME6211 3.3V LDO (U5), IP67 USB-C (J1), and 4-Button Inline Array.*

![PCBA 10 OMM 446 PMR446 Intercom Module Bottom 3D](../images/pcba/pcba10_omm446_intercom_bottom_3d.png)
*Figure 4.2b: PCBA 10 Bottom 3D (NiceRF DMR818S) -- NiceRF DMR818S 20-Pin SMD Transceiver (`U3`, $39.5 \times 24.0\,\text{mm}$), `BAT1` under `J1`, and `J_HELMET` at the right edge (`U6` and `ANT1` sit on `F.Cu`).*

### 4.1 PCB Specifications & Stackup (`PCBA 10 / 09`)
* **PCB Identifier:** `openmotorbridge_omm446_ucs` / `openmotorbridge_omm_ucs` (**`PCBA 10 / PCBA 09` Universal Tri-Band UCS**).
* **Dimensions:** $60.0 \times 30.0 \times 1.0\,\text{mm}$ ($R = 2.5\,\text{mm}$ corner radius) -- unified single-board layout across all modes.
* **Stackup:** 4-Layer FR4 TG150 ($1.0\,\text{mm}$ core thickness):
  - Top Layer (`F.Cu`, $35\,\mu\text{m}$ Cu): ESP32-C6 Host MCU (`U1`), ESP32-PICO-V3-02 Bluetooth Co-Processor (`U6` directly beside `ANT1`), Johanson 2450AT Chip Antenna (`ANT1`), ES8388 Stereo Audio Codec (`U4`), TI BQ24075 PMIC (`U2`), ME6211C33M5G LDO (`U5`), 4x Tactical Switches (`SW1`--`SW4`), IP67 USB-C (`J1` incl. `R1`/`R2` 5.1 kΩ), WS2812B-2020 RGB (`D1`), U.FL coaxial receptacle (`J3` at `115.5, 86.5`, DNP on `PCBA 09`).
  - Inner Layer 1 ($17.5\,\mu\text{m}$ Cu): Solid ground shield plane (`GND` shielding beneath the DMR818S transceiver).
  - Inner Layer 2 ($17.5\,\mu\text{m}$ Cu): Low-impedance power planes (`VCC_3V3` system, `SYS_PWR` 3.3–5.0V PA supply).
  - Bottom Layer (`B.Cu`, $35\,\mu\text{m}$ Cu): **2-Pin JST-SH LiPo Header (`BAT1` directly underneath USB-C `J1` at `KiCad 73.45, 100.05` / `Local 3.45, 15.05`, `rot = -90°`)**, NiceRF DMR818S module (`U3` in central bay `Local X = 6.0 .. 54.0 mm`, DNP on `PCBA 09`), **6-Pin Helmet Audio & PTT Header (`J_HELMET` at right edge `KiCad 127.05, 99.70` / `Local 57.05, 14.70`, `rot = +90°`)**.
* **Surface Finish:** ENIG (Electroless Nickel Immersion Gold).

---

## 5. NiceRF DMR818S Transceiver & Dual-Mode Radio

The RF core of `PCBA 10` is the **NiceRF DMR818S-U 20-pin SMD module** ($39.5 \times 24.0 \times 3.5\,\text{mm}$, $4.50\,\text{mm}$ pin pitch, $3.3\text{–}5.0\,\text{V}$ directly on `SYS_PWR`):

```mermaid
flowchart TD
    subgraph DMR818S["NiceRF DMR818S Transceiver Module (U3)"]
        BB["DMR Baseband & DSP\n* 57600 Bd Binary Protocol (0x68)\n* DMR Tier I/II + AMBE+2 Vocoder\n* CTCSS / CDCSS Encoder/Decoder"]
        PA["RF Power Amplifier (3.3-5.0V)\n* 0.5W Low-Power (CMD 0x17=0)\n* 2.0W High-Power (CMD 0x17=1)"]
        SW["TX/RX Switch & CS Sleep (Pin 13)"]
        BPF["446 MHz Bandpass Filter"]
        BB <--> PA
        PA --> SW
        SW <--> BPF
    end

    subgraph Host["Host MCU & Audio (U1 & U4)"]
        C6["Espressif ESP32-C6\n* Binary Protocol via UART @ 57600 Bd\n* PTT Control (GPIO 8 -> U3.14)\n* SPKEN Voice Detect (GPIO 9 <- U3.18)\n* CS Sleep/Active (GPIO 18 -> U3.13)"]
        CODEC["Everest Semi ES8388 Codec\n* ROUT2 (Pin 14) -> DMR818S MIC_IN (U3.1)\n* DMR818S LINE_OUT (U3.16) -> RIN2 (Pin 21)"]
    end

    C6 <-->|UART 57600 Bd| BB
    C6 -->|PTT_LOW| BB
    BB -->|SPKEN| C6
    C6 -->|CS_WAKE| SW
    CODEC <-->|Analog Audio Lines| BB
    BPF <-->|50 Ohm RF via J3| ANT["48mm 446MHz Stubby Antenna\nor U.FL Bike Coax"]
```

### 5.1 The Two Operating Modes: Analog PMR446 vs. Digital DMR Tier I

#### Mode 1: Analog PMR446 (Class 3a Compatibility)
* **Frequency Range:** $446.00625\,\text{MHz}$ to $446.19375\,\text{MHz}$ (16 channels at $12.5\,\text{kHz}$ spacing).
* **Modulation:** Narrowband FM (11K0F3E) with $\pm 2.5\,\text{kHz}$ peak deviation.
* **Subtone Squelch Encoding:**
  - **38 CTCSS Tones:** $67.0\,\text{Hz}$ to $250.3\,\text{Hz}$ continuous sub-audible tone.
  - **83 DCS Codes:** Digital 23-bit framing for selective squelch.
* **100% Interoperability:** Communicates with all standard PMR446 radios in the field (**Midland G7 Pro, G9 Pro, G11, G13, G15, G18**, Motorola TLKR / T82, Retevis, Baofeng).

#### Mode 2: Digital DMR Tier I (Class 3b Compatibility)
* **Standard:** ETSI TS 102 361-1 compliant (license-free digital radio in the 446 MHz band).
* **Modulation:** 2-Slot TDMA with 4FSK modulation ($4.8\,\text{kbaud} / 9.6\,\text{kbps}$ gross bit rate).
* **Voice Vocoder:** AMBE+2 ($2450\,\text{bps}$ vocoder + $1150\,\text{bps}$ FEC protection).
* **Addressing & Filtering:**
  - 16 digital pre-programmed channels.
  - **Color Codes 1 to 16:** Digitally separates groups on identical frequencies.
  - **DMO Direct Mode (Peer-to-Peer):** Fully digital communication without repeaters.
* **Crucial Advantage over Analog:** **Crystal clear, noise-free voice transmission right up to the fringe limit.** While analog signals get progressively noisier with distance, DMR stays clean until the signal cuts out completely.
* **100% Interoperability:** Communicates with digital handhelds like the **Midland D-10**, Retevis RT3S, TyT MD-380.

---

## 6. RF Power Output, Antennas & SAR Safety

### 6.1 Dual-Power Output Switching (0.5 W vs. 2.0 W via CMD `0x17`)
The **NiceRF DMR818S** module controls Sleep/Active via pin 13 `CS` (`SA818_PWR_HL`, ESP32-C6 `GPIO 18`: `HIGH` = Active, `LOW` = Sleep) and selects RF output power via **UART binary command `0x17`**:

| Operating Mode | UART CMD `0x17` | ERP Power Output | Range (Line-of-Sight) | Scope & Regulatory Compliance |
| :--- | :--- | :--- | :--- | :--- |
| **Helmet / PMR446 Mode** | **`0x00` (Low)** | **$0.5\,\text{W}$ ($500\,\text{mW}$)** | **$2.0\dots 4.0\,\text{km}$** | **Legal PMR446 Limit & SAR-Safe:** Protects **1000 mAh battery (13–18 h runtime)**. |
| **Pod / Export Mode** | **`0x01` (High)** | **$2.0\,\text{W}$ ($2000\,\text{mW}$)** | **$4.0\dots 8.0\,\text{km}$** | **Maximum Module Output (Export/Off-Road):** Powered via 5V bike DC rail inside pod. |

### 6.2 Unified Antenna Architecture: Symmetrical Twin-SMA Ports ($Y=12.5\,\text{mm}$ & $Y=23.5\,\text{mm}$) for Helmet & Pod Cartridge

The unified **Universal Tri-Band OMM Module (`PCBA 09/10`)** features a **100% service-safe Twin-SMA antenna architecture** (with zero cables attached to the removable top lid):

1. **Helmet Standalone Mode (Permanently Mounted Twin Stubby Antennas – ECE 22.06 Default):**
   - **Symmetrical Twin-SMA Bulkheads in the Parting Line ($Z = 10.5\,\text{mm}$):** Between the two rear M2 corner screws ($Y_1 = 7.0\,\text{mm}$, $Y_2 = 29.0\,\text{mm}$) on the $+X$ short flank of the UCS enclosure, **two waterproof IP67 SMA bulkhead jacks** exit with an $11.0\,\text{mm}$ center-to-center spacing:
     - **Port 1 (`SMA_24G` at $Y = 12.5\,\text{mm}$):** Directly connected to the U.FL port of `ESP32-C6-MINI-1U` (`U1`, $Y_{\text{mod}} = 8.4\,\text{mm}$) – fitted with the **$38\,\text{mm}$ 2.4 GHz stubby antenna**.
     - **Port 2 (`SMA_446` at $Y = 23.5\,\text{mm}$):** Directly connected to the `J3` U.FL jack next to `U3.7` of `NiceRF DMR818S` – fitted with the **$48\,\text{mm}$ 446 MHz helical stubby antenna**.
   - **Full Clearance Above the UCS Helmet Slot Rim ($Z = 10.5\,\text{mm}$):** Because the ECE 22.06 UCS helmet recess and `omm_ucs_helmet_cradle.scad` only enclose the lower $4.5\dots 5.2\,\text{mm}$ of the bottom shell while the parting line sits at **$Z = 10.5\,\text{mm}$**, both stubby antennas ($\varnothing 7.0\,\text{mm}$, bottom edge at $Z = 7.0\,\text{mm}$) clear the slot rim by **$1.8\,\text{mm}$ vertically** and project freely behind the curved helmet shell ($R \approx 135\,\text{mm}$). Both stubbies remain permanently attached in daily use—no antenna swapping required before a ride!
   - **100% Service-Safe Disassembly (Zero Lid Cables):** Both SMA bulkhead barrels sit captured in the bottom shell (`omm_ucs_bottom_shell`) and are clamped from above by the top shell. Removing the 4x M2 screws lifts the lid completely free of any coax cables during battery servicing.
   - **Bluetooth / BLE Local Link:** The secondary 2.4 GHz RF SoC (`ESP32-PICO-V3-02`, `U6`) uses its onboard ceramic chip antenna (`ANT1`) for short-range connectivity ($1\dots 3\,\text{m}$) to smartphones or guest bridges.

2. **Pod Cartridge Mode (Hermetic IP67 Sealed Cartridge & Fixed-Mount Booster):**
   - **Clean Architecture without Exterior Penetrations (`has_sma_port = false`):** All cartridges (Sena, Cardo, OMM, Blank) use a 100% unified, smooth monocoque enclosure without external radome appendages or sealing penetrations.
   - **Internal RF Radiation through PA12:** The antenna sits protected inside the internal longitudinal channel of the sled (2.4 GHz FPC flex antenna like Taoglas FXP73 or 446 MHz helix) and radiates loss-free ($< 0.3\,\text{dB}$ attenuation) through the 1.8 mm dielectric PA12 lid and composite saddlebag lid.
   - **Intelligent Software Dual-Power Switching (Automated Mode Detection):**
     - **In Helmet (Standalone):** Powered by the **1000 mAh LiPo battery (`Type 603040 / 602840`, $3.7\,\text{Wh}$)**. RF power is regulated to be SAR-safe and energy-efficient (2.4 GHz Mesh: $+10\dots +12\,\text{dBm}$, 446 MHz: 0.2 W ERP via `SA818_PWR_HL` = LOW), yielding **13–18 h runtime**.
     - **Docked in Pod (Fixed Mount):** Detects 5V vehicle power (TI BQ24075) and automatically ramps up to maximum legal vehicle limits: 2.4 GHz delivers full $+20\,\text{dBm}$ (100 mW EIRP), 446 MHz delivers full 0.5 W ERP (`SA818_PWR_HL` = HIGH).
   - **Optional Modular COTS 5V Booster / LNA for Fixed Installation:**
     - For permanent vehicle installations (e.g., convoy base station or support van), the cartridge cradle inlay (`cartridge_insert_omm_ucs.scad`) provides a dedicated mounting bed in its spacious rear chamber ($48 \times 53\,\text{mm}$) for an ultra-compact $25 \times 15\,\text{mm}$ 5V COTS bi-directional booster module.
     - **Receive LNA (+12 to +15 dB Gain):** The integrated Low-Noise Amplifier pulls weak signals out of the noise floor, effortlessly overcoming any rider body or luggage lid shadowing – matching the performance of an external antenna without a single external hole!
     - **100% Modular Decoupling:** The cartridge carrier PCB (`PCBA 03`) remains completely universal across all cartridges (Sena/Cardo are not burdened with unused RF silicon). The booster is plugged in purely as an optional modular accessory inside the OMM cartridge sled.
     - **Power Supply via Y-Branch on 8-Pin Header `J_AUDIO_PWR`:** The 5V DC supply for the booster ($< 100\,\text{mA}$) is provided directly via a 2-wire branch from **Pin 1 (`PGND`)** and **Pin 2 (`VCC_5V`)** of the standard cartridge gateway cable. Because the booster return current flows strictly through `PGND` while audio grounds `AGND_SPK` (Pin 3) and `AGND_MIC` (Pin 6) remain zero-current ($I = 0\,\text{mA}$), Kelvin grounding is preserved 100% – zero RF buzz or common-impedance coupling in the helmet audio!

### 6.3 Symmetrical Interface Separation on `B.Cu`: Battery (`BAT1` Under `J1`), Helmet Audio (`J_HELMET` Right) & External USB-C (`J1`)

To eliminate buffeting wind noise, snag hazards, and charger ground-loop hum while keeping both bottom headers 100% accessible next to the 1000 mAh LiPo battery, the interfaces are symmetrically segregated:

1. **Internal 2-Pin LiPo Battery Header (`BAT1`, 2-Pin JST-SH on `B.Cu` directly underneath `J1` USB-C):**
   - Located at **`KiCad (73.45, 100.05)` (`Local X = 3.45 mm, Y = 15.05 mm`, `rot = -90°`)** directly beneath the SMD USB-C receptacle `J1` (`F.Cu`) at the left edge of the board, completely outside the central $48.0 \times 30.0\,\text{mm}$ battery/transceiver bay (`Local X = 6.0 .. 54.0 mm`).

2. **Internal Helmet Audio & PTT Port (`J_HELMET`, 6-Pin JST-SH on `B.Cu` at right edge):**
   - Located on the bottom surface of the PCB symmetrically opposite `BAT1` at the right board edge (`KiCad X=127.05, Y=99.70 mm`, corresponding to `Local X = 57.05 mm, Y = 14.70 mm`, `rot = +90°`).
   - Remains completely uncovered beside the 1000 mAh LiPo cell, and the wires exit smoothly in a gentle bend through the bottom shell slot ($9.0 \times 9.0\,\text{mm}$ at $X = 55\dots 64\,\text{mm}$) into the helmet lining – **zero cables are exposed to aerodynamic wind**.
   - **Zero 5V DC Power:** Carries only passive headset signals (`HP_OUT_L`, `HP_OUT_R`, `AGND_SPK`, `MIC_IN+`, `AGND_MIC`, `BTN_PTT`) – completely free of charger noise or DC-DC ripple.

2. **External USB-C Port (`J1` with TPU Sealing Cap):**
   - Remains directly accessible on the front flank of the module.
   - **On-the-Go Charging:** Allows plugging in a power bank in a jacket pocket or a 20W USB-PD cable from the Front Node without disconnecting the helmet headset.
   - **Dual Firmware Update Paths:** Supports wired DFU flashing & telemetry via WebUSB as well as wireless OTA updates over BLE.
   - **In Pod Cartridge:** USB-C provides 5V vehicle power and optional audio/PTT via USB Audio Accessory Mode, or power via USB-C with audio routed wirelessly over BLE.

---

## 7. Complete Pinout & Schematic Interconnect (`PCBA 10`)

| Pad / Pin | Signal Name | Direction | Periphery / Function | Electrical Parameters |
| :---: | :--- | :---: | :--- | :--- |
| **`GPIO 0`** | `WS2812_DATA` | Output | D1: WS2812B-2020 RGB Status LED | $800\,\text{kHz}$ NZR protocol, 3.3V logic |
| **`GPIO 1`** | `CHG_STAT` | Input | U2 (BQ24075) /CHG Charge Indication | Open-drain, pullup to 3.3V |
| **`GPIO 2`** | `BTN_1` | Input | SW1: Push-To-Talk / Power (Active-Low) | Internal pullup $45\,\text{k}\Omega$ |
| **`GPIO 3`** | `BTN_2` | Input | SW2: Mesh / Tri-Band Mode Toggle | Internal pullup $45\,\text{k}\Omega$ |
| **`GPIO 4`** | `BTN_3` | Input | SW3: Volume / Channel Up | Internal pullup $45\,\text{k}\Omega$ |
| **`GPIO 5`** | `BTN_4` | Input | SW4: Volume / Channel Down | Internal pullup $45\,\text{k}\Omega$ |
| **`GPIO 6`** | `I2C_SCL` | Output | ES8388 (`U4.28`) I2C Control SCL | $4.7\,\text{k}\Omega$ pullup to 3.3V ($400\,\text{kHz}$) |
| **`GPIO 7`** | `I2C_SDA` | I/O | ES8388 (`U4.27`) I2C Control SDA | $4.7\,\text{k}\Omega$ pullup to 3.3V |
| **`GPIO 8`** | `SA818_PTT` | Output | DMR818S (`U3.14`) PTT Transmit Enable | **Low = TX Transmitting**, High = RX Idle |
| **`GPIO 9`** | `SA818_SQL` | Input | DMR818S (`U3.18`) SPKEN Voice Detect | **High = Audio/RX Active**, Low = Muted |
| **`GPIO 12`** | `USB_DN` | I/O | USB-C D- Line | Native USB 2.0 Full-Speed PHY (DFU Flashing) |
| **`GPIO 13`** | `USB_DP` | I/O | USB-C D+ Line | Native USB 2.0 Full-Speed PHY (DFU Flashing) |
| **`GPIO 14`** | `SA818_TXD` | Output | UART TX -> DMR818S (`U3.3` UART-RX) | $57600\,\text{Bd}$, 8N1, Binary Protocol `0x68` |
| **`GPIO 15`** | `SA818_RXD` | Input | UART RX <- DMR818S (`U3.2` UART-TX) | $57600\,\text{Bd}$, 8N1, Binary Protocol `0x68` |
| **`GPIO 16`** | `BT_UART_TX` | Output | UART TX -> U6 (`ESP32-PICO-V3-02`) | High-Speed Bridge UART |
| **`GPIO 17`** | `BT_UART_RX` | Input | UART RX <- U6 (`ESP32-PICO-V3-02`) | High-Speed Bridge UART |
| **`GPIO 18`** | `SA818_PWR_HL`| Output | DMR818S (`U3.13` CS) Sleep/Active | **High = Active**, Low = Sleep (Power via CMD `0x17`) |
| **`GPIO 19`** | `I2S_MCLK` | Output | ES8388 (`U4.1`) Master Clock | $12.288\,\text{MHz}$ ($256 \times f_s$) |
| **`GPIO 20`** | `I2S_BCLK` | Output | ES8388 (`U4.5`) Bit Clock | $3.072\,\text{MHz}$ |
| **`GPIO 21`** | `I2S_WS` | Output | ES8388 (`U4.7`) Frame Sync | $48.0\,\text{kHz}$ audio frame rate |
| **`GPIO 22`** | `I2S_DOUT` | Output | ES8388 (`U4.6`) DAC Out | I2S Standard Format |
| **`GPIO 23`** | `I2S_DIN` | Input | ES8388 (`U4.8`) ADC In | I2S Standard Format |

---

## 8. Audio Frontend, PTT Keying & 8-Pin Kelvin Grounding

### 8.1 Common-Impedance Coupling Prevention & Dual-Mode Audio Switching
During $0.5\,\text{W}$ to $2.0\,\text{W}$ transmissions, the **NiceRF DMR818S** RF power amplifier draws pulses of up to **$600\text{–}900\,\text{mA}$** from `SYS_PWR`.
* Sharing power ground with audio return would induce an $I \times R$ drop of $48\,\text{mV}$ across the microphone line ($5\dots 15\,\text{mV}$ signal), causing unbearable buzzing and motorboating noise.
* **Solution: 8-Pin Kelvin Grounding & Dual-Mode Switching on Header `J_AUDIO_PWR` (`J4` on `PCBA 03`):**
  - `Pin 1: GND` dumps power transients directly back to the LM5164 DC-DC converter.
  - `Pin 2: VCC_5V_PROT` feeds the module through the resettable polyfuse `F1` (1.1 A trip rating).
  - `Pin 3: GND` serves as clean, dedicated audio ground reference.
  - `Pin 4: POD_IO_DP_L` (Dual-Mode I/O) operates as analog Line-In Left (`AUDIO_IN_L`) or digital `OMM_USB_DP`.
  - `Pin 5: POD_IO_DM_R` (Dual-Mode I/O) operates as analog Line-In Right (`AUDIO_IN_R`) or digital `OMM_USB_DM`.
  - `Pin 6: OMM_DETECT` provides automatic mode-sensing: When an OMM module is inserted, the adapter grounds Pin 6 (**LOW / 0V**). This switches the high-speed dual SPDT analog/USB switch `U4` (`TI TS5A23157`), routing Pins 4 & 5 to the on-board **WCH CH554E USB 2.0 Full-Speed Host Controller (`U7`)**! With legacy analog OEM adapters (Sena/Cardo), Pin 6 remains open and is pulled to **HIGH (3.3V)** by $10\,\text{k}\Omega$ resistor `R9`, routing Pins 4 & 5 directly to the **Everest Semi ES8388 Codec** (`U3`).
  - `Pin 7: VOICE_OUT` routes analog speech from the ES8388 DAC to the headset microphone input.
  - `Pin 8: PTT_BTN` is the active-low hardware PTT button sense input with internal pull-up.
  - **Digital Audio Bridge via WCH CH554E USB Host (`U7`):** Because the ESP32-C6 (`U1` on `PCBA 03`) operates as a USB device on the 4-wire backbone, `U7` acts as a dedicated USB host for the OMM module. A **3.0 Mbps High-Speed UART bridge** (`CH554_UART_TX/RX` on GPIO 20/21) links `U7` and `U1`. Audio packets are streamed fully digitally with zero double D/A conversions!

```
+---------------------------------------------------------------------------------------------------+
|               8-PIN KELVIN GROUNDING & DUAL-MODE AUDIO ROUTING (J_AUDIO_PWR ON PCBA 03)           |
+---------------------------------------------------------------------------------------------------+
|                                                                                                   |
|  [ PCBA 09 / 10 OMM MODULE ]                                        [ SMART CARTRIDGE PCBA 03 ]   |
|                                                                                                   |
|  USB-C GND (Return up to 600 mA) ---(Pin 1: GND)-------------------> LM5164 DC-DC Return Plane      |
|  5V UPS Charging & Speisung <-------(Pin 2: VCC_5V_PROT)----------- 5V Supply via F1 Polyfuse      |
|  Clean Audio/USB Reference GND -----(Pin 3: GND)-------------------> Clean Audio GND Reference    |
|                                                                                                   |
|  [ Mode A: Analog Sena / Cardo Adapter ]                                                          |
|  Headset Audio Out Left ------------(Pin 4: POD_IO_DP_L)-----------> U4 (TS5A23157) -> ES8388 LIN1|
|  Headset Audio Out Right -----------(Pin 5: POD_IO_DM_R)-----------> U4 (TS5A23157) -> ES8388 RIN1|
|  Open (10k R9 pulls HIGH 3.3V) -----(Pin 6: OMM_DETECT)------------> U4 Control Input = HIGH       |
|  Headset Mic-In <-------------------(Pin 7: VOICE_OUT)-------------- ES8388 DAC Analog Voice Out  |
|  Handlebar / Pod PTT Button <-------(Pin 8: PTT_BTN)---------------- ESP32-C6 GPIO (PTT Sense)    |
|                                                                                                   |
|  [ Mode B: Digital OMM Tri-Band Module PCBA 09/10 ]                                              |
|  OMM USB D+ (Full-Speed) -----------(Pin 4: POD_IO_DP_L)-----------> U4 (TS5A23157) -> CH554E UDP |
|  OMM USB D- (Full-Speed) -----------(Pin 5: POD_IO_DM_R)-----------> U4 (TS5A23157) -> CH554E UDM |
|  GND Bridge in Adapter -------------(Pin 6: OMM_DETECT)------------> U4 Control Input = LOW (0V)   |
|                                                                      |                            |
|                                                                      v (3.0 Mbps UART Bridge)     |
|                                                            [ ESP32-C6 (U1) ] <-> [ CH554E (U7) ]  |
|                                                                      ^                            |
|                                                                      v (4-Wire USB Backbone)      |
|                                                            [ CENTRAL BOX PCBA 01 DSP ]            |
+---------------------------------------------------------------------------------------------------+
```

---

## 9. Cockpit & UI Integration: OMB PWA Radio Dashboard

When docked in the bike pod, all physical knobs are eliminated. Configuration is handled entirely from the handlebar buttons or the OMB PWA dashboard:

```
+-----------------------------------------------------------------------------------------+
|                    OMB PWA DASHBOARD: PMR446 & DMR CONTROL CENTER                       |
+-----------------------------------------------------------------------------------------+
|                                                                                         |
|   +---------------------------------------------------------------------------------+   |
|   |  MODE:   [ (o) ANALOG PMR446 ]   [ ( ) DIGITAL DMR TIER I ]                     |   |
|   +---------------------------------------------------------------------------------+   |
|                                                                                         |
|   CHANNEL:    < [ CHANNEL 08 : 446.09375 MHz ] >    (Mountain Rescue / Public Convoy)   |
|                                                                                         |
|   SUBTONE:   [ CTCSS: 16 (114.8 Hz) v ]             SQUELCH LEVEL: [----||-------] 3/8  |
|                                                                                         |
|   RF POWER:  [ 0.5 W HIGH (BIKE) ]                  STATUS:        [ RX: RSSI -82 dBm ] |
|                                                                                         |
|   +---------------------------------------------------------------------------------+   |
|   |                   [  PUSH TO TALK (HANDLEBAR BUTTON ACTIVE)  ]                  |   |
|   +---------------------------------------------------------------------------------+   |
|                                                                                         |
+-----------------------------------------------------------------------------------------+
```

---

# PART D: Cross-Bridging & Hardware Comparison Matrix

## 10. Cross-Bridging Matrix: OMM 446 to Sena, Cardo, and OMM 2.4 GHz

## 10. Cross-Bridging, Multi-Channel Audio Routing & Rider/Pillion Dynamics

When Bay 1 hosts a Sena SPIDER X Slim and Bay 2 hosts the OMM Universal Tri-Band module (`PCBA 09/10`), OpenMotorBridge acts as a seamless translation and DSP mixing hub:

```mermaid
flowchart TB
    subgraph PMR["446 MHz Radio Cell (Public Handheld Radios / Track Marshals)"]
        G9["Midland G9 Pro\n(Analog FM)"] <-->|446.09375 MHz| P10["OMM Tri-Band Module\n(PCBA 09/10 in Bay 2)"]
        D10["Midland D-10\n(Digital DMR)"] <-->|DMR Tier I 4FSK| P10
    end

    subgraph Pod2["Luggage Pod 2 (Gateway Right, PCBA 03)"]
        P10 <-->|USB Full-Speed Host| CH554E["WCH CH554E (U7)\nUSB 2.0 Host"]
        CH554E <-->|3.0 Mbps UART| C6_2["ESP32-C6 (U1)\nPod 2 Controller"]
    end

    subgraph Central["Central Box (PCBA 01) DSP Routing Matrix"]
        DSP["ESP32-S31 AI RISC-V DSP\n* 5 Compressed Audio Slots\n* Private Cabin Whisper (-12 dB)\n* Spatial Panning (70/30 L/R)\n* Raised-Cosine Ducking (-18 dB)\n* First-Receiver-Wins Arbitration"]
        BT802["3x Feasycom FSC-BT802 (CSR8670) BT 5.1 Modules\n* U9: Smartphone A2DP Sink / HFP 1.8\n* U13: Rider Audio & Mic Uplink\n* U14: Pillion Audio & Mic Uplink"]
        DSP <--> BT802
    end

    subgraph Helmets["100% Wireless Helmets (Bluetooth 5.1)"]
        H_RIDER["Rider Helmet (Direct BT 5.1 to U13)\n* Head-on wind (70-85 dBA)\n* Handlebar PTT (J_POD_L)"] <-->|Bluetooth HD| BT802
        H_PAX["Pillion Helmet (Direct BT 5.1 to U14)\n* Draft / Slipstream sheltered\n* Pillion PTT Whisper Mode"] <-->|Bluetooth HD| BT802
    end

    subgraph Pod1["Luggage Pod 1 (Gateway Left, PCBA 03)"]
        C6_1["ESP32-C6 (U1)\nPod 1 Controller"] <-->|Line-In / DAC Mic| SLED["Sena SPIDER X Slim\n(OEM Cartridge Adapter)"]
    end

    subgraph SenaNet["Motorcycle Riding Group (Sena Mesh 3.0)"]
        SLED <-->|2.4 GHz Sena Mesh| BIKES["Group (15 Riders on Sena 50S / 60S / Spider)"]
    end

    C6_2 <-->|4-Wire USB Backbone (Opus HD 24k / Vocoder)| DSP
    DSP <-->|4-Wire USB Backbone (Opus HD 24k / Vocoder)| C6_1
```

### 10.1 The 5 Compressed Audio Slots & 3.0 Mbps USB-Host Architecture
Rather than transmitting uncompressed raw PCM, OpenMotorBridge uses **pure compressed audio codecs**:
* **Codecs:** **Opus HD 24k** ($24\dots 32\,\text{kbps}$) for crystal-clear group mesh and downlink music, and **AMBE+2 / Codec2 / Opus Voice ($6\dots 8\,\text{kbps}$)** for 446 MHz PMR/DMR radio traffic.
* **5 Deterministic Audio Slots Across the System:**
  1. `Slot 1: Driver Voice Up` (Rider helmet microphone via Bluetooth 5.1 HFP 1.8 to `FSC-BT802 U13`)
  2. `Slot 2: Pillion Voice Up` (Pillion helmet microphone via Bluetooth 5.1 HFP 1.8 to `FSC-BT802 U14`)
  3. `Slot 3: Pod 1 Gateway Audio Down/Up` (Sena Mesh 3.0 stream over Branch 2)
  4. `Slot 4: Pod 2 Gateway Audio Down/Up` (OMM Tri-Band / Cardo DMC stream over Branch 3)
  5. `Slot 5: Media / Navigation Down` (Smartphone music & navigation via `FSC-BT802 U9`)
* **WCH CH554E USB Host & UART Bridge (`PCBA 03`):**
  The docked OMM module is polled by the on-board `CH554E` host (`U7`) via USB Full-Speed. Audio flows over a **3.0 Mbps UART bridge** (`CH554_UART_TX/RX` on GPIO 20/21) into the ESP32-C6 (`U1`), which packs them into 10 ms backbone frames (`USB_PKT_AUDIO_STREAM_UP/DOWN`).
* **Bus Utilization:** All 5 audio streams occupy **less than 8% of the USB 2.0 bandwidth**—zero bottlenecks, zero jitter, and $< 0.2\,\text{ms}$ transport latency.

### 10.2 Rider vs. Pillion Dynamics: Wind Asymmetry & Private Cabin Whisper
1. **Wireless Helmet Topology:**
   Rider and pillion helmets connect 100% wirelessly via Bluetooth 5.1 to the dedicated Feasycom `FSC-BT802` transceivers (`U13` and `U14`) on the Central Box. The saddlebag pods (Bays 1 & 2) are **general bike gateways** with **no static mapping to rider or pillion**.
2. **Acoustic Wind Asymmetry:**
   * The **rider** faces direct wind pressure and turbulence from the windscreen ($\approx 70\dots 85\,\text{dBA}$). The Central Box DSP compensates dynamically via the Knowles MEMS acoustic sensor on the Front Node and adaptive spectral filtering.
   * The **pillion** sits protected in the laminar slipstream of the rider with minimal wind noise. The Central Box maintains separate VAD (Voice Activity Detection) instances for each headset to prevent clipping or overdriving.
3. **Private Cabin Whisper (Pillion Whisper Mode via PTT):**
   * When the pillion presses their PTT button (on helmet or luggage grab handle), the DSP immediately activates Private Cabin Whisper:
     - Pillion speech is **routed exclusively and privately into the rider's helmet**.
     - Outbound transmission to the external group mesh (Sena, Cardo, OMM) is **completely muted**—confidential remarks stay on the motorcycle!
     - In the rider's headset, the external group mesh is ducked by **$-12\,\text{dB}$** for effortless speech clarity.
4. **Spatial Panning (3D Soundstage in Helmet):**
   * **External Public Radio (PMR446 / DMR):** Panned asymmetrically left ($70\,\% \text{Left} / 30\,\% \text{Right}$).
   * **Local Intercom Mesh (OMM 2.4G / Sena / Cardo):** Panned center ($50/50$).
   * **Downlink Music:** Continuous background on Slot 5, ducked by **$-18\,\text{dB}$** upon incoming speech.
   * The rider intuitively identifies who is speaking by directional hearing alone.

---

## 11. Hardware Comparison Matrix: OMM 2.4 GHz vs. OMM 446 vs. OEM

| Feature | OEM Systems (Sena Spider / Cardo Edge) | OMM 2.4 GHz HD-Mesh (`PCBA 09`) | OMM 446 PMR/DMR Radio (`PCBA 10`) |
| :--- | :--- | :--- | :--- |
| **Primary Purpose** | Interoperability with legacy brands | Open-source HD group mesh | Universal public radio interoperability |
| **RF Frequency** | $2.4\,\text{GHz}$ (ISM) | $2.4\,\text{GHz}$ (Wi-Fi 6 / 802.15.4) | **$446.0\dots 446.2\,\text{MHz}$ (PMR446)** |
| **Protocol** | Proprietary (Sena Mesh 2/3, Cardo DMC) | **Standard: 6LoWPAN / IPv6 Multicast** | **Standard: Analog FM + DMR Tier I** |
| **RF Power Output** | $100\,\text{mW}$ ($+20\,\text{dBm}$) | $100\,\text{mW}$ ($+20\,\text{dBm}$) | **$200\,\text{mW}$ (Helmet) / $500\,\text{mW}$ (Bike)** |
| **Range** | $800\dots 1200\,\text{m}$ per hop | $400\dots 800\,\text{m}$ (Mesh-Relay) | **$1.5\dots 6.0\,\text{km}$ (Narrowband)** |
| **Third-Party Devices** | Strictly brand-locked | OMM nodes & ESP32-C6 devices | **All PMR446 & DMR handhelds!** |
| **Audio Quality** | Wideband HD ($16\dots 24\,\text{kHz}$) | **Opus HD ($24\,\text{kHz}$, $< 18\,\text{ms}$)** | Analog voice ($3\,\text{kHz}$) / DMR AMBE+2 |
| **Connectors & Audio** | Proprietary terminal pins / cradle | **IP67 USB-C (Charge/DFU/Pod) + 6-Pin JST-SH J_HELMET (Helmet Audio/PTT, 0V DC) + SMA Coax** | **IP67 USB-C (Charge/DFU/Pod) + 6-Pin JST-SH J_HELMET (Helmet Audio/PTT, 0V DC) + SMA Coax** |
| **Antenna Options** | Internal fixed antenna | **38 mm Stubby (Helmet, Default) / External Bike Antenna (Pod)** | **48 mm Stubby (Helmet, Default) / External Bike Antenna (Pod)** |
| **Form Factor** | Brand-specific, incompatible | **ECE 22.06 UCS ($68 \times 36 \times 16.0\,\text{mm}$)** | **ECE 22.06 UCS ($68 \times 36 \times 16.0\,\text{mm}$)** |
| **Fasteners** | Glued or plastic clip tabs | **4x DIN 934 M2 captive hex nuts** | **4x DIN 934 M2 captive hex nuts** |
| **Serviceability & Battery** | E-waste upon battery degradation | **100% repairable, 1000 mAh LiPo (`BAT1` under `J1`)** | **100% repairable, 1000 mAh LiPo (`BAT1` under `J1`)** |
