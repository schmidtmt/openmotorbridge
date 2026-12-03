# 15 - Bill of Materials (BOM), COTS Sourcing & SMT Manufacturing (All 10 PCBAs)

This document serves as the master reference (Single Source of Truth) for the complete Bill of Materials (BOM), manufacturing specifications for all 10 active printed circuit board assemblies (`PCBA 01`, `PCBA 03`, `PCBA 05`, `PCBA 05B`, `PCBA 05C`, `PCBA 05D`, `PCBA 07`, `PCBA 08`, `PCBA 09`, `PCBA 10` - `PCBA 02`, `PCBA 04` and `PCBA 06` are retired without replacement) at JLCPCB / Eurocircuits, all mechanical 3D printed components, COTS procurement lists, and a comprehensive cost and ordering strategy (Solo builder vs. Community group buy).

---

## 1. PCBA 01: Central Box Main Controller (`openmotorbridge_central_box`, 4-Layer FR4 TG150)

| Designator | Component / MPN | Manufacturer | Package | LCSC / JLCPCB Part # | Function |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **U1** | LM5164-Q1 | Texas Instruments | SOIC-8-EP | C2843477 | Automotive 65V/72V Synchronous Buck Converter |
| **U2** | ESP32-S31-WROOM-1U | Espressif Systems | SMD Module | C2913200 | Host MCU (Dual-Core Xtensa LX7 @ 240 MHz, 16 MB Flash, 8 MB Octal-PSRAM) |
| **U3** | ES8388 | Everest Semi | QFN-28 (B.Cu) | C365736 | 24-Bit Stereo Audio Codec (I2S ADC/DAC) |
| **U5** | BMI270 | Bosch Sensortec | LGA-14 (B.Cu) | C2836813 | 6-Axis IMU for Lean Angle & Dynamics |
| **U6** | TCAN334G | Texas Instruments | SOIC-8 (B.Cu) | C842340 | 3.3V Automotive CAN-FD Transceiver (±58V Fault Protection) |
| **U8** | USB2517I-JZX | Microchip | QFN-64 | C136706 | Industrial 7-Port High-Speed USB 2.0 Hub Controller (-40°C...+85°C) |
| **U9** | Feasycom FSC-BT802 | Feasycom (CSR8670) | 36-Pin LGA (9.7x11.5mm) | C-FSC-BT802 | Bluetooth 5.1 Dual-Mode Audio Module (Smartphone Link: A2DP Sink, HFP 1.8 Voice Return, AVRCP 1.6) |
| **U13** | Feasycom FSC-BT802 | Feasycom (CSR8670) | 36-Pin LGA (9.7x11.5mm) | C-FSC-BT802 | Bluetooth 5.1 Dual-Mode Audio Module (Rider Helmet: aptX/AAC/SBC A2DP Source, HFP 1.8 Microphone Uplink) |
| **U14** | Feasycom FSC-BT802 | Feasycom (CSR8670) | 36-Pin LGA (9.7x11.5mm) | C-FSC-BT802 | Bluetooth 5.1 Dual-Mode Audio Module (Pillion Helmet: aptX/AAC/SBC A2DP Source, HFP 1.8 Microphone Uplink) |
| **U10** | SX1262IMLTRT | Semtech | QFN-24 | C190184 | Onboard 868/869 MHz LoRa Transceiver (+14 dBm CH1–3 / +22 dBm CH4, 24/7 UPS buffered) |
| **U11** | TPS7A0533 | Texas Instruments | SOT-23-5 (B.Cu)| C2845350 | 3.3V Ultra-Low-Noise LDO for Analog & Audio Rails |
| **U12** | TPS4H160BQPWPRQ1 | Texas Instruments | HTSSOP-28-1EP | C969241 | Automotive 40V Quad High-Side Smart Switch (AEC-Q100, Isolated Protection for Front, Pod 1, Pod 2, Radar) |
| **D3** | LM66100DCKR | Texas Instruments | SOT-23-6 (B.Cu)| C443274 | Automotive Ideal-Diode for Ultra-Low Drop Dual-Power OR-ing (12V Main vs. USB-C 5V) |
| **D1** | WS2812B-B | Worldsemi | 5050 SMD | C114586 | Onboard RGB Status LED for Visual Mode Diagnostics |
| **SW1** | TS-1187A-C-A-B | C&K / Omron | SMD Push-Button | C318884 | Hardware Pairing & Reset Button (3s Pair, 10s Purge) |
| **Y2** | 24.000 MHz Crystal | Murata / Abracon | SMD 3225-4 | C38378 | 24.000 MHz Crystal for USB2517I USB Hub |
| **J1** | 505568-0671 | Molex | Micro-Lock Plus 1.25mm 6P Vert.| C2897372 | Cable 1: Vehicle Power & CAN Bus (KL30, KL15, GND, CAN_H, CAN_L, Shield) |
| **J6** | 90814-0016 | Molex | Picoflex 1.27mm 16P Vert. SMD | C2901234 | Cable 2: OMB 4-Channel Periphery Bus (Front 60W, Pod 1 30W, Pod 2 30W, Radar 12V) |
| **J5** | 505568-0471 | Molex | Micro-Lock Plus 1.25mm 4P Vert.| C2897370 | UPS Battery Interface (BAT+, GND, 10k NTC Thermistor, GND) |
| **J4** | 505568-0371 | Molex | Micro-Lock Plus 1.25mm 3P Vert.| C2897369 | External Enclosure RGB Status LED (5V, WS2812B DIN, GND) |
| **J7** | 505568-0471 | Molex | Micro-Lock Plus 1.25mm 4P Vert.| C2897370 | Spare USB 2.0 Port 7 (5V, D-, D+, GND) |
| **J3** | TYPE-C-31-M-12 | Korean HRO | USB-C 16-Pin SMD Receptacle | C2765186 | Front Service, DFU Flash & Diagnostic Port (USB 2.0 High-Speed) |
| **J2** | DM3D-SF | Hirose | SMD Push-Pull (B.Cu) | C266624 | 4-Bit High-Speed SDIO MicroSD Socket for Tour Logging & Offline Maps |
| **ANT1** | U.FL-R-SMT-1 | Hirose / Murata | SMD RF | C2834595 | LoRa 868 MHz U.FL socket to Taoglas FXP895 in lid |
| **ANT2** | U.FL-R-SMT-1 | Hirose / Murata | SMD RF | C2834595 | Helmet Audio 2.4 GHz U.FL socket to Taoglas BT antenna in lid (Feasycom FSC-BT802 U9) |
| **ANT3** | 2450AT18D0100 | Johanson Technology | SMD 3216 (3.2x1.6mm) | C983086 | Onboard 2.4 GHz ceramic chip antenna for ESP32-S31 BLE Master (Pods, Cam, Keyfob, TPMS) |

*(Note: All PCB headers J1, J6, J5, J4, J7 point vertically UP into the housing overhead wiring channel, eliminating sharp wire bends and allowing the slide-in sled to be removed vibration-free).*

---

## 2. Satellite Pod Enclosure & Universal Mechatronics (Elimination of PCBA 02)
> **Architecture Note (v10.0 Standardized Node Architecture):**  
> The previous pod base carrier PCB `PCBA 02` and specialized cassette sleds have been **completely eliminated without replacement**.  
> The pod enclosure (`pod_base_housing.stl`) is a seamless, monolithic 1-piece 3D printed monocoque. `PCBA 03` rests vibration-damped on the enclosure floor and is powered via a shielded 4-wire bus (`VCC_BUS`, `GND`, `USB_D-`, `USB_D+`) with a 4-pin IP67 magnetic breakaway interface at the saddlebag parting line. A tool-free slide-in lid locks automatically and unlocks contact-free via an N52 magnet in the Smart Keyfob (`PCBA 07`). An EPDM dry flap protects internal electronics and the in-bag 30W USB-PD charging port from moisture.  
> **Universal Mechatronics ("One Size Fits All"):** For automated, non-destructive cold-booting of OEM intercoms (Cardo Packtalk Edge, Sena 50S/Spider, Midland) without voiding warranties or requiring manual pod disassembly, **two mini-solenoids** (JF-0530B) mount onto a continuously adjustable slide bracket (`012_universal_actuator_slide_bracket.stl`, 15–85 mm span). Upon KL15 ignition ON, `PCBA 03` energizes both actuators simultaneously for 2.0 s.

---

## 3. PCBA 03: Satellite Pod Interface Rev 4.0 (`openmotorbridge_pod_cartridge`, 4-Layer FR4 TG150, Single-Sided SMT)
> **Quantity Note:** Fitted **2x per motorcycle** (Pod 1 Left, Pod 2 Right).

| Designator | Component / MPN | Manufacturer | Package | LCSC / JLCPCB Part # | Function |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **U1** | SC8721 / TPS25750 | Southchip / TI | QFN-32 | C2843580 | Automotive USB-PD Sink Controller & Synchronous Buck-Boost (up to 30W USB-PD per pod) |
| **U2** | ESP32-C6-MINI-1U | Espressif | SMD Module (Top) | C5267233 | 32-Bit RISC-V Host MCU (manages pod profiles, USB 2.0 descriptors & power-gating) |
| **U3** | ES8388 | Everest Semi | QFN-28 (Bottom) | C2845349 | 24-Bit / 48 kHz Stereo Audio Codec (discrete L/R ADC & DAC channels) |
| **K1** | CPC1017NTR | IXYS / Littelfuse | SOP-4 | C26789 | 60V / 100mA Solid-State OptoMOS Relay for galvanically isolated PTT keying (`PTT_KEY`) |
| **Q1, Q2** | AO3400A | Alpha & Omega | SOT-23 | C20917 | 2x N-Channel MOSFETs (30V / 5.7A) for Mechatronic Cold-Start Actuators (2.0s pulse) |
| **F1** | MF-MSMF150-2 | Bourns | 1812 SMD | C22669 | PPTC 1.5A Resettable Fuse for internal USB charging rail |
| **J_BUS** | SM04B-GHS-TB | JST | 4-Pin 1.25mm SMD Horiz.| C2897370 | 4-Wire Automotive Backbone (`VCC_BUS`, `GND`, `USB_D-`, `USB_D+`) |
| **J_USBC** | TYPE-C-31-M-12 | Korean HRO | SMT/THT IP67 | C2765186 | Internal saddlebag charging receptacle for OEM headsets & smartphone (up to 30W USB-PD) |
| **J_ACT** | BM04B-SRSS-TB | JST | 4-Pin 1.0mm SMD Vert. | C160401 | Mechatronic Actuator Header (Pins: 1: VCC_ACT, 2: ACT1_DRIVE, 3: VCC_ACT, 4: ACT2_DRIVE) |
| **J_AUDIO_PWR**| BM08B-SRSS-TB | JST | 8-Pin 1.0mm SMD Vert. | C160404 | Audio & Power Header (Top-Entry, vertical, isolated PGND / AGND Kelvin grounds) |

---

## 4. Assembly PCBA 04 (Rear Pod 3): Retired Without Replacement (Clean Architecture v8.0)

> [!NOTE]
> **Architecture Streamlining v8.0:** Circuit board `PCBA 04` and the 3rd satellite enclosure (Rear Pod 3) have been **completely eliminated without replacement**:
> 1. **LoRa 868 MHz (SX1262):** Sits directly on the Central Box (`PCBA 01`), backed up 24/7 by the UPS battery for continuous anti-theft sentry.
> 2. **Multi-GNSS (SAM-M10Q):** Sits in the cool ram-air intake zone, interfaced via the modular snap-on sensor puck (`sensor_puck_environmental.stl`).
> 3. **Vehicle Backbone:** Runs over the shielded 4-wire automotive bus (`VCC_BUS` 12V/PD, `GND`, `USB_D-`, `USB_D+`), pulled without tools through the Harley frame wire caddy under the tank console (ZERO fuel tank lifting required!).
> 4. **Rear Radar:** Connects directly via Branch 4 of the 16-pin Periphery Bus (Cable 2) from the Central Box (12V Bordnetz) and transmits target telemetry over a shielded 2-wire high-speed link.

---

## 5. PCBA 05: Universal Front Node (`openmotorbridge_front_node`, 4-Layer FR4 TG150, 82 x 50 mm)

