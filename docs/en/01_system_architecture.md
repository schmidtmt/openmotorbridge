# 01 - System Architecture, Universal Satellite Topology & Acoustics

This document specifies the overall system architecture of **OpenMotorBridge v10.0 (Native USB-PD & Edge-AI Generation)**, the universal satellite topology, vehicle-integrated mounting concepts (saddlebag, frame, tail, and riser docking with 100% wireless helmet comfort), RF coexistence, and seamless integration into modern OEM motorcycle infotainment systems.

---

## 1. Problem Statement & Architectural Philosophy

Classic motorcycle communication systems are historically fragmented:
* **Incompatible Mesh Standards:** Sena Mesh 2.0/3.0, Cardo DMC Gen1/Gen2, Midland Wave Mesh, and analog PMR446 radio cannot communicate directly.
* **RF Overload & De-Sensing:** Operating multiple 2.4 GHz mesh transceivers in close proximity (e.g., on the same helmet or in a single enclosure) results in severe receiver desensitization (*De-Sensing*), intermodulation, and range drops of up to $80\,\%$.
* **Proprietary Infotainment Lock-in:** Systems like Harley-Davidson Boom! Box GTS / Skyline OS or BMW ConnectedRide require dedicated headset pairing and microphone impedance presence to route navigation audio and calls.

> [!IMPORTANT]
> **Authoritative System Architecture & Core Principles:**
> 1. **Triple-FSC-BT802 Bluetooth 5.1 Audio Hub on Central Box (`PCBA 01`):** Three identical Feasycom `FSC-BT802` (Qualcomm CSR8670, Bluetooth 5.1) modules over pure digital I2S (no analog `ES8388` codec on `PCBA 01`): `U9` (Smartphone Link with A2DP Sink, HFP 1.8 low-latency voice return, AVRCP 1.6), `U13` (Rider Helmet), and `U14` (Pillion Helmet).
> 2. **Universal Front Node (`PCBA 05`):** `ESP32-S31` host controller + `ESP32-C5` (`U9`, 2.4/5 GHz Wi-Fi 6 TCU uplink) + `FSC-BT802` (`U2`, Qualcomm CSR8670) Bluetooth bridge for seamless factory infotainment/headunit navigation audio capture, Knowles MEMS wind noise tracking, and discrete/CAN handlebar controls.
> 3. **Modular Radar Node (`PCBA 08`) is 100% OPTIONAL (Stage 2):** Pure radar and safety upgrade providing 77 GHz mmWave radar (Wheeltec MR20), 36x halo-RGB warning LEDs, and passive 5.9 GHz ETSI ITS-G5 (`802.11p`) V2X RX sniffing (`ESP32-C5`) — completely free of Bluetooth audio chips.
> 4. **Dual-Mode Intercom Pods (`PCBA 03`) & Phone 1 Role:** Unified "Phone 1" pairing role for Sena and Cardo — **mounting-agnostic** (e.g., saddlebags on Touring bikes, crash bars/frame tubes on Adventure bikes, or sun visors in support vehicles). Mechatronics (KL15 solenoid cold-start pulse, 5s auto-pairing, universal slide rails — no pogo pins, no model-specific rigid cartridges) remain 100% identical and hands-free. Carries onboard `FSC-BT802` (`U8`) + `pSemi PE4312` 6-bit DSA (`U9`, 0..31.5 dB SPI attenuation) on `B.Cu` for near-field wireless coupling, plus local `ES8388` (`U3`) and native `ESP32-C6` USB 2.0 for wired PTT / OMM.
> 5. **Cockpit/Glovebox Charging Infrastructure & Final Removal of CarPlay/AA:** The 5-port glovebox hub (`PCBA 05B`) and fragile Apple CarPlay / Android Auto screen mirroring have been definitively removed. Replaced by the automotive 30W dual-mode fast-charger (`SW3526` on Front Node `PCBA 05`) driving either modular 15W wireless Qi charging (QuadLock / MagSafe) or direct wired USB-PD / 5V charging.

**OpenMotorBridge v10.1** resolves these bottlenecks via a modular, decoupled **Satellite Topology**, interconnected via a **ruggedized 4-wire Automotive USB 2.0 & 12V Power Backbone (`VBUS`, `GND`, `D+`, `D-`)**, combined with the **`ESP32-S31`** (purely digital Audio DSP) and **3× Feasycom `FSC-BT802`** Bluetooth 5.1 audio transceivers:

```
                                  SYSTEM TOPOLOGY OVERVIEW (v10.1)
+---------------------------------------------------------------------------------------------+
| 1. COCKPIT / HANDLEBAR & KEYFOB:                                                            |
|    * Front Node (PCBA 05): ESP32-S31, ESP32-C5 (5 GHz Wi-Fi 6 TCU), FSC-BT802 (Bike Bridge) |
|    * Modular Sensor-Puck (PCBA 05D): SAM-M10Q GNSS, TMP117, OPT3001, BMP390, Knowles MEMS   |
|    * Symmetrical Dual Under-Perch Switches (PCBA 05C: Left PTT & BSD | Right Cam-Tag & BSD) |
|    * Charging Port (J4 / SW3526): 30W Dual-Mode Fast-Charge (15W Qi Puck or USB-PD / 5V)    |
|    * Smart Keyfob (PCBA 07): ESP32-C3FH4 + SX1262 LoRa CH3 868.000 MHz (24/7 Alarm Pager)   |
|    * Cockpit HUD: Dual OLEDs (0x3C/0x3D) & PWA / Companion App via WebBLE (COMM_48)         |
+---------------------------------------------------------------------------------------------+
| 2. CENTRAL CONTROL BOX (Under-Seat / over battery bridge, IP67 Sealed):                     |
|    * ESP32-S31 Dual-Core RISC-V (320 MHz, purely digital Audio DSP — no ES8388 on PCBA 01)  |
|    * 3x Feasycom FSC-BT802 BT 5.1 (U9 Phone-Link, U13 Rider Helmet, U14 Pillion Helmet)     |
|    * Semtech SX1262 LoRa (4-Channel 868/869 MHz) on UPS rail * Taoglas FXP895 (ANT1)        |
|    * USB2517I 7-Port USB 2.0 Hub (U8) * Quad-eFuse TPS4H160-Q1 (U12) * 4-Bit SDIO (J2)      |
|    * Dual-Power Input: 12V Vehicle OR 5V USB-C Service (J3 w/ LM66100 for Bench/Desk)       |
|    * LM5164-Q1 72V Step-Down * BQ24075 UPS & 2,200 mAh LiPo Backup * TCAN334G Listen-Only   |
|    * Two-Cable Architecture: 6-Pin DTM (Vehicle/CAN) + 16-Pin Periphery Bus (4 Branches)    |
+--+---------------------------------------------------------------------------------------+--+
   |                                                                                       |
   v 16-Pin Automotive Periphery Bus (Splits externally into 4 independent 4-wire branches)|
+-----------------------------------------+-----------------------------------------------+
| 3. INTERCOM POD 1 (PCBA 03, Flank L):   | 4. INTERCOM POD 2 (PCBA 03, Flank R):         |
| * Mounting-agnostic (Bag / Frame /      | * Mounting-agnostic (Bag / Frame /            |
|   Sun Visor), universal slide rails     |   Sun Visor), universal slide rails           |
| * Mechatronics (KL15 cold-start, 5s)    | * Mechatronics (KL15 cold-start, 5s)          |
| * B.Cu: FSC-BT802 (U8) + PE4312 DSA (U9)| * B.Cu: FSC-BT802 (U8) + PE4312 DSA (U9)      |
| * ES8388 Codec (U3) for Wired PTT / OMM | * ES8388 Codec (U3) for Wired PTT / OMM       |
+-----------------------------------------+-----------------------------------------------+
   |                                                                                       |
   +-> 5. VEHICLE POWER & CAN (Cable 1): 6-Pin Deutsch DTM (KL30, KL15, GND, CAN_H, CAN_L, Shield)
   +-> 6. REAR RADAR (Branch 4 - OPTIONAL): 4-Wire 12V Power & USB 2.0 Backbone            |
   |      Wheeltec MR20 77-GHz mmWave (PCBA 08, ESP32-C5) + 36x Halo RGB + 5.9 GHz V2X RX  |
   |                                                                                       |
   v Branch 1: 4-Wire Automotive Backbone (12V Power & 480 Mbps USB 2.0 through Frame Tunnel)
+-----------------------------------------------------------------------------------------+
| 7. FRONT NODE (PCBA 05 at Riser / Triple Tree):                                         |
| * ESP32-S31 (2.4 GHz Navi SoftAP) + ESP32-C5 (U9, 5 GHz Wi-Fi 6 TCU Uplink via SDIO)    |
| * FSC-BT802 (U2): Wireless Factory Navi Audio Bridge (SkylineOS / Boom! Box / BMW TFT)  |
| * SW3526 (U5): Autonomous 30W USB-PD & 15W Qi Fast-Charge (no USB hub, no CarPlay/AA)   |
| * Modular Sensor-Puck (PCBA 05D), Dual Cockpit OLEDs (0x3C/0x3D) & Mirror Pods (05C)    |
+-----------------------------------------------------------------------------------------+
| 8. SUPPORT VEHICLE TOPOLOGY (Car / Support-Van / Rally Sweep Vehicle / RV):             |
| * All-in-One Car Support Core Unit: Central Box (PCBA 01) & Front Node (PCBA 05) unified|
| * Detachable Sensor-Puck (PCBA 05D) docked to windshield via 1.5m lead                  |
| * 2 Intercom Pods on Sun Visors (Driver Pod 1, Passenger Pod 2: Sena/Cardo/OMM)         |
| * Car OBD2 (Listen-Only): Flat right-angle cable under sill/carpet OR optional BLE OBD2 |
| * External 868 MHz Magnetic Roof Antenna standard (15-25 km LoRa range to bike group)   |
+-----------------------------------------------------------------------------------------+
```

### 1.1 Guiding Principle: "Empower the Lead, Don't Replace Him"

Traditional telematics and motorcycle rider assistance systems tend toward digital paternalism: they clutter the cockpit with gearshift recommendations, unsolicited traffic jam warnings, and modal navigation pop-ups. OpenMotorBridge follows a radically opposite philosophy grounded in real-world group riding:

