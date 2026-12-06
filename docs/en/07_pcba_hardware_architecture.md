# 07 - Hardware Architecture & Board Lineup (v10.0)

This document serves as the **authoritative hardware specification for all active board assemblies (`PCBA 01`, `03`, `05`, `05B`, `07`, `08`, `09`, `10`)** of the OpenMotorBridge system (v10.0 Standardized Node Architecture), detailing layer stackups, controlled impedance classes, zoning concepts, and complete pinout tables.

> 📋 **Complete Pinout, Sub-Chip & Connector Reference Tables (SSOT):** All machine-generated MCU pinouts, sub-chip matrices, and connector tables from `data/pcba_pinouts.json` are maintained in **[Appendix A – PCBA Pinouts](appendix/A_pcba_pinouts.md)**.

---

## 1. Overview of the v10.0 Hardware Lineup

OpenMotorBridge v10.0 replaces the legacy experimental UWB wireless backbone with a heavy-duty, shielded **4-wire automotive backbone** (`VCC_BUS` 12V/PD, `USB_D-`, `USB_D+`, `GND`). This provides all nodes (saddlebag pods and front node) with **massive charging power (up to 60W USB-PD)** and **rock-solid native USB 2.0 data throughput** simultaneously -- completely impervious to RF shadowing from wet rain suits, soaked luggage, or aluminum panniers.

```
+----------------------------------------------------------------------------------------+
|                     OPENMOTORBRIDGE v10.0 HARDWARE LINEUP                              |
+-------+-------------------------------+---------------+---------+----------------------+
| Assy  | Name & Function               | PCB Outline   | Layers  | Key ICs / Components |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 01**| **Central Box Main Controller**| 85 x 55 mm    | 4 Layer | ESP32-S31-WROOM-1U, USB2517I,|
|       | (Under-Seat, Audio/UPS/PD)    | (77x47 mm M2.5)| (ENIG)  | 3x FSC-BT802 BT 5.1 (U9/13/14),|
|       | Dual-Power: 12V & USB-C Service|               |         | LM5164-Q1, LM66100 Ideal-Diode,|
|       | Vertical SMD (Micro-Lock Plus)|               |         | Quad eFuse U12, SX1262 LoRa,  |
|       | Triple-FSC-BT802 Symmetrical  |               |         | BMI270 IMU, CAN-FD Transceiver |
|       |                                |               |         | ANT1 LoRa U.FL, Onboard Ceramic|
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 03**| **Satellite Pod Interface**   | 42 x 48 mm    | 4 Layer | ESP32-C6, ES8388,    |
|       | (Intercom Pod 1 & 2 Tub Floor| (36x42 mm M2.5| (ENIG)  | 4-Wire Bus, SW3516   |
|       | In-Bag 30W USB-PD Charge Port | 2-Sided SMT   |         | 30W PD, J_AUDIO_PWR  |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 05**| **Universal Front Node**      | 82 x 50 mm    | 4 Layer | ESP32-S31-WROOM-1U, ESP32-C5, |
|       | (Cockpit Riser Hub, GNSS/Sens)| (4x M2.5)     | (ENIG)  | 5 GHz Wi-Fi 6, BT802,|
|       | 4-Wire Bus (Zero Tank Lift!)  |               |         | 60W Power, Knowles   |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 05B**| **Glovebox Hub (Archived)**   | 50 x 20 mm    | 2 Layer | *Historically archived* (rep-|
|       | (4-Port Media & Power-Inject) | (2x M2.5)     | (ENIG)  | laced by 30W Qi puck & USB-C; |
|       | Harley Skyline OS Upstream    | 2-Sided SMT   |         | eliminated in v10.5+)         |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 05C**| **Symmetrical Mirror Pod**    | 18.25 x 14 mm | 2 Layer | 2x Amber BSD LED,    |
|       | (2x Identical for Left/Right  | (M8/M10 Stud) | (ENIG)  | IP67 Tactile Sw (B), |
|       | 100% Software-Defined Gestures)| 2-Sided SMT  |         | TVS ESD, JST-GH 4P   |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 05D**| **Env & GNSS Sensor Puck**    | 34 x 34 mm    | 4 Layer | u-blox SAM-M10Q,     |
|       | (Snap-On Basket for FrontNode)| (Snap-Fit)    | (ENIG)  | TMP117, OPT3001,     |
|       | I2C/UART/1PPS Env & GNSS      | 100% SMT      |         | JST-GH 8P In (SM08B) |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 07**| **2-in-1 LoRa Smart-Keyfob**  | 38 x 19 mm    | 4 Layer | ESP32-C3FH4 RISC-V,   |
|       | (Silent Pager, N52 Key & Qi)  | (Pocket M2)   | (ENIG)  | SX1262 LoRa, BQ51050B |
|       | Opens Pod Slide-in Lid Latch  |               |         | 9mm Piezo Buzzer, Qi  |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 08**| **Radar 2.0 Sub-MCU & Wings** | 115 x 65 mm   | 2 Layer | ESP32-C3/C5 Sub-MCU, |
|       | (Wheeltec 77GHz & V2X Patch)  | (Wing M3)     | (ENIG)  | Wheeltec MR20 (AoP), |
|       | 12V & Bus Hardwire Link       |               |         | 36x WS2812B, JST-GH  |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 09**| **OMM 2.4 GHz UCS Intercom**  | 60 x 30 mm    | 4 Layer | ESP32-C6 + PICO-V3-02,|
|       | (ECE 22.06 Standalone & Pod)  | (UCS M2)      | (ENIG)  | Shared PCB (U3 DNP), |
|       | Native Digital USB Audio UAC  |               |         | BQ24075, ES8388, 1Ah |
+-------+-------------------------------+---------------+---------+----------------------+
| **PCBA 10**| **OMM 446 MHz UCS Intercom**  | 60 x 30 mm    | 4 Layer | NiceRF DMR818S (2W), |
|       | (DMR Tier I/II & PMR446 FM)   | (UCS M2)      | (ENIG)  | ESP32-C6, PICO-V3-02,|
|       | Dual-Mode PMR/DMR via USB-Audio| (UCS M2)     | (ENIG)  | BQ24075, ES8388, J3  |
+-------+-------------------------------+---------------+---------+----------------------+
```

### 1.1 Breakdown by System Component
1. **Core Assemblies (Standard on Every Motorcycle):**
   * **`PCBA 01` (Central Box Main Controller):** Central under-seat compute hub for power management, UPS, DSP audio mixing, dual Bluetooth headsets, LoRa mesh, and USB Hub coordination. Equipped with **Dual-Power Input** (12V vehicle power via Molex Micro-Lock Plus `J1` / Deutsch DTM-6 bulkhead or 5V USB-C Service Port `J3` via TI LM66100 ideal-diode OR-ing for benchtop flashing without a 12V lab power supply) and **vertical SMD headers (Pointing UP)** (Vehicle Power `J1`, 4-channel periphery bus `J6` Micro-Lock Plus 16-Pin, UPS battery `J5`, spare USB `J7`, USB-C `J3`).
   * **`PCBA 03` (Satellite Pod Interface Board):** Universal interface board mounted on the floor of both saddlebag pods (Pod 1 & Pod 2). Provides an integrated USB-C fast-charging port (up to 30W/60W) directly inside the bag and connects Sena, Cardo, or OMM losslessly to the 4-wire bus.
   * **`PCBA 05` (Universal Front Node):** Cockpit module at the handlebar riser for Multi-GNSS (SAM-M10Q), ram-air environmental sensing, ambient microphone, and Qi accessory power. Connected via the 4-wire backbone routed through the Harley wire caddy (**ZERO tank lifting required!**).
   * **`PCBA 05B` (Symmetrical Under-Perch Mirror Pods):** Two identical boards clamped under the mirror perch studs (Left & Right) for bilateral Blind Spot Detection (BSD amber LEDs) and software-defined thumb switches (PTT, Voice Assistant, 1-Click Hazard Pin Drop for Waze, Cam-Tags, SOS).
2. **Peripheral & Extension Modules:**
   * **`PCBA 07` (2-in-1 LoRa Smart-Keyfob & Silent Pager):** Wearable silent pager keyfob for 4.5 km alert range, N52 magnetic key for contactless release of the pod slide-in lid, and Qi inductive charging.
   * **`PCBA 08` (Radar 2.0 Sub-MCU & Warning Wings):** Tail module featuring 77-GHz mmWave sensor (AoP), autonomous collision strobe, and 5.9 GHz V2X uplink, hardwired via 12V and UART.
   * **`PCBA 09` / `PCBA 10` (OMM UCS Intercom Modules):** Standalone ECE 22.06 modules for helmets or plug-in audio engines in the saddlebag pods with dedicated ES8388 audio codec / I2S audio and USB-DFU/CDC telemetry.
3. **Retired Assemblies (Architecture Consolidation v10.0):**
   * **`PCBA 02` (Former Pod Base Board):** Completely eliminated. The pod housing is a monocoque with slide-in lid and dry-flap; `PCBA 03` rests directly on dampers at the housing floor.
   * **`PCBA 04` (Rear Pod 3):** Completely eliminated; LoRa resides on `PCBA 01`, GNSS on `PCBA 05`.
   * **`PCBA 06` (MagSafe Frame Dock Board):** Replaced by standard COTS 4-pin IP67 magnetic breakaway couplers.
   * **Qorvo DW3110 UWB Transceiver:** Retired across all boards in favor of the robust 4-wire automotive backbone with native USB 2.0 data and WebUSB flashing.

---

## 2. JLCPCB 4-Layer Stackup & Controlled Impedances (JLC04161H-7628)

All 4-layer boards (`PCBA 01` and `PCBA 05`) utilize the identical, strictly impedance-controlled stackup:

```
+-------------------------------------------------------------+
| Layer 1 (F.Cu - Top): High-Speed Signals, USB-Diff, Parts   |  (35 µm / 1 oz Cu)
+-------------------------------------------------------------+
| -- Prepreg 7628 (Dielectric, Er = 4.4, Thickness 0.2 mm) -- |
+-------------------------------------------------------------+
| Layer 2 (In1.Cu): Continuous Ground Plane (GND_PWR / AGND)  |  (17.5 µm Standard)
+-------------------------------------------------------------+
| -- FR4 Core (Isolation Core, Thickness 1.0 mm) ------------ |
+-------------------------------------------------------------+
| Layer 3 (In2.Cu): Power Planes (VCC_3V3, VCC_5V, VBUS)      |  (17.5 µm Standard)
+-------------------------------------------------------------+
| -- Prepreg 7628 (Dielectric, Er = 4.4, Thickness 0.2 mm) -- |
+-------------------------------------------------------------+
| Layer 4 (B.Cu - Bottom): Secondary Routing, Ground Shield   |  (35 µm / 1 oz Cu)
+-------------------------------------------------------------+
```

### 2.1 Standardized Net Classes
* **`Default`:** Trace width $0.20\,\text{mm}$, clearance $0.20\,\text{mm}$ (logic signals, GPIOs).
* **`Power_5V_12V`:** Trace width $0.60\,\text{mm}$ (current capability up to $2.2\,\text{A}$ at $\Delta T < 10\,^\circ\text{C}$).
* **`RF_50R`:** Trace width $0.35\,\text{mm}$, coplanar gap $0.20\,\text{mm}$ to ground (50 Ohm characteristic impedance for 868 MHz LoRa and 5.9 GHz V2X).
* **`USB_90R_DIFF`:** Trace width $0.20\,\text{mm}$, differential pair spacing $0.15\,\text{mm}$ ($90\,\Omega \pm 10\,\%$ differential impedance for USB 2.0 High-Speed 480 Mbps).
* **`Audio_Sensitive`:** Trace width $0.25\,\text{mm}$, clearance $0.30\,\text{mm}$ (shielded by flanking ground guard traces).

---

## 3. PCBA 01: Central Box Main Controller (`openmotorbridge_central_box`)

![PCBA 01 Central Box Main Controller Top 3D](../images/pcba/pcba01_central_box_3d.png)
*Figure 7.1a: KiCad 3D Render of Central Box Host PCB Top (PCBA 01, 85 x 55 mm, 4 Layers) featuring ESP32-S31-WROOM-1U, Microchip USB2517I 7-Port Hub, 3x Feasycom FSC-BT802 BT 5.1 Audio Modules (U9, U13, U14), LM5164-Q1 100V Buck, BQ24075 UPS Charger U4, Quad eFuse U12, SX1262 LoRa 868/869 MHz, and vertical SMD connectors (J1, J6, J5, J4, J7, J3) pointing UP.*

![PCBA 01 Central Box Main Controller Bottom 3D](../images/pcba/pcba01_central_box_bottom_3d.png)
*Figure 7.1b: KiCad 3D Render of Central Box Host PCB Bottom featuring Hirose DM3D MicroSD Push-Pull Slot (4-Bit SDIO), TI LM66100 Ideal-Diode OR-ing Circuit for Dual-Power (12V vehicle power vs. USB-C 5V Service), BMI270 6-Axis IMU, and TCAN334G CAN-FD Transceiver.*

![PCBA 01 Central Box Layout Overview](../images/pcba/pcba01_layout_v10.svg)
*Figure 7.1c: Vector-based component placement and routing layout of PCBA 01 (v10.0 Dual-Rail Monocoque Slide-In Standard).*

### 3.1 Board Specifications & Stackup
* **Dimensions:** $85.0 \times 55.0\,\text{mm}$ (Outer contour with 4x M2.5 mounting holes, $77.0 \times 47.0\,\text{mm}$ grid spacing, fully compatible with the Dual-Rail Slide-In chassis).
* **Layer Stackup:** 4 Layers FR-4 High-TG150 ($1.6\,\text{mm}$ overall thickness, $35\,\mu\text{m}$ Cu on outer layers L1/L4, $17.5\,\mu\text{m}$ on inner planes L2/L3, ENIG gold finish, impedance-controlled stackup JLCPCB JLC04161H-7628).
* **Dual-Power Input Circuitry:**
  * **12V Vehicle Power (Primary):** Molex Micro-Lock Plus 1.25mm 6-Pin vertical header `J1` (connected via internal silicone harness to the external Deutsch DTM04-6P bulkhead connector), fully reverse-polarity and surge-protected, backed by automotive eFuses.
  * **USB-C Service & Flash Port (`J3`):** 16-Pin USB-C Receptacle featuring a Texas Instruments `LM66100` Ideal Diode (`D3`) for ultra-low forward drop OR-ing (Vehicle 12V vs. USB 5V VBUS). Enables complete benchtop development, WebUSB/DFU flashing, and sensor calibration using any standard USB-C power source without requiring an external 12V lab power supply.
* **Compact Vertical SMD Headers (Pointing UP):**
  * All internal connectors are surface-mounted vertical headers pointing upward into the housing's overhead wiring trough. This eliminates sharp wire bends around the PCB edges and allows the PCBA to slide in and out of the enclosure without mechanical resistance.