| Designator | Component / MPN | Manufacturer | Package | LCSC / JLCPCB Part # | Function |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **U1** | ESP32-S31-WROOM-1U | Espressif Systems | SMD Module (18x19.2mm) | `C983085` | Dual-Core 320 MHz RISC-V SoC with native 480 Mbps High-Speed USB 2.0 PHY, AI-SIMD, U.FL (2.4 GHz internal radio disabled via firmware) |
| **U9** | ESP32-C5-WROOM-1U-N8R8T2 | Espressif Systems | 32-Pin SMD Module (B.Cu, 18.0x21.2mm) | `ESP32-C5-WROOM-1U` | 5 GHz Wi-Fi 6 (1T1R, 802.11ax) Co-Processor over 4-bit SDIO (`ESP-Hosted`) & top-side U.FL (`ANT1`) |
| **U2** | Feasycom FSC-BT802 | Feasycom (CSR8670) | 36-Pin LGA (9.7x11.5mm) | `C-FSC-BT802` | Bluetooth 5.1 Dual-Mode Audio Bridge (SkylineOS / Boom! Box GTS / BMW TFT Infotainment) |
| **U3** | TPS54302DDCR | Texas Instruments | SOT-23-6 | `C311974` | Automotive 28V Synchronous Buck (5V / 3.0A) for Cockpit Peripherals & Pods |
| **U5** | SW3526 | Ismartware | QFN-24 | `C2920045` | Autonomous 30W USB-PD Fast-Charge Buck Controller (5V/3A, 9V/3A, 12V/2.5A) for Smartphone & Qi-Puck at J4 |
| **U6** | TCAN334GDCNT | Texas Instruments | SOT-23-8 | `C2843515` | 3.3V CAN Transceiver (5 Mbps CAN-FD capable, with Pin 8 Silent-Listen-Only Mode) |
| **U7** | LM5050-Q1 | Texas Instruments | SOT-23-6 (B.Cu)| `C111394` | Automotive Ideal-Diode Controller for Dual-Power Input OR-ing |
| **K1** | CPC1017NTR | IXYS / Littelfuse | SOP-4 | `C26789` | 60V / 100mA 1-Form-A Solid-State Relay for switchable 120R CAN Termination (Auto-Sensing) |
| **Q1** | DMN63D8LDW-7 | Diodes Incorporated| SOT-363 | `C283890` | Dual N-Channel MOSFET (30V / 260mA) for directional mirror blind-spot LEDs |
| **Q2** | TPS1H100BQPWPRQ1 | Texas Instruments | HTSSOP-14 | `C2843520` | Automotive Smart High-Side Power Switch (up to 3.5A / 40W) for 12V Aux Light |
| **LED1**| WS2812B-2020 | Worldsemi | SMD 2020 | `C2843530` | Digitally controllable RGB status LED for enclosure lid light pipe |
| **MK1**| MSM261S4030H0R / SPH0645 | Knowles / Sipeed | 3.5x2.65 mm SMD | `C544577` | Digital I2S MEMS Acoustic Microphone for dynamic wind-noise compensation |
| **L1** | 4.7 µH Automotive Inductor | Sunlord / Wurth | SMD 5x5 mm | `C2843490` | Storage Inductor for TPS54302 5V Main Regulator |
| **L2** | 10 µH Automotive Inductor | Coilcraft / Wurth | SMD 7x7 mm | `C2843525` | Storage Inductor for SW3526 30W USB-PD Fast-Charge Regulator |
| **J_BUS** | SM04B-GHS-TB | JST | 4-Pin 1.25mm SMD | `C2897370` | 4-Wire Automotive Backbone (`VCC_BUS`, `GND`, `USB_D-`, `USB_D+`) to Central Box (Branch 1) |
| **J_SENSOR_EXT**| SM08B-GHS-TB | JST | 8-Pin 1.25mm SMD | `C2897374` | Modular Sensor Puck Interface to `PCBA 05D` (`3V3`, `GND`, `I2C_SDA`, `I2C_SCL`, `GNSS_TIMEPULSE`, `GNSS_TX`, `GNSS_RX`, `GNSS_RESET_N`) |
| **J_POD_L** | SM04B-GHS-TB | JST | 4-Pin 1.25mm SMD | `C2897370` | Left Mirror Pod Interface (`PCBA 05C`: BSD LED, PTT / gesture switch) |
| **J_POD_R** | SM04B-GHS-TB | JST | 4-Pin 1.25mm SMD | `C2897370` | Right Mirror Pod Interface (`PCBA 05C`: BSD LED, Hazard / Cam-Tag switch) |
| **J7** | TYPE-C-31-M-12 | Korean HRO | SMD Hybrid IP67 | `C2765186` | USB-C Service & 30W Fast-Charge Feed to Glovebox (Qi Puck & USB-C) |

---

## 5.1 PCBA 05B: Glovebox Media & Power-Injection Hub (Historically Archived)

> [!NOTE]
> **Architecture Status v10.5+:** `PCBA 05B` is in the current architecture completely **historically archived and retired**. The glove compartment is powered via a dedicated 2-wire DC feed (30W PD) to a magnetic Qi charging puck (15W inductive) and a USB-C port. Manufacturing data remains documented for legacy builds:

| Designator | Component / MPN | Manufacturer | Package | LCSC / JLCPCB Part # | Function |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **U1** | USB2514Bi-AEZG / USB2514B | Microchip | QFN-36 (6x6mm) | `C16251` | Industrial 4-Port High-Speed USB 2.0 Hub Controller (-40°C...+85°C) |
| **J1..J5** | TYPE-C-31-M-12 | Korean HRO | USB-C 16-Pin SMD | `C2765186` | 5x Opposing Dual-Edge USB-C Ports (North: `J2` FRONT_NODE, `J1` SKYLINE_HOST; South: `J3` PHONE_CHARGE, `J4` DONGLE, `J5` MEDIA) |
| **R1..R10** | 5.1k 1% | Yageo / Uni-Royal | SMD 0603 (B.Cu) | `C23186` | 10x USB-C CC1/CC2 Pull-Down Resistors for `J1..J5` |
| **R_RBIAS** | 12.0k 1% | Yageo / Uni-Royal | SMD 0603 | `C22790` | Reference Bias Resistor for `USB2514Bi` |
| **R_RST** | 10k 1% | Yageo / Uni-Royal | SMD 0603 | `C25804` | Pull-Up Resistor for `RESET_N` |
| **C_XTAL1, C_XTAL2** | 18pF 50V C0G | Murata / Yageo | SMD 0603 | `C1647` | Crystal Load Capacitors |
| **C_RST, C_VDD18** | 100nF 50V X7R | Yageo / Samsung | SMD 0603 | `C14663` | Ceramic Decoupling Capacitors (`RESET_N` & `VDD18` Core) |
| **C_IN1, C_OUT1** | 10µF 25V X5R | Samsung / Murata | SMD 0805 (`C_IN1` B.Cu) | `C15850` | Bulk Decoupling Capacitors on `VBUS_5V` & `VDD33` |
| **H1, H2** | MountingHole_Pad | M2.5 (Ø 2.7 mm) | SMD/THT Pad Ø 5.0 mm | Hardware | 2x Grounded M2.5 Mounting Holes (42.0 mm center pitch) |

---

## 5.2 PCBA 05C: Ultra-Compact Symmetrical Under-Perch Mirror Pod (`openmotorbridge_mirror_pod`, 2-Layer FR4 TG150, 18.25 x 14.0 mm, 2-Sided Z-Stacked SMT)
> **Quantity Note:** The module is 100% bilaterally symmetrical along its horizontal centerline ($Y = 7.0\,\text{mm}$) and fitted **2x per motorcycle** (Left under clutch perch nut, Right under brake perch nut).

| Designator | Component / MPN | Manufacturer | Package | LCSC / JLCPCB Part # | Function |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **SW1** | B3SL-1002P | Omron | SMD 6.2x6.5mm IP67 (`B.Cu`) | `C223874` | Tactile gold-contact sealed switch on `B.Cu` for 5-gesture engine (PTT, Cam-Tag, Hazard pin) |
| **LED1, LED2** | Osram Amber SMD LED | ams OSRAM | SMD 1206 (`F.Cu`) | `C2843590` | 2x Ultra-bright amber blind-spot alert LEDs (BSD), aimed at mirror glass |
| **R1, R2** | 150R 1% | Yageo / Uni-Royal | SMD 0603 (`F.Cu`) | `C22808` | 2x Current-limiting resistors for `LED1` & `LED2` |
| **C1** | 100nF 50V X7R | Yageo / Samsung | SMD 0603 (`F.Cu`) | `C14663` | Hardware RC debounce capacitor for `SW1` |
| **D1** | PESD5V0S1BL | Nexperia | SOD-882 (`F.Cu`) | `C19257` | Bidirectional TVS diode for ESD protection on switch contact line |
| **J1** | SM04B-GHS-TB | JST | 4-Pin 1.25mm SMD Horiz. (`F.Cu`) | `C2897370` | Connection to Front Node (`VCC_3V3`, `LED_CTRL`, `BTN_SIG`, `GND`) |
| **H1** | MountingHole_Pad | M2 (Ø 2.2 mm) | SMD/THT Pad Ø 4.2 mm | Hardware | Central M2 screw boss ($X = 15.0\,\text{mm}, Y = 7.0\,\text{mm}$) between `LED1` and `LED2` |

---

## 5.3 PCBA 05D: Modular Environmental & GNSS Sensor Puck (`openmotorbridge_sensor_puck`, 4-Layer FR4 TG150, 34 x 34 mm)

| Designator | Component / MPN | Manufacturer | Package | LCSC / JLCPCB Part # | Function |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **U1** | SAM-M10Q | u-blox | SMD Module (15.5x15.5mm) | `C5141445` | Ultra-low-power 10 Hz Multi-GNSS receiver with integrated ceramic patch antenna |
| **U2** | TMP117AIDRVR | Texas Instruments | WSON-6 (2x2mm) | `C2843535` | ±0.1°C high-precision digital I2C temperature sensor with thermal isolation moat |
| **U3** | OPT3001DNPR | Texas Instruments | USON-6 (2x2mm) | `C70268` | Digital ambient light sensor (0.01 lux to 83k lux) for automatic display dimming |
| **MIC1** | SPH0645LM4H-B | Knowles | LGA-6 (3.5x2.65mm) | `C544577` | Digital 24-bit I2S MEMS microphone (Bottom-Port) for wind-noise DSP |
| **J1** | SM06B-GHS-TB | JST | 6-Pin 1.25mm SMD Horiz. | `C2897372` | 6-Pin primary interface to Front Node (`3V3`, `GND`, `I2C_SDA`, `I2C_SCL`, `GNSS_TX`, `GNSS_RX`) |
| **J2** | SM04B-SRSS-TB | JST | 4-Pin 1.0mm SMD Horiz. | `C160402` | 4-Pin I2S microphone header (`I2S_BCLK`, `I2S_WS`, `I2S_SD`, `GND`) |

---

## 6. Assembly PCBA 06 (MagSafe Frame Dock): Retired Without Replacement (v10.0)

> [!NOTE]
> **Status:** In the **v10.0 Standardized Node Architecture**, `PCBA 06` is retired without replacement. The saddlebag disconnect is implemented via an industrial **4-Pin IP67 Magnetic Breakaway Coupler (COTS)** that cleanly separates the 4-wire automotive bus (`VCC_BUS`, `GND`, `USB_D-`, `USB_D+`) whenever the saddlebag is removed.

---

## 7. PCBA 07: 2-in-1 LoRa Smart-Keyfob & Pager (`openmotorbridge_smart_keyfob`, 4-Layer FR4 TG150, 38 x 19 mm)

| Ref | Component / Type | Package | Specification & Function | LCSC Part |
| :--- | :--- | :--- | :--- | :--- |
| **`U1`** | ESP32-C3FH4 | QFN-32 (5x5mm) | 32-Bit RISC-V SoC with BLE 5.0, 4MB embedded Flash, 160MHz | `C2877543` |
| **`U2`** | SX1262IMLTRT | QFN-24 (4x4mm) | Semtech 868/869 MHz LoRa Transceiver (CH3 max +14 dBm ETSI h1.4, TCXO) | `C908200` |
| **`U4`** | BQ51050BRHLR | VQFN-20 (3.5x4.5mm) | TI 5W Qi Wireless Receiver & integrated LiPo Direct Charger (4.2V) | `C89715` |
| **`U6`** | TPS7A0233PDBVR | SOT-23-5 | TI Ultra-Low-Iq (25 nA) 3.3V / 200mA LDO Linear Regulator | `C444645` |
| **`LS1`** | CPT-9019S-SMT | SMD 9x9mm | CUI Devices Piezo Sounder (85 dBA @ 10 cm, 2.7–4.0 kHz) | `C966804` |
| **`ANT1`** | 868MHz Ceramic Antenna | SMD 0805 | 868 MHz SMD chip antenna for SX1262 LoRa | `C2909988` |
| **`ANT2`** | 2.4GHz Ceramic Antenna | SMD 0805 | 2.4 GHz SMD chip antenna for ESP32-C3 BLE 5.0 | `C2909988` |
| **`Y1`** | 40.000 MHz 10ppm | SMD 2016 (4-Pin) | Precision RF crystal for ESP32-C3FH4 | `C386341` |
| **`Y3`** | 32.000 MHz ±0.5ppm | SMD 2016 (4-Pin) | Temperature Compensated Crystal Oscillator (TCXO) for SX1262 | `C2836473` |
| **`SW1`** | Alps SKRK / EVQ-P2 | SMD 3.9x2.9mm | Tactile IP67 micro push-button: ARM / Alarm System (GPIO 9 Boot) | `C115357` |
| **`SW2`** | Alps SKRK / EVQ-P2 | SMD 3.9x2.9mm | Tactile IP67 micro push-button: SOS / Panic Alert (GPIO 10) | `C115357` |
| **`D1`** | WS2812B-2020 | SMD 2020 (PLCC-4) | Digital RGB status LED (centered below PMMA lightpipe, GPIO 8) | `C2843785` |
| **`J1`** | BM02B-SRSS-TB | JST-SH 2-Pin SMD Vertical | 100% solderless plug connection for 180–200 mAh LiPo pouch battery (with PCM) | `C145956` |
| **`J2`** | BM04B-SRSS-TB | JST-SH 4-Pin SMD Vertical | USB CDC / JTAG Flashing & Telemetry (3V3, USB_DM, USB_DP, GND) | `C145958` |
| **`J3`** | BM02B-SRSS-TB | JST-SH 2-Pin SMD Vertical | 100% solderless plug connection for 24 mm Qi receiver coil (AC1/AC2) | `C145956` |
| **`C1`** | 10µF 10V X5R | SMD 0603 | LiPo battery buffer capacitor (VBAT) for BQ51050B & LDO | `C19702` |
| **`C2`** | 10µF 6.3V X5R | SMD 0603 | 3.3V VDD main bulk capacitor for ESP32-C3 | `C19702` |
| **`C3`** | 100nF 16V X7R | SMD 0402 | ESP32-C3 MCU decoupling capacitor | `C1525` |
| **`C4`** | 100nF 16V X7R | SMD 0402 | SX1262 LoRa RF decoupling capacitor | `C1525` |
| **`R1, R2`** | 10kΩ 1% | SMD 0402 | Pull-up resistors for tactile buttons SW1 (ARM) and SW2 (SOS) | `C25744` |