* **The Lead Rider is the Ultimate Sensor:**
  * No algorithm and no satellite uplink can detect mid-corner gravel, an obscured construction trench, a slow tractor around a blind bend, or crossing wildlife as rapidly and accurately as the trained eyes of an attentive road captain.
  * A 3-second voice announcement over the intercom (*"Watch out, road work on the right, merge left!"*) reaches every group member in milliseconds, requires zero glance diversion from the road surface, and allows immediate adjustment of speed and line.
* **Primacy of Stable, Cross-Brand Intercom:**
  * OpenMotorBridge's primary mission is not to lecture the rider, but to provide **unshakeable, uninterrupted voice communication between incompatible headset brands (Sena, Cardo, OMM)** with zero latency.
* **Respect for Established Visual Riding Habits:**
  * Even during an unforeseen radio dropout (e.g. depleted headset batteries), an organized group never falls apart: an attentive lead rider regularly scans the rear-view mirrors. If a following rider indicates right or flashes their high beam, the lead immediately recognizes the signal and pulls over at the next safe opportunity.
  * Digital electronics must respect and support these proven human routines rather than disrupting them with distracting on-screen menus.

---

## 2. Modular System Philosophy & Mounting Freedom (The Standardized Functional Nodes)

OpenMotorBridge v10.0 defines the platform across **standardized functional nodes** without redundant pods or wiring bloat:
1. **Central Control Box (Main ECU * PCBA 01):** Computational core (**`ESP32-S31`** Dual-Core RISC-V @ 320 MHz with 128-bit SIMD AI accelerator, purely digital audio DSP — no analog codec on `PCBA 01`), **3× Feasycom `FSC-BT802`** Bluetooth 5.1 Audio Modules (`U9` Phone Link, `U13` Rider Helmet, `U14` Pillion Helmet as 100% identical CSR8670 modules), multi-port automotive power engine (`U12 TPS4H160-Q1`), 100V automotive step-down (`LM5164-Q1`), and LiPo UPS (integrated `BQ24075` charger & power-path PMIC with 2,200 mAh flat cell on `J5`: charges automatically during riding and via 5V USB-C, buffers engine starter dips glitch-free, and powers Central Box & `SX1262` LoRa during clean rundown and standby). **Dual-Power Input:** In addition to 12V vehicle power, the Central Box supports a **5V USB-C Service input (`J3`)** with ideal-diode OR-ing (`LM66100`) — enabling benchtop flashing, testing, and sensor calibration using any standard USB-C charger without requiring a 12V bench power supply. **Two-Cable Architecture:** Cable 1 (6-Pin Deutsch DTM) for vehicle net & CAN; Cable 2 (16-Pin Automotive Connector) for the 4 autonomous system branches (Front Node 60W, Pod 1 30W, Pod 2 30W, Radar MR20 12V). Houses the **Semtech `SX1262` LoRa transceiver (868/869 MHz)** directly on the UPS rail for 24/7 theft sentry and periodic Long-Term Storage (`> 72 h` summer rain weeks or winter storage) health bursts (`PKT_BATTERY_HEALTH 0x33` on CH3 `868.000 MHz`, max `+14 dBm` ETSI `h1.4`). *(Mounted centrally under seat over battery bridge).*
2. **Intercom Pod 1 (`PCBA 03`, Left Flank, 30W Budget):** Mounting-agnostic universal Intercom Pod (e.g. touring saddlebag, adventure frame tube/rack, or support-vehicle sun visor) featuring a **slide-in lid**, captive **FOB magnetic latch**, internal **intermediate dry-flap splash guard**, **integrated 30W USB-PD charging**, and weatherproof outdoor port. Houses `PCBA 03` (`ESP32-C6` native USB 2.0, `FSC-BT802 U8` + `PE4312 DSA U9`, `ES8388 U3`) for Sena SPIDER X, Cardo Packtalk Edge, UCS standard, OMM 2.4 GHz, or OMM 446. **Mechatronic Cold-Start:** Dual mechatronic pushers on universal slide rails (`012_universal_actuator_slide_bracket.scad`) fire a 2.0s push impulse on KL15 ignition ON ("One Size Fits All" — zero pogo pins, zero soldering). Connected via 4-wire USB 2.0 bus with 4-pin IP68 magnetic breakaway coupling.
3. **Intercom Pod 2 (`PCBA 03`, Right Flank, 30W Budget):** Fully symmetrical universal Intercom Pod (supports dual-brand bridging or dual identical intercoms on separate mesh channels).
4. **Front Node & Cockpit Hub (PCBA 05 at Riser, 60W Power Budget):** Mounted on handlebar riser / triple tree. **60W USB-PD Power Engine** (Southchip SC8721/SC8102 Synchronous Buck-Boost) reliably feeds driver phone fast-charging (up to 27W), dedicated motorcycle GPS (15W for Garmin Zūmo XT2 / Tread / Chigee AIO-5 / Carpuride), action-cam continuous power (10W via weather-sealed USB-C lead), dual cockpit OLED displays (2W in Speaker Corner Pods), and sensors/host MCU/hub (3.5W). **Modular Sensor-Puck ("Basket"):** Integrates **u-blox SAM-M10Q Multi-GNSS**, **TI TMP117** thermometer, **OPT3001** light sensor, and **Knowles MEMS wind microphone**; snaps directly onto Front Node on bikes, or docks to car windshield via 1.5m extension lead. Directly interfaces to symmetrical dual under-perch mirror pods. Connected to Central Box via 4-wire backbone through Harley frame tunnel (**ZERO tank lifting required!**).
5. **Symmetrical Dual Under-Perch Mirror Pods (Left & Right):** Form-fitted and aerodynamic brackets clamped directly under both mirror perch studs.
   * **Left Mirror Pod:** Tactile thumb button (Factory default: PTT intercom/radio & voice assistant) + left directed amber blind-spot warning LED (BSD) aimed at left mirror reflection.
   * **Right Mirror Pod:** Tactile thumb button (Factory default: Short-press: Highlight Tag / Bookmark for Insta360/GoPro/DJI via BLE; Long-press: Video Record Start/Stop or SOS) + right directed amber blind-spot warning LED (BSD) aimed at right mirror reflection.
   * **100% Software-Defined Button Mapping (Freely Remappable via PWA):** The physical switches are software-defined and freely configurable (short-press, double-click, long-press for PTT, hazard pins, cam tags, garage doors via BLE).
   * **Safety Advantage:** True bilateral blind-spot detection directly in the rider's peripheral mirror glance angle. 100% symmetrical cockpit ergonomics with identical internal Z-stacked electronics (`PCBA 05C`, $18.25 \times 14.0\,\text{mm}$).
6. **Glovebox Fast-Charging Unit (Pure 30W Fast-Charging):** Located in the right fairing glove box of Touring baggers. The historical USB hub (`PCBA 05B`) and fragile screen-mirroring dongles have been completely removed. Powered from Front Node `J7` via a pure 2-wire DC line (up to 36W PD/QC). Houses a **magnetic Qi fast-charging puck** (15W inductive Qi2 / MagSafe, ~20–22W DC input) and a **secondary USB-C PD 3.0 fast-charge port**. Infotainment navigation audio is captured wirelessly via the Front Node's FSC-BT802 module.
7. **Radar 2.0 Sub-MCU & Rear Warning Wings (`PCBA 08` at Rear - OPTIONAL Stage 2):** Autonomous 77-GHz rear radar (Wheeltec MR20), fed via branch 4 of the 16-pin periphery harness; integrates `ESP32-C5` passive 5.9 GHz ETSI ITS-G5 (`802.11p`) V2X RX sniffer, 36x strobe warning LEDs, downward drip-loop, and roost deflector — completely free of Bluetooth audio chips (all pod wireless links live on `PCBA 03`). Optional under-fender mount for cruiser/bobber builds.

```
                     THE STANDARDIZED FUNCTIONAL NODES (v10.0)
+-----------------------------------------------------------------------------+
| 1. FRONT NODE (At Handlebar Riser): PCBA 05 (ESP32-S31 + C5) & PCBA 05D     |
|    Puck (SAM-M10Q GNSS, TMP117, OPT3001), Knowles Wind MEMS, FSC-BT802 Bridge|
+-----------------------------------------------------------------------------+
| 2. SYMMETRICAL DUAL UNDER-PERCH SWITCHES (PCBA 05C Left & Right):           |
|    * Left:  Tactile Button (Default: PTT), Left Blind-Spot LEDs (2x Amber)  |
|    * Right: Tactile Button (Default: Cam-Tag), Right Blind-Spot LEDs        |
|    * 100% Software-Defined: Freely remappable via PWA (PTT/Cam/Voice/SOS)    |
+-----------------------------------------------------------------------------+
| 3. GLOVE BOX FAST-CHARGER: 30W DC Feed with 15W Magnetic Qi-Puck (MagSafe)  |
|    and companion USB-C PD 3.0 port (replaces legacy PCBA 05B hub)           |
+-----------------------------------------------------------------------------+
| 4. CENTRAL BOX (Under Seat/Batt): ESP32-S31 AI Host, 3x FSC-BT802 Audio,    |
|    SX1262 LoRa 868/869MHz, Multi-Port Power Engine, UPS, Two-Cable Port     |
|    Dual-Power Input: 12V Vehicle OR 5V USB-C Service (Bench/Desk)           |
+------------------------------+----------------------------------------------+
| 5. INTERCOM POD 1 (Flank L):   | 6. INTERCOM POD 2 (Flank R):                 |
| * Slide-in Lid & FOB Lock    | * Slide-in Lid & FOB Lock                    |
| * Wired Audio: ES8388 + USB  | * Wired Audio: ES8388 + USB                  |
| * Wireless: FSC-BT802 + DSA  | * Wireless: FSC-BT802 + DSA                  |
| * 4-Pin Magnetic Breakaway   | * 4-Pin Magnetic Breakaway                   |
+------------------------------+----------------------------------------------+
| 7. REAR RADAR 2.0 (License Plate): Wheeltec MR20 77-GHz, 36x Alert LEDs     |
+-----------------------------------------------------------------------------+
```