* **Top-Layer Components (F.Cu):**
  * **Main Compute Hub (`U2`):** Espressif `ESP32-S31-WROOM-1U` (Dual-Core RISC-V @ 320 MHz with 128-bit SIMD AI Engine for on-device voice/audio filtering, 16 MB Flash, 8 MB Octal-PSRAM, external U.FL RF connector) handling system management, FreeRTOS DSP audio mixing, central geometric BLE Master (handlebar controls, saddlebag OEM adapters, action cams, keyfob, TPMS), and CAN-FD management.
  * **Industrial USB 2.0 Hub Controller (`U8`):** Microchip `USB2517I-JZX` (QFN-64, $-40\,^\circ\text{C}\dots+85\,^\circ\text{C}$ automotive rating) 7-Port High-Speed 480 Mbps Hub with 24.000 MHz crystal `Y2`. Interconnects Front Node, Pod 1, Pod 2, Radar, Helmet Audio, ESP32, and Service Port synchronously.
  * **Dedicated Triple Bluetooth 5.1 Audio Modules (`U9`, `U13`, `U14`):** **3x Feasycom `FSC-BT802`** (Qualcomm CSR8670, Bluetooth 5.1 Dual-Mode Audio Modules, 100% identical parts) with onboard ceramic antennas for Smartphone A2DP Sink / HFP 1.8 voice return (`U9`), Rider Helmet Audio & Mic Uplink (`U13`), and Pillion Audio & Mic Uplink (`U14`), coupled purely digitally via I2S (no analog codec on `PCBA 01`).
  * **Automotive Power Stage (`U1`):** Texas Instruments `LM5164-Q1` synchronous 100V buck converter (delivers `VCC_5V` from 12V–72V vehicle supply).
  * **LiPo Charger & Power-Path PMIC (`U4`):** Texas Instruments `BQ24075RGTR` (VQFN-16 3x3mm) with Dynamic Power Path Management (DPPM). Automatically charges the internal 2,200 mAh flat LiPo cell (`J5`) from `VCC_5V` (LM5164-Q1 or USB-C `J3`) at 1.0 A (`R16`), monitors cell temperature via NTC (`J5` Pin 3) and buffers starter crank voltage dips (down to 6.5V) and ignition-off rundowns seamlessly in $< 10\,\mu\text{s}$ on `VCC_SYS` (feeding the 3.3V ultra-low-noise LDO `U11` `TPS7A0533`).
  * **System LDO (`U11`):** Texas Instruments `TPS7A0533` ultra-low-noise LDO (supplies `VCC_3V3` glitch-free from `VCC_SYS` for ESP32-S31, SX1262 LoRa, and sensors).
  * **Quad Automotive eFuse Smart Switch (`U12`):** Texas Instruments `TPS4H160-Q1` HTSSOP-28 4-channel solid-state load switch (`IN1..IN4 = GPIO 53/35/40/42`, Rev 10.1 SSOT) providing dedicated current limiting, telemetry, and fault isolation for all 4 periphery branches (Front, Pod 1, Pod 2, Radar).
  * **Long-Range Telemetry (`U10`):** Semtech `SX1262` LoRa Transceiver (868/869 MHz; `+14 dBm` on CH1–3 per ETSI `h1.4`, `+22 dBm` on CH4 `869.525 MHz` per ETSI `h1.6`) with U.FL connector `ANT1` linked to the Taoglas FXP895 antenna embedded in the lid.
  * **Status & Interface Controls:** WS2812B RGB Smart-LED `D1`, pairing tactile switch `SW1`, plus vertical connectors `J1` (Power/CAN 6P), `J6` (Periphery Bus 16P), `J5` (UPS Battery 4P), `J7` (Spare USB 4P), and `J3` (USB-C 16P).
* **Bottom-Layer Components (B.Cu):**
  * **MicroSD Socket (`J2`):** Hirose `DM3D-SF` push-pull MicroSD card holder (4-Bit High-Speed SDIO: `CLK=55, CMD=59, DAT0..3=58/50/51/52`) positioned at the front edge for tool-free card swapping.
  * **6-Axis Motion Sensor (`U5`):** Bosch `BMI270` ultra-low-power IMU (I2C) for wake-on-motion theft surveillance and crash logging.
  * **CAN-FD Transceiver (`U6`):** Texas Instruments `TCAN334G` 5 Mbps CAN-FD transceiver (SOIC-8).
  * **Ideal Diode Circuit (`D3`):** Texas Instruments `LM66100` (SOT-23-6) for reverse-current-free Dual-Power OR-ing.
  * **System LDO (`U11`):** Texas Instruments `TPS7A0533` 3.3V ultra-low-noise LDO for clean system and sensor rails. *(Note: An analog ES8388 codec is permanently retired on PCBA 01 — pure digital I2S hub).*

---

### 3.2 PCB Connectors & Exact Pinout Tables