---

## 8. PCBA 08: Radar 2.0 Sub-MCU & 36-LED Wing Carrier (`openmotorbridge_radar_submcu`, 2-Layer FR4 TG150, 115 x 65 mm)

| Ref | Component / Type | Package | Specification & Function | LCSC Part |
| :--- | :--- | :--- | :--- | :--- |
| **`U1`** | ESP32-C5-WROOM-1U | SMD Module | 32-Bit RISC-V Sub-MCU & 5.9 GHz V2X Uplink (4MB Flash) | `C2843550` |
| **`U2`** | TPS7A0533 | SOT-23-5 | TI 3.3V / 500mA Low-Noise LDO Voltage Regulator | `C505293` |
| **`U3`** | TPS54302DDCR | SOT-23-6 | TI 28V Synchronous Buck (5.0V / 3A) for MR20 Radar & 36x Halo LEDs | `C311974` |
| **`D1..36`**| WS2812B-2020 | SMD 2020 | 36x Digital RGB LEDs in Dual Warning Wings (18 left, 18 right, autonomous strobe) | `C2843530` |
| **`J1`** | JST-GH 4-Pin (`BM04B-GHS-TBT`) | SMD Vertical 1.25mm | 4-Wire Automotive Bus from Branch 4 (`12V_RADAR`, `GND`, `UART_TX`, `UART_RX`) | `C2897370` |
| **`J2`** | JST-SH 4-Pin (`BM04B-SRSS-TB`) | SMD Vertical 1.0mm | Pigtail Interface to Wheeltec MR20 77-GHz Radar (`12V_OUT`, `GND`, `MR20_TX`, `MR20_RX`) | `C160401` |
| **`SW1..2`**| Alps SKRK SMD | SMD 3.9x2.9mm | Local Boot and Reset push-buttons | `C115358` |

---

## 8b. PCBA 09: OMM 2.4 GHz Autonomous Intercom Module (`openmotorbridge_omm_intercom`, 4-Layer FR4 TG150, 60 x 30 mm)

| Ref | Component / Type | Package | Specification & Function | LCSC Part |
| :--- | :--- | :--- | :--- | :---: |
| **`U1`** | ESP32-C6-MINI-1U | SMD Module w/ U.FL| 32-Bit RISC-V 160MHz Host MCU, Wi-Fi 6, 802.15.4 TDMA, BLE 5.3, 4MB Flash, integrated U.FL port for coax pigtail / stubby antenna | `C5267233` |
| **`U2`** | BQ24075RGTR | QFN-16 (3x3mm) | 1.5A LiPo PMIC with Dynamic Power Path Management (Zero-reboot UPS operation) | `C96825` |
| **`U3`** | XC6206P332MR | SOT-23-3 | 3.3V / 250mA Low-Iq LDO Voltage Regulator | `C5446` |
| **`U4`** | ES8388 | QFN-28 (4x4mm) | 24-Bit / 96kHz Stereo Audio Codec with separate L/R HP amps & differential mic preamp | `C365736` |
| **`U5`** | ESP32-PICO-V3-02 | QFN-48 (7x7mm) | Bluetooth Classic / BLE Co-Processor (Dual-Engine OMB Lite: HFP HD Voice, A2DP, Cross-Bridge, BLE GATT) | `C2686884` |
| **`ANT1`** | 2450AT18x100 | SMD 3216 (1.2x3.2mm) | 2.45 GHz Ceramic Chip Antenna for ESP32-PICO-V3-02 Bluetooth Co-Processor (Phone / Display link) | `C2909988` |
| **`J1`** | TYPE-C-31-M-12 | SMT/THT IP67 | Waterproof 16-Pin USB-C Receptacle (5V charging on the go via powerbank/bike, WebUSB DFU, pod dock) | `C2765186` |
| **`J_HELMET`**| SM06B-SRSS-TB | 6-Pin JST-SH 1.0mm Horiz.| Internal Helmet Audio & PTT port on B.Cu (HP_OUT_L, HP_OUT_R, AGND_SPK, MIC_IN+, AGND_MIC, BTN_PTT; 0V DC) | `C136657` |
| **`BAT1`** | BM02B-SRSS-TB | SMD 1.0mm pitch | Connection on B.Cu (directly under `J1` USB-C at `Local 3.45, 15.05`) to internal 1000-mAh LiPo pouch cell (`Type 603040 / 602840`, with PCM) | `C2902341` |
| **`D1`** | WS2812B-2020 | SMD 2020 | RGB Status LED (Charge, Mesh channel, pairing indicator) | `C2843785` |
| **`D2`** | USBLC6-2SC6 | SOT-23-6 | High-speed TVS diode array for USB D+/D- and VBUS ESD protection | `C7519` |
| **`SW1..4`** | EVQ-P2 / KMT0 | SMD 3.5x2.8mm | 4x Tactile IP67 micro-switches (Power, Mesh, Vol+, Vol-) | `C318884` |
| **`R_NTC`** | 10k NTC 1% | 0402 | Battery temperature monitoring according to JEITA standard | `C25804` |

---

## 8c. PCBA 10: OMM 446 Analog & Digital PMR446 Module (`openmotorbridge_omm446_ucs`, 4-Layer FR4 TG150, 60 x 30 mm)

| Ref | Component / Type | Package | Specification & Function | LCSC Part |
| :--- | :--- | :--- | :--- | :---: |
| **`U1`** | ESP32-C6-MINI-1U | SMD Module w/ U.FL| 32-Bit RISC-V Host MCU, BLE 5.3 Setup, WebUSB DFU, 57600 Bd binary protocol (`0x68`) engine for NiceRF DMR818S | `C5267233` |
| **`U2`** | BQ24075RGTR | QFN-16 (3x3mm) | 1.5A LiPo PMIC with DPPM (In-operation USB charging, internal battery as UPS) | `C96825` |
| **`U3`** | DMR818S | 20-Pin SMD Module (39.5x24.0mm)| 446 MHz Analog FM & Digital DMR Tier I/II Transceiver (0.5W Low / 2W High via CMD `0x17`, DNP on PCBA 09) | `NiceRF DMR818S-U` |
| **`U4`** | ES8388 | QFN-28 (4x4mm) | 24-Bit Stereo Audio Codec for radio audio processing & helmet speakers | `C365736` |
| **`U5`** | ME6211C33M5G | SOT-23-5 | 3.3V / 500mA High-Speed Low-Dropout Voltage Regulator | `C82942` |
| **`U6`** | ESP32-PICO-V3-02 | QFN-48 (7x7mm) | Bluetooth Classic / BLE Co-Processor (Dual-Engine OMB Lite: HFP HD Voice, A2DP, Cross-Bridge, BLE GATT) | `C2686884` |
| **`ANT1`** | 2450AT18x100 | SMD 3216 (1.2x3.2mm) | 2.45 GHz Ceramic Chip Antenna for ESP32-PICO-V3-02 Bluetooth Co-Processor | `C2909988` |
| **`J1`** | TYPE-C-31-M-12 | SMT/THT IP67 | Waterproof 16-Pin USB-C Receptacle (5V DC power, charging on the go, WebUSB DFU, pod dock) | `C2765186` |
| **`J_HELMET`**| SM06B-SRSS-TB | 6-Pin JST-SH 1.0mm Horiz.| Internal Helmet Audio & PTT port on B.Cu (HP_OUT_L, HP_OUT_R, AGND_SPK, MIC_IN+, AGND_MIC, BTN_PTT; 0V DC) | `C136657` |
| **`J_RF`** | U.FL-R-SMT-1 | SMD U.FL Socket (B.Cu)| 50 Ohm U.FL RF connector for coax pigtail to waterproof SMA bulkhead or bike antenna | `C14899` |
| **`BAT1`** | BM02B-SRSS-TB | SMD 1.0mm pitch | Connection on B.Cu (directly under `J1` USB-C at `Local 3.45, 15.05`) to internal 1000-mAh LiPo pouch cell (`Type 603040 / 602840`, with PCM) | `C2902341` |
| **`D1`** | WS2812B-2020 | SMD 2020 | RGB Status LED (RX Green, TX Red, DMR Blue, Charging Yellow) | `C2843785` |
| **`D2`** | USBLC6-2SC6 | SOT-23-6 | High-speed TVS diode array for USB D+/D- and VBUS ESD protection | `C7519` |
| **`SW1..4`** | EVQ-P2 / KMT0 | SMD 3.5x2.8mm | 4x Tactile IP67 micro-switches (PTT, Mode, Ch+, Ch-) | `C318884` |

---

## 9. 1-Click Ordering Guide for JLCPCB (All PCBAs Fully Assembled)

All manufacturing packages reside in the repository under `hardware/production_packages/` as complete ZIP and CSV archives:

| Subassembly / PCBA | Gerber ZIP Archive | BOM CSV File | CPL (Pick & Place) CSV | Layers | Manufacturing Notes |
| :--- | :--- | :--- | :--- | :---: | :--- |
| **PCBA 01: Central Box** | `01_main_box_pcba_gerbers_jlcpcb.zip` | `01_main_box_pcba_bom_jlcpcb.csv` | `01_main_box_pcba_cpl_jlcpcb.csv` | **4 Layers** | ENIG (Gold), 1.6 mm, TG150, 2-sided SMT (LM5050-Q1 on B.Cu) |
| **PCBA 03: Universal Pod**| `03_pod_cartridge_pcba_gerbers_jlcpcb.zip` | `03_pod_cartridge_pcba_bom_jlcpcb.csv` | `03_pod_cartridge_pcba_cpl_jlcpcb.csv` | **4 Layers** | ENIG (Gold), 1.6 mm, Single-Sided SMT (Top; Order 2x per vehicle) |
| **PCBA 05: Front Node** | `05_front_node_pcba_gerbers_jlcpcb.zip` | `05_front_node_pcba_bom_jlcpcb.csv` | `05_front_node_pcba_cpl_jlcpcb.csv` | **4 Layers** | ENIG (Gold), 1.6 mm, TG150, 2-sided SMT (LM5050-Q1 on B.Cu) |
| **PCBA 05B: Glovebox Hub** | `05b_cockpit_breakout_pcba_gerbers_jlcpcb.zip` | `05b_cockpit_breakout_pcba_bom_jlcpcb.csv` | `05b_cockpit_breakout_pcba_cpl_jlcpcb.csv` | **2 Layers** | ENIG, 1.6 mm, TG150, 50 x 20 mm, 2-sided SMT (5x USB-C Dual-Edge + USB2514Bi) |
| **PCBA 05C: Mirror Pod** | `05c_mirror_pod_pcba_gerbers_jlcpcb.zip` | `05c_mirror_pod_pcba_bom_jlcpcb.csv` | `05c_mirror_pod_pcba_cpl_jlcpcb.csv` | **2 Layers** | ENIG, 1.6 mm, TG150, 18.25 x 14.0 mm, 2-sided Z-Stacked SMT (2x per bike, SW1 on B.Cu) |
| **PCBA 05D: Sensor Puck** | `05d_sensor_puck_pcba_gerbers_jlcpcb.zip` | `05d_sensor_puck_pcba_bom_jlcpcb.csv` | `05d_sensor_puck_pcba_cpl_jlcpcb.csv` | **4 Layers** | ENIG, 1.6 mm, TG150, 34 x 34 mm, Single-Sided SMT Top (SAM-M10Q, TMP117, OPT3001, SPH0645) |
| **PCBA 06: MagSafe Dock** | - | - | - | - | *Purged in v10.0* (replaced by COTS 4-Pin IP67 magnetic breakaway coupling) |
| **PCBA 07: Smart-Keyfob** | `07_smart_keyfob_pcba_gerbers_jlcpcb.zip` | `07_smart_keyfob_pcba_bom_jlcpcb.csv` | `07_smart_keyfob_pcba_cpl_jlcpcb.csv` | **4 Layers** | ENIG (Gold), 1.0 mm, TG150, 2-sided SMT |
| **PCBA 08: Radar 2.0 Sub-MCU** | `08_radar_submcu_pcba_gerbers_jlcpcb.zip` | `08_radar_submcu_pcba_bom_jlcpcb.csv` | `08_radar_submcu_pcba_cpl_jlcpcb.csv` | **2 Layers** | ENIG (Gold), 1.2 mm, TG150, SMT Top (4-Pin JST-GH bus, 36x WS2812B) |
| **PCBA 09: OMM UCS Module** | `09_omm_ucs_pcba_gerbers_jlcpcb.zip` | `09_omm_ucs_pcba_bom_jlcpcb.csv` | `09_omm_ucs_pcba_cpl_jlcpcb.csv` | **4 Layers** | ENIG (Gold), 1.0 mm, TG150, 2-sided SMT (ECE 22.06 & Pod) |
| **PCBA 10: OMM 446 UCS** | `10_omm446_ucs_pcba_gerbers_jlcpcb.zip` | `10_omm446_ucs_pcba_bom_jlcpcb.csv` | `10_omm446_ucs_pcba_cpl_jlcpcb.csv` | **4 Layers** | ENIG (Gold), 1.0 mm, TG150, 2-sided SMT (ECE 22.06 & Pod) |