> [!NOTE]
> **Mounting Freedom - *Your Bike, Your Choice*:**  
> Where and how you place these modules on your motorcycle or vehicle is deliberately **entirely up to you**! OpenMotorBridge provides the standardized electronic layouts, enclosure dimensions, and interfaces.  
> For popular motorcycle categories and support vehicles, we deliver turnkey, 100% zero-drill and adhesive-free **Reference Mounting Kits** in **[Chapter 08 (Mechanics & CAD)](08_enclosures_mechanics_cad.md)**:
> * **Reference Kit 1 (Harley-Davidson CVO Road Glide ST & New Touring FLTRX/FLHX):**
>   - **ZERO OUTER FAIRING REMOVAL:** Never pry the painted Sharknose outer shell or Rockford Fosgate speaker grilles! The outer fairing remains 100% untouched.
>   - **ZERO FUEL TANK LIFTING:** 4-wire backbone cable is pulled through the open factory backbone wire caddy in 5 minutes using a nylon fish tape. Tank stays bolted in place.
>   - **Front Node at Riser / Triple Tree:** Optimal ambient airflow cooling ($< 35^\circ\text{C}$), unobstructed GNSS sky view.
>   - **Symmetrical Dual Under-Perch Mirror Pods:** Left PTT & BSD alert LED; Right Cam-Tag & BSD alert LED under mirror studs.
>   - **Glove Box Entry from Below:** Routed through the OEM rubber floor grommet (never pinching cables over door seals).
>   - **Pods 1 & 2 on Saddlebag Inner Walls:** Slide-in lid with FOB magnetic latch, dry-flap, and in-bag USB charging; 4-pin magnetic breakaway coupling on frame.
>   - **Central Box:** In battery tray under the seat. Dual-power input for desk diagnostics. Rear radar on license plate bracket.
> * **Reference Kit 2 (Harley-Davidson Road King Special / FLHRXS):** Pods 1 & 2 in saddlebags, Front Node at riser clamp / headlight nacelle, Central Box under seat.
> * **Reference Kit 3 (Classic Bagger & Cruiser - Street Glide / Electra Glide):** Pods 1 & 2 in saddlebags, Front Node at riser / batwing handlebar mount, Central Box under seat.
> * **Reference Kit 4 (Adventure & Touring Enduros - BMW GS, KTM Adventure, Africa Twin):** Pods 1 & 2 mounted strictly vehicle-fixed on crash bars / luggage rack (never inside aluminum cases!). Front Node on nav crossbar above TFT. Radar on rear luggage rack.
> * **Reference Kit 5 (Car / Support-Van / Rally Sweep Vehicle / RV):** All-in-One Car Support Core Unit (Central Box + Front Node consolidated), 2 Intercom Pods on sun visors via quick-release clips, car OBD2 Listen-Only (flat right-angle extension cable routed under door sill carpet OR optional BLE OBD2 dongle), external roof magnetic LoRa antenna.

### 2.1 Whitepaper Design Rationale: Decentralized Satellite Topology vs. Monolithic Single-Box

During the initial concept phase, an in-depth engineering evaluation analyzed whether the entire system should be housed within a single, large central enclosure (e.g. under the seat or behind the front fairing). The monolithic approach was unanimously rejected after electromagnetic simulation and physical prototyping:

#### Evaluation Matrix: Monolithic Single-Box vs. OpenMotorBridge Decentralized Satellite Architecture

| Evaluation Metric | Option A: Monolithic Single-Box | Option B: Handlebar/Cockpit-Only Box | **Option C: OMB Decentralized Satellites (Selected)** |
| :--- | :--- | :--- | :--- |
| **RF Self-Interference (De-Sensing)** | **Critical:** 2.4 GHz BLE, Wi-Fi, 868 MHz LoRa, GNSS L1/L5 & 72V buck converter in extreme proximity | **Critical:** Severe cross-talk into cockpit TFT and motorcycle radio antenna | **Optimal (> 45 dB Isolation):** GNSS at front air intake, LoRa in Central Box, Intercoms on lateral flanks |
| **Harness Bundle Diameter** | **Bulky:** 26+ discrete wire conductors routed through the motorcycle chassis | **Poor:** 18 conductors routed across the pivoting steering head (harness fatigue risk) | **Ultra-Slim:** Two-Cable Architecture with 4-wire USB-PD/data branches; ZERO tank lifting in frame caddy |
| **Thermal Dissipation** | **Hot-Spot (> 18 W):** 72V DC/DC + audio power amplifiers + battery charging under seat | **Thermal Overheating (> 85 °C):** Trapped heat accumulation directly behind headlight nacelle | **Evenly Distributed:** Max. 3-4 W per enclosure; passive convection cooling with zero hot-spots |
| **GNSS Zenith View & Radar** | **Obstructed:** Seat bench and rider's body block satellites & rear radar aperture | **Poor:** Rear blind-spot radar from handlebars is physically impossible | **Ideal:** Front Node SAM-M10Q has clear forward sky view; Rear Radar mounts directly on luggage/plate |
| **Dynamic Wind Sampling (AGC)** | **Physically impossible:** Zero dynamic ram-air pressure underneath the seat | **Feasible:** Wind pressure measurement directly at handlebar | **Excellent:** Knowles I2S MEMS positioned directly at windshield line in Front Node |

1. **Physics of RF Coexistence (Mitigating Receiver De-Sensitization):**
   * GNSS satellite signals reach the ground at ultra-low power levels of approximately **$-130\,\text{dBm}$ to $-160\,\text{dBm}$**.
   * Placing a high-voltage switching regulator, an 868 MHz LoRa transmitter, and dual 2.4 GHz mesh radios inside the same metallic chassis within inches of each other lifts the wideband thermal noise floor (*Noise Floor Lift*).
   * By placing the SAM-M10Q GNSS module in the Front Node in the cold air scoop, moving the internal vehicle backbone to the shielded **4-wire Automotive USB-PD & USB 2.0 bus**, housing LoRa 868 MHz in the Central Box, and placing Pods 1 & 2 on the lateral flanks, mutual RF degradation is eliminated.
2. **Harness Reliability Across the Steering Head:**
   * Every copper conductor traversing the rotating steering head suffers millions of bending cycles over a motorcycle's operational life.
   * By segregating cockpit, USB display, and PTT functions into the **Front Node (PCBA 05)** connected over the ruggedized **4-wire Automotive Backbone cable** pulled through the Harley frame wire caddy without tank removal, zero fragile data signal wires cross the steering axis.
3. **Conclusion:** Maximum signal integrity, zero thermal hot-spots, superior long-term mechanical reliability, and unmatched installation flexibility across all motorcycle categories.