> 📋 **PCBA 01 Connector Pinouts:** See [Appendix A – PCBA 01](appendix/A_pcba_pinouts.md#pcba-01) *(auto-generated from `data/pcba_pinouts.json`)*.

*Status LED note:* Status indication uses the onboard **WS2812B RGB LED (`D1`)** next to USB-C `J3` (via a $\varnothing 3.2\,\text{mm}$ PMMA lightpipe in the front wall); the legacy external `J4` header has been retired.
+---------------------------------------------------------------------------------------------------------------+
| CARD SLOT J2: HIROSE DM3D-SF PUSH-PULL MICROSD SOCKET (4-BIT SDIO)                                            |
+-----+----------------+--------------------------+---------------------+---------------------------------------+
| Pin | Signal Name    | Signal Type / Level      | Connected to        | Function & Specification              |
+-----+----------------+--------------------------+---------------------+---------------------------------------+
|  1  | SD_DAT2        | Digital I/O (3.3V SDIO)  | ESP32-S31 (Pin 34)  | SDIO Data Line 2 (10k Pull-Up)        |
|  2  | SD_DAT3        | Digital I/O (3.3V SDIO)  | ESP32-S31 (Pin 38)  | SDIO Data Line 3 / Card Select        |
|  3  | SD_CMD         | Digital I/O (3.3V SDIO)  | ESP32-S31 (Pin 36)  | SDIO Command / Response Line          |
|  4  | VCC_3V3        | Power In (+3.3V DC)      | 3.3V LDO Rail       | MicroSD Power Supply (100nF+10µF)     |
|  5  | SD_CLK         | Digital Out (Clock)      | ESP32-S31 (Pin 35)  | SDIO Bus Clock (up to 40 MHz)         |
|  6  | GND_PWR        | Ground (0V)              | GND_PWR Plane       | Supply Ground                         |
|  7  | SD_DAT0        | Digital I/O (3.3V SDIO)  | ESP32-S31 (Pin 37)  | SDIO Data Line 0                      |
|  8  | SD_DAT1        | Digital I/O (3.3V SDIO)  | ESP32-S31 (Pin 33)  | SDIO Data Line 1                      |
|  9  | SD_CD          | Digital In (Active Low)  | ESP32-S31 (Pin 39)  | Card Detect Switch (Card Inserted)    |
| SH  | GND_PWR        | Enclosure Shield         | GND_PWR Plane       | 3x Ground Retention Pads (SH1-SH3)    |
+-----+----------------+--------------------------+---------------------+---------------------------------------+
```

---

### 3.3 Sub-Chips & Peripheral Components (USB2517I, 3x FSC-BT802, SX1262, TCAN334G)

> 📋 **PCBA 01 Sub-Chip Tables:** See [Appendix A – PCBA 01](appendix/A_pcba_pinouts.md#pcba-01) *(auto-generated from `data/pcba_pinouts.json`)*.

### 3.4 Microchip USB2517I-JZX 7-Port Hub Architecture (`U8`)

---

### 3.4 Feasycom `FSC-BT802` Bluetooth 5.1 Triple-Transceiver (`U9`, `U13`, `U14`)

The **3× Feasycom `FSC-BT802`** (Qualcomm CSR8670) Bluetooth 5.1 audio modules placed on the Central Box are 100% identical parts. They cleanly separate the wireless radio domains and stream pure digital I2S:
* **`U9` (Smartphone Link):** A2DP Sink (aptX/AAC/SBC), HFP 1.8 low-latency voice return (< 20 ms latency) for phone calls & Siri/Google Assistant, and AVRCP 1.6 handlebar controls.
* **`U13` (Rider Helmet):** A2DP Source (aptX LL / AAC / SBC) and HFP 1.8 helmet microphone uplink.
* **`U14` (Pillion Helmet):** A2DP Source (aptX/SBC secondary stream) and HFP 1.8 helmet microphone uplink.

---

### 3.5 Quad Automotive Smart High-Side Switch (`U12`)

The integrated 4-channel High-Side Smart Switch (TI TPS4H160-Q1 in HTSSOP-28 package) protects the 12V periphery branches against cable short circuits, reverse polarity, and overload. Control inputs IN1–IN4 (Pins 3–6) are tied to `VCC_3V3` via hardware pull-up (autonomous powering as soon as the 3.3V rail is up; cold starts and sequenced peripheral enables take place at the protocol/node level):

---

### 3.6 ESP32-S31-WROOM-1U (`U2`) Complete Pinout Matrix

> 📋 **PCBA 01 MCU Pinout Matrix:** See [Appendix A – PCBA 01](appendix/A_pcba_pinouts.md#pcba-01) *(auto-generated from `data/pcba_pinouts.json`)*.

---

### 3.7 System-Wide RF Architecture, Frequency Isolation & Geometric BLE Master

In OpenMotorBridge v10.0, wireless communication is strictly partitioned by **RF physics, geometric center of mass, and frequency isolation**:

```
+---------------------------------------------------------------------------------------------------------------+
|                            GEOMETRIC MOTORCYCLE WIRELESS TOPOLOGY (v10.0)                                     |
+---------------------------------------------------------------------------------------------------------------+
|                                    [ HANDLEBAR / COCKPIT: FRONT NODE ]                                        |
|                                       • 5 GHz / 6 GHz Wi-Fi (C5 / E22)                                        |
|                                       • Wireless Android Auto / Apple CarPlay (10 cm)                         |
|                                       • High-Speed Dashcam Video-Sync & PWA Webserver                         |
|                                       • Freed from BLE (zero channel saturation!)                             |
|                                                       ▲                                                       |
|                                                       │  Cable 2 Branch 1: USB 2.0 High-Speed                 |
|                                                       │  (480 Mbps) + 12V 60W (Micro-Lock Plus 16P)           |
|                                                       ▼                                                       |
|     [ POD 1 LEFT: 50 cm ]               [ CENTRAL BOX: GEOMETRIC CENTER OF MASS ]       [ POD 2 RIGHT: 50 cm ]|
|  • OEM-Adapter (Sena Mesh)           • ESP32-S31 BLE-Master: Johanson Ceramic (ANT3) • OEM-Adapter (Cardo Edge)|
|  • In-Bag Charging Electronics       • Aggregates BLE: Controls, Cams, Keyfob, TPMS  • In-Bag Charging         |
|                                      • 3x Feasycom FSC-BT802 (BT 5.1): Symmetrical Audio Modules                |
|                                      • SX1262 LoRa: 868/869 MHz Swarm & SOS (U.FL ANT1)                        |
|                                      • S31 Wi-Fi: DISABLED IN NORMAL RIDE (Zero Jam)                          |
|                                                       ▲                                                       |
|                                                       │  Cable 2 Branch 4: USB 2.0 High-Speed                 |
|                                                       │  (480 Mbps) + 12V 1.5A (Micro-Lock Plus 16P)          |
|                                                       ▼                                                       |
|                                           [ REAR: RADAR NODE ]                                                |
|                                       • ESP32-C5 Sub-MCU with 5.9 GHz V2X (RX-only)                           |
|                                       • Wheeltec MR20 Radar & 36-LED Halo                                     |
|                                       • 100% Wired Data Transmission to Central Box                           |
+---------------------------------------------------------------------------------------------------------------+
```

1. **Central Box (PCBA 01) as Geometric BLE Master & Triple-Antenna Architecture:**
   * **Symmetrical Proximity:** Positioned on the battery bridge under the seat, the Central Box maintains an identical short distance of ~ $50\,\text{cm}$ to both saddlebag pods, ~ $90\,\text{cm}$ to handlebar controls, and ~ $30\,\text{cm}$ to the rider.
   * **Strict RF Isolation:**
     - **`ANT1` (U.FL, Taoglas FXP895, 868/869 MHz):** External monocoque lid antenna for the `SX1262` LoRa transceiver (theft sentry, Long-Term Storage, & convoy emergency recovery).
     - **3x Onboard 2.4 GHz Ceramic Antennas:** Dedicated to the three Feasycom `FSC-BT802` modules (`U9`, `U13`, `U14`), delivering physical channel isolation for phone and helmet links.
     - **`ANT3` (SMD Ceramic Chip, Johanson 2450AT18D0100, $3.2 \times 1.6\,\text{mm}$):** On-board at left PCB edge at $(X = 117.8\,\text{mm}, Y = 88.25\,\text{mm}, \text{rot} = 180^\circ)$ with feed pad facing inward and $>65\,\text{mm}$ separation from `ANT1`. Driven by `ESP32-S31` BLE 5.x for near-field vehicle controls without external pigtail clutter.
   * **Deterministic Event Parsing:** All control and sensor events (OEM adapter PTT signals from both pods, BMW WonderWheel / handlebar buttons, action cam triggers, smart keyfob proximity, and tire pressure TPMS) feed directly via BLE into the `ESP32-S31` state machine, eliminating USB bus forwarding latencies.
   * **Wi-Fi Inactive in Ride Mode:** The internal 2.4 GHz Wi-Fi transceiver of the `ESP32-S31` remains disabled during ride mode, completely eliminating co-channel interference with the adjacent Feasycom `FSC-BT802` audio modules.
2. **Front Node (PCBA 05 v10) as Cockpit Wi-Fi & Infotainment Specialist:**
   * **Strict Frequency Separation (5 GHz):** The Front Node runs its smartphone/cloud uplink on 5 GHz Wi-Fi 6 (`ESP32-C5-WROOM-1U`). Because this frequency is physically isolated from the 2.4 GHz Central Box band, helmet Bluetooth audio and cockpit Wi-Fi coexist with zero packet collisions.
   * **Line-of-Sight to Smartphone:** Short distance to the docked smartphone enables fast ride and telemetry downloads, plus direct bike navigation audio capture via the FSC-BT802 transceiver.
   * **Zero BLE Contention:** The Front Node does not manage any BLE connections.
3. **Radar Node (PCBA 08 v10) with 5.9 GHz C-ITS / V2X (ESP32-C5):**
   * The `ESP32-C5` runs in 802.11p OCB promiscuous mode (ETSI ITS-G5 on 5.9 GHz, channels 176/180) to capture unencrypted Car-to-X broadcasts (architecture analogous to *OpenTrafficMap* / *CITS-to-go*):
     - **SPATEM / SPaT & GLOSA:** Live traffic light phase countdowns (remaining red/green time in seconds) and Green Light Optimal Speed Advisory (GLOSA) for green-wave riding displayed in cockpit OLEDs or HUD.
     - **CAM & DENM:** Early detection of approaching emergency vehicles (siren priority), public transit, road hazard zones, queue tails, and breakdown vehicles.
   * All data streams (Wheeltec MR20 radar clusters, C-ITS telemetry, and 36-LED halo triggers) sync 100% hardwired over the shielded Micro-Lock Plus USB harness (Cable 2 Branch 4, USB 2.0 @ 480 Mbps) to the Central Box.

---

---

## 4. Intercom Pod Enclosure & Retirement of PCBA 02

In OpenMotorBridge v10.0, the legacy cartridge bay system is completely superseded:
1. **Monolithic Pod Housing with Slide-in Lid:** The housing remains permanently inside the saddlebag. The slide-in lid self-latches upon insertion and releases contact-free using the N52 magnet in the Smart-Keyfob (`PCBA 07`).
2. **Intermediate Dry-Flap Splash Guard:** A protective EPDM/silicone flap hermetically shields the underlying `PCBA 03` board from dripping water when the luggage is opened.
3. **4-Wire Backbone & Magnetic Breakaway Dock:** Interconnection uses a 4-wire shielded cable (12V vehicle power, GND, USB 2.0 D+/D-), separating non-destructively at the saddlebag rim via an IP67 4-pin magnetic breakaway coupling.

---

## 5. PCBA 03: Satellite Pod Interface Board (`openmotorbridge_pod_interface`)

![PCBA 03 Satellite Pod Board Top 3D](../images/pcba/pcba03_pod_cartridge_3d.png)
*Figure 7.3a: KiCad 3D view of the Satellite Pod Interface Board (PCBA 03, 42 x 48 mm) with ESP32-C6 Host MCU, SW3516 30W USB-PD charging controller, ES8388 audio codec, segregated bulkhead bus input & USB-C harness header, and rearward intercom and mechatronic headers.*

### 5.1 Board Specifications & Architecture
* **Dimensions:** $42.0 \times 48.0\,\text{mm}$ (4x M2.5 mounting holes on $36.0 \times 42.0\,\text{mm}$ pattern with vibration dampeners directly on the saddlebag pod floor).
  * **Length in X ($42.0\,\text{mm}$):** Strictly constrained towards the front (utilizing only the space gained by eliminating the legacy cassette faceplate). The entire volume behind the board remains 100% reserved for OEM cradles (Cardo Air-Mount, Sena SPIDER cradle, OMM) and the 15–85 mm actuator slide bracket.
  * **Width in Y ($48.0\,\text{mm}$):** Fully utilizes the clear width of the pod cavity ($63\,\text{mm}$) and actuator bracket ($54\,\text{mm}$). More than doubles the PCB area ($2016\,\text{mm}^2$ vs. legacy $875\,\text{mm}^2$), providing massive unbroken GND planes and relaxing the 4-layer routing.
* **Layer Stackup:** 4 Layers FR-4 High-TG150 ($1.6\,\text{mm}$ thickness, continuous GND plane L2, Power plane L3, ENIG gold finish).
* **Eliminated Legacy Overhead (Area Cleanup):**
  * **DW3110 UWB Subsystem:** IC `U2`, 38.4 MHz crystal `Y1`, U.FL socket `ANT_UWB`, and RF keepouts eliminated without replacement.
  * **4-Pin SWD Header (`J_PROG`):** Eliminated completely; ESP32-C6 features integrated USB-Serial/JTAG peripheral for flashing and DFU directly over USB.
  * **Blade-Slot Contacts (`J_DC_IN` / `PAD1`, `PAD2`):** Legacy 10 mm drawer contacts removed.
* **4-Pin Bus Input (`J_BUS` / 4-Pin JST-GH 1.25mm SMD):**
  * Located at the **lower left bulkhead edge** (exact position of former blade slot).
  * Direct, straight cable route (< 15 mm) to the saddlebag wall grommet without bend loops.
  * Carries the 4 conductors from the Central Box: `VCC_BUS` (+12V...+20V vehicle power / PD, fused 30W), `GND`, `USB_D+`, `USB_D-`.
* **Integrated 30W USB-PD Charging Zone & Chassis Socket Header (`J_USB_OUT` / 4-Pin JST-GH 1.25mm SMD):**
  * **Controller:** Ismartware `SW3516` or Injoinic `IP6538` (QFN-32, $5 \times 5\,\text{mm}$) synchronous step-down converter with integrated USB-PD 3.0 / PPS / QC4+ protocol controller and $7 \times 7\,\text{mm}$ shielded power inductor ($10\,\mu\text{H}$).
  * **Header `J_USB_OUT`:** Located at the **upper left bulkhead edge**.
* **Bulkhead Internal Headers & Enclosure Port Arrangement:**
  * **Short Bulkhead Wall Receptacle Layout (Port A & Port B):** Both external bulkhead ports are horizontally centered ($Y = 35.0\,\text{mm}$) and stacked vertically:
    * **Port A (Bus Socket):** Positioned above centerline at $Z = 26.5\,\text{mm}$ (with M8 protective collar / sealed cable gland to Central Box).
    * **Port B (USB-C Fast-Charge Receptacle):** Positioned below centerline at $Z = 11.5\,\text{mm}$ (with $7.0\,\text{mm}$ recessed plug-well for flush waterproof TPU sealing cap).
  * **Internal Silicone Pigtail Harnesses:** Connections from PCBA 03 to the bulkhead ports run through short, ultra-flexible 4-conductor silicone ribbon cables from headers `J_BUS` and `J_USB_OUT`. All insertion, pull, and leverage forces are absorbed 100% by the monolithic PA12 enclosure wall – the PCB remains completely free of mechanical strain!
  * **100% Bilateral Symmetry Guarantee (Left = Right):** Because both saddlebag pods are oriented identically at their bulkhead end-walls, the USB-C charging port remains ergonomically identical on both vehicle sides.
* **Rearward Interfaces (Facing right into the equipment chamber):**
  * **`J_AUDIO_PWR` (8-Pin JST-SH 1.0mm, top-right):** Direct connection to the OEM intercom harness (Sena, Cardo, OMM, Midland).
  * **`J_ACT` (8-Pin JST-SH 1.0mm, bottom-right):** Direct connection to up to 4 actuator channels (mini push-pull solenoids / micro-servos on the universal slide bracket `012_universal_actuator_slide_bracket.scad`).
  * **Advantage:** Spatial separation between Audio (top) and Actuators (bottom) prevents inductive switching spikes from coupling into sensitive analog audio lines. Both harnesses route backwards in parallel – zero cable crossings over the PCB!
* **Communication, Power & Audio ICs:**
  * `U1`: Espressif `ESP32-C6-MINI-1U` RISC-V MCU for charge monitoring, codec control, actuators, and USB audio bridge.
  * `U_PD`: Ismartware `SW3516` (QFN-32, $5 \times 5\,\text{mm}$) synchronous 30W USB-PD 3.0 / PPS / QC4+ step-down controller with $7 \times 7\,\text{mm}$ shielded power inductor `L_PD` ($10\,\mu\text{H}$) and 1210 solid polymer filter capacitors.
  * `U3`: Everest Semi `ES8388` 24-Bit / 48 kHz low-noise audio codec.
  * `U4`: TI `TS5A3159DBVR` analog/digital audio switch for automatic detection of analog OEM headsets vs. digital OMM modules via Pin 6 (`OMM_DETECT`).
  * `Q1..Q4`: 4x N-channel power MOSFETs (`AO3400A`, 30V/4A) with 4x flyback diodes (`1N4148WS`, D1..D4) for 4 independent actuator driver channels.
  * `F1`: 1812 SMD Polyfuse (PPTC) for protected 5V actuator and peripheral supply (`VCC_5V_PROT`).

### 5.2 External Connectors & Interfaces (J_BUS, J_USB_OUT, J_ACT, J_AUDIO_PWR)

> 📋 **PCBA 03 Connector Pinouts:** See [Appendix A – PCBA 03](appendix/A_pcba_pinouts.md#pcba-03) *(auto-generated from `data/pcba_pinouts.json`)*.

### 5.3 Sub-Chips & Peripheral Components (CH554E, TS5A23157, ES8388)

> 📋 **PCBA 03 Sub-Chip Tables:** See [Appendix A – PCBA 03](appendix/A_pcba_pinouts.md#pcba-03) *(auto-generated from `data/pcba_pinouts.json`)*.

### 5.4 ESP32-C6-MINI-1U (`U1`) Complete Pinout Matrix

> 📋 **PCBA 03 MCU Pinout Matrix:** See [Appendix A – PCBA 03](appendix/A_pcba_pinouts.md#pcba-03) *(auto-generated from `data/pcba_pinouts.json`)*.

### 5.5 Hardware & Protocol Switching (`J4` / `U4` / `U7`)

1. **Dual-Mode Switch Logic (`U4`, TS5A23157):**
   - `OMM_DETECT` drives both select inputs (`1IN`, `2IN`) of the SPDT switch `U4`.
   - **Idle / Analog OEM Headset:** When no OMM module is inserted, the onboard $100\,\text{k}\Omega$ pull-up `R9` holds `OMM_DETECT` HIGH ($3.3\,\text{V}$), routing `POD_IO_DP_L`/`POD_IO_DM_R` to the ES8388 (`U3`) analog line inputs.
   - **OMM Module Inserted (`PCBA 09` / `PCBA 10`):** Pin 6 is strapped to GND inside the harness/module, pulling `OMM_DETECT` LOW ($0\,\text{V}$) and switching `U4` directly to the `CH554E` USB-Host data pair (`OMM_USB_DP`/`OMM_USB_DM`).
2. **Dedicated USB Host Bridge (`U7`, WCH CH554E @ 3.0 Mbps UART):**
   - Because `ESP32-C6` (`U1`) uses its sole USB peripheral as a Device towards the Central Box (`PCBA 01`), `CH554E` acts as an autonomous USB 2.0 Full-Speed Host for the OMM module over a 3.0 Mbps full-duplex UART link (`GPIO 20`/`GPIO 21`).
   - All 5 concurrent compressed audio streams (Mesh Voice Opus 24k, PMR/DMR Voice, Mesh Stereo Music, Helmet Mic TX, Master Mix Downlink) total only $\approx 180\,\text{kbps}$ ($7.5\,\%$ bus load at 3.0 Mbps), leaving $>90\,\%$ headroom for jitter and bus DFU.
   - Complete pinouts for `J1` (`J_BUS`), `J2` (`J_USB_OUT`), `J3` (`J_ACT`), and `J4` (`J_AUDIO_PWR`) are maintained in [Appendix A – PCBA 03](appendix/A_pcba_pinouts.md#pcba-03).

---

## 6. PCBA 04: Rear Pod 3 Transceiver (Retired without Replacement)

The rear transceiver board `PCBA 04` and its enclosure are completely eliminated:
* The Semtech SX1262 LoRa transceiver operates directly on the Central Box (`PCBA 01`).
* The u-blox SAM-M10Q GNSS module operates in the ram-air scoop of the Front Node (`PCBA 05`).

---

## 7. PCBA 05: Universal Front Node (`openmotorbridge_front_node`)

![PCBA 05 Universal Front Node Top 3D](../images/pcba/pcba05_front_node_3d.png)
*Figure 7.5a: KiCad 3D view of the Universal Front Node Top (PCBA 05, 82 x 50 mm) featuring the ESP32-S31-WROOM-1U Host MCU (native 480 Mbps USB HS PHY, 2.4 GHz SoftAP via onboard U.FL), top-side U.FL `ANT1` for the bottom-mounted ESP32-C5-WROOM-1U-N8R8T2 5 GHz Wi-Fi 6 Co-Processor (4-bit SDIO / ESP-Hosted), Feasycom FSC-BT802 CSR8670 Navi/SkylineOS Audio Bridge (`ANT3`), modular Sensor Puck interface, Knowles SPH0645 MEMS acoustic sensor, 60W Power Engine (SW3526 QFN-24 30W USB-PD, TPS54302 5V Buck, TPS1H100 Aux Switch, SMBJ36CA TVS), and modular JST automotive connectors.*

### 7.1 Board Specifications & v10 Dual-Chip Architecture (ESP32-S31 + ESP32-C5)
* **Dimensions:** $82.0 \times 50.0\,\text{mm}$ with 4x M2.5 mounting holes ($75.0 \times 43.0\,\text{mm}$ hole pitch, enclosure footprint $98 \times 68 \times 25\,\text{mm}$ in sealed IP68 monocoque housing at handlebar riser).
* **Layer Stackup:** 4 Layers FR-4 High-TG150 ($1.6\,\text{mm}$, ENIG gold finish, impedance-controlled 50 $\Omega$ single-ended / 90 $\Omega$ differential USB & SDIO).
* **Host Microcontroller (`U1`, ESP32-S31-WROOM-1U):**
  * Dual-Core RISC-V processor clocked up to 320 MHz, AI-SIMD pipeline, and native High-Speed USB 2.0 PHY (480 Mbps).
  * **2.4 GHz Vehicle SoftAP for Cockpit Navis:** The internal 2.4 GHz radio of `ESP32-S31-WROOM-1U` uses the module's **onboard U.FL jack** to host a low-power cockpit Wi-Fi SoftAP (`OMB-Vehicle-2.4G`, $+2\,\text{dBm}$) for cockpit GPS units (BMW Navigator V/VI, Garmin Zūmo), forwarding traffic via NAPT over the 4-bit SDIO bus to the `ESP32-C5-WROOM-1U` 5 GHz uplink.
  * Native 480 Mbps USB connection directly via connector `J1` (4-wire automotive backbone to Central Box `PCBA 01`) for bus-wide flashing, DFU, telemetry, and GPX cloud sync.
* **Wireless Companion Radio (`U9`, ESP32-C5-WROOM-1U-N8R8T2 on `B.Cu`):**
  * Dedicated **5 GHz Wi-Fi 6 (802.11ax, 1T1R)** transceiver (~60 Mbps net throughput) in a 32-pin SMD module ($18.0 \times 21.2 \times 3.3\,\text{mm}$) mounted on the bottom layer (`B.Cu`).
  * **Top-Side U.FL Antenna Jack (`ANT1`):** The `-T2` variant routes the 5 GHz RF port through module pin 31 (`ANT2` / `WIFI_5G_RF_ANT`) via a controlled-impedance via to top-side Hirose U.FL connector `ANT1` on the north edge (`F.Cu`), allowing clean pigtail routing into the lid.
  * High-speed link to host MCU `ESP32-S31` via a 4-bit SDIO bus (`ESP-Hosted`: `SDIO_CLK`, `SDIO_CMD`, `SDIO_D0..D3`, `C5_IRQ`, `C5_EN` with R4/C29 RC delay).
  * **Strict 5 GHz Frequency Isolation:** Smartphone hotspot uplink and cloud telemetry operate exclusively on 5 GHz, guaranteeing zero co-channel interference with the Central Box 3× `FSC-BT802` / S31 Bluetooth links.
* **Infotainment Audio Bridge (`U2`, Feasycom FSC-BT802 / CSR8670):**
  * Dedicated Bluetooth 5.1 dual-mode audio subsystem for glitch-free wireless pairing to motorcycle headunits / cockpit GPS (Harley-Davidson SkylineOS / Boom! Box GTS / Garmin).
  * Digital I2S audio bus (`BT_I2S_BCLK`, `BT_I2S_WS`, `BT_I2S_DOUT`, `BT_I2S_DIN`) routed directly to host MCU `ESP32-S31` (`U1`) for bidirectional streaming (navigation prompts, music, microphone).
  * AT-command UART control link (`BT_UART_TX`, `BT_UART_RX`) connected to `ESP32-S31` GPIO 43/44 for automated profile switching and status monitoring.
  * Ceramic chip antenna (`ANT3`, Johanson `2450AT18A100` via `BT_RF_ANT`) for compact cockpit near-field pairing.
* **Automotive Backbone Connection (`J1`, Branch 1):** Shielded 4-wire cable from Central Box (12V-20V vehicle power, GND, USB 2.0 D+/D-) routed through the Harley backbone wire caddy (**ZERO tank lifting required!**).
* **60W Power Engine (Power Master):**
  * Low-Dropout Reverse Polarity Protection (`Q3`, AO3401A P-channel MOSFET with R19/R20 100k gate divider) & 36V TVS diode (`D4`, SMBJ36CA): Replaces lossy Schottky diodes to minimize input drop to < 5 mV ($R_{\text{DS(on)}} \le 25\,\text{m}\Omega$). Guarantees that under 5V USB workshop bench-boot mode (central USB-C service port J3 on PCBA 01), full ~4.95V to 5.00V is delivered to the TPS54302, reliably staying well above its UVLO shutdown threshold (typ. 4.30V, max. 4.50V).
  * TPS54302 Synchronous Buck Converter (`U3`): Regulates clean +5V (up to 3A) for cockpit peripherals, mirror pods, and WS2812B LEDs.
  * SW3526 QFN-24 Fast-Charge Buck Controller (`U5` on `B.Cu`, incl. `C27` 100nF BST, `C28` 1uF VDRV, `R21` 13k PSET): Up to 30W USB-PD (PPS, QC4+, AFC, FCP) for driver smartphone fast charging via `J4`.
  * TLV75533P Low-Noise LDO (`U7`): Dedicated +3.3V system rail for ESP32-S31, ESP32-C5, and onboard sensors.
  * TPS1H100 Smart High-Side Switch (`Q2`): Switched 12V high-side output (`J_AUX_LIGHT`) for auxiliary light pods or heated grips.
* **Modular Sensor-Puck ("Basket") Interface (`J_SENSOR_EXT` / `J6` / 8-Pin JST-GH):**
  * Routes power rails (`3V3`, `GND`), I2C bus (`SCL`, `SDA`), and dedicated GNSS hardware signals (`TIMEPULSE` 1PPS, `GNSS_TXD`, `GNSS_RXD`, `GNSS_RESET_N`) to the snap-on sensor cradle ([`sensor_puck_environmental.scad`](../../hardware/cad/scad/04_front_node/parts/sensor_puck_environmental.scad)).
  * Integrates u-blox SAM-M10Q Multi-GNSS, TI TMP117 precision thermometer, and OPT3001 light sensor (Knowles I2S MEMS microphone remains directly protected on the underside of PCBA 05).
  * Snaps directly onto the Front Node on bikes; unclips for remote mounting on car/van windshields via 1.5m extension lead.
* **Peripheral Ports & Enclosure Interfaces (100% Modular JST-GH SMD Horizontal Receptacles):**
  * **South Flank / Cockpit Wall (facing handlebars / rider, Y = 116.50 mm in KiCad / Y = 0 mm in enclosure, 3x oval ports $11.0 \times 5.5\,\text{mm}$):**
    * **`CKPT 1` (Right on enclosure, center $X = 33.50\,\text{mm}$):**
      * `J3` (JST-GH 4P, $X_{\text{rel}} = 19.73\,\text{mm}$, enclosure $X = 27.73\,\text{mm}$): Right Mirror Pod ([`PCBA 05C`](#73-pcba-05c-ultra-compact-bilateral-symmetric-under-perch-mirror-pod-board-openmotorbridge_mirror_pod)) (BSD Amber LED + Switch).
      * `J11` (JST-GH 4P, $X_{\text{rel}} = 31.24\,\text{mm}$, enclosure $X = 39.24\,\text{mm}$): Right Cockpit Speaker Corner Pod Display (I2C Bus + 3.3V + GND).
    * **`SENSOR` (Center on enclosure, center $X = 53.25\,\text{mm}$):**
      * `J6` (JST-GH 8P, $X_{\text{rel}} = 45.25\,\text{mm}$, enclosure $X = 53.25\,\text{mm}$): Environmental & GNSS Sensor Puck ([`PCBA 05D`](#74-pcba-05d-snap-on-sensor-puck-openmotorbridge_sensor_puck)) upward into snap cradle.
    * **`CKPT 2` (Left on enclosure, center $X = 73.00\,\text{mm}$):**
      * `J9` (JST-GH 4P, $X_{\text{rel}} = 59.26\,\text{mm}$, enclosure $X = 67.26\,\text{mm}$): Left Cockpit Speaker Corner Pod Display (I2C Bus + 3.3V + GND).
      * `J2` (JST-GH 4P, $X_{\text{rel}} = 70.77\,\text{mm}$, enclosure $X = 78.77\,\text{mm}$): Left Mirror Pod ([`PCBA 05C`](#73-pcba-05c-ultra-compact-bilateral-symmetric-under-perch-mirror-pod-board-openmotorbridge_mirror_pod)) (BSD Amber LED + Switch).
    * **Software-Defined Cockpit Ports:** The assignment of `CKPT 1` and `CKPT 2` to the left or right handlebar side is **100% freely configurable in firmware** (1-click swap in WebUI or automatic setup wizard *"Please press left mirror button"*). This **completely eliminates crossing cables at the handlebar riser**.
  * **North Flank / Vehicle & Accessory Wall (facing forward / downward, Y = 73.35 mm in KiCad / Y = 68 mm in enclosure):**
    * **`MAIN` (Enclosure center $X = 34.30\,\text{mm}$, Oval Port $11.0 \times 5.5\,\text{mm}$):**
      * `J1` (JST-GH 4P, $X_{\text{rel}} = 19.73\,\text{mm}$, enclosure $X = 27.73\,\text{mm}$): 4-wire automotive backbone (12V vehicle power, GND, USB 2.0 D+/D- to Central Box).
      * `J4` (JST-GH 6P, $X_{\text{rel}} = 32.85\,\text{mm}$, enclosure $X = 40.85\,\text{mm}$): Universal Cockpit & Glovebox fast-charging line (30W USB-PD via SW3526, CC1/CC2, 5V aux).
    * **`AUX 12V` (Enclosure center $X = 63.35\,\text{mm}$, Mini Port $6.5 \times 4.5\,\text{mm}$):**
      * `J7` (JST-GH 2P, $X_{\text{rel}} = 55.35\,\text{mm}$, enclosure $X = 63.35\,\text{mm}$): Switched 12V high-side output (up to 2.5 A / 30 W, `TPS1H100`) for auxiliary lights or heated grips.
    * **`NAV 12V` (Enclosure center $X = 71.48\,\text{mm}$, Mini Port $6.5 \times 4.5\,\text{mm}$):**
      * `J10` (JST-GH 2P, $X_{\text{rel}} = 63.48\,\text{mm}$, enclosure $X = 71.48\,\text{mm}$): Permanent 12V / 15W cockpit power feed for Garmin Zūmo XT2 / Tread / Chigee AIO-5 / Carpuride.
    * **`CAM 5V` (Enclosure center $X = 79.60\,\text{mm}$, Mini Port $6.5 \times 4.5\,\text{mm}$):**
      * `J8` (JST-GH 2P, $X_{\text{rel}} = 71.60\,\text{mm}$, enclosure $X = 79.60\,\text{mm}$): Filtered 5V / 10W power feed for GoPro / Insta360 action cams at handlebars.

---

### 7.1.1 Port Matrix & Deployment Scenarios

| Enclosure Port | PCB Header | Specification / Signal | Label | Scenario A: Touring (Skyline OS / GTS & Glovebox) | Scenario B: Universal (RKS, GS/GSA, Low Rider ST, Naked) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Cockpit Right** | `J3` | JST-GH 4P (5V, BSD LED, Switch, GND) | `CKPT 1` | **Active:** Right Mirror Pod ([`PCBA 05C`](#73-pcba-05c-ultra-compact-bilateral-symmetric-under-perch-mirror-pod-board-openmotorbridge_mirror_pod)) | **Active:** Right Mirror Pod ([`PCBA 05C`](#73-pcba-05c-ultra-compact-bilateral-symmetric-under-perch-mirror-pod-board-openmotorbridge_mirror_pod)) |
| **Cockpit Right** | `J11` | JST-GH 4P (3.3V, GND, I2C SCL/SDA) | `CKPT 1` | **Active:** Speaker Corner Display Right | **Blanking Plug** (no fairing speakers) |
| **Cockpit Center**| `J6` | JST-GH 8P (3.3V, GND, I2C, 1PPS, UART, RST)| `SENSOR` | **Active:** Sensor Puck ([`PCBA 05D`](#74-pcba-05d-snap-on-sensor-puck-openmotorbridge_sensor_puck)) snapped top | **Active:** Sensor Puck ([`PCBA 05D`](#74-pcba-05d-snap-on-sensor-puck-openmotorbridge_sensor_puck)) snapped top |
| **Cockpit Left** | `J9` | JST-GH 4P (3.3V, GND, I2C SCL/SDA) | `CKPT 2` | **Active:** Speaker Corner Display Left | **Blanking Plug** (no fairing speakers) |
| **Cockpit Left** | `J2` | JST-GH 4P (5V, BSD LED, Switch, GND) | `CKPT 2` | **Active:** Left Mirror Pod ([`PCBA 05C`](#73-pcba-05c-ultra-compact-bilateral-symmetric-under-perch-mirror-pod-board-openmotorbridge_mirror_pod)) | **Active:** Left Mirror Pod ([`PCBA 05C`](#73-pcba-05c-ultra-compact-bilateral-symmetric-under-perch-mirror-pod-board-openmotorbridge_mirror_pod)) |
| **Vehicle West** | `J1` | JST-GH 4P (12V-20V, GND, USB HS D+/D-)| `MAIN` | **ALWAYS Active:** 4-wire lifeline from Central Box [`PCBA 01`](#1-pcba-01-zentralbox-main-controller) | **ALWAYS Active:** 4-wire lifeline from Central Box [`PCBA 01`](#1-pcba-01-zentralbox-main-controller) |
| **Vehicle West** | `J4` | JST-GH 6P (30W PD, CC1/CC2, 5V Aux)| `MAIN` | **Active:** Fast-charging line to glovebox Qi puck / USB-C | **Active:** Fast-charging line to handlebar QuadLock Wireless Head / USB-C |
| **Vehicle Center**| `J5` | JST-GH 4P (5V gated, USB DN2 D+/D-) | `DONGLE` | **Blanking Plug** | **ONLY active** with aftermarket display; else **Blanking Plug** |
| **Vehicle East 1**| `J7` | JST-GH 2P (12V switched, max 2.5A) | `AUX 12V`| **Optional:** Auxiliary lights or **Mini Blanking Plug** | **Optional:** Auxiliary lights or **Mini Blanking Plug** |
| **Vehicle East 2**| `J10` | JST-GH 2P (12V continuous, max 1.5A)| `NAV 12V`| **Mini Blanking Plug:** Factory display (Skyline OS / GTS) active | **Active:** 12V power for Garmin Zūmo XT2 / Chigee AIO-5 |
| **Vehicle East 3**| `J8` | JST-GH 2P (5V BC1.2 DCP, max 2.0A) | `CAM 5V` | **Mini Blanking Plug:** On action-cam ride plugged with mini cable seal | **Mini Blanking Plug:** On action-cam ride plugged with mini cable seal |

> [!IMPORTANT]
> **Poka-Yoke Overvoltage Protection & Port Identification:**
> To reliably prevent accidental destruction of sensitive 5V peripherals (action cams) by plugging into 12V ports, all openings in the HP MJF PA12 enclosure are **recessed 0.5 mm deep and indelibly embossed with voltage and function** (`CAM 5V`, `NAV 12V`, `AUX 12V`, `DONGLE`, `MAIN`, `CKPT 1`, `SENSOR`, `CKPT 2`). In addition, all TPU blanking plugs and cable seals feature raised text abbreviations (`CAM`, `NAV`, `AUX`, `DONGLE`).

---

### 7.1.2 ESP32-S31-WROOM-1U (`U1`) Complete Pinout Matrix on PCBA 05

> 📋 **PCBA 05 MCU Pinout Matrix:** See [Appendix A – PCBA 05](appendix/A_pcba_pinouts.md#pcba-05) *(auto-generated from `data/pcba_pinouts.json`)*.

### 7.1.4 External Connectors & Interfaces (J1..J11)

> 📋 **PCBA 05 Connector Pinouts:** See [Appendix A – PCBA 05](appendix/A_pcba_pinouts.md#pcba-05) *(auto-generated from `data/pcba_pinouts.json`)*.

### 7.1.5 Sub-Chips & Peripherals (Feasycom FSC-BT802)

> 📋 **PCBA 05 Sub-Chip Tables:** See [Appendix A – PCBA 05](appendix/A_pcba_pinouts.md#pcba-05) *(auto-generated from `data/pcba_pinouts.json`)*.

### 7.1.3 Single-Chip Bluetooth 5.1 Architecture (FSC-BT802 / CSR8670)

> [!NOTE]
> **Architecture Upgrade to Single-Chip Bluetooth Transceiver:**  
> The legacy auxiliary MCU `U10` (ESP32-C3FH4) and USB hub `U2` (`USB2514Bi`) were completely removed and consolidated on `PCBA 05`. Infotainment, headset, and speaker audio streaming to Harley-Davidson SkylineOS / Boom! Box is now handled directly and wirelessly via the **Feasycom FSC-BT802** (Qualcomm CSR8670 dual-mode BT 5.1 audio transceiver, `U2`) paired with onboard ceramic chip antenna `ANT3` (`Johanson 2450AT18A100`).

#### 7.1.3 Header J4 Pinout: Glovebox Qi Charging & Aux Power (JST-GH 1.25mm 6-Pin Horizontal)
Connects the Universal Front Node (`PCBA 05`) to the glovebox / handlebar via a 6-conductor shielded automotive harness (modular connector for magnetic Qi / QuadLock puck or direct wired USB-C charging):

| Pin | Signal Name | Type | Level / Current | Function & Description |
| :-: | :--- | :---: | :---: | :--- |
| **1** | `VBUS_PD1_OUT` | Power Out | 5V / 9V / 12V / 15V / 20V (up to 30W) | USB Power Delivery & BC1.2 fast-charge rail from SW3526 (`U5`) |
| **2** | `GND` | Power | 0 V / Return | Power ground for USB-PD fast charging path |
| **3** | `USB_DN1_CC1` | Analog/Dig | $0\,\text{V} - 5.5\,\text{V}$ | Configuration Channel 1 for native USB-PD / BC1.2 contract negotiation |
| **4** | `USB_DN1_CC2` | Analog/Dig | $0\,\text{V} - 5.5\,\text{V}$ | Configuration Channel 2 for native USB-PD / BC1.2 contract negotiation |
| **5** | `VCC_5V` | Power Out | $5.0\,\text{V} \pm 2\,\%$ (max. 3.0A) | Clean 5V system rail from TPS54302 (`U3`) for non-PD legacy accessories |
| **6** | `GND` | Power | 0 V / Logic GND | Common signal and return ground |
| **MP**| `SHIELD` | Shield | Chassis GND / PE | 360° braided shield termination & strain relief (SMD retention solder tabs) |

#### 7.1.4 Header J6 Pinout: Sensor Puck Lifeline (`J_SENSOR_EXT`, JST-GH 1.25mm 8-Pin Horizontal)
Connects the Universal Front Node (`PCBA 05`) directly to the Environmental & GNSS Sensor Puck (`PCBA 05D`) via an 8-conductor shielded cable:

| Pin | Signal Name | Type | Level / Current | Function & Description |
| :-: | :--- | :---: | :---: | :--- |
| **1** | `VCC_3V3` | Power Out | $3.3\,\text{V} \pm 2\,\%$ (max. 300 mA) | Regulated system rail for SAM-M10Q, TMP117, and OPT3001 |
| **2** | `GND` | Power | 0 V / System Ground | Signal and RF return ground (direct ground plane tie) |
| **3** | `I2C_SDA` | Bidi Open-Drain | $0\,\text{V} - 3.3\,\text{V}$ | I2C Data Bus (SAM-M10Q DDC `0x42`, OPT3001 `0x44`, TMP117 `0x48`) from ESP32-S31 GPIO17 |
| **4** | `I2C_SCL` | Out Open-Drain | $0\,\text{V} - 3.3\,\text{V}$ (400 kHz) | I2C Clock Bus (Fast-Mode) from ESP32-S31 GPIO18 |
| **5** | `GNSS_TIMEPULSE` | Digital In | $0\,\text{V} - 3.3\,\text{V}$ | High-precision 1PPS hardware time synchronization pulse from SAM-M10Q to ESP32-S31 GPIO4 |
| **6** | `GNSS_TXD` | Digital In | $0\,\text{V} - 3.3\,\text{V}$ (UART) | High-speed serial telemetry stream (NMEA-0183 / UBX binary) from SAM-M10Q TXD to ESP32-S31 GPIO5 RX |
| **7** | `GNSS_RXD` | Digital Out | $0\,\text{V} - 3.3\,\text{V}$ (UART) | Serial control and configuration channel from ESP32-S31 GPIO10 TX to SAM-M10Q RXD |
| **8** | `GNSS_RESET_N` | Digital Out | $0\,\text{V} - 3.3\,\text{V}$ | Hardware reset line (Active-Low, 10k pull-up R3 on puck) from ESP32-S31 GPIO11 to SAM-M10Q RESET_N |
| **MP**| `SHIELD` | Shield | Chassis Ground / PE | Cable braided shield & mechanical strain relief (SMD tabs) |

---

### 7.2 PCBA 05B: Glovebox Hub (Archived / Retired)

> [!NOTE]
> `PCBA 05B` and external CarPlay/AA dongles have been retired as of v10.5+. Cockpit/glovebox power is supplied directly via `PCBA 05` `J4` (30W USB-PD Qi puck & USB-C).

---

### 7.3 PCBA 05C: Ultra-Compact Bilateral-Symmetric Under-Perch Mirror Pod Board (`openmotorbridge_mirror_pod`)

![PCBA 05C Mirror Pod 3D](../images/pcba/pcba05c_mirror_pod_3d.png)
*Figure 7.5e: 3D CAD view of the ultra-compact, bilateral-symmetric Under-Perch Mirror Pod (PCBA 05C, 18.25 x 14.0 mm, double-sided Z-stacked SMT) with dual amber BSD blind-spot warning LEDs (LED1/LED2 symmetrically above and below the M2 fastener at X=15.0 mm), bottom-side IP67-sealed tactile microswitch (Omron B3SL-1002P on B.Cu at X=9.0 mm), and horizontal JST-GH 4-pin SMD receptacle on the inboard short edge (X=3.5 mm).*

![PCBA 05C Mirror Pod Top View](../images/pcba/pcba05c_mirror_pod_top.png)
*Figure 7.5f: Component placement top view of PCBA 05C with TVS diode D1, debounce capacitor C1, and independent ballast resistors R1/R2 for maximum fault tolerance and bright sunlight visibility.*

#### 7.3.1 Technical Board Specifications & Components
* **Dimensions:** $18.25 \times 14.0\,\text{mm}$ (43% shorter via Z-stacking), 2 Layers FR4 High-TG150 ($1.6\,\text{mm}$, ENIG gold finish).
* **Bilateral-Symmetric Universal Design:** The PCB is mathematically and mechanically 100% symmetric along its central longitudinal axis ($Y = 7.0\,\text{mm}$). Consequently, **a single manufactured PCB variant serves both Left and Right mirror perches**. When mirroring the enclosure (`mirror([0, 1, 0])`), the end connector, central M2 screw boss, and bottom-mounted tactile button remain in identical positions on the $Y=0$ axis, while the dual synchronous LEDs simply swap top and bottom positions.
* **Form Factor:** Double-sided Z-stacked SMT (`F.Cu` & `B.Cu`), tailored for [`under_perch_mirror_pod.scad`](../../hardware/cad/scad/05_accessories/under_perch_mirror_pod.scad).
* **Components:**
  * **Dual `LED1` & `LED2` (Amber BSD Blind-Spot Warning LEDs on `F.Cu`):** Twin high-power SMD LEDs (1206, 590 nm amber, 120° viewing angle) located symmetrically above ($X = 15.0\,\text{mm}, Y = 11.2\,\text{mm}$) and below ($X = 15.0\,\text{mm}, Y = 2.8\,\text{mm}$) the M2 mounting hole (`H1` at $X = 15.0\,\text{mm}, Y = 7.0\,\text{mm}$), illuminating through the $38^\circ$ stadium diffuser lens for doubled lumen output in direct sunlight.
  * **`SW1` (Tactile Thumb Microswitch on `B.Cu`):** IP67-sealed tactile microswitch (Omron B3SL-1002P, centered on the bottom layer at $X = 9.0\,\text{mm}, Y = 7.0\,\text{mm}$) with crisp 300g actuation force for positive glove operation.
  * **Debouncing & ESD Protection:** 100 nF RC filter (`C1` at $X = 9.0\,\text{mm}, Y = 12.0\,\text{mm}$) for hardware debounce and bidirectional TVS diode (`D1`, PESD5V0S1BL at $X = 9.0\,\text{mm}, Y = 2.0\,\text{mm}$) against electrostatic discharge.
  * **Connector (`J1`):** 4-pin JST-GH SMD receptacle (`SM04B-GHS-TB`, 1.25 mm pitch) mounted axially on the short edge at $X = 3.50\,\text{mm}, Y = 7.0\,\text{mm}$ (runs cable cleanly along handlebar).

#### 7.3.2 Pinout of Mirror Pod Header (`J1` / 4-Pin JST-GH)

| Pin | Signal Name | Signal Type | Function & Level |
| :---: | :--- | :---: | :--- |
| **1** | **`VCC_LED`** | Power In (+5V / +12V) | Protected anode supply for blind-spot alert LED |
| **2** | **`BSD_LED_N`** | Cathode (Low-Side) | Switched ground from Front Node MOSFET (radar warning alert) |
| **3** | **`BTN_SIG_N`** | Digital In (Active-Low)| Switch signal to ground, hardware debounced with 100 nF RC filter |
| **4** | **`GND`** | Ground (0V) | Common signal and return ground |

#### 7.3.3 100% Software-Defined Button Mapping via PWA Dashboard
Both buttons are hardware-identical and freely assignable via the PWA dashboard across 5 gesture triggers (`SHORT_CLICK`, `DOUBLE_CLICK`, `TRIPLE_CLICK`, `LONG_PRESS`, `HOLD_GATE`):
* **Left Factory Default:** `HOLD_GATE` $\rightarrow$ PTT Intercom; `TRIPLE_CLICK` $\rightarrow$ Siri/Google Assistant; `DOUBLE_CLICK` $\rightarrow$ Mesh Channel Cycle.
* **Right Factory Default:** `SHORT_CLICK` $\rightarrow$ Action-Cam Highlight Tag (Insta360/GoPro BLE); `LONG_PRESS` $\rightarrow$ Video Record Start/Stop; 3s Hold $\rightarrow$ 868 MHz LoRa Emergency SOS.
* **Bindable Action Catalog:** 1-Click Hazard Pin Drop (Waze/OpenTrafficMap), Radar Acoustic Mute 30s, Garage Door Trigger (Shelly/Home Assistant), Auxiliary Lights, Heated Grips.

---

### 7.4 PCBA 05D: Snap-On Sensor Puck (`openmotorbridge_sensor_puck`)

![PCBA 05D Sensor Puck 3D](../images/pcba/pcba05d_sensor_puck_3d.png)
*Figure 7.5g: 3D CAD view of the snap-on 4-layer Sensor Puck (PCBA 05D, 34 x 34 mm) with u-blox SAM-M10Q patch antenna, thermal double-L isolation slot for TMP117, and horizontal 8-pin JST-GH receptacle.*

![PCBA 05D Sensor Puck Top View](../images/pcba/pcba05d_sensor_puck_top.png)
*Figure 7.5h: Component placement top view of PCBA 05D.*

#### 7.4.1 Technical Board Specifications & Components
* **Dimensions:** $34.0 \times 34.0\,\text{mm}$ with $2.0\,\text{mm}$ corner chamfers, 4 layers FR-4 High-TG150 ($1.6\,\text{mm}$, ENIG gold finish, Layer 2: 100% continuous RF GND plane for GNSS patch, Layer 3: 3.3V power plane).
* **Mounting:** Form-fitted inside custom $38.0 \times 38.0 \times 15.0\,\text{mm}$ snap enclosure ([`sensor_puck_environmental.scad`](../../hardware/cad/scad/04_front_node/parts/sensor_puck_environmental.scad), $34.8 \times 34.8\,\text{mm}$ internal cavity with $0.35\,\text{mm}$ clearance, perimeter snap lid & retention feet) docking directly in upper basket of Front Node lid or remote-mountable at windshield via 1.5m JST-GH cable. The North wall is completely solid (no `J2` cutout), ensuring optimal weather sealing (IP67).
* **Components:**
  * **`U1` (u-blox SAM-M10Q):** Multi-constellation GNSS module (GPS, GLONASS, Galileo, BeiDou) with integrated $15.5 \times 15.5\,\text{mm}$ ceramic patch antenna.
  * **`U2` (TI TMP117AIDRVR):** NIST-traceable digital temperature sensor ($\pm 0.1^\circ\text{C}$ accuracy) isolated on a thermally decoupled PCB tongue via a $0.8\,\text{mm}$ U-slot directly in the laminar frontal intake for black ice detection unaffected by engine waste heat.
  * **`U3` (TI OPT3001DNPR):** Ambient light sensor with human eye spectral response beneath the upper $\varnothing 4.5\,\text{mm}$ optical casing port (lux measurement for auto day/night mode switching in PWA and instrument clusters).
  * **`U4` (Bosch Sensortec BMP390):** High-precision barometric pressure and altimeter sensor in a 10-pin LGA 2x2mm package (I2C address `0x76`) for vertical ascent/descent rates, altitude profiling, and weather trend prediction.
  * **`J1` (Primary In / Lifeline):** 8-pin JST-GH SMD receptacle (`SM08B-GHS-TB`, 1.25 mm pitch) facing east (`+X`) to the Front Node wire harness.
  *(Note on architecture cleanup v10.0: The unused expansion connector `J2` and I2S lines have been retired. In place of `J2`, the Bosch BMP390 altimeter `U4` has been integrated. The 8-pin JST-GH lifeline now provides complete dedicated sensor and GNSS integration: I2C for TMP117, OPT3001 & BMP390, UART TX/RX for high-speed NMEA/UBX telemetry and commands, 1PPS timepulse for microsecond time synchronization, and active-low hardware reset to ESP32-S31 on Front Node. The Knowles SPH0645 I2S MEMS microphone remains sheltered from direct airflow on the underside of `PCBA 05`).*

#### 7.4.2 Pinout of Sensor Puck Primary In (`J1` / 8-Pin JST-GH)

| Pin | Signal Name | Signal Type | Function on PCBA 05D & Bus Behavior |
| :---: | :--- | :---: | :--- |
| **1** | **`VCC_3V3`** | Power (+3.3V) | Regulated system rail (supplies L3 power plane, U1, U2, U3, U4) |
| **2** | **`GND`** | Ground (0V) | Signal and RF ground (direct connection to L2 solid GND plane) |
| **3** | **`I2C_SDA`** | Bidi Open-Drain | I2C data bus (SAM-M10Q DDC addr `0x42`, OPT3001 addr `0x44`, TMP117 addr `0x48`, BMP390 addr `0x76`) |
| **4** | **`I2C_SCL`** | Input Open-Drain | I2C clock bus (400 kHz Fast-Mode from Front Node) |
| **5** | **`GNSS_TIMEPULSE`** | Digital Out | 1PPS hardware time synchronization pulse from SAM-M10Q (Pin 7) |
| **6** | **`GNSS_TXD`** | Digital Out | UART serial telemetry stream (NMEA/UBX) from SAM-M10Q (Pin 13) |
| **7** | **`GNSS_RXD`** | Digital In | UART serial control channel to SAM-M10Q (Pin 14) |
| **8** | **`GNSS_RESET_N`** | Digital In | Active-low hardware reset to SAM-M10Q (Pin 18, 10k pull-up R3 to 3.3V) |
| **MP** | **`GND`** | Shield | Mechanical latch tabs soldered to chassis / GND plane |

---

## 8. PCBA 06: MagSafe Frame Dock (Retired without Replacement)

The separate board `PCBA 06` has been **completely retired without replacement in v10.0**:
* Because the motorcycle pannier disconnect interface carries strictly 2-wire DC power, an **industrial 2-pin magnetic pogo connector (IP68 COTS)** is used instead of a custom PCB.
* Short-circuit protection and overload limiting are handled centrally on `PCBA 01` via the **TI TPS4H160-Q1 Smart Switch**.

---

## 9. PCBA 07: 2-in-1 LoRa Smart-Keyfob (`openmotorbridge_smart_keyfob`)

The PCBA 07 assembly constitutes the electronics core inside the pocket keyfob enclosure (`smart_keyfob_pager.scad`, $58 \times 34 \times 13\,\text{mm}$), overcoming the traditional weaknesses of motorcycle key fobs (exhausted CR2032 coin cells, winter sub-zero failure, and lack of two-way feedback):

![PCBA 07 2-in-1 LoRa Smart-Keyfob](../images/pcba/pcba07_smart_keyfob_3d.png)

*Figure 7.7: 3D board render of the ultra-compact PCBA 07 carrier board ($38.0 \times 19.0\,\text{mm}$, 4-layer FR-4 ENIG) hosting the ESP32-C3FH4 RISC-V MCU (embedded 4MB Flash), Semtech SX1262 LoRa transceiver, TI BQ51050BRHLR all-in-one Qi direct-to-battery charger, CUI 9mm piezo buzzer, and centered 3-element control cluster.*

```
                                PCBA 07 SYSTEM ARCHITECTURE
+----------------------------------------------------------------------------------------+
|                      ESPRESSIF ESP32-C3FH4 RISC-V BLUETOOTH LE 5.0 SoC                 |
| * 32-bit RISC-V core @ 160 MHz * Embedded 4 MB Flash * QFN-32 5x5mm (0.5mm pitch)      |
| * Unified ESP-IDF firmware stack, internal calibrated RTC (zero external 32kHz crystal)|
+--------------+-------------------------+-------------------------+---------------------+
               | SPI                     | Power / LDO             | PWM / GPIO
               v                         v                         v
+---------------------------+ +---------------------+ +----------------------------------+
| SEMTECH SX1262 LoRa       | | TI TPS7A0233 LDO    | | STATUS & ACOUSTICS               |
| * 868 MHz Emergency RX    | | * Ultra-Low-Iq LDO  | | * WS2812B RGB Status LED (D1)    |
| * Up to 4.5 km range      | | * 25 nA Quiescent   | | * CUI CPT-9019S 9mm Piezo 85dBA  |
| * Receives 0xFE packets   | | * 3.3V / 200mA Rail | | * 11mm tactile button separation |
+---------------------------+ +---------------------+ +----------------------------------+
               ^
               | Direct LiPo Battery Bus (VBAT)
+--------------+-------------------------------------------------------------------------+
|                    ALL-IN-ONE QI WIRELESS CHARGING & LIPO SUB-SYSTEM                   |
| * 180-200 mAh 1S LiPo pouch cell with integrated PCM protection board                  |
| * TI BQ51050BRHLR: All-in-one Qi Wireless Receiver & Direct LiPo CC/CV Charger (VQFN-20)|
| * Eliminates separate 5V regulator & charger ICs; direct connection to battery (J1)    |
| * 100% solderless JST-SH connections for battery (J1), USB debug (J2) and Qi coil (J3) |
+----------------------------------------------------------------------------------------+
```

### 9.1 Technical Board Characteristics
* **Dimensions:** $38.0 \times 19.0 \times 1.0\,\text{mm}$ (Ultra-compact 4-layer FR-4, $35\,\mu\text{m}$ Cu, ENIG gold finish, corner radius $R = 3\,\text{mm}$).
* **Core Silicon:**
  * Espressif `ESP32-C3FH4` SoC (32-bit RISC-V @ 160 MHz, Bluetooth Low Energy 5.0, embedded 4 MB SPI Flash, internal LDO decoupling, QFN-32 $5 \times 5\,\text{mm}$, 0.5 mm pitch).
  * Semtech `SX1262` LoRa Transceiver (**868.000 MHz Channel 3**, max `+14 dBm` ETSI `h1.4`, AES-128-GCM, receives emergency alerts up to 4.5 km range).
  * Texas Instruments `BQ51050BRHLR` All-in-One Qi Wireless Receiver & Direct Li-Ion Charger (VQFN-20 $3.5 \times 4.5\,\text{mm}$).
  * Texas Instruments `TPS7A0233PDBVR` Ultra-Low-$I_q$ 3.3V LDO (`U6`, SOT-23-5, $I_q = 25\,\text{nA}$).
  * CUI Devices `CPT-9019S-SMT` 9mm Piezo Buzzer (`LS1`, 85 dBA @ 10 cm, 2.7–4.0 kHz) for penetrating acoustic alert through thick motorcycle leather jackets.
* **Centered 3-Element Control Cluster Ergonomics:**
  * `SW1` (Arm / Disarm): $X = 117.0\,\text{mm}$.
  * `D1` (WS2812B-2020 RGB Status LED): $X = 122.5\,\text{mm}$ – centered precisely between switches beneath PMMA light pipe.
  * `SW2` (Panic / SOS): $X = 128.0\,\text{mm}$.
  * **$11.0\,\text{mm}$ physical tactile separation** prevents accidental trigger while wearing thick gloves; the 9mm buzzer `LS1` is isolated on the right board half ($X = 133.5\,\text{mm}$).
* **100% Solderless Assembly (`J3`, `J1` & `J2`):**
  * The 24–28 mm Qi inductive receiver coil plugs into an ultra-low-profile **2-pin JST-SH SMD header (`J3`, `BM02B-SRSS-TB`, 1.00 mm pitch)** on `B.Cu`.
  * The 180–200 mAh LiPo pouch battery plugs directly into an identical **2-pin JST-SH SMD header (`J1`, `BM02B-SRSS-TB`, 1.00 mm pitch)** on `B.Cu`.
  * The 4-pin **JST-SH SMD header (`J2`, `BM04B-SRSS-TB`, 1.00 mm pitch)** provides the native USB CDC / JTAG programming interface (`VCC_3V3`, `USB_DM`, `USB_DP`, `GND`).

### 9.2 Complete Interface & Pin-Mapping of ESP32-C3FH4 SoC (PCBA 07 `U1`)

> 📋 **PCBA 07 MCU Pinout Matrix:** See [Appendix A – PCBA 07](appendix/A_pcba_pinouts.md#pcba-07) *(auto-generated from `data/pcba_pinouts.json`)*.

### 9.3 Sub-Chips & Peripherals (SX1262 LoRa & BQ51050B Qi Charger)

> 📋 **PCBA 07 Sub-Chip Tables:** See [Appendix A – PCBA 07](appendix/A_pcba_pinouts.md#pcba-07) *(auto-generated from `data/pcba_pinouts.json`)*.

### 9.4 External Connectors (J1 LiPo, J3 Qi Coil)

> 📋 **PCBA 07 Connector Pinouts:** See [Appendix A – PCBA 07](appendix/A_pcba_pinouts.md#pcba-07) *(auto-generated from `data/pcba_pinouts.json`)*.

---

## 10. PCBA 08: 77 GHz mmWave Radar Sub-MCU & Visual Warning Wings (`openmotorbridge_radar_submcu`)

![PCBA 08 Radar 2.0 Sub-MCU & Warning Wings 3D](../images/pcba/pcba08_radar_submcu_3d.png)

*Figure 7.8a: 3D CAD view of the routed PCBA 08 top side (115 x 65 mm) with centered 61 x 51 mm radar aperture for the Wheeltec MR20 horn array and 36x WS2812B-2020 halo warning wing LEDs.*

![PCBA 08 Radar 2.0 Sub-MCU & Warning Wings Bottom 3D](../images/pcba/pcba08_radar_submcu_bottom_3d.png)

*Figure 7.8b: 3D CAD view of the PCBA 08 bottom side -- Right: 12V -> 5V/3.3V TI TPS54302 buck converter and TPS7A0533 LDO power stage; Left: ESP32-C3-WROOM-02U sub-MCU with external U.FL gold port; Bottom: Vertical JST-GH (J1, Bus/12V) and JST-SH (J2, Radar) connectors.*

### 10.1 Technical Board Specifications & Layer Stackup
* **Dimensions:** $115.0 \times 65.0 \times 1.6\,\text{mm}$ ($R = 5.0\,\text{mm}$ corner radii).
* **Central Radar Aperture:** $61.0 \times 51.0\,\text{mm}$ form-fitting aperture for the 77-GHz horn antenna array of the Wheeltec MR20 mmWave radar transceiver.
* **Layer Stackup:** 2-layer FR-4 High-TG150, $1.6\,\text{mm}$ board thickness, $35\,\mu\text{m}$ copper (1 oz), ENIG gold finish (Electroless Nickel Immersion Gold).
* **Fasteners:** 4x M3 mounting holes ($\varnothing 3.2\,\text{mm}$) spaced $107.0 \times 57.0\,\text{mm}$ for direct vibration-damped screw mounting inside the monocoque winged housing ([`radar_mr20_housing.scad`](../../hardware/cad/scad/05_accessories/radar_mr20_housing.scad)).
* **Design Rules:** OMB-v10 standard ($0.127\,\text{mm}$ trace/clearance, $0.25\,\text{mm}$ microvias with $0.15\,\text{mm}$ laser drill, $0.05\,\text{mm}$ annular ring).

### 10.2 Component Placement & Circuit Architecture

1. **Top Layer (`F.Cu`) -- 36-LED Halo Warning Wings (`D1` to `D36`):**
   * 36x ultra-bright **WS2812B-2020** addressable RGB LEDs in compact $2.0 \times 2.0\,\text{mm}$ PLCC-4 packages.
   * **Symmetrical Wing Array:** 18 LEDs along the left wing, 18 LEDs along the right wing.
   * **Clean Daisy-Chain:** Data signal originates at MCU GPIO8 (`WS2812_DATA`) via series resistor to `DIN` of D1, chained via `DOUT` sequentially through D36. Chain termination on D36 Pad 4 is cleanly terminated with `no_connect`.
   * **Solid 5V Power Delivery:** Full-plane 5V copper pour on `F.Cu` guarantees low-IR-drop current delivery up to $1.8\,\text{A}$ during simultaneous white-strobe emergency activation (blind spot / Prio-1 collision alert).

2. **Bottom Layer (`B.Cu`) -- Segregated Power & MCU Architecture:**
   * **Right Side (Integrated 12V Power Stage):**
     - **Texas Instruments TPS54302DDCR (`U3`):** 3A synchronous step-down converter (400 kHz, 4.5V--28V Vin) in SOT-23-6 package. Converts switched 12V vehicle input (`VCC_12V`) at $\approx 92\%$ efficiency to stable $5.0\,\text{V}$ (`VCC_5V`) for the 36 LEDs and radar sensor.
     - **Texas Instruments TPS7A0533PDBVR (`U2`):** Ultra-low-quiescent-current LDO ($I_Q = 1\,\mu\text{A}$) in SOT-23-5 package. Supplies clean, highly stable $3.3\,\text{V}$ (`VCC_3V3`) to the host MCU.
     - **Filtering & Support:** 4.7 µH shielded power choke (`L1`, SMD 4040), $10\,\mu\text{F}$ / 50V ceramic input capacitor (`C_IN1`), $22\,\mu\text{F}$ / 16V output capacitor (`C_OUT1`), and $100\,\text{nF}$ bootstrap capacitor (`C_BOOT`).
   * **Left Side (Sub-MCU & RF Subsystem):**
     - **Espressif ESP32-C5-WROOM-1U (`U1`):** 32-bit RISC-V dual-band Sub-MCU (2.4 GHz + 5 GHz / 5.9 GHz V2X) @ 160/240 MHz with 4 MB SPI flash and factory U.FL gold port. Enables real-time radar data evaluation alongside autonomous reception of Car-to-X / ITS-G5 safety messages (802.11p OCB) at the rear of the vehicle.
     - **Boot & Reset Circuitry:** Tactile SMD micro-switch `SW1` (boot mode strapping on GPIO9), pull-up resistors `R1` ($10\,\text{k}\Omega$ for `ESP_EN`), `R2` ($10\,\text{k}\Omega$ for `ESP_IO9_BOOT`), and decoupling capacitors `C3`/`C4` ($100\,\text{nF}$).

3. **Vertical Rear-Facing Headers (`B.Cu`):**
   * Both connectors mount vertically facing backwards into the enclosure cavity to eliminate harness bending stress:
     - **`J1` (Central Box Bus & 12V Power):** 4-pin **JST-GH** vertical header (`BM04B-GHS-TBT`, 1.25 mm pitch with positive locking latch).
     - **`J2` (Radar Module Direct Link):** 4-pin **JST-SH** vertical header (`BM04B-SRSS-TB`, 1.00 mm pitch).

---

### 10.3 Connector Pinout Definitions

> 📋 **PCBA 08 Connector Pinouts:** See [Appendix A – PCBA 08](appendix/A_pcba_pinouts.md#pcba-08) *(auto-generated from `data/pcba_pinouts.json`)*.

#### 10.3.1 MR20 Flexible Adapter Cable (Pigtail Specification)
To connect the elastomer-damped Wheeltec MR20 radar module to `PCBA 08` with vibration decoupling and without modifying the factory sensor cable, a flexible **8–10 cm adapter pigtail cable** serves as the bridge:

* **Board side:** 4-pin JST-SH mating connector (`SHR-04V-S-B`) to header `J2`.
* **Branching (Pigtail):**
  1. **Power Branch (2 wires):** Leads from Pin 1 (`VCC_12V`) and Pin 2 (`GND`) to a low-profile **DC 5.5 / 2.1 mm 90° right-angle plug** (Male, center positive, outer ground). Plugs directly into the radar's female DC barrel jack.
  2. **Signal Branch (3 wires):** Leads to a **JST-PH 2.0 mm 6-pin female receptacle housing** accepting the factory white radar connector:
     * Pin 1 (White): `MR20_TX` $\rightarrow$ to `J2` Pin 3
     * Pin 2 (Orange): `MR20_RX` $\rightarrow$ to `J2` Pin 4
     * Pin 3 (Green): `CAN_L` (NC / optional tap)
     * Pin 4 (Yellow): `CAN_H` (NC / optional tap)
     * Pin 5 (Black): `GND` $\rightarrow$ to `J2` Pin 2
     * Pin 6: `NC` (Empty)

* **Key Advantages:**
  * **Zero mechanical stress:** No rigid DC jacks on the PCB; vibrations are absorbed by the flexible cable.
  * **100% factory preservation:** The Wheeltec sensor remains untouched and can be replaced 1:1 anytime.
  * **Ultra-low profile:** Board height stays under 5 mm.

---

### 10.4 Complete Pinout of Host MCU U1 (ESP32-C5-WROOM-1U)

> 📋 **PCBA 08 MCU Pinout Matrix:** See [Appendix A – PCBA 08](appendix/A_pcba_pinouts.md#pcba-08) *(auto-generated from `data/pcba_pinouts.json`)*.

### 10.4.1 Sub-Chips (Wheeltec MR20 77GHz Radar)

> 📋 **PCBA 08 Sub-Chip Tables:** See [Appendix A – PCBA 08](appendix/A_pcba_pinouts.md#pcba-08) *(auto-generated from `data/pcba_pinouts.json`)*.

### 10.5 5.9 GHz C-ITS / ITS-G5 RF Subsystem & Radar Telemetry
* **Autonomous V2X Uplink:**
  * Driven via the U.FL gold port through a short $40\,\text{mm}$ RG-178 coaxial whip to the external 5.9 GHz ceramic patch antenna mounted on the housing side cavity.
  * Operates ETSI ITS-G5 (802.11p OCB) on safety channels 176 and 180:
    - **SPATEM / SPaT:** Live signal phases and countdown timer in seconds.
    - **GLOSA:** Green Light Optimal Speed Advisory for wave tracking.
    - **MAPEM:** High-precision intersection map to prevent false alerts.
    - **CAM:** Proximity beacons from emergency responders, buses, and connected vehicles.
    - **DENM:** Decentralized hazard notifications (traffic jams, black ice, disabled vehicles).
* **Local Edge-AI TTC Computation:**
  * MR20 front-end streams 20-Hz target vectors (range, relative velocity, azimuth angle).
  * Sub-MCU evaluates Time-to-Collision ($\text{TTC} = \frac{d}{v_{\text{rel}}}$) in real time.
  * When $\text{TTC} < 2.5\,\text{s}$, the autonomous strobe pattern triggers on the 36 halo LEDs without USB stack latency, and a high-priority packet (`USB_PKT_RADAR_TARGETS` with `URGENT` flag) notifies the Central Box to duck helmet audio by $-12\,\text{dB}$ and inject the audible warning chime.

### 10.6 Hardware Power-On Self-Test (POST) 36-LED Diagnostic Matrix

Upon vehicle ignition (KL15), the system enters an optical **POST Diagnostic Mode for 2.5 seconds**. The 36 LEDs surrounding the radar aperture are mapped into **18 functional pairs of 2 LEDs each** ($18 \times 2 = 36$):

```text
                          TOP BROW: D13 .. D18 (6 LEDs = 3 Pairs)
                      +-------------------------------------------+
                      |   [GNSS]       [LoRa Mesh]      [V2X/Wi-Fi]|
                      +-------------------------------------------+
   LEFT WING                                                                 RIGHT WING
   D1 .. D12 (12 LEDs = 6 Pairs)                                             D19 .. D30 (12 LEDs = 6 Pairs)
 +---------------------------+   +-------------------------------------+   +---------------------------+
 | D1/D2:   Front Node       |   |                                     |   | D19/D20: Pod 2 Radio      |
 | D3/D4:   CAN-Bus          |   |         WHEELTEC MR20               |   | D21/D22: 4-Wire USB Bus   |
 | D5/D6:   Pod 1 Intercom   |   |       77-GHz mmWave Radar           |   | D23/D24: BSD Mirror R     |
 | D7/D8:   BSD Mirror L     |   |                                     |   | D25/D26: Rear TPMS        |
 | D9/D10:  Front TPMS       |   |                                     |   | D27/D28: Dallas DS18B20   |
 | D11/D12: Actioncam BLE    |   |                                     |   | D29/D30: MicroSD Logger   |
 +---------------------------+   +-------------------------------------+   +---------------------------+
                      +-------------------------------------------+
                      |   [12V KL15]     [18650 UPS]     [77GHz Radar]|
                      +-------------------------------------------+
                         BOTTOM CHIN: D31 .. D36 (6 LEDs = 3 Pairs)
```

#### The 2-LED Principle per Function:
* **LED A (Left / Top): Hardware & Bus Presence:**
  - **Green:** Subsystem acknowledges on bus (1-Wire ROM-ID, I2C ACK, UART ping, USB/BLE link OK).
  - **Amber:** Handshake / bootloader active.
  - **Blinking Red:** Hardware missing / short circuit / bus timeout.
  - **Dark:** Component declared as "uninstalled / optional" in bike profile.
* **LED B (Right / Bottom): Functional State & Data Stream:**
  - **Green:** Normal operation active (data stream flowing, valid 3D fix, TPMS pressure within spec).
  - **Amber:** Initializing (e.g. GNSS seeking satellites, road frost condition $T \le +3^\circ\text{C}$).
  - **Red:** Sensor error / plausibility failure.

#### Mapping of the 18 Motorcycle Subsystems:
1. **Left Wing (Cockpit, Bus & Left Side):**
   * **D1 / D2:** Front Node (PCBA 05) 4-wire automotive USB-PD link & cockpit power (KL15).
   * **D3 / D4:** Motorcycle CAN-Bus (HD-LAN / K-CAN) transceiver & telemetry stream.
   * **D5 / D6:** Pod 1 (Left Intercom Pod PCBA 03) 4-wire automotive USB bus & charging state ready.
   * **D7 / D8:** BSD Mirror Alert Left (Header `J9`) N-MOSFET & driver circuit ready.
   * **D9 / D10:** Front TPMS (Bluetooth LE Tire Pressure) packet received & pressure in spec.
   * **D11 / D12:** Actioncam BLE Shutter Link paired & camera ready.
2. **Right Wing (Radio, Rear & Right Side):**
   * **D19 / D20:** Pod 2 (Right Intercom Pod PCBA 03) 4-wire automotive USB bus & charging state ready.
   * **D21 / D22:** Automotive USB 2.0 Backbone link & WebUSB enumeration active.
   * **D23 / D24:** BSD Mirror Alert Right (Header `J9`) N-MOSFET & driver circuit ready.
   * **D25 / D26:** Rear TPMS (Bluetooth LE Tire Pressure) packet received & pressure in spec.
   * **D27 / D28:** Dallas DS18B20 Road Temperature Sensor (`J6`) 1-Wire responsive & plausible.
   * **D29 / D30:** MicroSD-Card & Telemetry Blackbox SDIO 4-bit mounted & logging ready.
3. **Top Brow (Navigation, Mesh & RF):**
   * **D13 / D14:** u-blox SAM-M10Q Multi-GNSS I2C link & 3D fix ($\ge 6$ satellites).
   * **D15 / D16:** Semtech SX1262 LoRa (OpenMotorMesh 868 MHz) SPI PLL lock & mesh beacon.
   * **D17 / D18:** 5.9 GHz ITS-G5 / Wi-Fi 6 (V2X) RF transceiver active & PWA hotspot online.
4. **Bottom Chin (Power & Radar Transceiver):**
   * **D31 / D32:** Vehicle 12V supply stable ($11.5\dots 14.8\,\text{V}$) & KL15 gate closed.
   * **D33 / D34:** Internal 18650 UPS battery charge IC `BQ25895` & capacity $> 50\%$.
   * **D35 / D36:** Wheeltec MR20 77-GHz radar transceiver 20 Hz UART clusters & zero tracking faults.

#### Non-Blocking Architecture (Optional Accessory Safe):
* **No Radar Installed / Garmin Varia:** If no Radar 2.0 Sub-MCU is detected on UART or `radar_type: "none"` is configured, Central Box boot proceeds **asynchronously in $< 800\,\text{ms}$** with zero blocking delays.
* **Cockpit Acknowledgment:** The two **BSD mirror LEDs (`J9`) illuminate amber for 1.0 second** upon ignition-on for immediate visual rider verification from the saddle.
* **Support Vehicle (Kit 5):** Because support vans do not mount the rear radar unit, all diagnostic telemetry is mirrored directly onto the tablet dashboard in the PWA.

---

### 10.7 Configurable Warning Macros & Pattern Management

All visual warning and lighting macros on the Radar 2.0 Sub-MCU are individually **configurable via NVS bitmask flags** (`RadarMacroConfigBits_t`), ensuring compliance with local vehicle lighting regulations (ECE / StVZO) and rider preferences:

| Macro ID | Name & Function | Trigger & Dynamics | Config Flag (JSON / NVS) | Default |
| :--- | :--- | :--- | :--- | :---: |
| **`0x01`** | **Welcome & POST Sweep** | 2.5s 18-pair diagnostic matrix $\rightarrow$ sweep wipe into taillight | `post_matrix_enabled` | `true` |
| **`0x02`** | **ESS Brake Strobe** | $4.5\,\text{Hz}$ full-intensity red strobe on deceleration $a_x < -0.6\,\text{g}$ | `ess_strobe_enabled` | `true` |
| **`0x03`** | **Hazard Beacon** | $1.2\,\text{Hz}$ amber double-flash (*"Flash-Flash-Pause"*) when stopped with 4-way flashers | `hazard_beacon_enabled` | `true` |
| **`0x04`** | **Theft Deterrent Strobe** | $12\,\text{Hz}$ disorienting white/red strobe + mirror alert flash on alarm trigger | `theft_strobe_enabled` | `true` |
| **`0x05`** | **Convoy / Follow-Me Pulse** | Gentle breathing wave glow for lead guide / sweep vehicles | `convoy_marker_enabled` | `false` |
| **`0x06`** | **Tailgating Guard** | Inward-flowing warning wipe on extreme vehicle tailgating ($d < 3\,\text{m}, v > 50$) | `tailgating_guard_enabled` | `false` |
| **`0x07`** | **Standby Taillight (Astro-Dim)**| Soft red position glow (18%-50% PWM, auto-dimmed via solar position engine) | `ambient_glow_enabled` | `true` |

* **PWA & Handlebar Activation:** Every macro can be toggled and tested in the PWA under *Lighting & Safety*. While stationary ($v = 0\,\text{km/h}$), tapping the Harley TRIP button or Front Node PTT switch 4 times launches the POST diagnostic matrix for 10 seconds for convenient visual hardware verification.

---

## 11. PCBA 09 / 10: OMM Universal Tri-Band & 2.4 GHz Autonomous Intercom Module (`openmotorbridge_omm_ucs`)

The **`PCBA 09`** and **`PCBA 10`** boards share the exact same unified $60.0 \times 30.0 \times 1.0\,\text{mm}$ layout for the OpenMotorMesh (OMM) UCS system ($68.0 \times 36.0 \times 16.0\,\text{mm}$ enclosure with **1000 mAh LiPo battery `Type 603040 / 602840`**). Because every component of `PCBA 09` sits at the exact same X/Y coordinate as on `PCBA 10`, **`PCBA 10` serves as the Universal Tri-Band single-board platform** (OMM 2.4 GHz Mesh + BT-Mesh/Bridge + 446 MHz Analog PMR446 & Digital DMR Tier I with **100% software-defined mode switching & combo modes**), while `PCBA 09` represents the same board with optional 2.4 GHz-only population (DNP `U3` / `J_RF`).

![PCBA 09 OMM 2.4 GHz Intercom & UCS Module Top 3D](../images/pcba/pcba09_omm_intercom_top_3d.png)
*Figure 7.9a: PCBA 09 Top 3D (Current Routing & Placement) -- ESP32-C6 Host MCU (U1), ES8388 Audio Codec (U4), BQ24075 PMIC (U2), ME6211 3.3V LDO (U3/U5), IP67 USB-C (J1), and 4-Button Inline Array.*

![PCBA 09 OMM 2.4 GHz Intercom & UCS Module Bottom 3D (Dual-Engine)](../images/pcba/pcba09_omm_intercom_bottom_3d.png)
*Figure 7.9b: PCBA 09 Bottom 3D (Dual-Engine OMB Lite) -- 2-Pin LiPo Header `BAT1` directly underneath `J1` USB-C (`Local X=3.45, Y=15.05`), dedicated ESP32-PICO-V3-02 Bluetooth Classic/BLE Co-Processor (U5), Johanson 2450AT Chip Antenna (ANT1), and 6-Pin Helmet Header `J_HELMET` at the right edge (`Local X=57.05, Y=14.70`).*

### 11.1 Technical Board Specifications
* **Dimensions:** $60.0 \times 30.0 \times 1.0\,\text{mm}$ ($R = 2.5\,\text{mm}$ corner radii).
* **Layer Stackup:** 2/4-layer FR-4 High-TG150, $1.0\,\text{mm}$ board thickness, $35\,\mu\text{m}$ copper (1 oz), ENIG gold finish.
* **Fasteners:** 4x M2 mounting holes ($\varnothing 2.2\,\text{mm}$) spaced $52.0 \times 22.0\,\text{mm}$ for captive DIN 934 M2 hexagonal nut pockets in the $68.0 \times 36.0 \times 16.0\,\text{mm}$ UCS enclosure.

### 11.2 Key Components & Circuit Architecture
1. **Host MCU (`U1`):** Espressif ESP32-C6-MINI-1U (32-Bit RISC-V @ 160 MHz, 512 kB SRAM, 4 MB Flash, U.FL RF connector). Supports Wi-Fi 6, 802.15.4 TDMA mesh, and BLE 5.3 / LE Audio LC3.
2. **Power Path PMIC (`U2`):** Texas Instruments BQ24075RGTR with Dynamic Power Path Management (DPPM). Zero-reboot switching between external 5V USB-C and internal **1000 mAh LiPo cell (`Type 603040 / 602840`, $40 \times 28 \times 6.0\,\text{mm}$, $3.7\,\text{Wh}$)** in $< 10\,\mu\text{s}$ (**13–18 h** standalone helmet runtime). Internal cell acts as uninterruptible power supply (UPS). In standalone helmet mode, low-battery states trigger autonomous in-helmet voice prompts via the `ES8388` codec (20%: *“Battery low”*, 10%: *“Battery critical”*, 5%: *“Battery empty – shutting down”*).
3. **Stereo Audio Codec (`U4`):** Everest Semi ES8388 (24-Bit / 96 kHz I2S). Dedicated L/R headphone amplifiers for stereo helmet speakers and low-noise differential microphone preamplifier.
4. **2.4 GHz RF Antenna & Dual-/Triple-Engine Architecture:**
   * **Host MCU (`U1`):** Uses the factory-integrated U.FL gold port on the `ESP32-C6-MINI-1U` module.
   * **Helmet Default:** Uses compact stubby or internal FPC dipole antenna.
   * **Bluetooth Co-Processor (`U5/U6`):** The `ESP32-PICO-V3-02` operates on its own Johanson 2450AT ceramic chip antenna (`ANT1`, SMD 3216) for short-range smartphone, Cardo/Sena bridge, and cockpit links.
5. **User Interface:** 4x tactile IP67 micro-switches (`SW1` to `SW4`, C&K KMT0 / Alps SKRK) and 1x WS2812B-2020 RGB status LED.
6. **Interfaces & Symmetrical Connector Placement (`B.Cu`):**
   * `J1`: Waterproof IP67 USB-C receptacle (16-Pin) on `F.Cu` (`X=73.50, Y=100.00`) for on-the-go charging (powerbank/bike), WebUSB DFU flashing, and pod docking.
   * **`BAT1`: 2-Pin JST-SH micro receptacle (`BM02B-SRSS-TB` Vertical) on `B.Cu` directly underneath the USB-C port `J1` (`KiCad X=73.45, Y=100.05 mm` / `Local X=3.45, Y=15.05 mm`, `rot = -90°`)** to the **1S LiPo pouch cell (1000 mAh `Type 603040 / 602840`, $40 \times 28 \times 6.0\,\text{mm}$ with PCM)**.
   * **`J_HELMET`: 6-Pin JST-SH 1.0mm SMD Vertical Header (`BM06B-SRSS-TB`) on `B.Cu` symmetrically opposite at the right board edge (`KiCad X=127.05, Y=99.70 mm` / `Local X=57.05, Y=14.70 mm`, `rot = +90°`)**. Delivers pure, hum-free audio to helmet interior. Between `BAT1` and `J_HELMET`, a **completely unobstructed $48.0 \times 30.0\,\text{mm}$ central bay (`Local X = 6.0 .. 54.0 mm`)** houses the transceiver and 1000 mAh battery while keeping both connectors 100% uncovered.

### 11.3 Complete GPIO Pinout (ESP32-C6-MINI-1U)

> 📋 **PCBA 09 MCU Pinout Matrix:** See [Appendix A – PCBA 09](appendix/A_pcba_pinouts.md#pcba-09) *(auto-generated from `data/pcba_pinouts.json`)*.

### 11.3.1 Sub-Chips (ES8388 Codec & BQ24075 Charger)

> 📋 **PCBA 09 Sub-Chip Tables:** See [Appendix A – PCBA 09](appendix/A_pcba_pinouts.md#pcba-09) *(auto-generated from `data/pcba_pinouts.json`)*.

### 11.4 External Connectors (J1 USB-C & J2 Helmet Audio)

> 📋 **PCBA 09 Connector Pinouts:** See [Appendix A – PCBA 09](appendix/A_pcba_pinouts.md#pcba-09) *(auto-generated from `data/pcba_pinouts.json`)*.

#### 11.4.1 Multi-Use USB-C Details (`J1`)

The front-facing USB-C port `J1` (`TYPE-C-31-M-12_IP67`) serves as a universal multi-use interface for **charging**, **WebUSB/DFU flashing**, and **cartridge sled docking**:

| USB-C Pins | Net Name | Signal Type | Function / Adapter Connection |
| :---: | :--- | :--- | :--- |
| **A1, B12, A12, B1, SH** | `GND` / `PGND` | Power Ground | Pin 1 Cartridge Header `J_AUDIO_PWR` & Shield: Carries charge & operating return current |
| **A4, B9, A9, B4** | `VBUS_5V` | Power In (+5V) | Pin 2 Cartridge Header & USB charge cable: 5V supply & BQ24075 UPS battery charging |
| **A6, B6 (`DP1`, `DP2`)** | `USB_DP` | USB 2.0 PHY | Pin 7 Cartridge Header `AUDIO_IO_P` $\rightarrow$ ESP32-C6 GPIO 13 (via TVS `D2`): **Digital-Audio USB D+ & WebUSB** |
| **A7, B7 (`DN1`, `DN2`)** | `USB_DN` | USB 2.0 PHY | Pin 8 Cartridge Header `PTT_USB_N` $\rightarrow$ ESP32-C6 GPIO 12 (via TVS `D2`): **Digital-Audio USB D- & WebUSB** |
| **A5 (`CC1`)** | `CC1` | USB-C UFP | $5.1\,\text{k}\Omega$ Pull-Down to GND (UFP sink detection for standard 5V power) |
| **B5 (`CC2`)** | `CC2` | USB-C UFP | $5.1\,\text{k}\Omega$ Pull-Down to GND (UFP sink detection for standard 5V power) |
| **A8, B8 (`SBU1`, `SBU2`)** | `NC` | Unused | Free / Not connected (Analog audio remains 100% on `J_HELMET` on B.Cu) |

> [!NOTE]
> **Digital USB Audio instead of Analog Conversion:**
> In cartridge mode on the bike, audio between the Host MCU on `PCBA 03` and the OMM module (`PCBA 09`) is transmitted purely digitally as a USB audio stream (UAC / ESP USB serial) via `USB_DP` and `USB_DN`. No lossy D/A or A/D conversions occur in the sled; common-impedance ground loops are physically eliminated. Analog audio for helmet speakers and microphone is exclusively routed via the separate `J_HELMET` header on the bottom layer.

### 11.5 6-Pin Internal Helmet Audio & PTT Connector Pinout (`J_HELMET`)

The 6-pin header `J_HELMET` (JST-SH 1.0 mm, LCSC `C136657`) placed on `B.Cu` carries all analog audio and control lines directly into the helmet interior. By completely separating 5V charging power (which remains solely on USB-C `J1`), audio lines are 100% free of hum and charger noise:

| Pin # | Net Name (KiCad / Function) | Signal Type | Destination / Helmet Headset Peripheral | Electrical Specification |
| :---: | :--- | :--- | :--- | :--- |
| **1** | **`AUDIO_OUT_L`** (`HP_OUT_L`) | Audio Out | Left helmet speaker (Tip 3.5mm jack) | ES8388 `LOUT1`, $45\,\text{mW}$ @ $16\,\Omega$, AC-coupled |
| **2** | **`AUDIO_OUT_R`** (`HP_OUT_R`) | Audio Out | Right helmet speaker (Ring 3.5mm jack) | ES8388 `ROUT1`, $45\,\text{mW}$ @ $16\,\Omega$, AC-coupled |
| **3** | **`AGND_SPK`** | Audio Ground | Speaker ground reference (Sleeve 3.5mm jack) | Zero-current analog ground ($I = 0\,\text{mA}$), no charging noise |
| **4** | **`VOICE_IN`** (`MIC_IN+`) | Audio In | Microphone capsule (2-Pin Micro-JST Pin 1) | ES8388 `MIC1P` with programmable `MICBIAS` (2.2V) |
| **5** | **`AGND_MIC`** | Mic Ground | Microphone return (2-Pin Micro-JST Pin 2) | Isolated low-noise preamplifier ground |
| **6** | **`BTN_1`** (`BTN_PTT`) | Digital In | Helmet PTT button / chin bar clicker | ESP32-C6 GPIO 2, internal $45\,\text{k}\Omega$ pullup, active-low to GND |

---

## 12. PCBA 10: OMM Universal Tri-Band (2.4 GHz Mesh + BT-Mesh/Bridge + 446 MHz PMR/DMR) Intercom Module (`openmotorbridge_omm446_ucs`)

The **`PCBA 10`** board is the unified **Universal Tri-Band open-source hardware module** (shared 4-layer PCB with `PCBA 09`) that integrates every component of `PCBA 09` (2.4 GHz OMM Mesh on `U1` + Bluetooth Classic/BLE Co-Processor `U6` on `F.Cu` right beside `ANT1`) at the exact same X/Y coordinates while populating the license-free 446 MHz transceiver (`U3` **NiceRF DMR818S** + `J3` U.FL). On `PCBA 09`, `U3` and `J3` remain unpopulated (DNP). This enables **100% software-defined switching** between **OMM 2.4 GHz Mesh**, **BT-Mesh / Bridge**, **446 MHz Analog PMR446**, **446 MHz Digital DMR Tier I/II**, and simultaneous **Combo Modes**:

![PCBA 10 OMM 446 PMR446 Intercom Module Top 3D](../images/pcba/pcba10_omm446_intercom_top_3d.png)
*Figure 7.10a: PCBA 10 Top 3D (Current Routing & Placement) -- ESP32-C6 Host MCU (U1), ESP32-PICO-V3-02 Bluetooth Co-Processor (U6) next to Johanson 2450AT Chip Antenna (ANT1), ES8388 Audio Codec (U4), BQ24075 PMIC (U2), ME6211C33M5G 3.3V LDO (U5), IP67 USB-C (J1), U.FL Jack (J3), and 4-Button Inline Array.*

![PCBA 10 OMM 446 PMR446 Intercom Module Bottom 3D](../images/pcba/pcba10_omm446_intercom_bottom_3d.png)
*Figure 7.10b: PCBA 10 Bottom 3D (Universal Tri-Band: NiceRF DMR818S) -- 2-Pin LiPo Header `BAT1` directly underneath `J1` USB-C (`Local X=3.45, Y=15.05`), NiceRF DMR818S 20-Pin SMD Transceiver (`U3`, $39.5 \times 24.0\,\text{mm}$) in the central bay, and 6-Pin Helmet Header `J_HELMET` at the right edge (`Local X=57.05, Y=14.70`).*

* **Form-Factor Parity:** Exactly identical dimensions ($60.0 \times 30.0 \times 1.0\,\text{mm}$) and mounting points as `PCBA 09` inside the $68.0 \times 36.0 \times 16.0\,\text{mm}$ ECE 22.06 UCS enclosure.
* **Universal Application:** Operates autonomously in ECE 22.06 UCS helmet slots or docked into the cartridge sled (`PCBA 03`) on the motorcycle.
* **Tri-Band RF:** 2.4 GHz OMM HD-Mesh (`U1`), Bluetooth Classic HFP/A2DP/Bridge (`U6` on `F.Cu`), Analog FM (16 PMR446 channels, CTCSS/DCS), and Digital DMR Tier I/II (16 digital channels, TDMA 4FSK on `U3`).
* **Dual-Power RF Selection (Software-Controlled via Binary Command `0x17`):**
  * **0.5 W ERP (Low / PMR446-Compliant & Helmet Mode):** Full legal PMR446 maximum for license-free operation (2–4 km range).
  * **2.0 W ERP (High / Export & Off-Road Pod Mode):** Maximum module output via CMD `0x17` for remote vehicle antennas in the cartridge sled.
* **Power Management with 1000 mAh UPS:** TI BQ24075 with DPPM enables charging while operating via USB-C; internal **1000 mAh LiPo (`Type 603040 / 602840`, $40 \times 28 \times 6.0\,\text{mm}$, $3.7\,\text{Wh}$)** serves as seamless UPS (**13–18 h** standalone helmet runtime).
* **Tri-Band Antenna System (Twin-SMA at $+X$ Flank at $Y=12.5\,\text{mm}$ & $Y=23.5\,\text{mm}$):**
  * **2.4 GHz OMM Mesh Path (`SMA_24G` at $Y = 12.5\,\text{mm}$, $Z = 10.5\,\text{mm}$):** Uses the integrated U.FL port on `ESP32-C6-MINI-1U` (`U1`) via a $50\,\text{mm}$ coax pigtail to the first IP67 SMA bulkhead jack ($38\,\text{mm}$ 2.4 GHz stubby antenna on helmet or pod antenna).
  * **PMR/DMR 446 MHz Path (`SMA_446` at $Y = 23.5\,\text{mm}$, $Z = 10.5\,\text{mm}$):** NiceRF DMR818S (`U3.7 ANT`) feeds the adjacent U.FL jack `J3` (`F.Cu` at $(115.5, 86.5)\,\text{mm}$). A second $50\,\text{mm}$ micro-coax pigtail routes without cable crossing to the second IP67 SMA bulkhead jack ($48\,\text{mm}$ 446 MHz stubby antenna on helmet or 446 MHz pod antenna). Both SMA bulkheads sit captured in the bottom shell (zero lid cables during servicing) and project at $Z = 10.5\,\text{mm}$ freely above the UCS helmet slot rim ($Z = 5.2\,\text{mm}$).
  * **Bluetooth Co-Processor (`U6` on `F.Cu`):** Dedicated `ESP32-PICO-V3-02` directly next to its Johanson 2450AT ceramic chip antenna (`ANT1`) on the top side.
* **Interfaces & Symmetrical Connector Placement (`B.Cu`):**
  * `J1`: Waterproof IP67 USB-C receptacle (16-Pin, incl. 2× 5.1 kΩ `Rd` `R1`/`R2`) on `F.Cu` (`X=73.50, Y=100.00`) for charging and WebUSB DFU.
  * **`BAT1`: 2-Pin JST-SH micro receptacle (`BM02B-SRSS-TB` Vertical) on `B.Cu` directly underneath the USB-C port `J1` (`KiCad X=73.45, Y=100.05 mm` / `Local X=3.45, Y=15.05 mm`, `rot = -90°`)** to the **1S LiPo pouch cell (1000 mAh `Type 603040 / 602840`, $40 \times 28 \times 6.0\,\text{mm}$ with PCM)**.
  * **`J_HELMET`: 6-Pin JST-SH 1.0mm SMD Vertical Header (`BM06B-SRSS-TB`) on `B.Cu` symmetrically opposite at the right board edge (`KiCad X=127.05, Y=99.70 mm` / `Local X=57.05, Y=14.70 mm`, `rot = +90°`)** -- 100% pinout-compatible with PCBA 09. Both bottom connectors sit outside the $48.0 \times 30.0\,\text{mm}$ central bay (`Local X = 6.0 .. 54.0 mm`) and remain 100% uncovered.

### 12.3 Complete GPIO Pinout (ESP32-C6 to DMR818S & Periphery)

> 📋 **PCBA 10 MCU Pinout Matrix:** See [Appendix A – PCBA 10](appendix/A_pcba_pinouts.md#pcba-10) *(auto-generated from `data/pcba_pinouts.json`)*.

### 12.3.1 Sub-Chips (NiceRF DMR818S & ES8388 Codec)

> 📋 **PCBA 10 Sub-Chip Tables:** See [Appendix A – PCBA 10](appendix/A_pcba_pinouts.md#pcba-10) *(auto-generated from `data/pcba_pinouts.json`)*.

### 12.4 External Connectors (J1 USB-C & J2 Helmet Audio)

> 📋 **PCBA 10 Connector Pinouts:** See [Appendix A – PCBA 10](appendix/A_pcba_pinouts.md#pcba-10) *(auto-generated from `data/pcba_pinouts.json`)*.

#### 12.4.1 Multi-Use USB-C Details (`J1`)

Identical to PCBA 09: Universal interface for **charging (5V bike / powerbank)**, **WebUSB/DFU flashing**, and **cartridge sled docking** in Smart Cartridge (`PCBA 03`).

### 12.5 6-Pin Internal Helmet Audio & PTT Connector Pinout (`J_HELMET`)

The `J_HELMET` header on `B.Cu` is **100% pinout-compatible with PCBA 09**:

| Pin # | Net Name (KiCad / Function) | Signal Type | Destination / Helmet Headset Peripheral | Electrical Specification |
| :---: | :--- | :--- | :--- | :--- |
| **1** | **`AUDIO_OUT_L`** (`HP_OUT_L`) | Audio Out | Left helmet speaker (Tip 3.5mm jack) | ES8388 `LOUT1`, $45\,\text{mW}$ @ $16\,\Omega$, AC-coupled |
| **2** | **`AUDIO_OUT_R`** (`HP_OUT_R`) | Audio Out | Right helmet speaker (Ring 3.5mm jack) | ES8388 `ROUT1`, $45\,\text{mW}$ @ $16\,\Omega$, AC-coupled |
| **3** | **`AGND_SPK`** | Audio Ground | Speaker ground reference (Sleeve 3.5mm jack) | Zero-current analog ground ($I = 0\,\text{mA}$), no charging noise |
| **4** | **`VOICE_IN`** (`MIC_IN+`) | Audio In | Microphone capsule (2-Pin Micro-JST Pin 1) | ES8388 `MIC1P` with programmable `MICBIAS` (2.2V) |
| **5** | **`AGND_MIC`** | Mic Ground | Microphone return (2-Pin Micro-JST Pin 2) | Isolated low-noise preamplifier ground |
| **6** | **`BTN_1`** (`BTN_PTT`) | Digital In | Helmet PTT button / chin bar clicker | ESP32-C6 GPIO 2, internal $45\,\text{k}\Omega$ pullup, active-low to GND |