---

## 10. Mechanical & Enclosure BOM (3D Printing MJF PA12 & Hardware)

All main enclosures (Central Box, Saddlebag Pods, Front Node) utilize the **screwless v10.0 Dual-Rail Monocoque Slide-In Architecture** (tool-less dovetail slide-in trays with compression O-ring front lids and magnetic latching). All mounting brackets and clamps strictly follow the **IKEA Principle**: **Zero heat-set threaded brass inserts and zero self-tapping screws into plastic!** All clamps exclusively feature form-fit captive hexagonal nut pockets for standard metric stainless steel nuts (DIN 934 / DIN 985).

### 10.1 Base System (Universal for Every Motorcycle)
| Subassembly | STL File Path | Qty | Material & Process | Function & Description |
| :--- | :--- | :---: | :--- | :--- |
| **Main Box Monocoque Tub (Type A)** | [`000_monocoque_tub.stl`](../../hardware/cad/stl/01_main_box/000_monocoque_tub.stl) | **1** | MJF PA12 / ASA | Screwless monocoque outer tub ($140 \times 70 \times 35\,\text{mm}$) with dovetail rails & 4x M4 silentblock flanges |
| **Main Box Slide-In Tray** | [`010_slide_tray.stl`](../../hardware/cad/stl/01_main_box/010_slide_tray.stl) | **1** | MJF PA12 / ASA | Tool-less internal tray for `PCBA 01` & 2,200 mAh flat LiPo ($68 \times 39 \times 5.0\,\text{mm}$) |
| **Main Box Slide-In Lid** | [`020_slide_lid.stl`](../../hardware/cad/stl/01_main_box/020_slide_lid.stl) | **1** | MJF PA12 / ASA | L-profile front lid with 1.5 mm silicone seal groove, Gore ePTFE vent seat & two-cable outlet |
| **Pod Monocoque Tub (Type B)** | [`002_pod_housing_base.stl`](../../hardware/cad/stl/02_pod_base/002_pod_housing_base.stl) | **2** | MJF PA12 / ASA | Screwless saddlebag pod monocoque tub ($150 \times 70 \times 38\,\text{mm}$) for Pod 1 & Pod 2 |
| **Pod Slide-In Tray** | [`011_pod_slide_tray.stl`](../../hardware/cad/stl/02_pod_base/011_pod_slide_tray.stl) | **2** | MJF PA12 + TPU 95A | Slide-in tray for `PCBA 03` with universal TPU elastomer bed for OEM headsets & OMM UCS |
| **Pod Slide-In Lid** | [`021_pod_slide_lid.stl`](../../hardware/cad/stl/02_pod_base/021_pod_slide_lid.stl) | **2** | MJF PA12 / ASA | Tool-free L-profile front lid with 1.5 mm seal groove & 4-pin bus entry |
| **Universal Actuator Slide Bracket**| [`012_universal_actuator_slide_bracket.stl`](../../hardware/cad/stl/02_pod_base/012_universal_actuator_slide_bracket.stl) | **2** | MJF PA12 / ASA | Continuously adjustable 15–85 mm slide guide for 2x mini solenoids (`JF-0530B`) for cold-start |
| **Under-Perch Mirror Pod Housing**| [`under_perch_mirror_pod.stl`](../../hardware/cad/stl/05_accessories/under_perch_mirror_pod.stl) | **2 Sets** | MJF PA12 + Clear Resin | 4-piece, 100% Left/Right-identical mirror stem housing (`base`, `cover`, 45° thumb rocker `button`, angled TIR prism `lens`) for `PCBA 05C` ($18.25 \times 14.0\,\text{mm}$) |
| **Front Node Monocoque Tub** | [`001_front_node_monocoque_tub.stl`](../../hardware/cad/stl/04_front_node/001_front_node_monocoque_tub.stl) | **1** | MJF PA12 / ASA | Screwless cockpit monocoque tub (Type A, $98 \times 58 \times 22\,\text{mm}$) with 4-in-1 floor (AMPS, silentblocks), 4x M2.5 standoffs for `PCBA 05` & Knowles MEMS acoustic vent |
| **Front Node L-Slide Lid** | [`020_front_node_slide_lid.stl`](../../hardware/cad/stl/04_front_node/020_front_node_slide_lid.stl) | **1** | MJF PA12 / ASA | L-profile slide lid with wedge lock, Slam-to-Shut latches, 2.4/5 GHz dual antenna clips & Sensor Puck snap dock |
| **Front Node Cable Glands**| [`front_node_cable_glands_tpu.stl`](../../hardware/cad/stl/04_front_node/front_node_cable_glands_tpu.stl) | **1 Pair**| TPU 95A / 85A | Flexible split sealing comb for front USB and signal wiring |
| **Front Node USB-C Cap** | [`front_node_usbc_cap_tpu.stl`](../../hardware/cad/stl/04_front_node/front_node_usbc_cap_tpu.stl) | **1** | TPU 95A / 85A | Elastic dust cap with retention tether for service port |
| **Modular Sensor Puck Enclosure**| [`sensor_puck_top.stl`](../../hardware/cad/stl/05_accessories/sensor_puck_top.stl) | **1 Set** | MJF PA12 / ASA | 2-piece enclosure (`sensor_puck_top.stl` & `sensor_puck_bottom.stl`) for `PCBA 05D` ($34 \times 34\,\text{mm}$) |
| **Glovebox 5-Port USB-C Hub** | [`glovebox_power_injection_hub.stl`](../../hardware/cad/stl/04_front_node/glovebox_power_injection_hub.stl) | *Opt. (1)* | MJF PA12 / ASA | *(Historically archived / Replaced by 30W Qi Puck)* Form-fitting hub enclosure for `PCBA 05B` |
| **Fairing Tube Clamp**| [`front_node_fairing_tube_clamp.stl`](../../hardware/cad/stl/04_front_node/front_node_fairing_tube_clamp.stl) | *Opt. (1)* | MJF PA12 / ASA | 2-piece tube clamp (Ø 12–22 mm) for fairing stay & subframe struts |

### 10.2 OMM UCS Enclosures & Pod Mounting (ECE 22.06 & Gateway Operation)
> **Architecture Note:** In the v10.0 Monocoque Architecture, the universal TPU elastomer bed on `011_pod_slide_tray.stl` holds commercial OEM headsets (Sena Spider/50S/60X, Cardo Packtalk Edge) as well as autonomous OMM UCS modules directly without model-specific rigid plastic cassettes!

| Subassembly | STL File Path | Qty | Material | Function & Description |
| :--- | :--- | :---: | :--- | :--- |
| **OMM UCS Enclosure Top Shell**| [`omm_ucs_top_shell.stl`](../../hardware/cad/stl/03_pod_cartridges/omm_ucs_top_shell.stl) | *Opt. (1..2)*| MJF PA12 / ABS | Autonomous OMM UCS top shell for `PCBA 09` / `PCBA 10` with 4x DIN 934 M2 captive nut pockets |
| **OMM UCS Enclosure Bottom Shell**| [`omm_ucs_bottom_shell.stl`](../../hardware/cad/stl/03_pod_cartridges/omm_ucs_bottom_shell.stl) | *Opt. (1..2)*| MJF PA12 / ABS | Autonomous OMM UCS bottom shell with ECE 22.06 snap lugs, seal groove & SMA bulkhead |
| **OMM UCS Silicone Keypad**| [`omm_ucs_silicone_keypad.stl`](../../hardware/cad/stl/03_pod_cartridges/omm_ucs_silicone_keypad.stl) | *Opt. (1..2)*| Shore 50A Silicone| Seamless 100% waterproof 4-button switch pad with diffuse LED dome |
| **OMM UCS Cartridge/Helmet Cradle**| [`cartridge_insert_omm_ucs.stl`](../../hardware/cad/stl/03_pod_cartridges/cartridge_insert_omm_ucs.stl) | *Opt. (1..2)*| MJF PA12 / ASA | Form-fitted ECE 22.06 UCS cradle & cartridge adapter plate |

### 10.3 Vehicle-Specific Mounting Kits (3D Printed Parts)
* **Kit 1: BMW R1250 / R1300 GS (Standard / Vario Panniers):**
  * `adventure_transition_dock_base.stl` (2 pcs): Pannier-independent base cradles for the seat frame crease (Ø 28 mm tube) with 4x strap hook clearance pockets and 2-wire DC guide channel.
  * `adventure_transition_dock_lid.stl` (2 pcs): Aerodynamic body lids with transition crease & Cardo/Sena cutouts.
  * `adventure_underseat_cross_rail.stl` (1 pc): Rigid under-seat saddle bridge locking left and right docks with integrated 2-wire DC conduit.
  * `adventure_rack_radar_mount.stl` & `adventure_rack_radar_clamp_cap.stl` (1 pc each): Minimal, roost-shielded rear radar mount beneath luggage bridge (Ø 18 mm tube) with bottom-accessible M5 bolts and stone-deflector wedge.
  * `radar_swivel_tilt_cradle.stl` (1 pc): Heavy-duty swivel tilt cradle (Actioncam/GoPro-Hirth) with 2x M4 screws into radar housing.
* **Kit 2: BMW R1250 / R1300 GSA (Adventure with Ø 18 mm Stainless Rack):**
  * `adventure_gsa_cage_dock_body.stl` & `adventure_gsa_clamp_cap.stl` (2 pcs each): Heavy-duty cage docks for Pod 1 & 2 in the 45 mm dead space of the pannier frame with 85 mm dual-saddle clamp, 4x strap hook clearance pockets, stone-guard wedge & concealed 2-wire DC conduit with zip-tie anchor in tube shadow.
  * `adventure_rack_radar_mount.stl` & `adventure_rack_radar_clamp_cap.stl` (1 pc each): Roost-shielded rear radar mount under luggage bridge.
  * `radar_swivel_tilt_cradle.stl` (1 pc): Heavy-duty swivel tilt cradle with 2x M4 screws.
* **Kit 3: Harley-Davidson Touring & Classic Bagger (Street Glide, Road Glide, CVO, CVO ST, Road King Special):**
  * `saddlebag_lid_dock.stl` (2 pcs): Hard saddlebag lid mounting docks for Pod 1 & 2 with hinge Torx flange, 4x strap hook clearance pockets & 4-wire automotive strain relief.
  * `010_saddlebag_hole_grommet_split.stl` (2 pcs): Split EPDM/TPU grommet for Ø 4.2 mm 4-wire bus cable in OEM Ø 19.0 mm forward wall bore (100% Zero-Drill, above swingarm pivot) incl. U-slotted tunnel-spacer ring.
  * `radar_license_plate_bracket.stl` (1 pc): Vibration-isolated license plate radar bracket for Branch 4 (Radar).
  * `radar_swivel_tilt_cradle.stl` (1 pc): Radar 2.0 heavy-duty center-of-gravity swivel tilt cradle (Actioncam/GoPro-Hirth) with 2x M4 bolts and 36-tooth radial Hirth rosette.
  * `radar_mr20_housing.stl` & `radar_mr20_radome.stl` (1 pc): Radar 2.0 PA12 wing housing with tire roost deflector and PC radome.
  * `cots_magnetic_frame_dock_body.stl` (1 pc) & `cots_magnetic_frame_clamp.stl` (1 pc): COTS 4-pin magnetic frame dock for tool-free saddlebag removal at Ø 26 mm frame tube (optional; omitted when using pure inline-breakaway harness).
  * `glovebox_power_injection_hub.stl` (1 pc): 4-Port glovebox media & power-injection hub for right glovebox (Zero-drill pass-through, taps OEM USB-C to Skyline OS / Boom! Box, 30W phone fast charge, 10W switched dongle port, free media port; action-cam connects directly at Front Node).
  * `cockpit_speaker_corner_pod.stl` (2 pcs): Symmetrical Cockpit Display Pods for lower inner corners of Rockford Fosgate speaker grilles (Bagger / CVO ST).
* **Optional Bobber & Custom Bike Parts:**
  * `radar_center_underfender_mount.stl` (1 pc): Stealth Center Under-Fender Mount with 46 mm drop and integrated 42 mm tire roost deflector shield.
  * `radar_swivel_tilt_cradle.stl` (1 pc): Heavy-duty swivel tilt cradle with 2x M4 screws.