### 2.2 Vehicle Mounting (Crash Bars, Frame Tubes, Luggage Racks)
* **Universal Prism (V-Groove):** The bottom of each pod housing features a $120^\circ$ prism contour ($R = 15\,\text{mm}$) that cradles all standard motorcycle frame tubes:
  * $\varnothing 22\,\text{mm}$ ($7/8"$ handlebars and rear subframe tubes)
  * $\varnothing 25.4\,\text{mm}$ ($1"$ crash bars and cruiser frame tubes)
  * $\varnothing 28.6\,\text{mm}$ ($1\,1/8"$ tapered handlebars and enduro frames)
  * $\varnothing 32\,\text{mm}$ ($1\,1/4"$ heavy-duty crash bars)
  * **Flat Surfaces:** Sits rock-solid on flat panels (under-seat battery tray / side covers).
* **EPDM Tension Ring Retention:** Two UV-resistant EPDM rubber rings (or silicone ladder straps) wrap around the tube and hook into the 4 lateral side lugs. This simultaneously isolates high-frequency engine vibrations.
* **Theft-Resistant Fixed Mounting:** Integrated $5.0 \times 2.5\,\text{mm}$ passthrough slots allow threading standard $4.8\,\text{mm}$ zip-ties or stainless hose clamps.

### 2.3 Wireless Helmet Audio
* Heavy intercom hardware (Sena 50S / Cardo Edge) stays safely locked and weather-protected on the motorcycle.
* Helmets remain $100\%$ lightweight, aerodynamically stock, and completely cable-free. Audio I/O connects wirelessly via the Central Box's integrated Bluetooth interface.

### 2.4 Universal Off-the-Shelf OEM Adapter Interfacing
The universal monocoque pods ($150 \times 70 \times 38\,\text{mm}$ with tool-free slide-in lid, dry-flap, and $124 \times 53 \times 28\,\text{mm}$ interior cavity) accommodate all commercial off-the-shelf OEM adapters directly in the upper cradle:
* **Class S (Direct Pod Cradle * OMB Reference):** e.g. Sena SPIDER X Slim (primary recommendation), Cardo Packtalk Edge (Air-Mount), OMM UCS 2.4 GHz - 100% factory-unopened original device seated in the universal TPU elastomer bed on `011_pod_slide_tray` against $20\,\text{g}$ shock/vibration, directly interfaced to `PCBA 03` (USB-PD charging up to 30W, dedicated ES8388 audio codec, direct electrical PTT keying or BLE control plus 2x mechatronic cold-start solenoids on `012_universal_actuator_slide_bracket` for automated KL15 wake-up), zero pogo pins, zero soldering on the headset, 100% preservation of warranty and IP67 weatherproofing. Model-specific rigid plastic swap cartridges are completely eliminated.
* **Class A (Wireless Bridges & USB Power):** e.g. Sena +Mesh (B2M-01), Sena MeshPort Blue/Red - powered via internal USB-C port, wireless audio to helmet.
* **Class B (Pogo-Pin Cradles):** e.g. Sena 50S/60S/30K/20S EVO - analog audio via ES8388 codec on PCBA 03 and PTT keying via AO3400A MOSFETs.
* **Class C (Magnetic Air-Mount):** e.g. Cardo Packtalk Edge / Pro - tool-free magnetic docking via 2x N52 neodymium magnets.
* **Class D (Slide Cradles):** e.g. Cardo Packtalk Bold/Black, Freecom series - mechanical slide rail.
* **Class E (Analog PMR446 Radio):** e.g. Midland G7/G9 Pro, XT30 - dual-jack connection with PhotoMOS PTT keying.
*(Detailed wiring matrix and pinouts available in [Specification 02 (Intercom Matrix & Profiles)](02_intercom_matrix_profiles.md)).*

---

## 3. RF Coexistence, Spectrum Cleansing & Spatial Diversity (> 35 dB Isolation)

When operating multiple wireless transceivers simultaneously, RF congestion and receiver de-sensitization must be eliminated:

1. **Elimination of Cockpit 2.4 GHz Congestion via 4-Wire Automotive Bus:**
   * Traditional wireless motorcycle networks crowd all data, audio, and sensor streams onto 2.4 GHz (Bluetooth, Wi-Fi, ESP-NOW), causing severe packet collisions and latency spikes.
   * OpenMotorBridge completely decouples internal vehicle telemetry by migrating the Front Node <-> Central Box backbone link to the shielded **4-wire Automotive USB-PD & USB 2.0 bus (`VBUS`, `GND`, `D+`, `D-`)**.
   * **Zero RF Interference & Zero De-Sensing:** Eliminating short-range wireless backbones ensures zero RF desensitization of cockpit GNSS or helmet Bluetooth, and guarantees deterministic $< 0.2\,\text{ms}$ latency even through wet luggage or aluminum panniers.
2. **Physical Separation ($d \ge 45\,\text{cm}$ via Lateral Flank Placement):**
   * **Zero Pods on Helmets:** The weather-sealed universal monocoque pods ($150 \times 70 \times 38\,\text{mm}$) remain permanently mounted on the vehicle (e.g. left and right saddlebag lids, frame tubes, or crash bars). Rider and pillion helmets remain 100% cable-free.
   * **Metallic Barrier:** Pod 1 (left vehicle flank / left saddlebag) and Pod 2 (right vehicle flank / right saddlebag) utilize the motorcycle's steel/aluminum chassis, fuel tank, and engine block as a natural metallic shield, delivering **$> 35\,\text{dB}$ of free-space and absorption isolation**.
3. **Clean Spectrum Allocation Matrix:**
   * **4-Wire Automotive Bus:** Wired vehicle backbone (Front Node <-> Central Box, $< 0.2\,\text{ms}$ deterministic latency, 60W USB-PD).
   * **868 MHz (LoRa):** Long-range emergency fallback, tactical GPS telemetry, and 24/7 anti-theft sentry directly on Central Box PCBA 01.
   * **2.4 GHz:** Strictly reserved for external helmet audio links (Pod 1 Sena, Pod 2 Cardo) and smartphone BLE.
   * **5 GHz Wi-Fi:** Reserved for wireless Apple CarPlay / Android Auto (CP2AA bridge).

---

## 4. Physical Interfaces & Signal Matrix

### 4.1 Central Box Two-Cable Architecture (Vehicle Power, CAN & 16-Pin Periphery Bus)
To prevent cable clutter and resolve pin count limitations, OpenMotorBridge v10.0 strictly separates vehicle-side power/CAN from the modular OMB periphery bus via **two separate, sealed automotive-grade industrial connectors (IP67/IP69K)** on the Central Box front face:

#### A. Cable 1: Vehicle Power & CAN Bus (6-Pin Deutsch DTM06-6S)
Direct connection to vehicle battery, ignition switch, and OEM CAN network:
* **Pin 1:** `KL30_IN` (+12V fused continuous battery power, AWG20 0.5 mm²)
* **Pin 2:** `KL15_IGN` (+12V ignition switched wake-up & voltage sense, AWG22 0.34 mm²)
* **Pin 3:** `VEHICLE_GND` (Chassis ground / battery negative, AWG20 0.5 mm²)
* **Pin 4:** `CAN_H` (High-Speed CAN per ISO 11898-2, AWG24 0.22 mm²)
* **Pin 5:** `CAN_L` (Low-Speed / Dominant CAN per ISO 11898-2, AWG24 0.22 mm²)
* **Pin 6:** `CHASSIS_SHIELD` (Frame earth / braided EMI shield)

#### B. Cable 2: OMB Periphery Bus (16-Pin Automotive Connector, e.g. TE Superseal / Deutsch DTM 16-Pin)
Carries 4 autonomous system branches (each with 4 conductors: `VCC`, `GND`, `D+`, `D-`) and breaks out externally within the protected vehicle harness into 4 dedicated branch pigtails:

| Branch / Pigtail | Connector Type | Target Device | Power & Transferred Signals |
| :--- | :--- | :--- | :--- |
| **Branch 1 (Front Backbone)** | 4-Pin Automotive Sealed | **Front Node & Cockpit** (PCBA 05) | **60W USB-PD** (`VBUS_60W`, AWG18), `GND` (AWG18), `USB_D+` / `USB_D-` (AWG26 twisted) |
| **Branch 2 (Saddlebag Left)** | 4-Pin Magnetic Breakaway IP68 | **Satellite Pod 1** (Sena / Cardo / OMM) | **30W USB-PD** (`POD1_VBUS`, AWG20), `POD1_GND` (AWG20), `USB_D+` / `USB_D-` (AWG28 twisted) |
| **Branch 3 (Saddlebag Right)** | 4-Pin Magnetic Breakaway IP68 | **Satellite Pod 2** (Cardo / Sena / OMM) | **30W USB-PD** (`POD2_VBUS`, AWG20), `POD2_GND` (AWG20), `USB_D+` / `USB_D-` (AWG28 twisted) |
| **Branch 4 (Rear Radar)** | Binder M5 4-Pin IP67 | **Rear Radar MR20** (PCBA 08) | **12V Switched** (`RADAR_12V`, AWG22), `RADAR_GND` (AWG22), `USB_D+` / `USB_D-` (AWG28 twisted) |

### 4.2 Central Box (PCBA 01) RF & Sensor Interface Architecture
| Subsystem | Component | Location / Interface | Function |
| :--- | :--- | :--- | :--- |
| **LoRa 868 MHz** | Semtech SX1262 | Onboard PCBA 01 (SPI) | Long-range tactical telemetry & 24/7 theft sentry (FXP895 antenna in enclosure lid) |
| **Automotive Backbone Hub** | Microchip USB2517I / High-Speed USB | PCBA 01 | 7-port Automotive USB 2.0 host engine managing Front Node (60W), Pods (30W), Radar (12V) and USB telemetry |
| **CAN-Bus** | TI TCAN334G | Onboard PCBA 01 (Cable 1 DTM-6 pins 4/5) | Vehicle CAN telemetry & listen-only monitoring |
| **Triple-Bluetooth Hub** | 3x Feasycom FSC-BT802 (BT 5.1) | Top side PCBA 01 (I2S/UART) | Dedicated transceivers: U9 (Phone Link), U13 (Rider Helmet), U14 (Pillion Helmet) |
| **IMU** | Bosch BMI270 | Onboard PCBA 01 (I2C) | 6-DOF lean angle, acceleration, crash & tilt detection |
| **Barometer** | Bosch BMP390 | Onboard PCBA 01 (I2C) | Barometric weather trend & absolute pressure elevation |

### 4.3 Front Node (PCBA 05) Cockpit Interface Matrix (60W Power Budget)
| Port | Connector Type | Function | Connected Hardware |
| :--- | :--- | :--- | :--- |
| **`J1`** | JST-PH 2.0mm 2-Pin | 12V Switched Power | Auxiliary switched feed (KL15 & GND) for optional local taps |
| **`J2`** | JST-PH 2.0mm 3-Pin | Display Audio CAN | Cockpit CAN bus (CAN_H, CAN_L, GND) for Harley Skyline OS / TFT |
| **`J3`** | JST-PH 2.0mm 4-Pin | Handlebar Multi-Button Interface | Discrete switch inputs: PTT Intercom, Video Bookmark, Voice (< 1.8 ms) |
| **`J4`** | JST-GH 4-Pin / Terminals | 30W Glovebox DC Feed | Pure 2-wire DC line (up to 36W PD) to Glovebox 15W Qi-Puck & USB-C |
| **`J5`** | USB-C Receptacle IP67 | 27W USB-PD Fast Charging | Handlebar smartphone (QuadLock / SP Connect) via SC8721/SC8102 Buck-Boost |
| **`J7`** | USB-C Onboard | Service & Flash Port | `ESP32-S31` firmware update & WebSerial diagnostics |
| **`J8`** | JST-PH 2.0mm 2-Pin | 10W Action-Cam Power Supply (Power-Only / BC 1.2 DCP) | Weather-sealed direct USB-C lead for GoPro / Insta360 camera. D+/D- isolated from `USB2517I` host. |
| **`J9`** | JST-PH 2.0mm 3-Pin | Blind-Spot Mirror LEDs | 2x amber 12V LEDs on mirror stems via N-MOSFET drivers L+R |
| **`J10`** | JST-PH 2.0mm 2-Pin | 15W Dedicated GPS Nav Feed (Power-Only) | 12V/1.25A or 5V/3A DC power lead for Garmin Zūmo XT2 / Tread / Chigee AIO-5. No host data lines. |
| **`J11`** | JST-PH 2.0mm 2-Pin | Auxiliary Front Spotlights | Up to 4.5A high-side switched LED lights (auto-strobe on emergency stop) |
| **`J12`** | SparkFun Qwiic (JST-SH 4P) | Modular Sensor-Puck ("Basket") | **u-blox SAM-M10Q Multi-GNSS patch**, **TI TMP117** precision temp, **OPT3001** light sensor |
| **`J_BUS`** | 4-Pin JST-GH (1.25 mm) | 4-Wire Automotive Backbone | Branch 1: `VCC_BUS` (60W USB-PD), `GND`, `USB_D-`, `USB_D+` to Central Box (< 0.2 ms latency) |
| **`BT_OEM`**| FSC-BT802 Module | Bike Infotainment Audio Bridge | Qualcomm CSR8670 capturing navigation audio prompts from Boom! Box GTS / Skyline OS |

---

## 5. Integration into OEM Infotainment Systems

### 5.1 Harley-Davidson Boom! Box GTS & Skyline OS

#### 5.1.1 Headunit Audio Bridge & Microphone Impedance Emulation
* **Background & Audio Routing:** Harley-Davidson locks certain headset audio routing features unless a valid headset presence is recognized.
* **Microphone Impedance Emulation:** OpenMotorBridge integrates a passive resistance network emulating the standard $1.0\dots 2.2\,\text{k}\Omega$ DC microphone impedance.
* **Result:** The headunit routes spoken navigation prompts and system audio cleanly to the Bluetooth output, where the Front Node's **FSC-BT802 module** captures the audio stream digitally.
* **DSP Mixing:** Spoken navigation commands from the factory headunit are routed over the 4-wire bus to the Central Box DSP and mixed into the rider and pillion helmets with **-12 dB ducking** on background music.

#### 5.1.2 Display Ergonomics & Realities: Adventure Bikes (GS) vs. Touring Baggers (Road Glide)
* **BMW GS / Adventure Bikes:**
  * The rider mounts their smartphone in plain view on the handlebar (QuadLock / SP Connect).
  * The **OMB Companion App** (live lean angle, TPMS, radar halo) or Kurviger map is directly visible during riding.
* **Harley-Davidson Road Glide / Touring:**
  * Handlebar space is occupied by the large 6.5" or 12.3" fairing display; the phone is tucked inside the fairing glovebox on the magnetic Qi fast-charging puck.
  * Because Android Auto and CarPlay have been **deliberately removed** (preventing severe overheating and connection drops), the OMB app is **not mirrored onto the Harley screen**.
  * The rider uses the bike's built-in factory maps on the big fairing display, while OMB provides lossless audio guidance, music, phone calls, and radar pings directly into the helmet.
    * The Front Node's internal USB host and `TI TPS2051B` load switch supply and manage this port autonomously with **software-controlled 2.5s cold reboot**, automatic **over-temperature power-gating**, and 0.0 µA deep sleep.
  * **Strict Isolation of Navi (`J10`) & Action-Cam (`J8`):** Both devices receive **strictly Power-Only / BC 1.2 DCP leads** from the switching converters and have **zero data connection to the USB bus**, preventing mass storage / PC connection and webcam lockups.
* **Headunit Audio Bridge (`FSC-BT802` `U2`) & Source-Aware CAN Gating:**
  * Captures spoken navigation and infotainment audio from Harley-Davidson Skyline OS / Boom! Box GTS or BMW TFT cleanly over Bluetooth 5.1 (no WHIM or legacy USB emulation required), mixing it into helmets with `-12 dB` ducking.
  * **Collision Protection:** Checks `infotainment_source_active` (CAN `0x388`) so handlebar media buttons only control the smartphone when OMB/BT media is active.
* **2.4 GHz Onboard SoftAP (`OMB-Vehicle-2.4G`) for External Cockpit Navis:**
  * The Front Node `ESP32-S31` provides a low-power (`+2 dBm`) 2.4 GHz Wi-Fi SoftAP bridging live traffic data via NAPT over 4-bit SDIO to the `ESP32-C5` (`U9`) 5 GHz Wi-Fi 6 smartphone hotspot uplink (replacing legacy USB ethernet tethering).
  * **Benefit:** Dedicated motorcycle navigation units (Garmin Zūmo XT/XT2, BMW Navigator) receive **instant live traffic and road closure updates upon ignition ON**.
* **Intelligent Standstill Filter & KL15 Buffer Capacitor (`C_BUF`):**
  * Low-ESR buffer capacitors keep the controller alive for $\approx 1\dots 2\,\text{s}$ upon ignition off, cleanly closing all open files.
* **Automotive Power Supply:** Fully supplied via Branch 1 of the OMB periphery bus (60W USB-PD); onboard TI TPS63070 buck-boost provides full ISO 7637-2 cold-cranking compliance.

### 5.2 BMW Motorrad ConnectedRide & CAN-Bus Integration (Strictly Listen-Only)
* **Real-Time Telemetry (100% Passive):** Via the onboard `TCAN334G` CAN transceiver (`U6`) in **strict Listen-Only mode** (zero active CAN TX, zero interference with vehicle ECUs or factory TFT), the bridge captures wheel speeds, lean angles, turn indicators, and Wonderwheel inputs.
* **Alert Delivery:** All OMB status and safety warnings are delivered non-invasively via helmet audio chimes, Cockpit OLEDs (`PCBA 05`), mirror LEDs (`PCBA 05C`), and the PWA / Companion App — never by writing onto the vehicle CAN bus.

### 5.3 Rear Radar 2.0 & Blind-Spot Assistant (Wheeltec MR20 77 GHz mmWave & Garmin Varia) on Dedicated Standalone Mount
* **Rear Mounting & Leveling (Zero Pod 3):** The rear radar module mounts completely autonomously without requiring an extra satellite enclosure, seated on a minimal dedicated bracket (e.g. [`adventure_rack_radar_mount.stl`](../../hardware/cad/stl/02_pod_base/adventure_rack_radar_mount.stl) under the luggage bridge or model-specific plate adapters). Connection is routed via Branch 4 of the 16-Pin Automotive harness (Pins: 12V switched, GND; telemetry streams via shielded high-speed CAN / Serial). A bionic 36-tooth Hirth coupling ensures distortion-free, 100% horizontal leveling.
* **Dual-Radar Architecture (Two Interchangeable Radar Engines):**
  * **Radar 2.0 (Wheeltec MR20 77 GHz mmWave - Standard):**
    - Integrated in an IP67 winged monocoque housing ([`radar_mr20_housing.scad`](../../hardware/cad/scad/05_accessories/radar_mr20_housing.scad)) with PCBA 08 (ESP32-C5 Dual-Band Sub-MCU).
    - 77 GHz FMCW horn-array antenna with $\pm 60^\circ$ ($120^\circ$) horizontal FoV and up to $90\,\text{m}$ detection range.
    - 36-LED Neopixel dual warning wings (18 left, 18 right): Directional blind-spot detection (BSD), brake-light strobe on deceleration $> 0.4\,g$, and dynamically expanding proximity halo on rapid overtaking traffic ($TTC < 2.5\,\text{s}$).
    - Autonomous 5.9 GHz ITS-G5 (V2X) ceramic patch antenna cradle in the left wing for Car-to-X safety broadcasts.
    - Binder Series 707 M5 4-pin IP67 connector (power + macro-UART), mechanically decoupled.
  * **Radar 1.0 (Garmin Varia RTL515 / eRTL615 - Legacy):**
    - 24 GHz Doppler streaming (0xAA preamble, $140\,\text{m}$ detection range, $20\,\text{Hz}$ update) via GoPro Lock Dock.
* **Dynamic Threat Estimation & Time-To-Collision (TTC):**
  * $\text{TTC} = \frac{d}{v_{\text{rel}}}$.
  * **Clear (Green):** No vehicle in danger zone or $v_{\text{rel}} \le 10\,\text{km/h}$.
  * **Amber (Approaching):** $d \le 80\,\text{m}$ and $v_{\text{rel}} > 15\,\text{km/h}$ (standard vehicle closing in).
  * **Red (Collision Hazard):** $\text{TTC} < 3.5\,\text{s}$ or ($d \le 35\,\text{m}$ and $v_{\text{rel}} > 25\,\text{km/h}$).
* **Acoustic Helmet Warnings (Priority-1 Ducking):** On amber/red hazard alerts, the audio DSP immediately ducks music/intercom to **$-18\,\text{dB}$** ($< 15\,\text{ms}$ attack) and injects a crisp **synthesized dual-tone chime** ($880\,\text{Hz} \rightarrow 1760\,\text{Hz}$ on Amber, $988\,\text{Hz} \rightarrow 1976\,\text{Hz}$ on Red) directly into the rider's helmet.
* **Astronomical Dimming & Tunnel Detection:**
  * Computes the solar elevation angle $\alpha_{\text{sun}}$ from GNSS coordinates and UTC time: Dimming levels transition smoothly from 100% (daylight) down to 18% (night).
  * **Tunnel Detector:** Immediate loss of GNSS signal ($Fix = 0$ for $> 1.5\,\text{s}$) at speed $> 30\,\text{km/h}$ forces BSD LEDs to night dimming (18%) to eliminate rear-view mirror glare.
* **Turn Signal Coupling:** Right turn signal monitors left overtaking lane; left turn signal enforces dual-lane threat monitoring.

#### 5.3.1 Autonomous Weather Trend Engine (BMP390 with GNSS Altitude Compensation)
* **Physical Barometric Trend:** Normalizes ambient absolute pressure against GNSS ellipsoid altitude ($P_0 = P \cdot (1 - h / 44330)^{-5.255}$).
* **Trend Classification:** Detects barometric drops $> 2.0\,\text{hPa/h}$ or temperature plunges $> 3\,^\circ\text{C}/15\,\text{min}$ as incoming storm fronts without requiring any cellular data uplink.
* **Safe Delivery:** Weather alerts are announced while stationary ($v = 0\,\text{km/h}$) or during rest stops.

#### 5.3.2 Emergency Stop Signal (ESS) Brake Flashing via Rear Radar & Aux Power Port
* **100% CAN Listen-Only Compliant Operation:**
  * When the Central Box 6-DOF IMU detects acute emergency deceleration ($a_x < -6.0\,\text{m/s}^2$ or $> 0.6\,\text{g}$ from speed):
  * OpenMotorBridge dispatches macro commands over the 4-wire USB backbone to Rear Radar 2.0 (`PCBA 08` / Wheeltec MR20):
    - Triggers the dual 18-LED Neopixel warning wings (36 LEDs total) into an ultra-bright, synchronized $4.5\,\text{Hz}$ emergency brake strobe.
  * **Result:** Maximum warning conspicuity for trailing drivers with **zero splicing into factory motorcycle brake lines or CAN TX**.

#### 5.3.3 TI TMP117 High-Precision Road & Ambient Temperature Safety (Port J12 on Front Node)
* **Mounting Location & Cockpit Integration:**
  * The digital precision temperature sensor **TI TMP117** ($\pm 0.1^\circ\text{C}$ NIST-traceable laboratory accuracy, 16-bit I2C) connects directly via Qwiic port `J12` on the Front Node (PCBA 05).
  * It sits shielded inside the laminar cold air scoop of the front fairing -- thermally isolated from engine heat soak and direct solar irradiation.
* **I2C Protocol & Resolution:**
  * 16-bit resolution ($0.0078^\circ\text{C}$ LSB, sampling rate 1.0 s).
* **Black Ice Guard (Early Warning):**
  * When measured ambient temperature drops to $T \le +3.0^\circ\text{C}$ (hazard of freezing wet patches and black ice on bridges and mountain passes), OMB initiates a two-tier safety warning:
    1. **Acoustic Warning Chime:** A discreet low dual-tone ping ($440\,\text{Hz} \rightarrow 330\,\text{Hz}$) is played once into the rider headset.
    2. **Visual Snowflake Indicator:** The blue ice-crystal warning icon lights up persistently in the PWA Ride HUD and on the mirror LEDs (`J9`) until temperature sustainably rises above $+4.5^\circ\text{C}$ (hysteretic deadband against flicker).

### 5.4 LoRa 868 MHz Bike Alarm Pager & Parking Sentry (OEM BCM + Autonomous IMU)
* **The Limitation of Traditional Bike Alarms:** When parked at a hotel or mountain pass café, the bike's audible horn alarm cannot be heard from $> 50\dots 100\,\text{m}$ away.
* **OpenMotorBridge as Long-Range LoRa Pager:**
  1. **OEM Alarm Integration (e.g. Harley Smart Security / BMW DWA):**
     * OMB monitors the CAN bus strictly Listen-Only in low-power standby (buffered by the onboard `2,200 mAh` LiPo UPS cell on `J5`).
     * If the factory BCM triggers the vehicle alarm (`bcm_alarm_triggered == 1`), OMB immediately detects the broadcast.
  2. **Autonomous Protection (for bikes without OEM alarm or Intercom Pod tamper):**
     * Internal 6-DOF IMU (`BMI270 U5`) detects attitude changes (lifting off sidestand, impact shocks).
     * Reed switches on Intercom Pod slide-in lids detect unauthorized pod tampering.
  3. **LoRa CH3 `868.000 MHz` Long-Range Alert (`0xAB` Header, `PKT_BIKE_ALARM = 0x32`, AES-128-GCM):**
     * OMB transmits an encrypted emergency packet (max `+14 dBm` ETSI `h1.4`, $1\dots 4.5\,\text{km}$ penetration through concrete hotel walls) to the rider's Smart Keyfob (`PCBA 07`) and optional smart-home gateway:
       > *"🚨 THEFT ALERT: Your motorcycle is being moved! (Distance: 180 m)"*

### 5.5 Universal BLE Tire Pressure Monitoring (TPMS) for Non-CAN Bikes
* **Target Motorcycles:** All bikes lacking factory CAN tire pressure sensors (Naked bikes, sportbikes, enduros like Yamaha Ténéré 700, KTM Adventure).
* **Operation:**
  * The Central Box Bluetooth 5.0 controller passively captures standard advertisement frames from commercial BLE valve cap sensors (e.g. FOBO Bike / Deelife).
  * No wiring required; valve caps screw directly onto stems and pair in seconds via the WebApp PWA.
  * **Cockpit Display & Voice Warnings:** Live tire pressure and temperature appear on the Ride HUD; sudden pressure drop triggers immediate priority acoustic warnings in the helmet.

### 5.6 Proximity & Standstill Privacy Mute (Local Conversation Mode)
* **Problem:** When two riders stop side-by-side at a stoplight or roadside with visors raised, their open helmet mics cause acoustic feedback and broadcast private discussions to the entire mesh group.
* **Automated Proximity Muting:**
  * **Condition:** Vehicle at rest ($v = 0\,\text{km/h}$) AND extreme proximity detected ($< 3\,\text{m}$, 2.4 GHz RSSI $> -45\,\text{dBm}$ to partner bike).
  * OMB automatically mutes helmet mic transmission to the wide-area group mesh (playing a subtle confirmation chime: *"Local Mode"*).
  * Riders speak naturally face-to-face through open visors.
  * Resuming riding ($v > 8\,\text{km/h}$) or single-clicking PTT instantly reopens the group mesh.

### 5.7 Action Cam Event Tagging & Video Telemetry (.srt / .csv)
* **Automated Incident Bookmarking:**
  * In addition to manual PTT bookmarking for scenic viewpoints, the Front Node automatically fires a BLE bookmark to GoPro / Insta360 cameras on safety events:
    * Emergency braking ($a_x < -6.0\,\text{m/s}^2$)
    * Radar collision hazard RED ($\text{TTC} < 2.5\,\text{s}$)
    * eCall crash detection ($> 6.5\,\text{g}$)
  * Eliminates tedious scrubbing through hours of raw tour footage to locate critical traffic incidents.
* **Video Telemetry Export:**
  * The PWA exports time-synchronized `.srt` or `.csv` telemetry alongside GPX tracks, enabling pixel-perfect speed, lean angle, and radar hazard overlays in Dashware or Insta360 Studio.

### 5.8 2-in-1 LoRa Smart-Keyfob (Alarm-Pager, N52 Key & MagSafe Qi Dock)
* **All-in-One Keychain Token:**
  * Combines the $20 \times 10 \times 5\,\text{mm}$ N52 neodymium magnetic key for contactless pod slide-in lid latch release with a silent LoRa 868 MHz alarm pager inside a compact PA12-MJF enclosure ($58 \times 34 \times 13\,\text{mm}$).
  * An integrated $0{,}5\,\text{mm}$ mu-metal shield isolates internal electronics, LRA actuator, and LiPo cell from magnetic saturation.
* **Rechargeable LiPo & MagSafe Cockpit Docking:**
  * Features a rechargeable 250 mAh 1S LiPo pouch cell, eliminating coin-cell failures in sub-zero winter rides.
  * Recharges inductively whenever magnetically docked on the Cockpit Qi pad or MagSafe frame dock (`009_magsafe_frame_dock.stl`) during rides.
* **Tactile LRA & Acoustic Alerting:**
  * Powered by a TI DRV2605L driver driving a $10 \times 3{,}6\,\text{mm}$ LRA coin motor for crisp pre-alarm clicks and crescendo theft alarms easily felt through heavy leather riding gear.

### 5.9 Active Safety Light Management (ESS Hazard Strobe & Aux Light J11)
* **Emergency Stop Signal (ESS):**
  * Monitors longitudinal deceleration $a_x$ via the 6-axis IMU (default threshold $a_x < -0{,}60\,\text{g}$).
  * On emergency hard braking, OMB pulses the 36× Halo warning LEDs on Rear Radar 2.0 (`PCBA 08`) over the USB backbone and optionally the front auxiliary headlights (`PCBA 05` `Q2` `TPS1H100`) with high-frequency **4.5 Hz stroboscopic hazard flashing** to alert trailing traffic.
* **Auxiliary Headlights (Front Node J11 via TPS1H100):**
  * The 4.5A smart high-side switch drives auxiliary LED fog/driving lights across three modes: `[OFF]`, `[ALWAYS-ON]`, or `[AUTO-STROBE ON ESS]`.

### 5.10 Apple Find My & Google Find My Device Crowdsourced Tracking (Dual-Beaconing)
* **Global Tracking with Zero SIM & Zero Monthly Fees:**
  * In standby / deep sleep, the ESP32-S31 broadcasts alternating **Apple Find My (FMNP)** and **Google Find My Device (FMDN)** BLE advertisements every 2.0 seconds ($2{,}5\,\text{ms}$ duration).
  * Leverages over **~1.5 billion iPhones and ~3 billion Android smartphones** globally to locate stolen motorcycles even inside underground parking garages and unfamiliar cities.
* **Ultra-Low-Power Autonomous Endurance:**
  * Dual-beaconing draws an average current of only $\approx 15\,\mu\text{A}$.
  * Combined with IMU wake-on-motion ($6\,\mu\text{A}$), the internal **2,200 mAh LiPo backup cell** delivers **3 to 4 years of autonomous tracking readiness**, even if thieves sever the motorcycle's 12V starter battery.

### 5.11 Smart Docking Telemetry & "Phone Left-Behind" Alerting
* **Workflow-Agnostic Correlation Engine:**
  * Riders frequently start the motorcycle while their phone is still in their jacket pocket, docking it on the handlebar (Qi `J10` / USB `J5`) or in the glove box (`J5_MP3`) minutes later after engine warmup.
  * The smartphone connects over Bluetooth LE on startup. Once placed in the dock, the smartphone reports its charging state (`battery.charging == true`) over BLE, allowing OMB to immediately correlate charging current with the rider's identity.
* **3-Tier Device Detection Matrix:**
  * *USB Memory Stick / MP3 Player (Class `0x08`):* Minimal current draw ($< 0{,}5\,\text{W}$), media mounted locally, **zero false alarms** on departure.
  * *Rider Smartphone:* High USB-PD ($> 15\,\text{W}$) or Qi ($10\dots 15\,\text{W}$) charging draw with active BLE owner handshake.
  * *Guest Device:* Neutral charging without dashboard profile changes.
* **Single-Edge Transition & Left-Behind Warning:**
  * Automatic switching to the Cockpit view executes **strictly once upon the rising edge** of docking. Manual navigation to other tabs is strictly respected without force-redirecting (User Override Protection).
  * If the rider turns ignition OFF (`KL15 == 0`) and walks away ($d > 3\,\text{m}$) while Qi or USB still detects a seated smartphone, the system sounds two rapid horn chirps and vibrates the Smart-Keyfob to prevent leaving expensive phones behind.
* **System-Wide RF Architecture (The 5 RF Bands of OpenMotorBridge):**
  1. **Automotive 4-Wire USB-PD & USB 2.0 Backbone (Wired):** Ultra-rugged physical bus (`VBUS`, `GND`, `D+`, `D-`) between Central Box, Front Node, and Pods. Completely eliminates the former UWB wireless backbone: provides up to 60W USB-PD charging, deterministic $< 0.2\,\text{ms}$ latency, zero packet loss from rider rain gear or aluminum luggage.
  2. **Rear 5.9 GHz V2X (RX-only) & 77 GHz mmWave (`PCBA 08` - OPTIONAL):** `ESP32-C5` with passive 5.9 GHz ETSI ITS-G5 (`802.11p` OCB) promiscuous reception for inter-vehicle V2X safety alerts (CAM / DENM / SPATEM — strictly RX-only, no TX) combined with the Wheeltec MR20 mmWave radar for rear proximity awareness and emergency strobe triggering. Completely free of Bluetooth audio chips.
  3. **Front 2.4 / 5 GHz Wi-Fi 6 (`PCBA 05` `ESP32-C5` `U9`):** Dedicated high-speed 5 GHz Wi-Fi 6 TCU uplink at the cockpit Front Node for A-GPS AssistNow, Post-Ride WebDAV GPX sync, and PWA web service, plus throttled `+2 dBm` 2.4 GHz SoftAP for external cockpit navis. Fully freed from BLE master stack overhead.
  4. **2.4 GHz Audio & Geometric BLE Master:**
     * *Central Box:* Dedicated 3× Feasycom `FSC-BT802` (CSR8670, Bluetooth 5.1) Audio Transceivers (`U9` Phone-Link, `U13` Rider, `U14` Pillion) delivering aptX LL / AAC / SBC audio (< 20 ms latency) and HFP 1.8 voice return over pure digital I2S without host jitter. The **`ESP32-S31` serves as the motorcycle's geometric BLE Master**, aggregating all peripheral endpoints (OEM adapters in both Pods, handlebar controls, action cam, keyfob, TPMS, and PWA dashboard). Internal S31 Wi-Fi is disabled during ride mode to prevent co-channel interference with the `FSC-BT802` modules.
  5. **LoRa 868/869 MHz (Semtech `SX1262`):** 4-channel long-range inter-vehicle backbone (CH1 `868.200` Open Discovery/ECDH/eCall, CH2 `868.450` Group Telemetry/FRW, CH3 `868.000` Private Sentry/Keyfob/Long-Term Storage, CH4 `869.525` `+22 dBm` Split-Rescue & Codec2 PTT Voice) directly powered from the UPS battery rail.

### 5.12 Cognitive Cockpit Decluttering & Silent Background Protection
* **Strict Demarcation: When Automation Acts - and When It Stays Silent:**
  * Digital telemetry and automated alerts trigger exclusively where human voice or perception physically fails:
    1. **Crash Detection & eCall on Incapacitation:** If a rider lies motionless in a ditch following an impact with $> 6.5\,\text{g}$ and $> 70^\circ$ lean angle, they are often unconscious or their helmet cable has severed. Here, the autonomous LoRa emergency broadcast (868 MHz) floods GPS distress packets to the entire group.
    2. **Group Separation Beyond Audio Range (Lost-Rider Tracking):** If the gap to the sweep rider in mountain terrain exceeds the 2.4 GHz audio range ($> 1.5\,\text{km}$), an 868 MHz LoRa packet silently alerts the lead rider with the exact distance to the separated member.
    3. **Invisible Hazard Zones:** Vehicles approaching rapidly ($+60\,\text{km/h}$) in the blind spot (Garmin Varia rear radar) or creeping tire pressure loss (TPMS) are caught before motorcycle stability is compromised.
    4. **Silent Parking Sentry (Ignition OFF):** Tampering with the parked motorcycle silently triggers the 2-in-1 LoRa Smart-Keyfob (LRA haptic pager) in the rider's jacket pocket.
* **Strict Ban on Riding-Time Push Alerts ($v > 0$):**
  * General traffic congestion alerts, weather radar text summaries, and CAN fuel broadcast spam are strictly banned from pushing onto the screen while in motion. The rider's cognitive bandwidth remains 100% dedicated to vehicle control and apex sightlines.

### 5.13 Support Vehicle & Van Architecture (Rally, Sweep Vehicle, Tour Operations)
* **The Role of the Support Vehicle in Organized Groups:**
  * During alpine tours, guided motorcycle adventures, desert rallies, or riding academies, a support vehicle (van, transporter, motorhome/RV) often follows the convoy as a luggage carrier, tool transport, mobile workshop, or sweep vehicle.
  * Conventional motorcycle electronics fail in automobiles because the closed sheet-metal chassis acts as a heavily attenuating Faraday cage, and motorcycle intercoms lack RF penetration into an enclosed car cabin.
* **OpenMotorBridge Support-Van Kit (Reference Kit 5):**
  * **2 Intercom Pods on 2 Sun Visors (Driver & Passenger Sides):**
    * Intercom Pod 1 (driver side) and Intercom Pod 2 (passenger side) snap onto the sun visors using tool-free visor clips ([`car_sun_visor_pod_clip.stl`](../../hardware/cad/stl/05_accessories/car_sun_visor_pod_clip.stl)).
    * **RF Physics Advantage:** Antennas radiate forward and laterally through the glass automotive windshield -- **100% free of metallic chassis attenuation and Faraday shielding**, fully concealed with zero external vehicle antennas.
    * **Versatile Convoy Modes:**
      - **Mode A (Chase vehicle for mixed motorcycle group):** Intercom Pod 1 with Sena SPIDER X Slim (Mesh 3.0/2.0), Intercom Pod 2 with Cardo Packtalk Edge (DMC Gen 2). Enables simultaneous full-duplex communication into both major motorcycle mesh ecosystems!
      - **Mode B (Pure Car/Camper Convoy):** Intercom Pod 1 with OMM 2.4 GHz Module (OpenMotorMesh), Intercom Pod 2 with Midland PMR446 Radio for universal public radio.
  * **All-in-One Car Support Core Unit (Zero UWB & Thermal Safety):**
    * **Central Box (`PCBA 01`) and Front Node (`PCBA 05`) Consolidated:** With UWB completely replaced in v10.0 by the 4-wire automotive bus, near-field de-sensing is eliminated. Both boards are mounted together as a compact dual unit ("All-in-One Car Support Core Unit") under the passenger seat or in the center console.
    * **Single 12V Power Cable:** A single automotive 12V connection to the cigarette lighter or fuse tap powers the entire core unit -- eliminating cross-cabin Y-harness clutter.
    * **SAM-M10Q GNSS Puck:** Positioned unobtrusively at windshield corner connected via a slim sensor wire.
  * **In-Cabin Audio Reality (Mandatory Physical PTT):**
    * Because cabin audio/radio runs independently on the car speakers, open VOX microphones would transmit road noise and music into the motorcycle group. Therefore, **a physical PTT button** (gear lever, center console, or hand mic) is mandatory for speech uplink, while incoming group audio plays through a dedicated 12V speaker-mic, vehicle handsfree (`FSC-BT802 U9`), or an autonomous OMM desk handset on the center console.
  * **External 868 MHz Magnetic Roof Antenna as Default (15–25 km LoRa Range):**
    * In an automotive steel cabin, the Faraday body attenuates RF signals by $20\dots 30\,\text{dB}$.
    * Reference Kit 5 therefore standardizes on a miniature $\varnothing 30\,\text{mm}$ magnetic roof mount antenna with $2.5\,\text{m}$ thin RG-174 coaxial cable routed through the elastic tailgate weatherstrip seal.
    * The metallic vehicle roof acts as a $360^\circ$ ground plane ($+3\,\text{dBi}$ gain), ensuring $15\dots 25\,\text{km}$ real-world LoRa range to the motorcycle group across valleys and mountain passes.
  * **Concealed Wiring:**
    * Ultra-flat USB-C ribbon cables route invisibly behind A-pillar weatherstrips directly to the two sun visors.
  * **Automotive OBD2 Telemetry (Strictly Listen-Only & Zero Pedal-Footwell Hazards):**
    * Because passenger-car OBD2 sockets typically sit on the left side of the driver's footwell, **loose cables must NEVER cross the pedal area (clutch, brake, throttle)**. Two safe, strictly passive options are supported:
      1. **Hardwired (Default, works out-of-the-box with `PCBA 01` `TCAN334G`):** Ultra-low-profile **90° right-angle OBD2 ribbon extension cable** routed immediately behind the left kick panel, beneath the door sill trim and under-seat carpet directly to `PCBA 01` `J1` (`CAN_H`/`CAN_L`, Listen-Only) — 100% clear of the pedals.
      2. **Wireless (Optional, tracked as `REQ-37` in RTM):** Compact **BLE OBD2 dongle** (e.g., vGate / OBDLink CX) plugged flush into the OBD2 port with zero footwell wiring, paired to the Central Box `ESP32-S31` NimBLE client.
    * Vehicle telemetry (speed, RPM, fuel level %, coolant temperature) broadcasts autonomously into the 868 MHz LoRa mesh -- zero smartphone dependency.
* **Real-Time Fleet Telemetry without Cellular Service (PWA Fleet Dashboard):**
  * An iPad or Android tablet mounted in the car runs the OpenMotorBridge PWA dashboard in offline vector map mode.
  * Over the 868 MHz LoRa mesh, the support crew receives second-by-second telemetry updates (GPS coordinate fixes, road speeds, crash/SOS alerts, tire pressures, ambient road temperature) from all group motorcycles over a radius of up to $15\,\text{km}$ -- autonomous, robust, and completely independent of cellular network coverage.

---

## 6. Internet Uplink, V2X Swarm Telemetry & Waze "Auto-Click" (Android Companion)

OpenMotorBridge incorporates a dedicated **Internet Uplink via the Android Companion App** (`bar.f0o.omb`) for extended telematics, C-ITS integration, and community mapping, while keeping all core riding-critical and life-safety functions 100% autonomous and offline-capable:

### 6.1 Physical Transmission Path: BLE for Control & 5 GHz Wi-Fi 6 for High-Speed Sync
* **Clean Separation of Control & Bulk Data:** Continuous live telemetry, PWA/companion control, and event triggers between Central Box (`ESP32-S31`) and smartphone run **deterministically and at minimal power over Bluetooth Low Energy (WebBLE / NimBLE)**, preserving phone battery and leaving the phone's Wi-Fi free.
* **On-Demand 5 GHz Wi-Fi 6 TCU Uplink (`PCBA 05` `ESP32-C5`):** For bulk transfers (post-ride WebDAV GPX sync, AssistNow A-GPS, NAPT live traffic to cockpit navis), the Front Node connects on demand to the smartphone's 5 GHz hotspot or home garage Wi-Fi.

### 6.2 Android Internet Uplink: Layer-5 SOCKS5 Relay, C-ITS / OpenTrafficMap & Waze "Auto-Click"
On Android devices, the background companion app (`bar.f0o.omb`) delivers powerful integration options:
1. **Layer-5 SOCKS5 / Stream Relay with Cellular Binding:**
   * Binds outbound network sockets explicitly to cellular transport (`NetworkCapabilities.TRANSPORT_CELLULAR`).
   * **Zero Conflict with Tailscale / WireGuard:** Operates purely at application layer (L5) without claiming an Android `VpnService` slot, allowing user VPNs (e.g. Home Assistant Tailscale nodes) to remain 100% active.
2. **V2X Car-to-X Networking (C-ITS / ITS-G5), Traffic Light Countdown (SPaT/GLOSA) & OpenTrafficMap:**
   * **Hardware & RF Architecture (ESP32-C5 in 802.11p OCB Mode):**
     - On the rear Radar Node (PCBA 08), the **ESP32-C5** serves as an autonomous C-ITS / ITS-G5 receiver. Operating in 802.11p OCB mode (*Outside the Context of a BSS*) with modified PHY promiscuous capture, it sniffs unencrypted Car-to-X broadcasts across the European 5.9 GHz ITS band (5855–5925 MHz, primarily channel 180 / 5900 MHz and channel 176 / 5880 MHz).
     - This leverages the open-source receiver design established by **OpenTrafficMap** and the community project **`cits-to-go`** (Codeberg `sascha8a/cits-to-go`, featured in c't Magazine 23/2026 and heise+).
   * **Broadcast Formats & Cockpit Capabilities:**
     - **SPATEM / SPaT (*Signal Phase and Timing*):** Second-by-second traffic light phase countdown (remaining red/green time in seconds) and **GLOSA** (*Green Light Optimal Speed Advisory* – recommended speed for green-wave cruising, e.g. *"Reduce to 42 km/h for green pass-through"*). Visualized on the Cockpit Speaker Corner Pod OLEDs, PWA Head-Up Display (HUD), or the OMB Companion App.
     - **MAPEM / MAP (*Intersection Topology*):** Lane-level intersection geometry, enabling direction-selective filtering so the rider is only alerted to the traffic light phase of their own turning lane (e.g. left-turn vs. straight).
     - **CAM (*Cooperative Awareness Messages*):** Real-time telemetry of surrounding vehicles, warning early of approaching emergency vehicles (siren priority), public transit (trams/buses), and connected passenger cars (e.g. VW Car2X).
     - **DENM (*Decentralized Environmental Notification Messages*):** Direct road hazard alerts (queue tails hidden behind bends, broken-down vehicles, emergency hard-braking ahead, black ice/aquaplaning, wrong-way drivers).
     - **IVIM (*Infrastructure to Vehicle Information Messages*):** Dynamic overhead speed limits and lane clearance signs.
   * **In-Vehicle Data Pipeline & Acoustic Helmet Cues:**
     - Captured raw frames stream from PCBA 08 over **Cable 2 Branch 4 (Picoflex High-Speed USB 2.0 @ 480 Mbps)** to the Central Box (PCBA 01).
     - The **ESP32-S31** parses frames deterministically inside a FreeRTOS task:
       1. **Visual:** Dispatched to cockpit displays (Speaker Corner Pod OLEDs / PWA HUD).
       2. **Acoustic via Feasycom `FSC-BT802` (`U13`):** Subtle helmet audio chime 3 seconds prior to green switch (prepare for departure without fixating eyes on the light) and urgent acoustic alerts for approaching sirens.
       3. **Swarm Uplink:** Pushed over BLE/USB to the Android Companion App, which feeds the crowd data into the decentralized OpenTrafficMap network and downloads local GeoJSON hazard tiles.
3. **Waze "Auto-Click" & Swarm Automation:**
   * When OMB detects a hazard via V2X or IMU ($a_x < -0.6\,\text{g}$ emergency braking, crash, or obstacle):
     - Dispatches a trigger packet to the companion app.
     - Dispatches a standardized Android broadcast intent (`bar.f0o.omb.ACTION_WAZE_REPORT` with hazard type & GNSS coordinates) that Play-Store-trusted automation tools (**Tasker + AutoInput**, **MacroDroid**) or an optional standalone helper APK consume to **automatically submit the hazard pin into Waze** — intentionally keeping `BIND_ACCESSIBILITY_SERVICE` out of the main `bar.f0o.omb` APK so sideloading and in-app OTA updates are never blocked by Google Play Protect.
     - Hands remain on the handlebar while the Waze crowd is updated instantly.
4. **A-GPS Cold-Start Acceleration (u-blox AssistNow Online):**
   * Companion app fetches compact AssistNow Online ephemeris data ($3\dots 8\,\text{kB}$) on KL15 ignition ON.
   * Injected over Qwiic I2C `J12` into SAM-M10Q on Front Node PCBA 05: drops Time-To-First-Fix from $\sim 30\,\text{s}$ to **$< 1.5\,\text{seconds}$** with $+15\,\text{dB}$ sensitivity boost.

### 6.3 100% Offline-First Guarantee (Safety First)
When mobile cellular drops out on remote mountain passes:
* All safety-critical functions (77 GHz radar $< 15\,\text{ms}$, 4-wire USB backbone $< 0.2\,\text{ms}$, Intercom matrix, IMU crash detection, emergency brake strobing) continue operating **100% autonomously on vehicle hardware** with zero cloud dependency.

---

## 7. Documentation Roadmap & Single Source of Truth (SSOT) Architecture

To eliminate redundancy and enforce strict ownership of topics, the OpenMotorBridge documentation is structured modularly. Every technical domain possesses an authoritative **Single Source of Truth (SSOT)**:

| Technical Domain | Authoritative Reference Document | Scope & Core Focus |
| :--- | :--- | :--- |
| **Intercom Profiles & Matrix** | **[Chapter 02](02_intercom_matrix_profiles.md)** | Sena Mesh 2.0/3.0, Cardo DMC Gen1/2, Midland PMR, Audio Routing & Levels |
| **Acoustics, DSP & Ducking** | **[Chapter 03](03_audio_dsp_acoustics.md)** | Raised-Cosine Filters, Ducking (-12 dB / -18 dB), Wind-AGC, Latency Budgets |
| **Mesh, LoRa & Navigation** | **[Chapter 04](04_mesh_lora_navigation.md)** | SX1262 LoRa Mesh, Dynamic Routing, Emergency SOS, Cluster Merging |
| **OMM Intercom Modules (2.4G & 446M)** | **[Chapter 04b](04b_omm_intercom_module.md)** | PCBA 09 (2.4 GHz HD-Mesh) & PCBA 10 (446 MHz PMR/DMR), ECE 22.06 UCS |
| **Power Management & UPS** | **[Chapter 05](05_power_management_ups.md)** | LM5164 Step-Down, BQ24075 UPS, Dual-Battery Cold Boot, JEITA Thermal |
| **Telemetry & Blackbox** | **[Chapter 06](06_telemetry_blackbox_webdav.md)** | MicroSD-FAT32 Ring Buffer, 15-State EKF Lean Angle, WebDAV / Cloud Sync |
| **PCBA Hardware Architecture (SSOT)**| **[Chapter 07](07_pcba_hardware_architecture.md)** | **All 9 Active Boards**, 4-Layer Stackup, 3D Renders, Functional Zoning |
| **Enclosures, Mechanics & CAD (SSOT)**| **[Chapter 08](08_enclosures_mechanics_cad.md)** | **All Enclosure Types A–D**, OpenSCAD Parameters, ECE Standards, Printing |
| **Firmware Architecture** | **[Chapter 09](09_firmware_architecture.md)** | FreeRTOS Task Matrix, 4-Wire USB-PD & USB 2.0 Protocol, 5-Gesture Engine |
| **WebApp PWA & Companion** | **[Chapter 10](10_webapp_pwa_dashboard.md)** | Ride HUD, WebBLE Protocol, Android Companion (`bar.f0o.omb`), Offline OSM |
| **Smartphone & Navigation** | **[Chapter 11](11_smartphone_integration_charging_navigation.md)**| 30W Fast Charging, Qi Puck, FSC-BT802 HFP 1.8, BLE Navigation |
| **CAN Bus Vehicle Profiles** | **[Chapter 12](12_can_bus_vehicle_profiles.md)** | BMW, KTM, Ducati, Harley CAN Matrices, LIN/K-Line Interfaces |
| **Simulation & Testbench (HIL/SIL)**| **[Chapter 13](13_simulation_testbench.md)** | Python Netlist Validator, FreeRTOS Timing Verification, Signal Integrity |
| **EMC & RF Hardening** | **[Chapter 14](14_emv_rf_hardening.md)** | CISPR 25 Class 5, 8-Band RF Matrix, ESD Protection, Coexistence |
| **BOM, Procurement & Manufacturing**| **[Chapter 15](15_bom_manufacturing.md)** | **Complete Bill of Materials**, JLCPCB SMT Data, COTS Docks, Harnesses |
| **Assembly Instructions** | **[Chapter 16](16_build_instructions_assembly.md)** | Step-by-Step Build Guide, Harness Fabrication, Torques, Commissioning |
| **Standards & References** | **[Chapter 17](17_standards_references.md)** | ECE 22.06, DIN/ISO Standards, IEEE 802.11, Bluetooth SIG, USB-IF Specs |
| **Legal Compliance & Privacy** | **[Chapter 18](18_legal_compliance_dsgvo.md)** | RED 2014/53/EU, FCC Part 15, CE Marking, GDPR Telemetry Compliance |
| **Appendix A: PCBA Pinouts (SSOT)** | **[Appendix A](appendix/A_pcba_pinouts.md)** | Auto-generated MCU, Sub-Chip & Connector Tables from `data/pcba_pinouts.json` |
| **Appendix B: Comm Matrix (SSOT)** | **[Appendix B](appendix/B_system_communication_matrix.md)** | Auto-generated Bus & Channel Matrix (79 channels) from `data/system_communication_matrix.json` |
| **Appendix C: Mounting Kits & CAD** | **[Appendix C](appendix/C_vehicle_mounting_kits_cad.md)** | Vehicle-Specific Zero-Drill Mounting Kits & OpenSCAD/STL Library |