* **Kit 4: Support Car / Van Convoy Kit (Car-Kit / Reference Kit 5):**
  * `car_sun_visor_pod_clip.stl` (2 pcs): Quick-release spring clips for secure, vibration-free mounting of Pod 1 and Pod 2 to the sun visors in chase car or van (driver and passenger side).
  * `glovebox_power_injection_hub.stl` (1 pc): Form-fitting hub enclosure for center console / armrest (power-injection & USB host tap in chase vehicle).
  * `car_dashboard_wedge_dock.stl` (1 pc): Windshield base conversion wedge for remote snap-on sensor puck (`sensor_puck_environmental.stl`) in non-metallized toll window.


---

## 11. Pre-Assembled COTS Harnesses & RF Antennas (Zero Crimping, Zero Soldering!)

No custom wire harnessing or crimping is required. The system leverages 100% commercially available, industrially molded standard cables (COTS):

### 11.1 The Two-Cable Architecture of the Central Box

```text
               TWO-CABLE ARCHITECTURE (PLUG-AND-PLAY COTS FINISHED HARNESSES)
+-------------------------+
| CENTRAL BOX (PCBA 01)   |
| (Under Rider Seat)      |
+-+---------------------+-+
  |                     |
  | [J1]                | [J_PERIPH]
  v                     v
CABLE 1 (Vehicle & CAN) CABLE 2 (OMB Periphery Bus)
Deutsch DTM06-6S (IP68) 16-Pin Automotive Header (IP68)
  |                     |
  +-> Pin 1: KL30 (+12V) +-> Branch 1 (1.5 m, AWG22/28): Front Node (60W USB-PD + USB 2.0 D+/D-)
  +-> Pin 2: KL15 (Ign)  +-> Branch 2 (1.0 m, AWG22/28): Pod 1 Left (30W USB-PD + USB 2.0 D+/D-)
  +-> Pin 3: GND (Earth) +-> Branch 3 (1.0 m, AWG22/28): Pod 2 Right (30W USB-PD + USB 2.0 D+/D-)
  +-> Pin 4: CAN_H       +-> Branch 4 (0.5 m, AWG20/26): Rear Radar MR20 (12V switched + Telemetry)
  +-> Pin 5: CAN_L
  +-> Pin 6: SHIELD
```

### 11.2 The 12V Workshop & Chase Vehicle Y-Adapter Harness ("Bench & Support-Car Harness")

For laboratory testing (bench commissioning without motorcycle harness) as well as mobile deployment in convoy chase vehicles (support van, rental car, race director car), the universal **12V Y-adapter harness** is utilized. It powers Front Node and Central Box in parallel from any 12V DC power source.

**Architectural Advantage:** The USB-C port of the Central Box remains completely free on the hardware level for wired connections to the car's infotainment head unit (Apple CarPlay / Android Auto audio and display mirroring) or to a laptop (WebSerial flashing):

| Component / Subassembly | Specification / Part Number | Sourcing / P/N | Qty | Function |
| :--- | :--- | :--- | :---: | :--- |
| **12V DC Supply Plug** | Cigarette lighter plug with 5A fuse ($5 \times 20\,\text{mm}$) & LED *or* 4mm banana plugs | COTS Standard | 1 pc | Connects to 12V vehicle socket or lab power supply |
| **Main Trunk Cable** | FLRY-B $2 \times 0.75\,\text{mm}^2$ (AWG18), length $1.0\,\text{m}$ (Red: +12V, Black: GND) | Automotive wire | 1 m | Feed line to Y-junction point |
| **Branch A (Front Node)** | JST JWPF 2-Pin receptacle `02R-JWPF-VSLE-S` with socket pins `SWPR-001T-P025` | JST / Mouser | 1 pc | Pin 1: +12V (Red, KL15), Pin 2: GND (Black), lead $1.5\,\text{m}$ ($2 \times 0.5\,\text{mm}^2$) |
| **Branch B (Central Box)** | Deutsch DTM 6-Pin receptacle `DTM06-6S`, wedgelock `WM-6S`, sockets `0462-201-20141` | TE Connectivity / Mouser | 1 pc | Pin 1: KL30 (+12V), Pin 2: KL15 (+12V jumpered), Pin 3: GND (Black), lead $0.5\,\text{m}$ ($2 \times 0.75\,\text{mm}^2$) |
| **Sealing Plugs (DTM-6)** | Size 20 sealing plugs `0413-204-2005` (White/Red) | TE Connectivity | 3 pcs | IP68 sealing of unused chambers 4–6 (CAN pins) |
| **Opt. Branch C (Radar)** | JST JWPF 2-Pin receptacle `02R-JWPF-VSLE-S` with socket pins `SWPR-001T-P025` | JST / Mouser | Opt. (1)| Pin 1: +12V, Pin 2: GND, lead $0.5\,\text{m}$ ($2 \times 0.35\,\text{mm}^2$) for radar bench test |
| **Heatshrink / Y-Splice** | Raychem ATUM 4:1 adhesive-lined heatshrink or molded boot | TE Connectivity | 1 pc | Watertight, strain-relieved encapsulation of the Y-junction |

### 11.3 RF Antennas & Sensors (COTS)
1. **Shielded 4-Wire Automotive Backbone Cable (2.5 m):** 2x AWG22 + 2x AWG28 twisted with foil shield for USB 2.0 & up to 60W USB-PD.
2. **LoRa 868 MHz Flex Antenna (1 pc):** **Taoglas FXP895** ($110 \times 20 \times 0.8\,\text{mm}$) with 50 $\Omega$ U.FL feed for Central Box lid pocket.
3. **Multi-GNSS Module (1 pc):** **u-blox SAM-M10Q** with integrated $15.5 \times 15.5\,\text{mm}$ ceramic patch antenna on PCBA 05D, connected to port `SENSOR` of Front Node.
4. **Environmental Sensors (PCBA 05D I2C Bus):**
   * **TI TMP117:** High-precision temperature sensor ($\pm 0.1\,^\circ\text{C}$) for black ice early warning.
5. **868 MHz Miniature Magnetic Roof Mount Antenna (1 pc, Default in Car Kit):** Compact $\varnothing 30\,\text{mm}$ magnetic base with 8 cm stainless whip (+3.0 dBi) and $2.5\,\text{m}$ RG-174 coaxial cable (SMA male) for scratch-free roof mounting (overcoming 20-30 dB chassis attenuation). Complemented by a $100\,\text{mm}$ IP67 SMA female to U.FL bulkhead pigtail with O-ring for Central Box rear knockout.

### 11.4 Pre-Assembled COTS Harnesses for Front Node & Peripherals (v10 Multi-Port)

For all interconnections between the hermetic IP68 Front Node, the Glovebox Hub, and cockpit/vehicle peripherals, **factory pre-crimped COTS cables (Plug & Play)** are utilized exclusively. Zero manual crimping or field soldering is required:

| Function / Assembly | Header on PCB | Connector Type & Pitch | Mating End / Enclosure Outlet | Length | Sourcing / Model |
| :--- | :--- | :--- | :--- | :---: | :--- |
| **Glovebox 30W Fast-Charge Feed** | Front Node `J7` / USB-Out | USB-C Plug | Glovebox Qi Puck & USB-C Fast-Charge | 60 cm | Shielded 30W USB-PD charging cable (pure 2-wire DC feed) |
| **Magnetic Qi Charging Puck** | Glovebox DC Feed | USB-C Receptacle | Inductive charging (MagSafe) in right glovebox | 15 cm | COTS 15W Qi/Qi2 magnetic puck (approx. 20–22W DC input) |
| **Auxiliary USB-C Fast-Charge Port**| Glovebox DC Feed | USB-C Receptacle | Wired charging (secondary phone / tablet) | Direct | COTS USB-C PD 3.0 panel-mount port |
| **Action Cam Power Supply** | Front Node `J8` (`CAM 5V`) | JST-PH 2-Pin (2.0 mm) | Action Cam (GoPro / Insta360) on handlebar/screen | 30–50 cm | COTS JST-PH to USB-C power-only charging cable (10W) |
| **Navi 12V Power Supply** | Front Node `J_NAV` (`NAV 12V`) | JST-PH 2-Pin (2.0 mm) | GPS Navigator (Garmin Zumo / TomTom Rider) | 30–50 cm | COTS JST-PH 2P pigtail (switched 12V) |
| **Auxiliary Light Output** | Front Node `J_AUX_LIGHT` (`AUX 12V`)| JST-PH 2-Pin (2.0 mm) | Auxiliary driving lights / fog lights | 40 cm | COTS JST-PH 2P pigtail (switched 12V / 3.5A via TPS1H100) |
| **Left Mirror Pod (PTT & BSD)** | Front Node `J_POD_L` | JST-GH 4-Pin (1.25 mm Latch) | `PCBA 05C` in left Under-Perch Mirror Pod (`J1`) | 45 cm | COTS JST-GH 4P cable (PTT switch & 2x amber BSD alert LEDs) |
| **Right Mirror Pod (CAM & BSD)**| Front Node `J_POD_R` | JST-GH 4-Pin (1.25 mm Latch) | `PCBA 05C` in right Under-Perch Mirror Pod (`J1`) | 45 cm | COTS JST-GH 4P cable (Action cam tag button & 2x BSD LEDs) |
| **Sensor Puck (GNSS / Climate / Light / Baro)** | Front Node `J_SENSOR_EXT` | JST-GH 8-Pin (1.25 mm Latch) | `PCBA 05D` in Sensor Puck enclosure (`J1`) | 15–30 cm | COTS JST-GH 8P cable (`3V3`, `GND`, `I2C_SDA`, `I2C_SCL`, `GNSS_TIMEPULSE`, `GNSS_TX`, `GNSS_RX`, `GNSS_RESET_N`) |
| **MR20 Radar Pigtail Adapter** | Radar `PCBA 08` `J2` | JST-SH 4-Pin (1.0 mm) | Y-cable adapter: JST-SH 4P to DC 5.5/2.1mm 90° (12V) + JST-PH 6P receptacle (TX/RX/GND) | 8–10 cm | Modular pigtail cable (vibration decoupling) |
| **Central Box Service Port**| Central Box `PCBA 01` `J3` | USB-C SMD Receptacle | Waterproof USB-C receptacle (IP67) at front lid | Direct | Integrated in `020_slide_lid.stl` |
| **UPS LiPo Battery Plug** | Central Box `PCBA 01` `J5` | Micro-Lock Plus 4-Pin (1.25 mm) | Integrated harness with 10k NTC of 2,200 mAh LiPo pack | 8 cm | Pre-crimped on LiPo battery pouch |

### 11.5 Gateway Adapter Cables for OEM Intercoms (Header `J_AUDIO_PWR` / 8-Pin JST-SH)

To operate commercial OEM intercom modules completely non-destructively and without voiding factory warranties, the 8-pin **JST-SH 1.0 mm Header `J_AUDIO_PWR`** on `PCBA 03` connects to model-specific COTS adapter cable harnesses. Complete physical separation of high-current power return (`PGND`) and audio references (`AGND_SPK`, `AGND_MIC`) eliminates all ground-loop charging and Mesh TDMA buzzing:

| Headset Model / Class | Adapter Cable Type & Connectors | 8-Pin JST-SH Header Pinout | Length | Function & Key Features |
| :--- | :--- | :--- | :---: | :--- |
| **Sena SPIDER X Slim**<br>*(OMB Reference K2a)* | **8-Pin JST-SH to 3-Way Pigtail:**<br>- 2-Pin Micro-JST (Direct-DC 3.85V)<br>- 2.5 mm Jack (Mic In)<br>- 3.5 mm Stereo Jack (Spk Out) | **Pin 1:** `GND` (Power Return)<br>**Pin 2:** `VCC_5V_PROT` (Feed to MP2315 step-down $\rightarrow 3.85\,\text{V}$)<br>**Pin 3:** `GND` (Ground Reference)<br>**Pin 4:** `POD_IO_DP_L` (Spk L $\rightarrow$ ES8388 Line-In L via `U4` NO)<br>**Pin 5:** `POD_IO_DM_R` (Spk R $\rightarrow$ ES8388 Line-In R via `U4` NO)<br>**Pin 6:** `OMM_DETECT` (**Open / N/C** $\rightarrow$ `R9` pull-up to 3.3V holds `U4` in NO/Analog)<br>**Pin 7:** `VOICE_OUT` (Audio from ES8388 DAC $\rightarrow$ Sena Mic)<br>**Pin 8:** `PTT_BTN` (PTT Button / N/C) | 8 cm | **Zero Pogo-Pins & Zero Hum:** Direct 3.85V battery-free supply. High DC return current flows solely across Pin 1 (`GND`). Audio lines stay 100% hum-free over zero-current Pin 3! |
| **Cardo Packtalk Edge / Pro**<br>*(Class 4 DMC Gen2)* | **8-Pin JST-SH to 3.5mm, Micro-2Pin & 90° USB-C:**<br>- 3.5 mm Stereo Jack (Spk Out L/R)<br>- Cardo 2-Pin Micro Plug (Mic In)<br>- Right-Angle USB-C (5V Charge Port) | **Pin 1:** `GND` (USB-C charge return up to 500 mA)<br>**Pin 2:** `VCC_5V_PROT` (USB-C 5V charge & run power)<br>**Pin 3:** `GND` (Ground Reference)<br>**Pin 4:** `POD_IO_DP_L` (Spk L $\rightarrow$ ES8388 Line-In L via `U4` NO)<br>**Pin 5:** `POD_IO_DM_R` (Spk R $\rightarrow$ ES8388 Line-In R via `U4` NO)<br>**Pin 6:** `OMM_DETECT` (**Open / N/C** $\rightarrow$ `R9` pull-up to 3.3V holds `U4` in NO/Analog)<br>**Pin 7:** `VOICE_OUT` (Audio from ES8388 DAC $\rightarrow$ Cardo Mic)<br>**Pin 8:** `PTT_BTN` (PTT Button / N/C) | 10 cm | Connects Air-Mount cradle or pogo pads. 500 mA charging current returns across Pin 1; audio lines stay completely decoupled on pins 3, 4, 5, and 7 -- zero charging whine in helmet! |
| **OpenMotorMesh (OMM) 2.4 GHz / 446**<br>*(Class C/D Native UCS)* | **8-Pin JST-SH to USB-C (90° Angled, 4-Conductor):**<br>- 8-Pin JST-SH 1.0mm Socket<br>- Right-Angle USB-C Plug (VBUS, GND, D+, D-) | **Pin 1:** `GND` (USB-C GND Power Return)<br>**Pin 2:** `VCC_5V_PROT` (USB-C VBUS 5V supply & UPS charge)<br>**Pin 3:** `GND` (Ground Reference)<br>**Pin 4:** `POD_IO_DP_L` $\rightarrow$ USB-C D+ (`OMM_USB_DP` to CH554E USB Host via `U4` NC)<br>**Pin 5:** `POD_IO_DM_R` $\rightarrow$ USB-C D- (`OMM_USB_DM` to CH554E USB Host via `U4` NC)<br>**Pin 6:** `OMM_DETECT` (**GND bridge inside connector / LOW** $\rightarrow$ switches `U4` to NC/Digital)<br>**Pin 7..8:** N/C (Analog paths unpopulated) | 5 cm | **Pure Digital USB 2.0 Full-Speed Audio Channel:** Losslessly transfers digital PCM/Opus audio stream between CH554E USB-Host / ESP32-C6 (`PCBA 03`) and OMM module (`PCBA 09`/`10`). Zero D/A conversion losses, zero common-impedance hum. |

### 11.6 Mechatronic Cold-Start & Digital 4-Wire Automotive Bus

In OpenMotorBridge v10.0, automated mechatronic cold-start boot is handled via 2 mini-solenoids on the universal slide bracket (2.0 s simultaneous pulse upon KL15 ignition ON via `J_ACT` / dual AO3400A MOSFETs on PCBA 03), while routine PTT and media control is handled digitally via BLE GATT / AVRCP or direct OptoMOS PTT keying:

1. **Mechatronic Cold-Start Actuators (JF-0530B):**
   * Two mini linear solenoids (12V DC, 300 mA, 10 mm stroke, ~4 N push force) fitted with soft Shore A50 silicone caps mounted on `012_universal_actuator_slide_bracket.stl`. They physically actuate OEM intercom buttons (e.g. Cardo Intercom + Media, Sena Phone + Jog button) for 2.0 s upon KL15 power-up, waking dormant intercoms without voiding warranties or draining batteries in standby.
2. **4-Wire Automotive Bus Cable:**
   * **Specification:** Shielded 4-conductor automotive cable (2x AWG22 power `VCC_BUS` / `GND`, 2x AWG28 twisted `USB_D-` / `USB_D+`).
   * **Routing:** From Central Box harness through Harley frame caddy (ZERO tank removal) to saddlebag breakaway coupling.
3. **OptoMOS PTT Keying (`CPC1017N`):**
   * Keys analog radios (Midland PMR446) or audio ports bounce-free in $< 10\,\mu\text{s}$ against ground.
4. **USB-PD Power-Cycling & In-Bag Fast Charge:**
   * Powers OEM communicators ON and OFF gracefully via software power-gating and supplies up to 30W USB-PD fast charging per pod.

### 11.7 Pannier Disconnect (Industrial 4-Pin Magnetic Pogo Breakaway Coupler IP67 COTS) & Mounting

Instead of the former proprietary `PCBA 06` board, the tool-free pannier breakaway connection for the **4-wire automotive bus (`VCC_BUS`, `GND`, `USB_D-`, `USB_D+`)** is engineered with an industrial **4-Pin Magnetic Pogo Breakaway Coupler (IP67/IP68 COTS)**:

```text
                   THE 4-PIN MAGNETIC POGO SADDLEBAG DISCONNECT (IP67 COTS)
  +--------------------+                                    +--------------------+
  | BIKE FRAME         |                                    | HARD SADDLEBAG     |
  | (Under rider seat  |                                    | (Pannier / Vario)  |
  |  at Ø 26 mm tube)  |                                    |                    |
  | [cots_magnetic_    |     Magnetic Breakaway Coupling    | [010_saddlebag_    |
  |  frame_dock.stl]   |     (10 - 15 N axial hold force)   |  grommet_split.stl]|
  |   +--------------+ |             (Click!)               | +----------------+ |
  |   | 4-Pin Magnet-| | <================================> | | 4-Pin Magnet-  | |
  |   | Pogo SOCKET  | |  VCC_BUS (30W), GND, USB_D+, D-    | | Pogo PLUG      | |
  |   +-------+------+ |                                    | +-------+--------+ |
  +-----------|--------+                                    +---------|----------+
              | 4-Wire PUR (AWG20/24 shielded)                        | 4-Wire PUR (AWG20/24)
              v                                                       v (on lid tether)
   [Central Box J6 Branch 2/3]                              [Saddlebag Pod PCBA 03 J_BUS]
```

1. **The Magnetic Coupler (COTS):**
   * Industrial 4-Pin magnetic pogo connector (IP67/IP68 waterproof with gold-plated pogo pins for power + USB 2.0 data and N52 neodymium ring magnets).
   * Electrical parameters: Up to $5.0\,\text{A}$ continuous current on power pins (supporting 30W USB-PD per pod) plus shielded differential `USB_D+`/`USB_D-`; contact resistance $< 30\,\text{m}\Omega$.
   * **Mechanic-Proof Breakaway:** Disconnects non-destructively under $10\dots 15\,\text{N}$ axial pull if luggage is removed in shop or hotel without uncoupling. Self-aligns upon reinstallation.
2. **Mechanical Frame Mounting (Bike Side):**
   * **Option A (Elastic Inline Breakaway Harness - Standard for Adventure Bikes):** The magnetic coupler floats inline, sealed in resin and adhesive-lined heatshrink, held by an EPDM clip or cable tie to frame tube or passenger footpeg bracket. Zero rigid frame dock required.
   * **Option B (Stationary COTS Frame Dock for Baggers/Harley):** Sits form-fitting inside [`cots_magnetic_frame_dock.scad`](../../hardware/cad/scad/02_pod_base/parts/cots_magnetic_frame_dock.scad). Clamped to Ø 25.4–28.6 mm frame tube via `cots_magnetic_frame_clamp.stl` with 4x M3 screws into captive DIN 934 nut pockets (100% solder-free).
3. **Mechanical Saddlebag Mounting (100% Zero-Drill):**
   * **Mounting Location:** Forward OEM saddlebag mounting bore (above swingarm pivot) in complete spray shadow.
   * **100% Zero-Drill (OEM $\varnothing 19.0\,\text{mm}$ Hole):** Factory rubber isolator is removed; pre-assembled OMB harness slides smoothly through bare $\varnothing 19\,\text{mm}$ bore without de-pinning.
   * **Split Grommet & U-Tunnel Spacer Ring:** Split EPDM/TPU grommet ([`010_saddlebag_hole_grommet_split.scad`](../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad)) wraps around cable and M8 sleeve. A C-slotted 4 mm PA12-CF/Alu spacer transfers clamping force directly to the sleeve, keeping 360° lever freedom. Saddlebag remains 100% watertight (IP67).
   * **Integral Stage-1 Strain Relief:** Cable tie tower on grommet anchors cable. Any $10\dots 15\,\text{N}$ pull transfers into the saddlebag wall, never straining internal wiring.

### 11.8 OMM UCS Helmet Accessories: Audio Harness, RF Coaxial Pigtails & Stubby Antennas

For standalone helmet operation of both intercom modules (**PCBA 09: OMM 2.4 GHz HD-Mesh** and **PCBA 10: OMM 446 PMR/DMR**) in standard ECE 22.06 UCS slots, commercially available COTS accessories provide plug-and-play assembly:

1. **OMM UCS Helmet Audio & PTT Harness (`J_HELMET` Pigtail):**
   * **PCB Side:** 6-Pin JST-SH female connector ($1.0\,\text{mm}$ pitch, gold-plated crimp contacts, positive snap-lock to header `J_HELMET` on `B.Cu`).
   * **Wire Harness:** High-flex AWG30/32 silicone wires (halogen-free, flexible routing beneath helmet cheek pads, length $120\dots 150\,\text{mm}$).
   * **Helmet Interfacing:**
     - **Speakers:** $3.5\,\text{mm}$ inline gold-plated stereo jack for 40 mm helmet speakers (JBL, Sena HD) carrying Pin 1 (`HP_OUT_L`), Pin 2 (`HP_OUT_R`), and Pin 3 (`AGND_SPK`).
     - **Microphone:** 2-Pin Micro-JST / Molex PicoBlade socket for boom or adhesive ECM microphone carrying Pin 4 (`MIC_IN+`) and Pin 5 (`AGND_MIC`).
     - **PTT Switch:** 2-conductor lead to weather-sealed velcro/finger PTT button carrying Pin 6 (`BTN_PTT`) keyed to GND.
   * **Zero Charging Whine / Hum:** The harness carries **0 V DC power**. Ground-loop hum and switching noise from charging regulators are physically impossible!
   * **Grommet Routing:** Exits smoothly through the $7.0 \times 9.0\,\text{mm}$ floor cutout in the lower shell directly into helmet liner recesses.

2. **RF Micro-Coaxial Pigtail (U.FL to SMA Bulkhead):**
   * **Coax Cable:** 50 $\Omega$ low-loss micro-coax (RG-178 with FEP jacket or $\varnothing 1.13\,\text{mm}$ silver-plated, length $45\dots 50\,\text{mm}$, shielding $> 60\,\text{dB}$, insertion loss $< 0.15\,\text{dB}$).
   * **PCB Side:** IPEX MHF1 / U.FL female snap connector (clicks onto `U1` on PCBA 09 or `J_RF` on PCBA 10).
   * **Enclosure Side:** SMA-Female Bulkhead jack (1/4"-36 UNS thread with D-cut flat anti-twist profile).

3. **IP67 Antenna Feedthrough (Bulkhead with O-Ring):**
   * **Seal:** UV- and ozone-resistant EPDM / Silicone O-ring (Shore 60A, $\varnothing 6.0 \times 1.0\,\text{mm}$).
   * **Fastening:** A4 / 316 stainless steel hex nut with internal star lockwasher for vibration-proof retention.
   * **Fitment:** Seats inside the $5.0 \times 4.0\,\text{mm}$ cutout at the $+X$ flank of the OMM UCS enclosure ([`omm_ucs_module.scad`](../../hardware/cad/scad/03_pod_cartridges/parts/omm_ucs_module.scad)) to maintain IP67 water and dust sealing.

4. **Compact Helmet Stubby Antennas (COTS Stubby Antennas):**
   * **Stubby Antenna 1 (OMM 2.4 GHz HD-Mesh, PCBA 09):**
     - 2.4 GHz ISM band stubby antenna ($2400\dots 2500\,\text{MHz}$), $+2.0\dots +2.5\,\text{dBi}$ omnidirectional gain.
     - SMA-Male connector, overall length only **$35\dots 40\,\text{mm}$**, diameter $\varnothing 8\,\text{mm}$, weight approx. $6\,\text{g}$.
     - Rubber-duck flexible TPU jacket prevents helmet buffeting, wind whistle, and lever forces at highway speeds.
   * **Stubby Antenna 2 (OMM 446 MHz PMR/DMR, PCBA 10):**
     - 446 MHz PMR446 / DMR Tier I stubby antenna ($430\dots 470\,\text{MHz}$, resonant at $446.1\,\text{MHz}$), approx. $0\dots +1.5\,\text{dBi}$ gain.
     - SMA-Male connector, length approx. **$45\dots 50\,\text{mm}$**, diameter $\varnothing 10\,\text{mm}$, weight approx. $9\,\text{g}$.
     - Shortened helical coil inside flexible shock-damping rubber jacket. Delivers $1.5\dots 2.5\,\text{km}$ range with full rider ergonomics.

5. **Optional Fixed-Installation Upgrade in Pod Pod (5V COTS Bi-Directional Booster / LNA):**
   * **Purpose:** For permanent fixed installations of OMM modules in sealed pods (`has_sma_port = false`), compensating for luggage lid and rider body shadowing without external holes or appendages.
   * **Specification:** Ultra-compact 5V bi-directional RF booster module ($25 \times 15\,\text{mm}$) featuring an integrated Low-Noise Amplifier (+12 dB RX gain, NF < 2.5 dB) and automatic T/R power detection.
   * **100% Modular Decoupling:** Seats form-fittingly in the rear cradle bay of `pod_insert_omm_ucs.scad` and draws 5V from `PCBA 03`. The universal carrier board `PCBA 03` remains completely untouched and identical across Sena and Cardo pods.
   * **Power Supply via 2-Pin Branch from `J_AUDIO_PWR`:** The 5V DC supply ($< 100\,\text{mA}$) branches directly off **Pin 1 (`PGND`)** and **Pin 2 (`VCC_5V`)** of the 8-pin pod gateway harness. Because the booster return current flows exclusively across `PGND` and the audio ground lines (`AGND_SPK`, `AGND_MIC`) remain zero-current, Kelvin ground isolation is 100% maintained – zero common-impedance RF whine in helmet audio!

---

## 12. COTS Hardware & Fastener Procurement List (1 Complete Kit)

<!-- AUTOGEN_BOM_TABLE_START -->

| Component | Specification / Type | Sourcing Source | Qty (Ref-Set) | Location & Purpose |
| :--- | :--- | :--- | :---: | :--- |
| **3M Dual Lock SJ3550 Fastener** | Pilzkopf-Klettband selbstklebend (VHB-Kleber) | 3M / Amazon | 0.8 m | Rattle-free tool-less mounting of dongles and sensors in cockpit and luggage |
| **3M VHB R130 Adhesive Pad** | 3M VHB R130 Hochleistungs-Klebepad passgenau | 3M / COTS | 1 pcs | Vibration-proof & weatherproof ECE 22.06 helmet mounting for OMM UCS cradle |
| **Stainless Steel Lanyard Bushing (Keyfob)** | 316L V4A Ø 8.5 x 4.5 mm, L = 13 mm | Normteil / Misumi | 1 pcs | Press-fit stainless bushing inside solid block of keyfob lanyard eyelet |
| **M2 Stainless Nut (Captive UCS)** | DIN 934 M2 V4A | Normteil / Amazon | 18 pcs | Captive in OMM UCS upper shell (4x), pod slide tray PCBA 03 (4x) & under-perch mirror pods (1x per pod) |
| **M2 Retainer Plate Screw (Countersunk)** | DIN 7991 V4A M2 x 6 mm | Normteil / Amazon | 8 pcs | Retaining actuator clamping bridge plates (4x per gateway cartridge) |
| **M2 Cartridge PCB Screw** | DIN 7985 / DIN 912 V4A M2 x 6 mm | Normteil / Amazon | 8 pcs | Securing PCBA 03 in cartridge sled (4x per cartridge; bulkhead screws eliminated) |
| **M2 UCS Module Screw** | DIN 912 V4A M2 x 8 mm | Normteil / Amazon | 10 pcs | Fastening OMM UCS housing shells (4x per module) and central boss H1 of under-perch mirror pods (1x per pod) |
| **M2.5 Stainless Nut (Captive)** | DIN 934 M2.5 V4A | Normteil / Amazon | 18 pcs | Captive in hex nut pockets (4x PCBA 01 slide tray, 4x PCBA 05 Front Node, 2x PCBA 05B hub, 4x actuator slide bracket) |
| **M2.5 PCB Mounting Screw** | DIN 912 V4A M2.5 x 6 mm | Normteil / Amazon | 12 pcs | Fastening boards & clamps (4x PCBA 01, 4x PCBA 05, 2x PCBA 05B glovebox hub, 2x OMM helmet rim clamp) |
| **M4 Stainless Nut (AMPS & Radar)** | DIN 934 M4 V4A | Normteil / Amazon | 10 pcs | 4x Central Box M4 silentblocks, 4x Front Node tub (AMPS pockets), 2x Radar 2.0 rear housing |
| **M4 Screw (Radar Cradle)** | DIN 912 V4A M4 x 12 mm | Normteil / Amazon | 2 pcs | Securing adapter bracket radar_swivel_tilt_cradle to Radar 2.0 housing |
| **M4 Anti-Vibration Silentblocks** | Typ A M4 Außen/Innen Ø 15 x 10 mm | Ganter / Normteil | 4 pcs | Vibration-decoupled 4-point mounting of Central Box on bike frame (damps 10-100 Hz) |
| **M5 Clamp Screw (Hirth & Tube Clamps)** | DIN 912 V4A M5 x 25 mm | Normteil / Amazon | 3 pcs | Horizontal axis bolt for Hirth gear lock joints & round tube clamps (Ø 12-22 mm) |
| **M5 Lock Nut / Stainless Nut** | DIN 985 / DIN 934 M5 V4A | Normteil / Amazon | 3 pcs | Captive lock nuts in radar forks and tube clamp caps |
| **N52 Magnetic Release Key** | N52 Neodym-Block 20 x 10 x 5 mm (vernickelt) | Supermagnete / Web | 2 pcs | Contactless magnetic key for anti-theft ejection of pods from motorcycle bays |
| **Gore ePTFE Pressure Vent** | Ø 12 mm selbstklebendes ePTFE Membran-Patch IP68 | Gore / COTS | 2 pcs | Pressure equalization & condensation prevention in Central Box lid pocket |
| **OMM Silicone Gasket Cord Ø 0.8 mm** | Silikon-Rundschnur Ø 0.8 mm Shore 40A | O-Ring-Shop / Web | 0.4 m | Ultra-flexible housing seal for OMM UCS enclosure (approx. 22 cm per module, IP67) |
| **Silicone Sealing Cord Ø 1.5 mm** | Silikon-Rundschnur Ø 1.5 mm Shore 40A | O-Ring-Shop / Amazon | 1.4 m | Continuous sealing cord for Central Box (40 cm) & Front Node (30 cm) groove for IP67 |
| **1S LiPo Pouch Battery 1000 mAh (OMM)** | 3.7V / 3.70Wh (Typ 603040 / 602840, 40x28x6.0 mm) mit PCM & 2-Pin JST-SH | EEMB / Web | 2 pcs | Internal 1000 mAh battery for universal OMM Tri-Band UCS module (13-18 h standalone helmet runtime, sits cleanly between BAT1 and J_HELMET) |
| **1S LiPo Pouch Battery 180-200 mAh (Keyfob)** | 3.7V / 0.74Wh (Typ 402030, 25x18x3.8 mm) mit PCM & JST-SH 2-Pin | EEMB / Web | 1 pcs | Flat LiPo pouch for Smart Keyfob (100% solderless with JST-SH 2P plug) |
| **4-Pin IP67 Pod Bulkhead Feed-Through (J_BUS)** | 4-Pin Automotive Magnetkupplung (VCC_BUS, GND, USB_D-, USB_D+) mit EPDM-Flanschdichtung | COTS Automotive / Web | 2 pcs | Tool-free 4-pin IP67 bus feed-through for Pod 1 & Pod 2 (30W USB-PD + USB 2.0 data) |
| **5V DC Miniature Solenoid (JF-0530B Cold-Start)** | JF-0530B / Ø 6.5 x 12 mm, Hub 2.0 mm, mit TPU-Dämpfungsspitze | Solenoid / Web | 4 pcs | Mechatronic cold-start pushers on universal slide rail to wake Sena/Cardo units (2x per pod) |
| **5V Bi-Directional RF Booster / LNA** | 25 x 15 mm, +12 dB RX-LNA, NF < 2.5 dB, 5V DC via J_AUDIO_PWR | COTS Standard / Web | 1 pcs | Fixed-mount booster inside cartridge sled for maximum range in sealed pod |
| **Helmet Speakers & ECM Mic Kit** | 40 mm 32 Ohm Hi-Fi Stereo-Lautsprecher + ECM Schwanenhalsmikrofon | COTS Audio / Web | 1 Set | Plug-and-play audio peripherals for OMM UCS headset inside helmet |
| **Polycarbonate Radome Window** | Laserzuschnitt Polycarbonat 1.6 mm (RF-transparent) | COTS / Plexiglas | 1 pcs | Microwave & optical window for MR20 radar & 24-LED Halo |
| **Buffer Battery (LiPo UPS 2,200 mAh)** | 1S 3.7V 2.200 mAh Flat-Pack (Typ 504068) Molex Micro-Fit | EEMB / Enerpower | 1 pcs | Seamless UPS reserve in Central Box during engine cranking & ignition off |
| **Qi Inductive Receiver Coil Ø 24 mm** | Ø 24 x 0.3 mm Flachspule mit Ferritfolie (0.3 mm) & JST-SH 2-Pin | Sunlord / Web | 1 pcs | Ultra-thin Qi receiver coil for Smart Keyfob (100% solderless plug connection) |
| **Wheeltec MR20 77-GHz mmWave Radar** | 77-GHz FMCW Automotive Radar (150 m Reichweite) | Wheeltec / DE-Distributor | 1 pcs | Automotive mmWave radar for blind spot detection & forward/rear collision alert |
| **OMM 2.4 GHz Stubby Antenna** | 2.4 GHz Rubber-Duck (38 mm, SMA-Male, +2.5 dBi omni) | COTS Standard | 2 pcs | Compact 38 mm 2.4 GHz stubby antenna (SMA-Male) for SMA_24G on OMM Tri-Band UCS module (buffet-free on helmet and in pod) |
| **OMM 446 MHz Stubby Antenna** | 446 MHz Helical-Stummelantenne (48 mm, SMA-Male, PMR/DMR) | COTS Standard | 2 pcs | Compact 48 mm 446 MHz helical stubby antenna (SMA-Male) for SMA_446 on OMM Tri-Band UCS module (PMR446 & DMR Tier I) |
| **Taoglas FXP524 V2X Flex Antenna** | 5.9 GHz Flex-Patch (+3.5 dBi) mit U.FL Buchse (50 mm) | Taoglas / Mouser | 1 pcs | Car-to-X / ITS-G5 RF uplink for ESP32-C5 sub-MCU on PCBA 08 |
| **Taoglas FXP73 2.4 GHz FPC Flex Antenna** | 2.4 GHz FPC Klebeantenne (+2.5 dBi) mit U.FL (50 mm) | Taoglas / Mouser | 3 pcs | Internal 2.4/5 GHz FPC adhesive antenna in Central Box lid (PCBA 01) and Front Node lid (PCBA 05: 1× 2.4 GHz on U1 onboard U.FL + 1× 5 GHz on ANT1 U.FL for ESP32-C5) |
| **Taoglas FXP895 LoRa Flex Antenna** | 868 MHz Flex-Dipol (+2.0 dBi) U.FL (100 mm) | Taoglas / Mouser | 1 pcs | Long-range convoy mesh for SX1262 LoRa in Central Box lid cavity |
| **4-Wire Automotive Pod Cable (PUR)** | 2x 0.5 mm² (Power) + 2x AWG24 Twisted-Pair (USB 2.0 D+/D-) auf 4-Pin JST-GH (J_BUS) | COTS Standard | 2 pcs | 4-wire automotive cable from Branch 2/3 to Pod 1 & 2 (VCC_BUS, GND, USB_D+, USB_D-) |
| **COTS USB-C Smartphone Cable** | Standard USB-C auf USB-C Kabel (20-30 cm, gewinkelt/geflochten) | Amazon / COTS | 2 pcs | Connection from Cockpit Satellite to smartphone with strain relief |
| **JST-PH Pigtail Assortment Set** | 2-Pin, 3-Pin, 4-Pin JST-PH mit vormontierten Litzen | Amazon / COTS | 1 Set | CAN bus, handlebar buttons, mirror LEDs, Qi charger & action cam |
| **J_ACT Actuator Harness** | Vorkonfektioniertes 8-Pin JST-SH Kabel (Top-Entry) auf 2x 2-Pin Litzenpaare für Kaltstart-Hubmagnete (AWG28 Silikon, 60 mm) | Adafruit / SparkFun | 2 pcs | Connects PCBA 03 J_ACT to the 2 cold-start solenoids on the universal slide bracket |
| **J_AUDIO_PWR Cable Cardo Packtalk** | 8-Pin JST-SH (Top-Entry) auf 3.5mm Spk, Micro-2Pin Mic & 90° USB-C 5V (10 cm) | COTS Standard | 1 pcs | Couples Cardo Air-Mount cradle via vertical top-entry with 5V charge & pristine audio without ground loop |
| **J_AUDIO_PWR Cable OMM (with Booster Tap)** | 8-Pin JST-SH (Top-Entry) auf 90° USB-C (5 cm) + 2-Pin 5V Booster-Pigtail (Pin 1 PGND, Pin 2 VCC_5V) | COTS Standard | 1 pcs | Connection PCBA 03 to OMM USB-C port (straight from top) & power branch for optional booster |
| **J_AUDIO_PWR Cable Sena SPIDER X** | 8-Pin JST-SH (Top-Entry) auf 3-fach Pigtail (Direct-DC, 2.5mm Mic, 3.5mm Spk, 8 cm) | COTS Standard | 1 pcs | Direct-DC power (3.85V) & stereo audio with Kelvin grounding plugged straight from top (zero pogo-pins) |
| **Automotive Fuse Holder & 2A Fuse** | Wasserdichter Halter + 2A Mini-Flachsicherung | Hella / MTA | 1 pcs | Direct battery terminal protection (KL30) |
| **OMM Helmet Audio & PTT Harness (J_HELMET)** | 6-Pin JST-SH 1.0mm auf 3.5mm Stereo-Klinke + 2-Pin Mic + PTT (0V DC, 12-15 cm) | COTS Standard | 1 pcs | Hum-free headset & mic harness for helmet interior (pure 0V DC signals) |
| **RF Micro-Coax Pigtail (U.FL to SMA IP67)** | 50 mm low-loss RG-178 / 1.13mm mit IP67 EPDM O-Ring & V4A-Mutter | COTS Standard | 4 pcs | Watertight IP67 U.FL-to-SMA bulkhead feed-through for dual SMA ports (SMA_24G & SMA_446) of OMM Tri-Band UCS module (2x per module) |
| **Radar 4-Wire Bus Cable (PUR)** | 4x 0.34 mm² (AWG22) mit 4-Pin JST-GH Stecker auf PCBA 08 J1 | COTS Standard | 1 pcs | 4-wire link for rear radar PCBA 08 (12V_RADAR, GND, CAN/UART) on Branch 4 |
| **Sensor Puck 8-Pin JST-GH Link Cable** | 8-Pin JST-GH 1.25 mm (SM08B-GHS-TB) geschirmte Silikon-/PUR-Leitung, 25 cm | COTS Standard | 1 pcs | Direct 8-pin link from Front Node (J6) to external Sensor Puck PCBA 05D (3V3, GND, I2C_SDA, I2C_SCL, TIMEPULSE, GNSS_TXD, GNSS_RXD, GNSS_RESET_N) |
| **Mirror Pod 4-Pin JST-GH Lead (PUR)** | 4-Pin JST-GH 1.25 mm (SM04B-GHS-TB) auf geschirmtes Ø 2.8 mm PUR-Rundkabel, 60 cm | COTS Standard | 2 pcs | Connects left and right under-perch mirror pods (PCBA 05C J1) to Front Node (J_POD_L / J_POD_R: VCC_3V3, LED_CTRL, BTN_SIG, GND) |
| **Universal Pigtail Adapter Set (JST-JWPF to Open Wire Posi-Tap)** | JST-JWPF 2-Pin & 3-Pin mit verzinnten Aderenden (AWG20) und 4x Posi-Tap Zerstörungsfrei-Klemmen | Posi-Products / COTS | 1 Set | For bikes without pre-assembled plugs: Non-destructive wire tap via Posi-Tap connectors |
| **Central Box USB-C Flashing Pigtail** | IDC 10-Pin auf wasserdichte Panel-Mount USB-C Buchse IP67 | COTS Standard | 1 pcs | CarPlay / firmware flashing port on Central Box flank |
| **Two-Cable Main Harness (6-Pin Power/CAN & 16-Pin Backbone)** | Molex Micro-Lock Plus 6-Pin (J1) + Molex Picoflex 16-Pin (J6) mit 4x 4-Ader Satellitensträngen | COTS / Deutsch | 1 pcs | Central v10 two-cable harness: J1 (bike power & CAN) and J6 (4x 4-wire star backbone to Front Node, Pod 1/2 & Radar) |

<!-- AUTOGEN_BOM_TABLE_END -->

---

## 13. Minimalist Tooling List (The True IKEA Principle)

Because **no soldering, no crimping, and no thermal heat-staking of threaded inserts** is required, the tool kit shrinks to an absolute minimum that every rider carries in their standard toolkit:

| Tool | Size / Specification | Assembly Purpose |
| :--- | :--- | :--- |
| **Hex Key Set (Allen)** | **1.5 mm / 2.0 mm / 2.5 mm / 3.0 mm** | Tightening all enclosures, circuit boards, and clamps |
| **Phillips / Torx Driver** | **TX10 / PH1** | Enclosure covers and anti-theft security screws |
| **Open-End Wrench / Socket**| **7 mm AF / 8 mm AF** | Counter-holding M4/M5 nuts during clamp assembly |
| **Scissors / Utility Knife**| Standard | Trimming silicone O-ring cord to length |
| **Silicone Grease** | Liqui Moly / OKS 1110 (small tube) | Lightly lubricating enclosure seals |

> [!TIP]
> **No soldering iron, no hot air station, no specialized crimper, and no heat-staking brass insert tool is needed.** All mechanical and electronic modules assemble exclusively with pre-crimped snap connectors and standard fasteners!

---

## 14. Cost Calculation, Ordering Strategy & Economies of Scale (Solo vs. 2-3 Bikes)

> [!IMPORTANT]
> **Important Note Regarding Commercial Intercoms:**
> The estimated hardware cost of **approx. 130 € to 250 €** applies **exclusively to the OpenMotorBridge system** (assembled PCBAs, 3D printed parts, COTS harnesses, 2,200 mAh backup battery, gaskets, standard hardware).
> Any commercial third-party intercoms inserted into the gateway bays (such as **Sena SPIDER X Slim**, **Cardo Packtalk Edge**) or radar devices (**Garmin Varia RTL515 / eRTL615**) are **sourced by the user** and not included in the self-build BOM cost!

### 14.1 Scenario A: Solo Builder (1 Complete System for 1 Motorcycle)
When an individual builder orders all PCBs alone:
* JLCPCB supplies 5 boards per design (2 fully assembled plus 3 unpopulated spares).
* **Cost Breakdown Solo Builder:**
  * JLCPCB PCBAs (PCBA 01, 03 [2x], 05 assembled incl. shipping & customs): approx. 135-160 €
  * 3D Printing (MJF PA12 bureau or own ASA filament): approx. 35-45 €
  * COTS harnesses, 2,200 mAh LiPo, stainless fasteners & gaskets: approx. 35-45 €
  * **Total System Cost Solo: approx. 205 € to 250 €**

### 14.2 Scenario B: Community / Group Order (2 to 3 Motorcycles)
When 2 to 3 riders order together:
* All 5 boards are ordered fully populated from JLCPCB.
* Fixed setup fees distribute across 5 fully operational board sets.
* **Cost Breakdown per Motorcycle (at 3 bikes):**
  * JLCPCB PCBAs (share per bike): approx. 70-80 €
  * 3D Printing (per bike): approx. 30-35 €
  * COTS harnesses, 2,200 mAh LiPo, fasteners (bulk discount): approx. 30 €
  * **Total Cost per Motorcycle: only approx. 130 € to 145 €!**

### 14.3 Smart Procurement Guide & Strategy for Commercial Intercoms (Prime Day Traps, Mechatronics & Helmet Generations)

Builders intending to purchase commercial third-party intercoms for Bay 1 or Bay 2 should observe these market and engineering principles:

1. **Market Dynamics & "Prime Day Traps" with COTS Intercoms:**
   * **Sena Spider Series (Spider ST1 / RT1 / Spider X):** Regularly retails around 190–210 €. During major sales events (such as Amazon Prime Day), retailers frequently inflate list prices artificially to 260–270 €, resulting in higher out-of-pocket costs despite deceptive discount tags.
   * **Cardo Packtalk Edge:** Frequently experiences artificial price increases up to MSRP right before sales promotions, only to be reduced back to its normal street price of ~260 € on the day of the sale.
   * **Recommendation:** Use historical price-tracking tools (Keepa, CamelCamelCamel). The most reliable purchasing window for motorcycle communication hardware is the off-season (November to February) or certified warehouse refurbished units.
2. **The "Helmet Generation Trap" & Planned Obsolescence (Schuberth C4 $\rightarrow$ C5 $\rightarrow$ C6):**
   * **Historical Compatibility Churn:** Riders with a Schuberth C4 and built-in Sena SC1 (Bluetooth-only) were forced to buy an expensive external Sena `+Mesh` adapter (~130 €) to join modern mesh rides. Upgrading to the Schuberth C5 with SC2 (Mesh 2.0 native) immediately rendered that adapter useless. As Sena introduces the 60-series (Mesh 3.0 / Wave), riders face another 400–600 € helmet-specific hardware cycle.
   * **The OpenMotorBridge Solution:** The rider's expensive helmet remains untouched for years, connected strictly via standard Bluetooth to the Central Box. There is zero redundant purchase of proprietary helmet units. When the group's mesh technology advances, only the bike-mounted pod module is swapped or upgraded via open OMM 2.4G / OMM 446.
   * **Upcycling Option for Retired Helmets (€0 Acquisition Cost):** When retiring a helmet after its 5- to 7-year service life or switching brands (e.g., Schuberth C5 with SC2, Shoei Neotec 2/3 with SRL-Mesh/SRL3, or HJC with Smart HJC 50B), the existing system need not be scrapped or sold off cheaply with a degraded battery: Using a universal 3.75V battery-eliminator mod, it can be upcycled directly into Bay 1 as a full Sena Mesh 3.0 bike gateway (see [Chapter 02, Section 3.2](02_intercom_matrix_profiles.md#32-practical-guide-universal-oem-intercom-upcycling-for-helmet-switchers-schuberth-sc2-shoei-srl-series-hjc-smart-50b)).
3. **Mechatronic Advantage: Dedicated Pushbuttons vs. Jog Dials ("Poison for Mechatronics"):**
   * Rotary jog dials (such as on the Sena 50S, 20S, 30K, or new 60S) introduce mechanical rotational backlash, soft stops without tactile feedback, and require complex angular torque actuators. For mechatronic direct digital controls or micro-plungers (handling automated Power ON/OFF), jog dials are poison for mechatronic reliability.
   * **Strict Procurement Recommendation:** For pod bay installation, strictly select units with **dedicated, tactile pushbuttons**:
     * In the Sena ecosystem: **Sena 60X** (modular/integrated buttons, avoiding the 60S dial), **Sena Spider RT1**, or **Sena Spider X Slim** (crisp snap domes, flat profile).
     * In the Cardo ecosystem: **Cardo Packtalk Edge / Neo** (pronounced 3-button ergonomics with linear orthogonal actuation).

---

## 15. Component Lifecycle & SMT Sourcing Audit (EOL / NRND Alternatives)

### 15.1 Critical Finding: MEMS Microphone (Knowles SPH0645LM4H-B is EOL)
* **Status:** The originally specified Knowles **SPH0645LM4H-B** is formally declared **Obsolete / End-of-Life**.
* **Recommended Successor / Primary Part:** **Sipeed / Zilltek MSM261S4030H0R** (LCSC Part: **`C544577`**).
  * *Advantages:* 100% standard I2S compliant (no DMA bit-shift workarounds required in ESP-IDF), excellent large-scale stock availability at LCSC, pin and footprint compatible.

### 15.2 JLCPCB Extended-Parts & Second-Source Alternatives

| Subassembly / Function | Primary Component | JLCPCB / LCSC Part | Status / Sourcing | Recommended Second-Source / Drop-In Alternative |
| :--- | :--- | :--- | :--- | :--- |
| **Central Box 12V Buck** | TI LM5164-Q1 | `C2843477` | Active (TI), JLCPCB Extended | **TI LMR36015** (60V 1.5A, `C2843480`) or **XLSEMI XL7005A** (80V) |
| **Front Node USB Hub** | Microchip USB2514Bi | `C16251` | Active, Industrial (-40..+85°C) | **Terminus FE1.1s / FE8.1** (JLCPCB Basic Part, cents-level price) |
| **CAN-FD Transceiver (3.3V)** | TI TCAN334GDCNR | `C842340` | Active (TI) | **TI TCAN332G / TCAN337G** or **SITCORE SIT1051T/3** |
| **Audio Transformer (1500V)**| Bourns LM-NP-1001-B1L| `C114402` | Active, JLCPCB Extended | **Triad Magnetics SP-66** or **Bourns SM-LP-5001** |
| **Stereo DSP Codec** | Everest Semi ES8388 | `C365736` | Active (Standard in ESP-ADF) | **Everest Semi ES8311** or **TI TLV320AIC3104** |

---

## 16. Conformal Coating Manufacturing Guidelines (IPC-CC-830B)

To ensure 100% automotive-grade reliability against vibration, condensation, and road salt, all 10 active PCBAs are conformal coated during the assembly process:

### 16.1 Coating Specification
* **Standard:** Certified to **IPC-CC-830B** and **MIL-I-46058C**.
* **Type:** **Modified Acrylic Resin (AR)**, e.g., *Peters ELPEGUARD SL 1307 FLZ* (fast curing, UV fluorescent for optical inspection).
* **Layer Thickness:** $30\,\mu\text{m} \dots 60\,\mu\text{m}$ evenly across top and bottom layers.

### 16.2 Mandatory Masking Zones (Kapton Tape Protection)
The following areas must **never** be coated:
1. **Connectors & Sockets:**
   * USB-C receptacles (`J7` Front Node, service ports)
   * M8 / M5 connector pins (`J2` Pod Base, Binder M5 Radar)
   * JST-SH / JST-PH pin headers (`J_COCKPIT`, `J_VEHICLE`, `J7` Front Node, `J1..J2` Pods)
   * MicroSD card slot (`J2` Central Box)
2. **Acoustic Sensors & Venting:**
   * **MEMS Microphone (`MIC1` MSM261S4030H0R on PCBA 05):** Acoustic inlet port ($\varnothing 0.5\,\text{mm}$) must be sealed with a Kapton dot!
   * **Equalization Vent (Gore ePTFE Vent):** Must remain free of lacquer.
3. **RF Antenna Connectors & Test Points:**
   * U.FL coaxial sockets (`ANT1`, `ANT2`)
   * Test points for in-circuit programming and oscilloscope probing
