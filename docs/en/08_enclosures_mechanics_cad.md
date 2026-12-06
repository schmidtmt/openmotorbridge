# 08 - Mechanical Enclosures, CAD Models & Sealing System (All Units)

This document specifies the mechanical engineering, thermal dissipation, IP67/IP69K sealing concepts, kinematics of the quick-change auto-eject system, and all CAD and STL assets of OpenMotorBridge v10.0 Standardized Node Architecture:
1. **Central Control Box (Type A):** v10 Dual-Rail Monocoque Slide-In Platform (`000_monocoque_tub.scad`, `010_slide_tray.scad`, `020_slide_lid.scad`) with 5-sided monolithic PA12 tub, tool-free slide-in intermediate tray (Rail 1 at $Z = 18.0\,\text{mm}$ with molded 1S LiPo battery cradle and recessed nests for Taoglas FXP895 LoRa-868 and Taoglas FXP73 2.4-GHz), 100% cable-free L-Slide Lid (Rail 2 at $Z = 33.0\,\text{mm}$ with Slam-to-Shut PA12 deadbolt latches), rear MicroSD maintenance slot and optional SMA antenna bulkhead in the fixed lower sill, and planar 4-layer copper heat spreader.
2. **Universal Saddlebag Satellite Pod System (Type B):** Mechanically identical monocoque enclosure (`015_pod_monocoque_tub.scad`, `014_pod_dry_flap.scad`, `013_pod_slide_lid.scad`, `016_fob_magnetic_lock_mechanism.scad`) for both satellite pods (Pods 1 & 2 Audio/Intercom, 2x symmetric) featuring a tool-free L-shaped slide-in lid, fixed $14.0\,\text{mm}$ lower rear wall (with fixed optional SMA antenna knockout), concealed PA12 U-yoke FOB magnetic latch with downward-gripping **PA12 plastic claws ("Plastikkrallen")** (unlocked via Smart Keyfob), internal seated TPU splash shield (dry-flap), integrated in-bag USB charging port (5V/12V PD up to 30W), direct EPDM contoured cradle with wall-guided actuator cross-struts (`012_universal_actuator_slide_bracket.scad` in `Rail 1`) for OEM communicators (Sena SPIDER X Slim, Cardo Packtalk Edge, OMM 2.4 GHz UCS, Midland PMR446) or 100% watertight dry box, and 4-wire automotive backbone with 4-pin IP67 magnetic breakaway dock.
3. **Universal Front Node (Type C):** Ultra-compact Cockpit & Sensor Hub ($98.0 \times 68.0 \times 22.0\,\text{mm}$) in v10 Monocoque architecture (`00_front_node_tub.scad`, `01_front_node_lid.scad`) tailored for the $82 \times 50\,\text{mm}$ 4-layer `PCBA 05` with a 4-in-1 universal mounting system (AMPS, riser clamp, silentblocks, 3M Dual-Lock), direct interfacing to symmetrical dual under-perch mirror pods (`PCBA 05C`), 5-Port USB-C glovebox hub (`PCBA 05B`, $82 \times 54 \times 15\,\text{mm}$), 4-wire automotive backbone (ZERO fuel tank removal!), and external aerodynamic Sensor Puck (`PCBA 05D`, $38 \times 38 \times 15\,\text{mm}$ modular snap cradle housing $34 \times 34\,\text{mm}$ PCBA 05D with u-blox SAM-M10Q GNSS and TI TMP117 / OPT3001 airflow sensors).
4. **2-in-1 LoRa Smart-Keyfob & Pager (Type D):** Ultra-compact pocket companion ($58.0 \times 34.0 \times 13.0\,\text{mm}$) molded in PA12-MJF with perimeter TPU shock bumper, integrated N52 neodymium ejection key, $0.5\,\text{mm}$ Mu-metal magnetic flux shield, MagSafe/Qi inductive charging receiver, LRA haptic motor, and wireless SX1262 LoRa/BLE alert pager.
5. **Vehicle-Specific Reference Mounting Kits (Zero-Drill):** Fully engineered, non-destructive bolt-on mounting kits for CVO Road Glide ST (Kit 1), Road King Special (Kit 2), Classic Bagger & Cruiser (Kit 3), and Adventure & Touring Enduros (BMW GS, KTM Adventure, Africa Twin - Kit 4 with minimal under-rack radar bracket).

---

## 1. Type A: Central Control Box (v10 Dual-Rail Monocoque Slide-In Platform)

> [!IMPORTANT]
> **v10 Architectural Standard: Dual-Rail Monocoque Slide-In Platform (Full Parity with Pod Architecture)**  
> The Central Control Box (Type A) has transitioned from legacy 3-tier vertical screw sandwiches to the **v10 Dual-Rail Monocoque Slide-In Platform**:
> 1. **Monolithic Monocoque Tub (`000_monocoque_tub.scad`):** One-piece 5-sided PA12-MJF enclosure tub featuring a 100% solid, leak-free bottom floor (2.5 mm wall thickness) and 4x M4 silentblock mounting ears ($128 \times 46\dots 56\,\text{mm}$). The PCBA 01 mainboard ($85 \times 55\,\text{mm}$) installs directly from above with full clearance onto 4x integrated M2.5/M3 standoffs ($77 \times 47\,\text{mm}$ pitch) with captive DIN 934 hex nut pockets on the underside. All front interfaces (Deutsch DTM-6, 16-Pin Periphery, USB-C, and SW1 button) reside stationary on the monolithic front wall.
> 2. **Middle Guide Rails Track 1 ($Z = 18.0\,\text{mm}$, `010_slide_tray.scad`):** Tool-free slide-in intermediate tray. Slides into longitudinal side wall guide grooves to hermetically separate the mainboard chamber from the battery and antenna compartment without requiring vertical screws. Holds the 1S LiPo backup battery (67 x 38 x 5 mm) in a molded cradle, Taoglas FXP895 (LoRa 868 MHz) and FXP73 (2.4 GHz) in recessed nests, and incorporates cable drop slots (J7 battery, U.FL coax) and convection louvers for chimney cooling of the PCBA 01 power stage.
> 3. **Upper Guide Rails Track 2 ($Z = 33.0\,\text{mm}$, `020_slide_lid.scad`):** L-shaped slide lid (L-Slide Lid). Lateral guide tongues slide inside deep C-grooves captivated beneath a solid PA12 retaining roof lip ($Z = 35.5\dots 38.0\,\text{mm}$), preventing vertical lift or prying under severe chassis vibration. Upon reaching full insertion, the 15° wedge nose seats into the front wall undercut to compress the front perimeter seal.
> 4. **Integrated Heckwand with Slam-to-Shut Deadbolt Latching:** The vertical drop leg of the L-lid seals the rear insertion portal above the $15.0\,\text{mm}$ lower sill, overlapping it with an external labyrinth drip apron. Two non-metallic PA12 deadbolt legs snap into sill sockets (released tool-free or via pry slots on the rear face).
> 5. **Lower Rear Sill & Service Access:** The stationary lower sill ($Z = 0\dots 15.0\,\text{mm}$) hosts an externally accessible MicroSD card slot (watertight silicone cap) and optional SMA antenna bulkhead.

The Central Box enclosure is engineered in **PA12 (HP Multi Jet Fusion)** for harsh motorcycle environments (up to 20 g vibration, direct spray, under-seat heat soak):

- **External Dimensions:** $110.0 \times 74.0 \times 38.0\,\text{mm}$ (L x W x H; monolithic $38.0\,\text{mm}$ tub with L-Slide Lid).
- **Mounting:** 4x corner ears on lower case with **hole spacing $128.0 \times 46\dots 56\,\text{mm}$** for M4 EPDM silentblocks (Shore 50A).
- **Internal Clearance:** $105.0 \times 69.0 \times 35.5\,\text{mm}$ (optimized for the $85.0 \times 55.0\,\text{mm}$ 4-layer main PCBA 01 with symmetric margins of $10.0\,\text{mm}$ in X and $7.0\,\text{mm}$ in Y).
- **Ingress Protection:** IP67 / IP69K (dust-tight, submersible to 1 m, steam-jet resistant).
- **100% Screw-Free Lid Servicing & Infinite Re-Usability:** The entire upper enclosure assembly (intermediate tray and top lid) operates without a single vertical enclosure screw. The PCB attaches via captive **DIN 934 hex nut pockets**, eliminating stripped plastic threads and brass heat-set inserts.

### 1.1 3D CAD Model & Dual-Rail Monocoque Architecture

![OpenMotorBridge Central Box Closed 3D Enclosure](../images/cad/main_box_enclosure_cad.png)

*Figure 8.1: Photorealistic 3D CAD render of the closed Central Box (Type A) in v10 Dual-Rail Monocoque construction with front interfaces (DTM-6, 16-Pin Periphery, USB-C cap, SW1 button with RGB lens) and central Gore ePTFE pressure compensation vent.*

```
+------------------------------------------------------------+  ^
| 1. L-SLIDE LID (Rail 2 C-Groove at Z = 33.0 mm)            |  |
|    * Gore ePTFE pressure equalization vent (Ø 11.5 mm)     |  | 38.0 mm
|    * 15° Front wedge nose for positive gasket compression  |  | Total
|    * Integrated rear Heckwand with overlapping drip apron  |  | Height
|    * 2x Slam-to-Shut PA12 deadbolt latches into rear sill  |  | (PA12
|    * 100% cable-free lid (zero antennas in lid; stress-free|  |  Tub)
|      slide-in and maintenance)                             |  |
+------------------------------------------------------------+  |
| 2. SLIDE-IN INTERMEDIATE TRAY (Rail 1 at Z = 18.0 mm)      |  |
|    * Molded battery cradle for 1S LiPo (67 x 38 x 5 mm)    |  |
|    * Recessed adhesive nest for Taoglas FXP895 (LoRa 868)  |  |
|    * Recessed adhesive nest for Taoglas FXP73 (2.4 GHz)    |  |
|    * Convection louvers for PCBA 01 power stage chimney    |  |
|    * Cable drop slots (J7 battery, U.FL coaxial lines)     |  |
|    * Ergonomic rear pull handle for tool-free servicing    |  |
+------------------------------------------------------------+  |
| 3. MONOLITHIC MONOCOQUE TUB (Z = 0..38.0 mm)               |  |
|    * 4-Layer Main PCBA 01 (85 x 55 mm) on 3.5 mm standoffs |  |
|      (77 x 47 mm hole pitch, captive DIN 934 M2.5/M3 nuts) |  |
|    * Stationary front wall for DTM-6, 16-Pin, USB-C, SW1   |  |
|    * Stationary rear sill (Z = 0..15 mm) with MicroSD slot |  |
|      and deadbolt latch sockets                            |  |
|    * 4x M4 silentblock mounting ears (128 x 46..56 mm)     |  |
|    * 100% solid, leak-free floor (2.5 mm PA12 wall)        |  |
+------------------------------------------------------------+  v
```

### 1.2 3D Exploded View & Layer Architecture (CAD Fitting)

![OpenMotorBridge Central Box Exploded 3D CAD Fitting](../images/cad/main_box_full_assembly_exploded_3d.png)

*Figure 8.2: True-to-scale 3D CAD exploded view of the Central Box along the vertical Z-axis. Shown: Monocoque tub with integrated standoffs and front ports, populated PCBA 01 v10 (ESP32-S31 with on-board Johanson ceramic chip antenna ANT3, Triple-FSC-BT802 Bluetooth 5.1 Audio Transceivers for driver, passenger and smartphone, USB2517I 7-Port Hub, SX1262 LoRa with ANT1 U.FL port, U12 Quad Power Switch), slide-in intermediate tray with LiPo battery and Taoglas dual flex antennas, and L-Slide Lid with Gore vent and integrated rear bulkhead.*

### 1.3 3D X-Ray Assembly & Component Clearance

![OpenMotorBridge Central Box Mated 3D X-Ray CAD Fitting](../images/cad/main_box_assembly_mated_3d.png)

*Figure 8.3: Transparent 3D X-ray view of the closed Central Box showing clean internal clearances.*

### 1.4 True-to-Scale Longitudinal & Cross Section (X-Z Thermal & Y-Z Cable Routing)

![OpenMotorBridge Central Box Cross Sections](../images/cad/main_box_assembly_cross_section.png)

*Figure 8.5: True-to-scale 2D cross sections of the Central Box (X-Z and Y-Z planes).*

---

## 2. Thermal Dissipation & Planar PCB Heat Spreading

Total heat dissipation during standard riding is only **$\approx 1{,}5\,\text{W}$** (peaking at $2{,}45\,\text{W}$ during fast charging):

1. **Planar 4-Layer Copper Heat Spreader ($85 \times 55\,\text{mm}$):** Two continuous $35\,\mu\text{m}$ inner copper layers spread heat rapidly ($\lambda = 390\,\text{W/(m}\cdot\text{K)}$) across the entire board surface.
2. **11x Intermediate Convection Slots:** 5 rear slots, 4 side slots, and 2 front slots allow warm air to rise into the upper lid chamber.
3. **Worst-Case Thermal Margins ($45^\circ\text{C}$ ambient + $13^\circ\text{C}$ motor heat = $58^\circ\text{C}$ under seat):**
   * **LM5164-Q1:** $T_j = 93{,}8^\circ\text{C}$ (Max $+150^\circ\text{C}$ $\rightarrow$ $+56{,}2^\circ\text{C}$ margin).
   * **ESP32-S31:** $T_j = 90{,}2^\circ\text{C}$ (Max $+105^\circ\text{C}$ $\rightarrow$ $+14{,}8^\circ\text{C}$ margin, zero throttling).
   * **3.3V LDO:** $T_j = 110{,}4^\circ\text{C}$ (Max $+125^\circ\text{C}$).
   * **1S LiPo Battery:** Safely remains below $60^\circ\text{C}$ (JEITA NTC pauses charging above $45^\circ\text{C}$).

### 2.2 Upper Enclosure Tray: 1S LiPo Battery Cradle & Intermediate Pass-Throughs
* **Integrated LiPo Battery Pocket:** Form-fitting recess ($68{,}0 \times 39{,}0 \times 5{,}0\,\text{mm}$) molded into the top of the intermediate tray accommodating an ultra-flat **2,200 mAh 1S LiPo backup cell** (Type 504068 or 503870). By expanding horizontal footprint rather than vertical thickness, the overall Central Box height remains strictly at **$38{,}0\,\text{mm}$**, preserving crucial clearance beneath motorcycle seat pans.
* **100 % Free Cross-Section for all 11 Convective Slots:** The battery cradle is centrally located from $X = 17{,}0\dots 88{,}0\,\text{mm}$ and $Y = 13{,}0\dots 55{,}0\,\text{mm}$. This maintains a solid $2{,}5\dots 4{,}5\,\text{mm}$ clearance to all 11 perimeter ventilation slots (5 rear, 4 flanks, 2 front), preserving thermal chimney circulation for the LM5164-Q1 and BQ24075 regulators on the lower PCB.
* **Vibration Isolation:** A $1{,}0\,\text{mm}$ damping EPDM foam mat underneath and a transverse elastic EPDM strap ($40 \times 12\,\text{mm}$) anchored to molded retention lugs hold the cell securely under $20\,\text{g}$ shocks.
* **Molex Micro-Fit 3.0 Battery Header (`J_BAT`):**
  * Pin 1: `VBAT+` ($+3{,}7\,\text{V}$ LiPo positive via BQ24075)
  * Pin 2: `GND` (LiPo ground with embedded Murata 10k NTC thermistor for JEITA charging guard)
* **Pass-Through Slot & Cable Routing:**
  * Generous front cable aperture ($25{,}0 \times 4{,}0\,\text{mm}$ at $Y = 4\dots 8\,\text{mm}$) with radiused edges ($R = 1{,}5\,\text{mm}$) positioned $5{,}0\,\text{mm}$ ahead of the battery cradle.
  * Routes battery silicone wiring cleanly down to the `J_BAT` header on PCBA 01 alongside the wiring connecting to the front-panel automotive header `J1`.

---

## 3. Front Panel Interfaces, Antenna Accommodations & Rear Port

```
                      FRONT WALL OF UPPER TRAY
+-------------------------------------------------------------+
| +------------+  +--------+  +----------+  +---------------+ |
| | 1. USB-C   |  | 2. RGB |  | 3. SW1   |  | 4. Deutsch    | |
| |    Service |  |    LED |  |    Pair/ |  |    Automotive | |
| |    Alu Cap |  |  Ø3.2mm|  |    Reset |  |    Flange     | |
| +------------+  +--------+  +----------+  +---------------+ |
+-------------------------------------------------------------+
```

1. **Automotive Flange (Two-Cable Architecture J1 & J6):** Automotive-grade flange with silicone perimeter seal and 2x M3 mounting screws ($28.0\,\text{mm}$ pitch). Routes the Central Box Two-Cable Architecture to the outside: Cable 1 (6-Pin Deutsch DTM06-6S to internal silicone wire harness plugging into vertical PCB header `J1` Molex Micro-Lock Plus 1.25mm: KL30, KL15, GND, CAN-H, CAN-L, Shield) and Cable 2 (16-Pin Automotive connector to internal harness plugging into vertical PCB header `J6` Molex Picoflex 1.27mm 2x08: 4 branches of 4 conductors each for Front Node 60W, Pod 1 30W, Pod 2 30W, and Rear Radar MR20 12V/Telemetry). All PCB headers on PCBA 01 point vertically UP into the enclosure wiring trough, eliminating sharp cable bends at board boundaries.
2. **SW1 Push-Button (`SW_PAIR_RESET`):** IP67 waterproof momentary tactile switch with sealed silicone boot and M7 threaded bushing. Used for 3-second Bluetooth/audio pairing and 10-second factory reset / NVS key purge.
3. **USB-C Service Port:** Circular panel-mount waterproof receptacle sealed by a blue anodized aluminum screw cap with captive EPDM O-ring, wired directly to port `J3` on PCBA 01 for firmware flashing, ESP-IDF live telemetry, and emergency diagnostics.
4. **RGB Status LED Viewing Window:** Diffuse PMMA light pipe ($\varnothing\,3.2\,\text{mm}$) with perimeter O-ring channeling light from vertical header `J4` / onboard WS2812B RGB LED directly to the front face (Green = normal / mesh OK, Blue = BT audio streaming, Orange = radar warning active, Red = theft tamper alert).

### 3.1 Integrated Antenna Pockets & RF Transparency

OpenMotorBridge implements a dual, fully integrated internal antenna concept eliminating protruding external antennas while maintaining maximum range:
1. **LoRa 868 MHz Primary Antenna (Taoglas FXP895):**
   * Form-fitting nest ($86.0 \times 16.0 \times 1.0\,\text{mm}$) molded into the top side of the slide-in intermediate tray (`010_slide_tray.scad`).
   * Radiates horizontally polarized RF upwards through the $2.5\,\text{mm}$ RF-neutral PA12 L-Slide Lid (`020_slide_lid.scad`, $\varepsilon_r \approx 2.3\dots 2.7$, $\tan\delta \approx 0.015$), providing up to $15\,\text{km}$ LoRa mesh range.
   * Leaves the enclosure L-Slide Lid (`020_slide_lid.scad`) 100% passive and cable-free, allowing rapid field opening without risk of tearing fragile U.FL coax leads.
2. **Wi-Fi 6 / BLE 5.4 Antenna for ESP32-S31 (Taoglas FXP73):**
   * Securely encapsulated in a parallel nest on the slide-in intermediate tray (`010_slide_tray.scad`, $47.0 \times 7.5 \times 0.8\,\text{mm}$), feeding the ESP32-S31-WROOM-1U (`U2`) with 2.4 GHz RF for the web dashboard and OTA updates.
3. **LoRa 868 MHz Secondary Option (Rear SMA Bulkhead in Stationary Sill with 0.4 mm Knockout Membrane):**
   * Positioned on the stationary lower rear sill (`000_monocoque_tub.scad`, $Z = 0\dots 15.0\,\text{mm}$) at $X = 85.0\,\text{mm}$ ($\varnothing\,6.5\,\text{mm}$ through-bore with $\varnothing\,9.5 \times 1.2\,\text{mm}$ O-ring counterbore).
   * **Factory IP68/IP69K Sealed:** Molded with a solid $0.4\,\text{mm}$ PA12 knockout membrane, keeping the enclosure 100% airtight and waterproof by default.
   * **Tool-Free Punch-Out:** For carbon fiber cowls or rally raid whip antennas, the $0.4\,\text{mm}$ membrane can be cleanly punched out with a small driver to install an IP67 SMA bulkhead socket with O-ring. Because the port resides in the stationary sill, the antenna remains undisturbed when sliding the L-lid open.
4. **100% Solid Monocoque Floor (Removal of Legacy UWB Antenna Pocket):**
   * In v10.0, the bottom floor of `000_monocoque_tub.scad` is a continuous, homogeneous $2.5\,\text{mm}$ PA12 wall with all vehicle interconnects running over the shielded 4-wire automotive bus.
5. **Bluetooth 5.1 Audio (3× Feasycom `FSC-BT802`, CSR8670):**
   * Utilize onboard 2.4 GHz ceramic chip antennas with optimized copper keepouts on `PCBA 01`, radiating cleanly through the RF-transparent PA12 mid-tray and lid.

---

## 4. Enclosure System Type B: Universal Satellite Pod (Slide-in Lid & Integrated Dry Box)

In OpenMotorBridge v10.0, the legacy modular cartridge system (with dual enclosure tunnels, Poka-Yoke guide rails, stainless steel ejection springs, and electromechanical plunger actuators) is completely eliminated.

Instead, both satellite pods (Pod 1 in the left saddlebag, Pod 2 in the right saddlebag) adopt an **ultra-compact, direct monocoque enclosure featuring a tool-free slide-in lid, concealed FOB magnetic latch, protective intermediate dry-flap, and integrated in-bag USB charging port**:

1. **Type B (Universal Monocoque Pod Enclosure):** A 100% bilateral monocoque chassis ($150.0 \times 70.0 \times 38.0\,\text{mm}$ outer dimensions; $141.0 \times 61.0 \times 32.3\,\text{mm}$ interior cavity with $93.5 \times 61.0\,\text{mm}$ clear equipment floor behind the $46.0 \times 61.0\,\text{mm}$ electronics bay -- **over 40% more usable interior volume** than the former cartridge system), permanently mounted inside the saddlebag, onto the rear subframe, or to crash bars.
2. **L-Shaped Slide-in Lid (`013_pod_slide_lid.scad`) with Fixed Rear Sill & Downward PA12 Claws ("Plastikkrallen"):** A one-piece L-profile slot-in lid combining the horizontal cover plate ($146.5 \times 60.5\,\text{mm}$ lid body, $64.9\,\text{mm}$ across tongues, guided in the lateral C-grooves `Rail 2` at $Z = 32.0\dots 35.6\,\text{mm}$ with $0.5\,\text{mm}$ vertical clearance to groove roof) and the upper vertical rear wall (`Heckwand`). The monocoque tub features a **fixed lower rear sill ($Z = 0\dots 14.0\,\text{mm}$)** tall enough to permanently house the **optional SMA antenna bulkhead knockout port ($Z = 7.5\,\text{mm}$, $Y = 35.0\,\text{mm}$)**. Inside the lid's rear wall sits a spring-loaded, non-metallic **PA12 U-yoke latch (`016_fob_magnetic_lock_mechanism.scad`) with two downward-gripping PA12 plastic claws ("Plastikkrallen")** that reach down around the central SMA arch and hook positively into the low fixed rear wall ($Z = 9.8\dots 14.2\,\text{mm}$).
3. **Invisible FOB Magnetic Latch:** Locking is secured and released contact-free via the Smart Keyfob (`PCBA 07` with N52 neodymium core) held against the exterior rear-wall target -- lifting the PA12 U-yoke and its downward plastic claws by $3.2\,\text{mm}$ out of the lower rear wall, 100% tool-free, without external locks or pushbuttons, and fully tamper- and theft-proof.
4. **Two-Zone Architecture with Intermediate Dry-Flap:**
   * **Lower Electronics Zone:** Houses the `PCBA 03` interface board ($42.0 \times 48.0\,\text{mm}$) with native USB-PD power supply and 4-wire automotive backbone.
   * **Chassis-Mounted Bulkhead Ports (Port A & Port B):** Both external interfaces are horizontally centered ($Y = 35.0\,\text{mm}$) on the short bulkhead end-wall and stacked vertically:
     * **Port A (Bus Interface, top at $Z = 26.5\,\text{mm}$):** Flush 4-Pin IP67 magnetic break-away receptacle (HytePro style) connected via an ultra-flat internal 4-conductor silicone ribbon cable (`VCC_BUS`, `USB_D-`, `USB_D+`, `GND`) directly to header `J_BUS` on `PCBA 03`.
     * **Port B (USB-C Charging Socket, bottom at $Z = 11.5\,\text{mm}$):** Deeply recessed ($7.0\,\text{mm}$) form-fitting USB-C socket (30W USB-PD) connected via an ultra-flexible 4-conductor internal silicone ribbon cable to header `J_USB_OUT` on `PCBA 03`.
     * This guarantees 100% bilateral symmetry (left and right saddlebag pods are ergonomically identical) and transfers all mechanical plugging and lever stresses directly into the rigid PA12 chassis wall -- leaving the PCB completely isolated from mechanical strain.
   * **Intermediate Splash-Guard Cover (Dry-Flap):** A seated TPU/EPDM intermediate barrier (`014_pod_dry_flap.scad`, $48.0 \times 56.0\,\text{mm}$) resting on the perimeter step shelf ($Z = 14.5\,\text{mm}$) hermetically shields `PCBA 03` and cable headers from dirt and water while leaving the upper C-rails free for the actuator cross-struts.
   * **Upper Equipment Chamber / Dry Box:** Offers a generous $93.5 \times 61.0\,\text{mm}$ clear floor ($141.0 \times 61.0\,\text{mm}$ total cavity floor) directly accommodating Sena SPIDER X Slim, Cardo Packtalk Edge, OMM 2.4 GHz UCS, or Midland PMR446. When no intercom is installed, the entire compartment serves as a hermetic **Mini Dry Box** for vehicle registration, cash, and emergency keys.

---

### 4.1 3D CAD Model & Cutaway of Satellite Pod (Type B)

![OpenMotorBridge Satellite Pod 3D Cutaway CAD](../images/cad/pod_monocoque_assembly_cutaway_3d.png)

*Figure 8.6: Photorealistic 3D CAD cutaway view of the universal satellite pod (Type B). Clearly visible is the authentic slot-in guide mechanics: The housing sidewalls run up to the full height of $Z = 38.0\,\text{mm}$. On the inner face of both sidewalls is a deep horizontal C-groove ($Z = 32.0\dots 35.2\,\text{mm}$) in which the guide tongues of the slide-in lid glide. Above this groove is a solid $2.8\,\text{mm}$ thick PA12 upper retaining lip (housing ceiling overhang) that locks the lid positively against vertical lifting -- prying or lifting off from above is physically impossible (not a drop-on lid!). The lid can only slide horizontally through the rear entry slot. Inside the chamber: PCBA 03 beneath the protective EPDM dry-flap, end-wall Port A (upper) and Port B (lower), and the modular dual-strut actuator system (`012_universal_actuator_slide_bracket.scad`) positioned over the Cardo Packtalk Edge. Due to the under-slung carriage design and 100% flush DIN 7991 countersunk Torx screws, generous overhead clearance of over $8\,\text{mm}$ ($6.2\,\text{mm}$ to seal lip) remains to the lid undersurface -- ensuring zero friction or collision risk.*

![OpenMotorBridge Satellite Pod Exploded 3D View CAD](../images/cad/pod_monocoque_assembly_exploded_3d.png)

*Figure 8.7: 3D CAD exploded assembly of the universal satellite pod illustrating authentic horizontal slide-in kinematics: The slide-in lid retracts backwards along the X-axis out of the rear entry slot. Clearly visible are the continuous lateral guide tongues along the lid flanks, the deep C-groove guide rails in the housing sidewalls with upper retaining lip, the monocoque chassis with tube saddle, Port A magnetic connector and Port B USB-C socket, PCBA 03 carrier board on M2.5 elastomer dampers, EPDM dry-flap protective shield, the two independent cross-struts of the modular actuator bracket with flush-countersunk DIN 7991 Torx clamp screws, the Cardo Packtalk Edge in its OEM Air-Mount cradle, and rear EPDM sealing plugs for the C-guide rails.*

### 4.2 Kinematics of the L-Slide-In Lid (L-Profile, Non-Metallic PA12 U-Yoke with Downward Plastic Claws & 100% Internal FOB Latch)

The Satellite Pod opens and latches via a **one-piece L-profile slide lid** (`013_pod_slide_lid.scad`, horizontal cover + upper rear bulkhead `Heckwand` molded as a single monolithic part). It slides horizontally along internal C-groove channels (`Rail 2`, $Z = 32.0\dots 35.2\,\text{mm}$) and latches automatically via a **100% non-metallic PA12 U-yoke deadbolt (`016_fob_magnetic_lock_mechanism.scad`) with two downward-gripping plastic claws ("Plastikkrallen")** that reach down from the lid's rear wall into the fixed $14.0\,\text{mm}$ lower tub rear wall:

![OpenMotorBridge Magnetic FOB Lock CAD](../images/cad/pod_slide_lid_magnetic_lock_3d.png)

*Figure 8.8: 3D CAD cross-section of the 100% internal FOB latch mechanism at the rear bulkhead: For security, ergonomic, and RF reasons, the latch is constructed as a wide-spanning, inverted U-yoke from PA12 (`016_fob_magnetic_lock_mechanism.scad`). This eliminates all internal sheet metal that could attenuate 868 MHz LoRa, 2.4 GHz BLE, or Mesh wireless signals. The center cross-bridge houses a small N52 neodymium coin magnet (silver, $\varnothing\,6.0 \times 2.0\,\text{mm}$). Two vertical locking legs with downward-gripping PA12 plastic claws ("Plastikkrallen") at the outer corners ($Y = 8.5\,\text{mm}$ and $Y = 55.5\,\text{mm}$) reach down from the lid's rear wall and hook into blind undercut pockets ($Z = 9.8\dots 14.2\,\text{mm}$) of the fixed $14.0\,\text{mm}$ lower tub rear wall via 45° lead-in chamfers. The open central portal arch completely clears the fixed optional SMA antenna knockout port ($Z = 7.5\,\text{mm}$, $Y = 35.0\,\text{mm}$). When the Smart Keyfob (PCBA 07) approaches the exterior RFID target on the rear wall, magnetic attraction lifts the U-yoke and its downward plastic claws by $3.2\,\text{mm}$ -- both claws disengage upward from the lower rear wall and the L-lid slides freely backwards.*

```
                 L-SLIDE-IN LID: REAR U-YOKE WITH CENTRAL SMA ARCH
=================================================================================

                     EXTERIOR ENVIRONMENT (SMOOTH BULKHEAD WITH RFID TARGET)
  ------------------------------------+------------------------------------------
   [SMART KEYFOB PCBA 07]             |  SMOOTH REAR WALL WITH DRIP APRON
    (N52 Neodymium Core)              |  (3.5 mm overlap over lower tub sill)
             v                        |
       +-----------+                  |    +-----------------------------+
       | N52 MAGNET|                  |    | UPPER WALL OVERHANG (ROOF)  | (Z=35.2..38mm)
       |   (Key)   |                  |    | Locks lid against UPWARD pull!
       +-----+-----+                  |    +--------------+--------------+
  ===========|========================+===================|======================
   L-LID     | (Magnetic flux lifts   |  L-SLIDE LID      | [C-GROOVE CHANNEL]
   BULKHEAD  v  U-yoke upward)        |  (100% flush      v  (Z=32.0..35.2mm)
        +----+----+                   |   underside!)
        |N52 COIN | (Ø 6 x 2 mm)      |
   +====+=========+====+              |   [SPRING 1 / SPRING 2 at corners]
   | PA12 U-CROSS-BRIDGE|              |   (depress U-yoke into sill sockets)
   | (RF-Transparent!) |              |
   +--+-------------+--+              |
      |             |                 |
   [LEG 1]       [LEG 2]              |
   (Left Corner) (Right Corner)       |   OPEN CENTRAL PORTAL ARCH:
      |             |                 |   Completely clears fixed SMA bulkhead!
  ----+-------------+-----------------+------------------------------------------
   FIXED LOWER TUB SILL (Z = 0..14 mm)|
      v             v                 |
  [SOCKET 1]    [SOCKET 2]            |   ( O ) FIXED SMA BULKHEAD PORT
  <-- 100% INTERNAL & TAMPER-PROOF!   |   (Antenna stays securely on motorcycle!)
```

1. **100% Flush Underside (Zero Interior Collisions):**
   * Relocating the latch into the upper rear wall eliminates all downward-protruding bosses from the lid underside.
   * The lid glides smoothly over communicators, wiring harnesses, and actuator brackets with ample clearance.

2. **100% RF-Transparent PA12 U-Yoke (Zero Antenna Shielding):**
   * Eliminating stamped sheet-metal parts ensures no wireless signal attenuation for LoRa, Bluetooth, or Mesh radios.
   * A tiny N52 neodymium coin ($\varnothing\,6.0 \times 2.0\,\text{mm}$) provides minimal moving mass with maximum magnetic coupling.

3. **Slam-to-Shut Dual-Corner Latching:**
   * Outer corner legs ($Y = 8.5\,\text{mm}$ and $Y = 55.5\,\text{mm}$) snap automatically into the lower tub sill upon full insertion.
   * Dual-corner engagement prevents twisting, prying, and road vibration chatter.

4. **Labyrinth Shingle Seal (IP67 Drip Apron) & Fixed SMA Bulkhead:**
   * The upper rear bulkhead features a $3.5\,\text{mm}$ downward drip apron overlapping the lower sill. Rain and road spray cannot crawl upward against gravity.
   * The optional SMA antenna port resides permanently in the lower tub sill ($Z = 7.5\,\text{mm}$), keeping external antennas and coax pigtails completely undisturbed when opening the pod.

---

### 4.3 Internal Architecture: Two-Zone Layout, Dry-Flap & In-Bag USB

The interior of the satellite pod is partitioned into two vertically isolated levels:

![OpenMotorBridge Satellite Pod X-Ray View CAD](../images/cad/pod_monocoque_xray_assembly_3d.png)

*Figure 8.9: Transparent 3D X-Ray and kinematics view of the monocoque satellite pod with the slide-in lid partially retracted to the right (rearward) for demonstration: Clearly evident is the open right-hand insertion portal (bulkhead opening at the rear) through which the lid enters horizontally along the lateral C-groove guide rails. Revealed in the forward section: the low-profile 4-layer carrier board PCBA 03 beneath the EPDM dry-flap, internal cable routes to Port A (upper) and Port B (lower), and inside the upper equipment chamber the Cardo Packtalk Edge with the modular dual-strut actuator bracket system with flush-countersunk Torx screws.*

```
            POD INTERIOR: TWO-ZONE ARCHITECTURE & DRY-FLAP
+-----------------------------------------------------------------------------+
| SLIDE-IN LID (Guided tongue-and-groove, silicone IP67 seal, FOB latch)     |
+-----------------------------------------------------------------------------+
| UPPER ZONE: DEVICE COMPARTMENT / DRY BOX                                    |
| * OEM Intercom (Sena SPIDER X Slim, Cardo Packtalk Edge, OMM UCS, Midland)  |
| * OR: 100% watertight Mini Dry Box for papers, cash, keys                  |
+ - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - +
| INTERMEDIATE DRY-FLAP (Hinged EPDM/silicone protective shield)              |
+ - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - +
| LOWER ZONE: ELECTRONICS & POWER SUPPLY                                      |
| * PCBA 03 Interface Board (42x48 mm, MCU, ES8388, SW3516 30W PD, 4-Wire)    |
| * Port A Bus Socket at Bulkhead Top (M8/gland, internal silicone cable)      |
| * Port B USB-PD Socket at Bulkhead Bottom (30W PD, internal silicone cable)   |
+-----------------------------------------------------------------------------+
```

1. **Lower Electronics Zone (`PCBA 03`):**
   * The [PCBA 03](07_pcba_hardware_architecture.md#5-pcba-03-satellite-pod-interface-board-openmotorbridge_pod_interface) ($42.0 \times 48.0\,\text{mm}$) board mounts on 4x M2.5 elastomer dampers directly to the floor ($36.0 \times 42.0\,\text{mm}$ hole pitch).
   * **Front-Constrained Length in X ($42.0\,\text{mm}$):** Strictly limited to the space freed forward by eliminating the legacy cassette faceplate. The entire rear chamber ($88\,\text{mm}$ clear length) remains fully reserved for OEM cradles (Cardo Air-Mount, Sena SPIDER cradle, OMM) and the universal dual-carriage actuator slide bracket (`012_universal_actuator_slide_bracket.scad`).
   * **Width in Y ($48.0\,\text{mm}$):** Optimally uses the clear pod tub width ($63\,\text{mm}$), more than doubling PCB area and enabling spacious 4-layer routing with solid thermal GND planes for the 30W step-down converter.
   * **Short Bulkhead End-Wall (Vehicle Interfaces):**
     * Both ports are horizontally centered on the short bulkhead wall ($Y = 35.0\,\text{mm}$) and stacked vertically:
     * **Port A (top, $Z = 26.5\,\text{mm}$):** Chassis-mounted Bus socket (4-wire automotive backbone `VCC_BUS`, `GND`, `USB_D+`, `USB_D-`), connected via a short internal 4-conductor silicone ribbon cable to header `J_BUS` (4-Pin JST-GH).
     * **Port B (bottom, $Z = 11.5\,\text{mm}$):** Chassis-mounted USB-C charging port (30W USB-PD), connected via an ultra-flexible 4-conductor internal silicone ribbon cable to PCB header `J_USB_OUT` (4-Pin JST-GH). Guarantees 100% bilateral symmetry for left and right saddlebag pods and insulates the PCB from all mechanical insertion and lever forces.
   * **Rearward Interfaces (Facing Equipment Chamber):**
     * **`J_AUDIO_PWR` (8-Pin JST-SH, top-right):** Intercom OEM harness interface (`AUDIO_IN_L/R`, `AUDIO_IO_P`, `OMM_DETECT`, `PTT_BTN`, `VCC_5V_PROT`, `GND`).
     * **`J_ACT` (8-Pin JST-SH, bottom-right):** Actuator drive for 5V cold-start solenoids on the slide bracket (4 channels `ACT_1`..`ACT_4` with flyback diodes `D1`..`D4`, dual `VCC_5V_PROT`, and dual `GND`).
     * Spatial clearance prevents solenoid inductive switching spikes from coupling into audio lines; both cable runs exit parallel to the rear.

![PCBA 03 Satellite Pod Interface Board 3D Rendering](../images/pcba/pcba03_pod_cartridge_3d.png)

*Figure 8.10: Photorealistic 3D CAD rendering of the PCBA 03 interface board ($42.0 \times 48.0\,\text{mm}$) with 100% SMT single-sided assembly on top layer F.Cu: 30W USB-PD sync buck stage with SW3516 and 7x7 mm power inductor, ESP32-C6-MINI-1U host MCU, ES8388 24-bit stereo audio codec, 4-channel actuator MOSFET array (Q1..Q4), and end-wall JST-GH headers `J_BUS` and `J_USB_OUT`.*

![PCBA 03 Satellite Pod Interface Board Orthographic Top View](../images/pcba/pcba03_pod_cartridge_top.png)

*Figure 8.11: Orthographic top view (F.Cu) of PCBA 03 showing 1.0 mm corner chamfers, 4x M2.5 mounting holes ($36.0 \times 42.0\,\text{mm}$ pitch), and clean topological zoning between power stage, host processor, and audio codec circuitry.*

2. **Intermediate Dry-Flap Splash Guard:**
   * Above `PCBA 03`, a hinged or slide-in Shore 50A silicone/EPDM flap hermetically seals the lower bay.
   * Opening the slide-in lid in torrential rain or with wet gloves will not expose the sensitive PCBA to dripping water.

3. **Upper Compartment & Watertight Dry Box:**
   * **With Intercom:** Serves as a tailored cradle for the communication module, cushioned on vibration-damping EPDM foam and plugged directly into `PCBA 03` via a short OEM cable whip.
   * **Without Intercom (Dry Box Mode):** When empty, the $120 \times 55 \times 18\,\text{mm}$ compartment functions as a secure, dry safe for registration documents, emergency cash, or toll transponders.

---

### 4.4 Direct Intercom Integration & Volume Gain (Zero Cartridges)

Eliminating the internal cartridge guide rails, double sled walls, and mechanical ejection springs expands the internal cavity dramatically to **$141.0 \times 61.0 \times 32.3\,\text{mm}$ (with $93.5 \times 61.0\,\text{mm}$ clear equipment floor behind the $46.0 \times 61.0\,\text{mm}$ electronics bay)** -- yielding a **net usable interior volume increase of over 40%** compared to the previous cartridge concept!

In the following 4-variant inspection view (featuring an ergonomically cut-open front wall), the expansive interior floor and the low-profile `PCBA 03` with its 4-conductor flat silicone ribbon cable routing to the bulkhead 4-pin magnetic breakaway socket (Port A) are clearly visible:

![Monocoque Satellite Pod 4-Variant Inlay Gallery](../images/cad/pod_device_variants_quad.png)

*Figure 8.12: Universal modular equipment inlays for the monocoque satellite pod compared across all 4 configurations with revealed interior (from left to right): 1. Sena SPIDER X Slim in contoured EPDM bed, 2. Cardo Packtalk Edge docked on genuine OEM Air-Mount cradle, 3. OMM 2.4 GHz UCS Transceiver with 5V RF booster, 4. Hermetic Mini Dry Box with emergency key & backup fuse compartments. All variants share the exact same monocoque tub, same PCBA 03 carrier board, same protective dry-flap, and flush 4-pin IP67 magnetic break-away interface -- 100% cartridge-free with maximum room gain.*

1. **Sena SPIDER X Slim (Reference Setup):**
   * The ultra-flat OEM communicator rests in a contoured EPDM pocket in the upper chamber.
   * The factory 3-wire Sena micro-cable whip (DC power, audio-out, mic-in) plugs directly into `PCBA 03`.
   * **Cold-Boot via Mechatronic Impulse & Digital Runtime Control:** Just like the Cardo Packtalk Edge, the powered-off Sena SPIDER X Slim is booted upon ignition ON (`KL15`) via a 2.0 s pulse of the universal actuator slide bracket (`012_universal_actuator_slide_bracket.scad`). Once booted, all runtime controls (Mesh toggle, channel cycling, volume, PTT) operate **100% digitally and wear-free** via the `PCBA 03` onboard `FSC-BT802` (`U8`) Bluetooth 5.1 / `ESP32-S31` BLE GATT bridge or via the handlebar under-perch thumb switches!

2. **Cardo Packtalk Edge / Pro:**
   * The original **Cardo Air-Mount magnetic cradle** screws directly to the housing bed with 2x M3 screws.
   * The Cardo clicks onto its OEM magnetic mount; the OEM audio whip exits at the rear underside of the cradle, routes protected under the cradle, and plugs beneath the EPDM dry-flap directly into `PCBA 03` (header `J_AUDIO_PWR`).
   * **The Hardware Reality of Commercial OEM Headsets (Power-On / Power-Off):**
     * While native OMB transceivers (OMM 2.4 GHz UCS) feature native **USB-Power-On** (booting automatically whenever 5V VBUS is energized), commercial intercoms (Cardo Packtalk Edge/Neo, Sena SPIDER X/50S) **have neither USB-Power-On nor Bluetooth-Wakeup in their powered-off state**:
        * When a headset is turned OFF, its internal processor is dormant -- waking it up over BLE is physically impossible.
        * To power on upon vehicle ignition ON (KL15), the Cardo strictly requires pressing **Media Key + Intercom Key simultaneously for 2.0 s**!
        * To power off when parking (preventing parasitic battery drain), the same key combination must be pressed again.
   * **The Mechatronic Solution: Modular Dual-Strut Actuator System ("Slot-In Cross-Struts with 3D Z-Carriages" / `012_universal_actuator_slide_bracket.scad`):**
     * **Why No Rigid Portal Bridge or Screwed Floor Bosses Are Needed:** To achieve maximum versatility in minimal space, the v10.0 design employs **two completely independent, low-profile cross-struts**:
       1. **Zero Obstructions on Tub Floor:** The monocoque tub floor remains 100% smooth, continuous, and waterproof. Any helmet communicator (Cardo Packtalk Edge on Air-Mount, Sena in clamp shoe, or handheld radio) enjoys unobstructed floor clearance.
       2. **Integrated C-Guide Rails in Tub Sidewalls:** Both interior longitudinal sidewalls feature integrated C-profile guide channels with an undercut upper retaining lip at $Z = 22.0\,\text{mm}$.
       3. **100% Reaction Force Absorption:** When an actuator pushes down with $3\dots 5\,\text{N}$ onto the communicator button, the strut end tabs lock solidly upward into the undercut C-profile -- ensuring extreme torsional stiffness and zero upward deflection.
       4. **Tool-Free Slide-In & Waterproofing (EPDM Plugs):** Struts slide effortlessly from the rear bulkhead into the sidewall C-rails like precision drawer runners. Once positioned, two molded EPDM rubber plugs are pressed into the rear openings, sealing them 100% dust- and waterproof (IP68) while acting as mechanical travel stops.

![Modular Dual-Strut Actuator System over Cardo Packtalk Edge](../images/cad/universal_actuator_slide_bracket_cad.png)

*Figure 8.13: Modular Dual-Strut Actuator System (`012_universal_actuator_slide_bracket.scad`) inside the Intercom Pod: 1. Two Independent Cross-Struts: Slide along the integrated sidewall C-channels (X-axis). 2. Lateral Alignment (Y-axis): Central slotted rails ($Y = 16\dots 54\,\text{mm}$) allow continuous positioning of the actuator carriages directly above the communicator keys. 3. Height Adjustment (Z-axis): The actuator cage provides a vertical adjustment slot ($8\,\text{mm}$ travel) to dial in the ideal plunger clearance for any button profile (Cardo, Sena, Midland, PMR). 4. 100% IKEA Principle: All clamp points use standard DIN 934 M2.5 stainless hex nuts housed in captive printed hex pockets -- no soldering iron, no heat-set inserts, infinitely serviceable. 5. EPDM Rubber Plugs: Seal the rear rail entries and lock the struts in place.*

   * **True 3-Axis Adjustability (X, Y, Z) & 100% IKEA-Principle Fastening:**
     * **Which Thread Do the Clamp Screws Grip Into?**
       True to the OpenMotorBridge IKEA principle, there are **no threads cut into plastic and no brass inserts to melt in**:
       - Each cross-strut and actuator carriage integrates form-fit **DIN 934 hex nut pockets** for standard A4/V4A stainless steel M2.5 nuts.
       - Screws grip **exclusively into genuine machine metal threads** (M2.5 stainless screw into DIN 934 stainless nut).
       - Fasteners can be loosened, fine-tuned, and re-torqued ($0.4\,\text{Nm}$) countless times -- **zero wear, zero stripped plastic threads, 100% vibration-proof under 10G off-road conditions**.
     * **How the System is Adjusted in 2 Minutes for Any Communicator:**
       1. **X-Axis (Longitudinal):** Slide the two cross-struts into the sidewall C-rails from the rear and position them over the target keys (e.g., Media Key at $X \approx 76\,\text{mm}$, Intercom Key at $X \approx 117\,\text{mm}$). Snug the end clamp screws.
       2. **Y-Axis (Lateral):** Slightly loosen the Z-carriage clamp screw and slide the carriage sideways along the strut slot directly over the keycap.
       3. **Z-Axis (Vertical):** Lower the actuator within the vertical guide slot until the soft Shore A50 TPU plunger foot hovers approx. $0.5\,\text{mm}$ above the button.
       4. **Lock & Seal:** Tighten the M2.5 clamp screw (locking both Y- and Z-axes simultaneously!). Press the two EPDM rubber plugs into the rear rail slots -- done!
       5. **Zero Shifting:** Even under brutal 10G off-road jolts or washboard gravel, the assembly cannot budge. Solenoid reaction forces are channeled straight into the rigid sidewall structure, delivering 100% stroke energy directly onto the keycaps.

3. **OpenMotorMesh (OMM 2.4 GHz UCS Transceiver Bed):**
   * The full-scale UCS transceiver module ($78 \times 44 \times 14\,\text{mm}$) and the 5V RF power booster ($32 \times 24 \times 9\,\text{mm}$) rest securely inside a tailored high-density EPDM equipment bed ($90 \times 52\,\text{mm}$).
   * The OMM system natively supports **USB-Power-On**: As soon as the Central Box energizes the 5V/12V bus at KL15, the transceiver boots automatically without requiring any physical button presses.
   * Audio is processed via the onboard ES8388 codec; telemetry, control data and DFU updates route over a short 90° USB-C ribbon cable directly to `PCBA 03` (USB CDC/DFU). An internal coaxial pigtail connects the gold SMA output directly to the rear bulkhead antenna fitting.

4. **PMR446 Radios & Midland Communicators:**
   * Compact PMR446 radios or Midland devices (BTR1 / BT Mini) connect via pre-terminated spiral adapter whips to `PCBA 03`.
   * Hardware PTT is keyed via the onboard open-drain MOSFET on `PCBA 03`, triggered by the left handlebar thumb switch.

---

### 4.5 The 4-Wire Automotive Backbone (Power & USB 2.0)

Interconnection from the Central Box to both saddlebag pods utilizes a heavy-duty shielded **4-wire automotive cable harness** ($4 \times 0.34\,\text{mm}^2$, FLRY-B):

| Wire | Color | Signal | Function & Protection |
| :---: | :--- | :---: | :--- |
| **1** | **Red (RD)** | **`VCC_BUS`** | Switched DC power (12V vehicle, up to 60W USB-PD from Central Box) |
| **2** | **White (WH)** | **`USB_D-`** | USB 2.0 High-Speed data bus (inverted), TVS diode protected |
| **3** | **Green (GN)** | **`USB_D+`** | USB 2.0 High-Speed data bus (non-inverted), TVS diode protected |
| **4** | **Black (BK)** | **`GND`** | Common power and signal ground |

* **Saddlebag Magnetic Breakaway Dock (4-Pin IP67):**
  * Located at the saddlebag rim parting line is a flush-mount **4-pin magnetic breakaway connector (IP67)**.
  * Removing the saddlebag separates the connection 100% non-destructively without tools.
  * An onboard eFuse on the Central Box (`PCBA 01`) trips in $< 1\,\mu\text{s}$ upon any short circuit (e.g., road spray/metal contact while disconnected) and auto-resets when normal conditions return.
* **Advantages over UWB Wireless:**
  * **100% Signal Reliability:** Zero RF attenuation from wet rain suits, soaked luggage, or aluminum pannier walls.
  * **True In-Bag Charging Power:** Up to 30W/60W high-speed charging directly inside luggage.
  * **Zero-Disassembly Firmware Updates:** Communicators and pod MCUs can be updated directly via WebUSB from a smartphone or laptop.

---

## 5. Type C: Universal Front Node (v10.0 Monocoque Slot-In Cockpit & Sensor Hub)

In Version 10.0, the Front Node enclosure transitions to the **screwless v10 Monocoque Slot-In / Slide-In architecture**, mirroring the proven mechanical platform of the Central Box (`01_main_box`) and Satellite Pods (`02_pod_base`). It is engineered specifically for sheltered installation on handlebars, risers, triple trees, crash bars, or front subframes (**ZERO Fairing Removal!** No disassembly or opening of complex touring fairings like Harley Sharknose / Batwing is required):

- **Outer Dimensions:** Slim **$98.0 \times 68.0 \times 22.0\,\text{mm}$** (L x W x H, tailored for the $82 \times 50\,\text{mm}$ 4-layer PCBA 05).
- **Material:** HP Multi Jet Fusion (MJF) PA12, black glass-bead blasted and chemically vapor smoothed.
- **Protection Class:** IP67 (submersion and high-pressure water jet proof) with integrated Gore-Tex pressure equalization vent (ePTFE vent) against condensation.
- **v10 Slide-In Kinematics (L-Slide Lid):** Longitudinal C-profile guide rails in North and South sidewalls with solid PA12 retaining roof lips captivate the lid with 100% form-fit against vibration. At the East wall, a $15^\circ$ wedge nose (Front Wedge-Lock) pulls the lid down/forward into the front gasket; at the West insertion portal, dual tool-free deadbolt snaps (Slam-to-Shut) lock into the massive lower sill.
- **Universal Dual-Band Antenna System (ESP32-S31 2.4 GHz + ESP32-C5 5 GHz Wi-Fi 6):** Specially engineered internal hybrid antenna cradles inside the lid cavity accommodate either **self-adhesive Flex PCB dipoles** (e.g. Taoglas FXP73 / Molex) or **internal omnidirectional stub antennas** ($\varnothing 6.5 \times 32\,\text{mm}$ via integrated snap-in C-clips). Dedicated coaxial strain-relief routing channels lead directly to the onboard U.FL jack of `ESP32-S31-WROOM-1U` (`U1`, 2.4 GHz SoftAP) and to top-side U.FL port `ANT1` (`U9` `ESP32-C5-WROOM-1U-N8R8T2`, 5 GHz Wi-Fi 6).
- **Laminar GNSS & Climate Sensor Puck:** The modular sensor cluster (u-blox SAM-M10Q Multi-GNSS patch module with $15 \times 15\,\text{mm}$ ground plane, TI TMP117 laboratory-grade $\pm 0.1\,^\circ\text{C}$ temperature sensor, and TI OPT3001 ambient light sensor) docks tool-free via positive snap-latches directly onto the slide lid.

![Universal Front Node Closed CAD](../images/cad/front_node_closed_cad.png)

*Figure 8.18: Closed Front Node v10 Monocoque Slot-In IP67 enclosure with docked Sensor Puck.*

![Universal Front Node Exploded 3D](../images/cad/front_node_exploded_3d.png)

*Figure 8.19: 3D exploded view of the Front Node: Monocoque lower tub, PCBA 05 (82 x 50 mm), 2.4/5 GHz dual antenna tier, L-Slide Lid, and Sensor Puck (North flank Y=68 mm: Vehicle & Accessories; South flank Y=0 mm: Cockpit & Sensors).*

![Universal Front Node Cutaway 3D](../images/cad/front_node_cutaway_3d.png)

*Figure 8.20: Transparent 3D cutaway view of the Front Node showing Knowles MEMS acoustic duct, C-profile guide rails, and internal Wi-Fi antenna chamber.*

### 5.1 The 4-in-1 Universal Mounting System of the Front Node

![Universal Front Node Bottom CAD 4-in-1](../images/cad/front_node_bottom_cad.png)

*Figure 8.21: Enclosure bottom view of the Front Node showing AMPS hole pattern, $120^\circ$ V-groove tube saddle, EPDM strap anchor tabs, silentblock mounting holes, and 3M Dual-Lock hook-and-loop channels.*

```
+----------------------------------------------------------------------------------------+
|                   THE 4-IN-1 UNIVERSAL MOUNTING SYSTEM (BOTTOM VIEW)                   |
+----------------------------------------------------------------------------------------+
| 1. AMPS HOLE PATTERN (30 x 38 mm):                                                     |
|    * 4x form-fitting DIN 934 M4 captive hex nut pockets in AMPS layout (100% iron-free)|
|    * Compatible with all RAM-Mount ball adapters, Garmin brackets & cockpit crossbars  |
+----------------------------------------------------------------------------------------+
| 2. TUBE SADDLE PRISM (120° V-Groove):                                                  |
|    * Integrated channel fitting tube diameters from Ø 22 mm to Ø 32 mm                 |
|    * 4x anchor tabs for 2x weatherproof EPDM elastic straps (BMW GS / crash bars)      |
|    * 100% toolless rapid mounting without scratching frame paint                       |
+----------------------------------------------------------------------------------------+
| 3. SILENTBLOCK VIBRATION ISOLATION:                                                    |
|    * Corner holes for M4 silentblocks (Shore 50A EPDM)                                 |
|    * Isolates high-frequency engine vibrations inside the fairing beak of 1-cyl / V2   |
+----------------------------------------------------------------------------------------+
| 4. 3M DUAL-LOCK VELCRO CHANNELS:                                                       |
|    * 2x recessed 20 mm channels for self-adhesive 3M Dual-Lock mushroom tape           |
|    * Perfect for flat plastic inner fairing surfaces in Batwing or Sharknose cowls     |
+----------------------------------------------------------------------------------------+
```

### 5.2 Front Node Enclosure & Interface Layout (The Thornless IP68 Multi-Port Architecture)

In Version 10.0, the interface architecture of PCBA 05 ($82 \times 50\,\text{mm}$, [`openmotorbridge_front_node.kicad_pcb`](../../hardware/kicad_front_node/openmotorbridge_front_node.kicad_pcb)) relies on a hermetically sealed **IP68 monocoque lower tub with subtle, flush TPU sealing inserts and form-fitting blanking plugs**, eliminating protruding rubber conical horns ("no hedgehog look") entirely:

> [!NOTE]
> **Advantages of the v10 Monocoque Slot-In Architecture over 4-Corner Screws:**
> 1. **100% Continuous Hold-Down Force:** Rather than point clamping at corners—which led to center-wall bowing and gasket fatigue on long $98\,\text{mm}$ spans—continuous C-profile guide rails with $1.6\,\text{mm}$ PA12 retaining lips secure the lid along its entire length rattle-free.
> 2. **Front Wedge-Lock & Slam-to-Shut Deadbolt:** The insertion kinematics utilize a $15^\circ$ wedge nose at the closed East end that automatically compresses the front perimeter seal. Dual resilient snap deadbolts in the West portal lock the lid securely against vibration.
> 3. **Universal Antenna Accommodation:** Dual-band antennas (1× 2.4 GHz on `U1` onboard U.FL + 1× 5 GHz for `U9` ESP32-C5 via `ANT1` U.FL) are sheltered inside the lid cavity—compatible with both adhesive flex dipoles and $\varnothing 6.5\,\text{mm}$ internal stub antennas.
> 4. **Serviceability & Maintenance:** Zero screws required to open the box; external firmware flashing and diagnostics via the sealed USB-C port `J7`.
> 5. **Flush Sealing & No Pierce Membranes:** All cable entries sit flush with the enclosure walls ($0\,\text{mm}$ protrusion, subtle $0.8\,\text{mm}$ retaining rim inside). Unused ports are waterproof-sealed with form-fitting TPU plugs. When removing accessories (e.g. action cam), the port is capped with its blanking plug—no dangling wires, no open holes.

```
                         FRONT NODE v10 MONOCOQUE LAYOUT (TOP VIEW)
+-----------------------------------------------------------------------------------------------------------------------------+
+------------------------------------+-------------------------------------------------+--------------------------------------+
| LEFT FLANK / WEST (X = 0 mm)       |              INTERNAL CHAMBER (82 x 50 mm PCB)  | RIGHT FLANK / EAST (X = 98 mm)       |
|                                    |                                                 |                                      |
| * Monocoque insertion portal with  | * ESP32-S31 Core MCU (480M USB HS, 2.4G off) | * J7: IP67 Waterproof USB-C Service  |
|   solid 6.0 mm lower sill          | * ESP32-C5-WROOM-1U 5 GHz Wi-Fi 6 (ANT1 U.FL)   |   Port with tethered TPU sealing cap |
| * 2x Deadbolt snap catch sockets   | * USB2514Bi Automotive 4-Port USB 2.0 Hub       |   (100% Hermetically Sealed)         |
| * Heckwand drip apron overlap      | * SW3526 30W USB-PD Controller & Choke          | * Front Wedge-Lock pocket for lid    |
| * SW1 (Boot) & SW2 (Reset) Switches| * MK1: Knowles SPH0645 I2S MEMS Microphone      | * LED1: WS2812B RGB Status Display   |
| * Shields internal power stage:    | * TPS1H100 Smart High-Side Switch (Aux Light)   |   (Polycarbonate Light-Pipe Dome)    |
|   - D4: SMBJ36CA 36V TVS Diode     | * U4: TPS2051B USB Power Gate (Dongle restart)  | * M4/M5 Silentblock Flange Ear       |
|   - U3 / L1: TPS54302 5V/3A Buck   | * U7: TLV75533P 3.3V Ultra-Low-Noise LDO        |   (Center Y = 34.0 mm, Z = 0..5 mm)  |
| * M4/M5 Silentblock Flange Ear     | * 4x M2.5 Standoffs (75.0 x 43.0 mm pitch)      |                                      |
+------------------------------------+-------------------------------------------------+--------------------------------------+
| COCKPIT WALL (SOUTH FLANK Y = 0 mm in top view / facing rider):                                                             |
|  * Port 1 [ CKPT 1 ] (X = 33.50 mm): Oval port (11.0 x 5.5 mm) for J3 Pod R (4P) + J11 Disp R (4P) (Right Cockpit)         |
|  * Port 2 [ SENSOR ] (X = 53.25 mm): Oval port (11.0 x 5.5 mm) for J6 Sensor Puck (8P) (Sensor Puck top docked)            |
|  * Port 3 [ CKPT 2 ] (X = 73.00 mm): Oval port (11.0 x 5.5 mm) for J9 Disp L (4P) + J2 Pod L (4P) (Left Cockpit)          |
+-----------------------------------------------------------------------------------------------------------------------------+
| VEHICLE & ACCESSORY WALL (NORTH FLANK Y = 68 mm / facing forward/downward):                                                 |
|  * Port 1 [ MAIN ]   (X = 34.30 mm): Oval port (11.0 x 5.5 mm) for J1 Backbone (4P) + J4 Ext Hub (8P)                        |
|  * Port 2 [ DONGLE ] (X = 54.00 mm): Oval port (11.0 x 5.5 mm) for J5 Dongle (4P, CarPlay/AA) - Flush blanking plug        |
|  * Port 3 [ AUX 12V ] (X = 63.35 mm): Mini port (6.5 x 4.5 mm) for J7 Aux Light (2P, 12V switched Auxiliary Spotlights)     |
|  * Port 4 [ NAV 12V ] (X = 71.48 mm): Mini port (6.5 x 4.5 mm) for J10 Navi Power (2P, 12V Garmin / Chigee AIO-5)          |
|  * Port 5 [ CAM 5V ] (X = 79.60 mm): Mini port (6.5 x 4.5 mm) for J8 Action Cam (2P, 5V GoPro / Insta360)                   |
+-----------------------------------------------------------------------------------------------------------------------------+
```

1. **Cockpit Wall (Facing Rider / Handlebars, South Flank Y = 0 mm, 3x Identical Oval Ports $11.0 \times 5.5\,\text{mm}$):**
   - **`CKPT 1` ($X = 33.50\,\text{mm}$):** Carries wiring for Right Mirror Pod (`J3`) and optional Right Corner Display (`J11`). Uses either a dual-cable or single-cable TPU grommet.
   - **`SENSOR` ($X = 53.25\,\text{mm}$):** Routes the 8-pin JST-GH ribbon cable for `J6` upward directly into the top-docked Sensor Puck.
   - **`CKPT 2` ($X = 73.00\,\text{mm}$):** Carries wiring for Left Mirror Pod (`J2`) and optional Left Corner Display (`J9`).
   - **Software-Defined Inversion:** Ports `CKPT 1` and `CKPT 2` can be swapped symmetrically in firmware via a single click in the WebUI.
2. **Vehicle & Accessory Wall (Facing Forward / Downward, North Flank Y = 68 mm):**
   - **`MAIN` ($X = 34.30\,\text{mm}$, Oval Port $11.0 \times 5.5\,\text{mm}$):** Accommodates the 4-wire shielded backbone cable (`J1`) from Central Box and the 8-pin harness to Glovebox Hub (`J4`).
   - **`DONGLE` ($X = 54.00\,\text{mm}$, Oval Port $11.0 \times 5.5\,\text{mm}$):** Downstream USB port 2 with remote cold-boot power gate (`TPS2051B`, `J5`). On faired touring baggers (dongle in glovebox), sealed with flush TPU blanking plug. On naked bikes with retrofit CarPlay screens, used as 1-cable exit.
   - **`AUX 12V` ($X = 63.35\,\text{mm}$, Mini Port $6.5 \times 4.5\,\text{mm}$):** Switched 12V auxiliary lighting or heated grips (`J7`).
   - **`NAV 12V` ($X = 71.48\,\text{mm}$, Mini Port $6.5 \times 4.5\,\text{mm}$):** Dedicated 12V supply for Garmin Zūmo XT2 / Tread / Chigee AIO-5 (`J10`).
   - **`CAM 5V` ($X = 79.60\,\text{mm}$, Mini Port $6.5 \times 4.5\,\text{mm}$):** Filtered 5V supply for action cameras (`J8`).
3. **Poka-Yoke Embossing & Sealing Plugs:**
   - Directly above each port, the HP MJF PA12 housing is laser/CAD-embossed $0.6\,\text{mm}$ deep (`CAM 5V`, `NAV 12V`, `AUX 12V`, `DONGLE`, `MAIN` on North wall; `CKPT 1`, `SENSOR`, `CKPT 2` on South wall).
   - Each TPU plug features matching embossed labels on its outer face.
4. **Right Short Flank / East Flank ($X = 98.0\,\text{mm}$):**
   - IP67 waterproof USB-C service receptacle (`J7`) with tethered TPU sealing plug (`front_node_usbc_cap_tpu.stl`) for firmware updates and WebSerial configuration without tools.
5. **Left Short Flank / West Flank ($X = 0\,\text{mm}$):**
   - Horizontal slide insertion portal with integrated $6.0\,\text{mm}$ lower sill and Heckwand labyrinth drip apron.
6. **Bottom Face ($Z = 0\,\text{mm}$):**
   - Acoustic canal ($\varnothing 2.5\,\text{mm}$) with waterproof Gore ePTFE membrane ($\varnothing 6.0 \times 0.8\,\text{mm}$) for Knowles SPH0645 $I^2S$ microphone (`MK1`) for dynamic Speed-Volume-Control.

![Universal Front Node Vehicle Ports CAD](../images/cad/front_node_north_ports.png)

*Figure 8.22: Vehicle & accessory port wall of the Front Node (North flank Y = 68 mm / facing vehicle) with flush ports for Port 1 [ MAIN ] (4P backbone & 8P glovebox hub), Port 2 [ DONGLE ] (CarPlay/AA), and the three mini ports [ AUX 12V ], [ NAV 12V ], and [ CAM 5V ]. Clearly embossed and sealed with flush TPU plugs.*

![Universal Front Node Cockpit Ports CAD](../images/cad/front_node_south_ports.png)

*Figure 8.23: Cockpit port wall of the Front Node (South flank Y = 0 mm / facing rider) showing flush TPU sealing grommets for Port 1 [ CKPT 1 ] (Mirror Pod / Display Right), Port 2 [ SENSOR ] (Sensor Puck), and Port 3 [ CKPT 2 ] (Mirror Pod / Display Left) with top-docked Sensor Puck.*

---

### 5.3 The Evolution from Satellite Blocks to the Integrated Glovebox Charging System

> [!NOTE]
> **Architecture Status v10.5+ (Harmonization):** The former 5-port USB hub (`PCBA 05B` / `glovebox_power_injection_hub.scad`) and external CarPlay/AA dongles are completely retired and **historically archived**. In their place, a universal pre-regulated fast-charging line from Front Node `J4` (`PCBA 05`, SW3526 30W Dual-Mode: USB-PD 3.0 / 5V BC1.2) powers either a **magnetic Qi fast-charging puck (15W inductive / MagSafe / QuadLock)** or provides direct wired charging for mobile devices and 5V legacy accessories.

In earlier iterations of OpenMotorBridge, two separate satellite breakout blocks were envisioned: a "Cockpit Satellite" and a "Vehicle Satellite", connected via dovetail slide rails. **In Version 10.0, this concept has been fundamentally streamlined and modernized through the integrated multi-port architecture:**

```
                            THE v10 HARDWARE EVOLUTION (FRONT AREA)
  +-------------------------------------+             +-------------------------------------+
  |   FORMERLY: VEHICLE SATELLITE       |             |   FORMERLY: COCKPIT SATELLITE       |
  |   (vehicle_breakout_block.scad)     |             |   (cockpit_breakout_block.scad)     |
  +-------------------------------------+             +-------------------------------------+
                     |                                                   |
                     v                                                   v
  [ INTEGRATED IN FRONT NODE (PCBA 05) ]              [ NEW: 5-PORT GLOVEBOX HUB (PCBA 05B) ]
  * All vehicle & sensor connections                  * Dedicated media & power injection hub
    seat flush in IP68 lower tub:                       for Harley Media Compartment (Glovebox)
    - MAIN (4P backbone + 6P hub)                     * J1 Upstream (Front Node) & J2 Headunit Out
    - DONGLE (CarPlay/AA switched)                    * J3 10W switched Dongle Port (remote reset)
    - AUX 12V (auxiliary lights)                      * J4 30W USB-PD Phone Fast Charge
    - NAV 12V (Garmin / Chigee AIO-5)                 * J5 USB 2.0 Media / Service Port (Sticks)
    - CAM 5V (filtered action cam)                    * Integrated passive cooling louvers
    - CKPT 1 & 2 (mirror pods / disp)                 * Compact dimensions: 82 x 54 x 15 mm (PCB 50 x 20 mm)
  * External box OBSOLETE & ELIMINATED!               * Dovetail coupler ELIMINATED!
```

1. **Complete Elimination of the External Vehicle Satellite:**
   - By integrating flush IP68 multi-port sealing grommets directly into the monocoque lower tub of the Front Node (`PCBA 05`), all vehicle and sensor lines plug directly into the main enclosure.
   - An external vehicle breakout box with open JST connectors in the spray zone is **completely obsolete**. This saves precious cavity volume behind fairings, eliminates contact resistance, and prevents moisture ingress during monsoon rides.

2. **Evolution of the Cockpit Satellite into the 5-Port Glovebox Hub (PCBA 05B / `glovebox_power_injection_hub.scad`):**
   - The former cockpit distributor has evolved into the specialized, compact **5-Port Glovebox USB-C Media & Power-Injection Hub (PCBA 05B)** ([`glovebox_power_injection_hub.scad`](../../hardware/cad/scad/04_front_node/glovebox_power_injection_hub.scad)), tailored for the right glovebox (Media Compartment) of modern touring baggers (Road Glide, Street Glide, CVO, CVO ST 2024+).
   - **Outer Dimensions:** Compact $55.0 \times 25.0 \times 15.0\,\text{mm}$ enclosure (outer envelope $55.0 \times 25.0 \times 17.0\,\text{mm}$ with mounting flanges, HP MJF PA12 housing the $50.0 \times 20.0\,\text{mm}$ opposing dual-edge USB-C `PCBA 05B` with **5x USB-C sockets `J1..J5`**), secured tool-free via an integrated 3M Dual-Lock channel on the compartment floor.
   - **Functional Interfaces & Master Role Allocation:**
     - **Data Master:** **Skyline OS** connected to `J1` (`HOST`) is the sole USB 2.0 Host for all data.
     - **Power Master:** The Front Node (`PCBA 05`) powers the hub via `J2` (`FRONT`) from its 60W power engine.
     - **`J2` (`FRONT`, North Edge, X = 13.68 mm):** Feed line from Universal Front Node (`PCBA 05`, Header `J4` to USB-C) carrying headset emulation data and power.
     - **`J1` (`HOST`, North Edge, X = 27.18 mm):** Uplink connecting to the OEM Harley USB-C lead to the head unit (Skyline OS / Boom! Box GTS) with digital Harley headset emulation for native Apple CarPlay.
     - **`J3` (`PHONE`, South Edge, X = 7.82 mm):** Thermally managed 15W/30W USB-PD fast charging (prevents battery heat buildup in the closed glovebox).
     - **`J4` (`DONGLE`, South Edge, X = 19.82 mm):** 10W switched VBUS (`TPS2051B`) for wireless CarPlay/Android Auto adapters (Ottocast / CarlinKit) with remote cold-restart from WebUI.
     - **`J5` (`MEDIA`, South Edge, X = 31.82 mm):** High-Speed USB 2.0 pass-through port for USB memory drives (FLAC/MP3 music) or official Harley software updates.
   - **Passive Convection Louvers:** Angled ventilation slots in the top lid channel heat upwards and away from phones.

![Glovebox Media & Power-Injection Hub CAD](../images/cad/glovebox_power_injection_hub_cad.png)

*Figure 8.24: 5-Port Glovebox USB-C Media & Power-Injection Hub (PCBA 05B, glovebox_power_injection_hub.scad, 55 x 25 x 15 mm, outer envelope 55 x 25 x 17 mm) for the right media compartment of touring baggers with 5x USB-C ports (North: `J2 FRONT`, `J1 HOST`; South: `J3 PHONE` 15W/30W PD, `J4 DONGLE` 10W switched, `J5 MEDIA`) and passive convection cooling slots.*

3. **Elimination of the Dovetail Interlocking Slide:**
   - With the Vehicle Satellite eliminated and the Glovebox Hub dedicated to the media compartment, the combined dovetail slider is no longer required.
   - On naked cruisers (Road King Special) and adventure bikes (BMW GS), cockpit accessories (phone charger, action cam, GPS, PTT button) connect directly to the Front Node's flush ports—zero satellite boxes needed.

---

### 5.4 Vehicle-Specific Mounting & Integration Concepts

The v10 monocoque Front Node paired with the Glovebox Hub resolves packaging across all three primary vehicle archetypes:

```
+-----------------------------------------------------------------------------------------------------+
|                              MOUNTING STRATEGIES BY VEHICLE ARCHETYPE                               |
+------------------------------------+--------------------------------+-------------------------------+
| BMW GS / GSA ADVENTURE             | HARLEY ROAD KING SPECIAL (RKS) | HARLEY ROAD GLIDE / TOURING   |
+------------------------------------+--------------------------------+-------------------------------+
| * Location: On front subframe      | * Location: Low at riser clamp | * Location: On inner fairing  |
|   (Geweih) under beak behind side  |   / triple tree beneath head-  |   structure tubing (Ø 16-19mm |
|   fairing panels (like ezCAN)      |   light & windshield           |   via front_node_tube_clamp)  |
| * Harnessing: Leads for Mirror     | * "Front-to-Back Flip":        | * Glovebox: 4-Port Hub        |
|   Pods (CKPT 1/2) & Navi route     |   - Flush ports face FORWARD   |   (PCBA 05B) for 30W phone,   |
|   along factory BMW brake line     |     into nacelle shadow        |   dongle & media flash drive  |
| * Zero satellite boxes needed:     |   - Rider sees clean, solid    | * Zero Fairing Disassembly!   |
|   AUX 12V & NAV 12V plug directly  |     enclosure wall             | * Shortest runs to Skyline,   |
|   into Front Node lower tub        |   - Integrated dock for SAM-   |   Displays & Airflow Sensors  |
| * Zero steering head clutter       |     M10Q GNSS puck             |                               |
|                                    | * No CAN forward necessary     |                               |
+------------------------------------+--------------------------------+-------------------------------+
```

1. **BMW R 1200 / 1250 / 1300 GS & Adventure (Beak & Subframe Mount):**
   - The Front Node enclosure is mounted in the sheltered space beneath the beak and behind side fairing panels on the front subframe (Geweih) using its 4-in-1 AMPS pattern or M4 silentblocks (identical to professional auxiliary controllers like Hex ezCAN or Denali CANsmart).
   - From the Front Node, vibration-damped leads for Mirror Pods (`CKPT 1`/`CKPT 2`), Sensor Puck, and phone charger route along the factory BMW brake hose guide up the steering stem.
   - At the handlebars, ports `CKPT 1` and `CKPT 2` feed the Mirror Pods with BSD warning LEDs and PTT button. No external Vehicle Satellite is needed—auxiliary driving lights (`AUX 12V`) and GPS (`NAV 12V`) plug directly into the flush ports of the Front Node lower tub.
2. **Harley-Davidson Road King Special (RKS) & Naked Cruisers ("Front-to-Back Flip"):**
   - On purist unfaired motorcycles, the Front Node mounts low on the handlebar riser base or top triple clamp in front of the handlebars.
   - **The "Front-to-Back Flip" Principle:** The housing is installed rotated $180^\circ$:
     - Flush multi-port sealing grommets exit **forward / downward**, disappearing into the optical shadow behind the massive headlight nacelle and fork tin covers.
     - The wall facing the rider is a completely clean, solid, aesthetically pleasing surface without exposed plugs, sockets, or screws.
     - Mounted directly on this rider-facing wall is a low-profile **micro-dock for the external u-blox SAM-M10Q GNSS puck**, connected via a short concealed sensor lead to port `SENSOR` on the Front Node. The rider sees an intentional instrument surface rather than brackets and wires.
     - Because the Road King Special lacks a cockpit CAN display, no CAN bus wiring is routed forward—the Central Box under the seat handles CAN logging directly at the 6-pin HD diagnostic port.
   - **The 3 Flexible Cockpit Operating Modes (Zero-Hardware-Change):**
     Through the integrated multi-port architecture, the rider has three fully plug-and-play operating concepts available on a naked cruiser—without exchanging a single PCB or enclosure part:

     | Mode | Smartphone / Handlebar Charger | `[ DONGLE ]` Port | `[ NAV 12V ]` / `[ CAM 5V ]` |
     | :--- | :--- | :--- | :--- |
     | **Mode A: Purist / SP Connect** *(Default)* | Smartphone on handlebar (Navi & Display) | *Free / Blanking Plug* | Action-Cam (GoPro / Insta360) |
     | **Mode B: Classic Navigator** | Smartphone in pocket (charging) | *Free / Blanking Plug* | Garmin Zūmo XT / TomTom Rider |
     | **Mode C: Smart-Screen Upgrade** *(Optional)* | Smartphone in pocket (charging) | **Ottocast CP2AA Dongle** | Carpuride / Chigee Smart Screen |

     * **The Inherent Elegance of Mode C (Standalone Smart-Screen):**
       * Instead of an OEM dashboard head unit (like on the Road Glide), an off-the-shelf 5" or 7" motorcycle touchscreen (Carpuride W502/W702, Chigee AIO-5) connects to the Front Node. The screen functions as the USB host display.
       * Via the internal automotive USB hub (`USB2514B`) on PCBA 05, this screen communicates directly with the wireless adapter on **`[ DONGLE ]`**. Budget screens that only support *wired* CarPlay/Android Auto out of the box are immediately converted into **full wireless CarPlay & wireless Android Auto systems**!
       * **Zero-Power-Penalty:** A 5" or 7" screen draws approx. 5V @ 1.5–2.0A (7.5–10W) at peak daylight brightness. Because the screen replaces the standalone GPS navigator, the power demand of `[ NAV 12V ]` is eliminated—the power budget is repurposed 1:1 by the smart screen.
       * **Helmet Audio & Voice Control:** Audio prompts and high-fidelity music streaming continue to route directly from the smartphone to the helmet headset (Cardo/Sena) via Bluetooth / OMM. The PTT button on the Mirror Pods triggers Siri / Google Assistant.
3. **Harley-Davidson Road Glide / Street Glide (Touring Sharknose & Batwing Fairing):**
   - The Front Node is clamped directly to the round tubular steel subframe (Ø 16–19 mm) behind the fairing using the 2-piece clamp ([`front_node_fairing_tube_clamp.scad`](../../hardware/cad/scad/04_front_node/front_node_fairing_tube_clamp.scad)).
   - The right glovebox (Media Compartment) houses the **4-Port Glovebox Hub** ([`glovebox_power_injection_hub.scad`](../../hardware/cad/scad/04_front_node/glovebox_power_injection_hub.scad)), fed from beneath through the OEM rubber grommet directly from port `MAIN` on the Front Node.
   - Provides ultra-short cable runs to the Harley Skyline OS / Boom! Box GTS head unit, Ottocast CP2AA wireless dongle, and cold air scoop sensor cluster.
4. **Bagger & Touring Cockpit-Glance Displays: Symmetrical Dual Speaker Corner-Pods ([`cockpit_speaker_corner_pod.scad`](../../hardware/cad/scad/04_front_node/cockpit_speaker_corner_pod.scad)):**
   - **Riding Ergonomics:** On modern touring baggers, the rider's smartphone charges safely and weather-protected in the right glove box (Media Compartment) via USB-PD (protecting optical camera stabilizers from engine vibrations and battery packs from direct solar heat). However, high-priority glanceable telemetry requires a dedicated, reflection-free display in the primary line of sight.
   - **Exclusion of Suboptimal Mounting Locations:**
     - *Handlebar Riser Plate:* The CVO ST features an exclusive, laser-etched/CNC-machined "CVO ST / Screamin' Eagle 121 High Output" emblem that must remain 100% visible and unmarred.
     - *Windshield Lip / Base:* Mounting above the cluster forces unsightly cables across the massive 12.3" Skyline OS display.
     - *Glove Box Lids:* Sits far too low in the rider's downward line of sight (near knees/fuel tank).
   - **The Winning Location: Lower Inner Corners of Rockford Fosgate Stage II Speaker Grilles:**
     - Two form-fitting display pods ([`cockpit_speaker_corner_pod.scad`](../../hardware/cad/scad/04_front_node/cockpit_speaker_corner_pod.scad)) clip securely onto the lower inner corners of the speaker grilles flanking the 12.3" Skyline OS display.
     - **Preservation of Factory Brand Heritage:** The upper Rockford Fosgate branding and Harley-Davidson Bar & Shield emblems remain 100% visible and untouched.
     - **Concealed Cable Routing (Zero Fairing Disassembly):** Leads drop directly into the natural shadow seam at the inner speaker pod rim, routing invisibly into the steering head / triple tree cavity to the Front Node (`PCBA 05`). **0 cm visible cable, 0 outer fairing screws removed!**
     - **Electronics & Display Architecture:** Two sunlight-readable miniature displays (e.g. 1.28" Round or 1.69" IPS) are driven locally by the Front Node's `ESP32-S31` (`PCBA 05`) via high-speed SPI/QSPI (left: 24/77 GHz rear radar proximity bar & blind spot warnings; right: turn-by-turn navigation arrows, TPMS pressures, intercom speaking state, and smartphone battery level). Telemetry streams over the 4-wire automotive bus.

---

## 6. Vehicle-Specific Reference Mounting Kits (Zero-Drill / Bolt-On)

> 📋 **Moved to Appendix C:** All vehicle-specific reference mounting kits (Harley-Davidson Touring, BMW R1250/1300 GS/GSA, Naked/Sport, Support Van) including mounting dimensions and CAD renders are documented in **[Appendix C – Vehicle Mounting Kits & CAD Catalog](appendix/C_vehicle_mounting_kits_cad.md#1-vehicle-specific-reference-mounting-kits-zero-drill--bolt-on)**.

---

## 7. Type D: 2-in-1 LoRa Smart-Keyfob & Pager (`smart_keyfob_pager.scad`)

The **OpenMotorBridge 2-in-1 Smart-Keyfob** ([`smart_keyfob_pager.scad`](../../hardware/cad/scad/05_accessories/smart_keyfob_pager.scad)) eliminates the drawbacks of traditional motorcycle transponders (weak coin cells, cold susceptibility, lack of return channel, and the need for separate mechanical release tools). It combines an ultra-strong N52 neodymium release key with an autonomous 868 MHz LoRa alarm pager inside an ergonomic, pocket-sized enclosure:

![OpenMotorBridge 2-in-1 Smart-Keyfob 3D CAD Assembly](../images/cad/smart_keyfob_pager_assembly.png)

*Figure 8.34: 3D CAD overall view of the 2-in-1 LoRa Smart-Keyfob (`smart_keyfob_pager.scad`). Visible: ergonomically rounded PA12-MJF housing ($58 \times 34 \times 13\,\text{mm}$), perimeter orange TPU shock-absorbing bumper, 316L stainless keyring eyelet, and side-mounted N52 neodymium ejection key with tactile orientation rib.*

![OpenMotorBridge 2-in-1 Smart-Keyfob Exploded 3D CAD Fitting](../images/cad/smart_keyfob_pager_exploded.png)

*Figure 8.35: 3D CAD exploded view of the Smart-Keyfob. From bottom to top: PA12-MJF lower shell with rear MagSafe alignment pocket, 180-200 mAh LiPo pouch cell ($25 \times 18 \times 3.8\,\text{mm}$), PCBA 07 carrier board ($38 \times 19\,\text{mm}$), Semtech SX1262 LoRa transceiver, LRA haptic motor, Mu-metal magnetic flux shield ($0.5\,\text{mm}$), N52 neodymium key block ($20 \times 10 \times 5\,\text{mm}$), and upper shell with optical diffuser aperture for the RGB status LED.*

### 7.1 Mechanical Architecture & Enclosure Parameters
* **Outer Dimensions:** $58.0 \times 34.0 \times 13.0\,\text{mm}$ (Length x Width x Thickness; lower shell $6.5\,\text{mm}$, upper shell $6.5\,\text{mm}$).
* **Materials & Manufacturing:** High-strength PA12 printed via HP Multi Jet Fusion (MJF), glass-bead blasted, chemically smoothed, and hydrophobically sealed.
* **Shock-Absorbing TPU Bumper:** Perimeter $0.8\,\text{mm}$ TPU-95A protective rim (Orange `#ff9f0a`) with side clearance for magnet contact. Reliably protects housing and internal electronics during drops onto asphalt from up to $2\,\text{m}$.
* **316L Stainless Steel Eyelet:** Solid keyhole bushing ($\varnothing 4.5\,\text{mm}$ ID, $3.5\,\text{mm}$ wall thickness) for standard motorcycle keyrings and carabiners.
* **Integrated N52 Neodymium Key Block ($20 \times 10 \times 5\,\text{mm}$):**
  * Press-fitted flush into the narrow lateral edge with a corrosion-resistant Ni-Cu-Ni triple plating (bright metallic finish, clearly depicted in the CAD renders) and equipped with a tactile North-pole index rib.
  * When brought within proximity of the magnetic release target zone on the Pod housing, the concentrated B-field ($B_r \approx 1.48\,\text{T}$) attracts the internal steel rocker anchor and releases the slide-in lid latch.
* **0.5 mm Mu-Metal / Soft Iron Flux Shield:**
  * Positioned immediately behind the N52 magnet. Hermetically shields internal RF and battery components (`SX1262` LoRa, `ESP32-C3FH4` BLE SoC, LiPo cell) against magnetic flux saturation, directing 100% of magnetic force outward.
* **Silent Alarm Pager with LRA Haptic Motor:**
  * A $\varnothing 10 \times 3.6\,\text{mm}$ Linear Resonant Actuator (LRA) vibrates silently in the rider's jacket pocket upon tamper detection, jacking attempts, or unauthorized cassette prying.
* **MagSafe / Qi Inductive Charging:**
  * Rear face integrates a magnetic alignment ring ($\varnothing 28\,\text{mm}$ OD, $\varnothing 22\,\text{mm}$ ID). Snaps onto the cockpit dock (`009_magsafe_frame_dock.stl`) with standard Qi charging pad during rides for automated wireless replenishment.
* **Zero-False-Alarm Presence Token:**
  * Proximity BLE beacon authenticates the legitimate owner. Tamper alarms are suppressed when the owner opens the pod lid, triggering only during unauthorized physical prying attempts.

#### 7.1.1 Button Ergonomics, LED/Piezo Integration & Screwless PCB Retention (`PCBA 07`)
* **Tactile Dual-Button Cluster (`SW1` / `SW2`):** Two Alps SKRK SMD switches sit on the lower-right edge of `PCBA 07` (`SW1` = `ARM / MUTE` on RTC `GPIO 2`, `SW2` = `SOS / PAIR` on RTC `GPIO 3`, Rev 10.1 SSOT for true Deep-Sleep wakeup `< 20 µA`), actuated via upper-shell cylindrical plungers usable with winter motorcycle gloves.
* **Optical & Acoustic Outlets (`D1` / `LS1`):** Status RGB LED (`D1` WS2812B-2020) couples through a sealed PMMA light pipe; the 9 mm piezo buzzer (`LS1` CUI CPT-9019S, 85 dBA @ 10 cm) vents through three $0.8\,\text{mm}$ micro-apertures.
* **Screwless 4-Layer Mechanical Stack:** Lower shell floor holds the $\varnothing 24\,\text{mm}$ Qi receiver coil, a $0.3\,\text{mm}$ ferrite shield sheet, the 180–200 mAh LiPo pouch cell, and `PCBA 07` clamped cleanly between perimeter resting ledges and upper-shell hold-down ribs. Both the Qi coil (`J3`) and LiPo cell (`J1`) connect 100 % solder-free via 2-pin JST-SH SMD headers to the TI `BQ51050BRHLR` direct wireless LiPo charger.

#### 7.1.2 4-Pin USB-Serial-JTAG / UART-DFU Service Header (`J2`)
* `PCBA 07` exposes a compact 4-pin $1.27\,\text{mm}$ service header `J2` (`VCC_3V3`, `USB_D-`/`TX`, `USB_D+`/`RX`, `GND`) directly interfacing the native `ESP32-C3FH4` USB-Serial-JTAG / UART0 ROM bootloader (**no** SWD programmer needed).
* An internal $1.2\,\text{mm}$ ceiling clearance pocket in `smart_keyfob_pager.scad` accommodates populated prototype headers; production units leave `J2` DNP and flash via a 4-pin $1.27\,\text{mm}$ pogo-pin clip. After initial flashing via `idf.py flash`, subsequent updates run wirelessly via BLE OTA from the PWA.

### 7.2 Architectural Decision: Why N52 Neodymium + LoRa + MagSafe over UWB / Active Servos?

| Criterion | Active Bluetooth / UWB Lock | N52 Permanent Magnet + LoRa Pager (OpenMotorBridge) |
| :--- | :--- | :--- |
| **Emergency Release with Dead Battery** | **Impossible** (Enclosure lid remains locked) | **100% Fail-Safe** (Permanent magnet requires zero battery power) |
| **Standby Current Consumption** | 15-45 mA (UWB drains keyfob cell in weeks) | **< 50 nA Standby** (Months of runtime, recharges on cockpit dock) |
| **Mechanical Reliability** | Miniature electric servo jams from road grime/grit | **Solid N52 Neodymium Block** (Indestructible, zero moving parts in key) |
| **Tamper Alarm Pager Range** | 10-30 m (BLE fails through hotel/garage walls) | **Up to 4.5 km** (Semtech SX1262 868 MHz penetrates reinforced concrete) |
| **False-Alarm Mitigation** | Pure shock sensors trigger false alerts | **Zero-False-Alarm:** Presence beacon verifies owner intent |

---

## 8. Cockpit Accessories & Ergonomic Controls (`05_accessories/`)

### 8.1 Symmetrical Dual Under-Perch Mirror Pods (`under_perch_mirror_pod.scad`)

The **Symmetrical Dual Under-Perch Mirror Pods** ([`under_perch_mirror_pod.scad`](../../hardware/cad/scad/05_accessories/under_perch_mirror_pod.scad)) integrate tactile switches and radar blind-spot warnings into an elegant, form-fitted assembly clamped directly beneath both mirror mounting studs:

![Under-Perch Tactile Switch Bracket 3D CAD](../images/cad/under_perch_switch_bracket_cad.png)

*Figure 8.36: 3D CAD view of the 100% symmetrical Under-Perch Mirror Pod (`under_perch_switch_bracket_cad.png`). Depicted are the inline M8/M10 mirror flange with anti-rotation crush ribs, the 45°-angled pivoting thumb paddle rocker (`button_dome`) along the lower front edge, the protected under-flange cable conduit, and the unbroken angled Total Internal Reflection (TIR) optical prism (`diffuser_lens`) with rear StVZO anti-glare bezel for the dual amber Blind Spot Detection (BSD) warning LEDs.*

* **Symmetrical Ergonomics & Functional Division (Left & Right):**
  * **Left Under-Perch Pod (Intercom & Voice Communication):**
    * **45° Tactile Thumb Rocker Paddle (PTT):** Zero-latency Push-to-Talk intercom transmission for Sena, Cardo, Midland, or OMM Mesh; triple-click triggers Siri / Google Assistant.
    * **Left Blind-Spot Alert (Dual BSD Amber LEDs + Angled TIR Prism):** The angled transparent prism collects vertical ($+Z$) light from both 1206 LEDs via dual light-collector pillars and bends it via a $48^\circ$ TIR facet glare-free at a $38^\circ$ angle directly toward the left mirror glass and rider sightline.
  * **Right Under-Perch Pod (Action-Cam & Media Bookmarks):**
    * **45° Tactile Thumb Rocker Paddle for Action-Cam:** Short-press instantly sets a highlight bookmark / chapter tag in ongoing footage (BLE connection with Insta360 X3/X4, GoPro Hero 11/12/13, or DJI Osmo Action 4/5); long-press starts or stops recording (3s hold triggers emergency SOS).
    * **Right Blind-Spot Alert (Dual BSD Amber LEDs + Angled TIR Prism):** Projects glare-free via the angled optical prism toward the right mirror glass when traffic is detected in the right blind spot (critical when merging right after passing).
  * **Bilateral Safety Advantage:** Delivers intuitive, side-specific blind-spot warnings directly in the peripheral sightline of the exact mirror the rider checks naturally.

* **Mechanical, Optical & Electrical Advantages:**
  * **0 mm Straight Handlebar Space:** Consumes zero millimeter of straight handlebar tube, leaving upper master cylinder clamps **100% free for valved exhaust switches (Dr. Jekill & Mr. Hyde / KessTech)**.
  * **100% Identical Universal PCB (`PCBA 05C`, $18.25 \times 14.0\,\text{mm}$) AND 100% Identical Universal Enclosure ($23.25 \times 20.0 \times 16.5\,\text{mm}$):** Engineered strictly along the $Y=0\,\text{mm}$ mirror symmetry plane with an inline M8/M10 mirror stem flange (`X = -21.025 mm`), rear JST-SH connector (`J1` on `F.Cu`), downward-facing Omron B3SL-1002P tactile switch (`SW1` on `B.Cu`), submerged central M2 screw counterbore (`H1` at $X=+4.875\,\text{mm}$), and symmetric 1206 LEDs (`LED1`, `LED2` at $X=+5.875\,\text{mm}, Y=\pm 4.2\,\text{mm}$), **both the PCB and all 4 enclosure parts (`base`, `cover`, `button`, `lens`) are 100% identical for Left and Right handlebars**.
  * **45° Pivoting Thumb Rocker with 90° Force Deflection (`button_dome`):** Because the IP67 microswitch (`SW1`) on `B.Cu` faces straight down ($-Z$), an internal lever arm pivoting around rear trunnion pins ($X=-6.2\,\text{mm}$) with an external $45^\circ$ ribbed thumb paddle converts horizontal or diagonal gloved thumb pushes friction-free into a vertical upward ($+Z$) stroke directly onto `SW1`.
  * **Unbroken Angled Optical TIR Prism (`diffuser_lens`):** Dual vertical collimator legs capture the upward ($+Z$) emission of `LED1` and `LED2` on either side of the submerged M2 screw head (`H1`) and merge above the screw into a continuous, bent ("abgeknickt") PMMA/PC TIR prism head with micro-Fresnel grooves and a rear StVZO glare shield. The cover (`pod_cover`) sits in front of the flange spine so it can be removed upward without unbolting the mirror stem.
  * **Universal Mounting:** Clamps directly beneath mirror perch threads (M8 / M10 / M12 or Harley Torx bolt).
  * **Automotive Integration (Reference Kit 5 - Chase Van):** Handlebar brackets are omitted; a discrete switch rests on the center console or shift lever, with primary voice handled handsfree via CarPlay or headset.

#### 8.1.1 Software-Defined Multi-Action Button Architecture & Action Catalog

The functions of both physical tactile thumb buttons are **100% software-defined** and never hardwired to a single purpose. The factory default division (Left = PTT/Intercom, Right = Action-Cam) represents solely the optimized **Factory Default Profile**.

Via the local **OMB PWA Dashboard**, each button (Left and Right completely independent) can be freely customized and mapped across multiple gesture triggers.

* **Hardware Layer (Zero-Hardcoding):**
  * `PCBA 05C` incorporates a high-reliability, IP67-sealed tactile microswitch (`SW1` on `B.Cu`) with crisp tactile feedback ($300\,\text{g}$ actuation force, ensuring positive actuation even with heavy leather winter gloves).
  * The switch operates as an active-low input pulling to GND, protected by an onboard 100 nF RC debounce filter and a bidirectional TVS diode against electrostatic discharge (ESD).
  * The signal travels via the 4-pin JST-GH harness directly to interrupt-capable GPIOs on the Front Node MCU (`PCBA 05`).

* **Firmware Gesture Recognition Engine (Front Node & `ESP32-S31`):**
  The firmware samples the edge transitions using an autonomous, state-driven gesture engine:
  1. `SHORT_CLICK` (Short press $< 300\,\text{ms}$, release pause $> 250\,\text{ms}$): Rapid impulse for bookmarking, toggling, or photo snapshot.
  2. `DOUBLE_CLICK` (Two clicks within $400\,\text{ms}$): Secondary shortcuts or channel cycling.
  3. `TRIPLE_CLICK` (Three clicks within $500\,\text{ms}$): Explicit triggering of system services (e.g., Voice Assistant).
  4. `LONG_PRESS` (Sustained hold $> 800\,\text{ms}$ until release): Confirmation-critical commands like recording start/stop or mode switching.
  5. `HOLD_GATE` (Continuous active state while held): Classic gate state for half-duplex radio (PTT active while depressed, immediately muted upon release).

* **The OMB Action Catalog (Freely Assignable via PWA):**

| Category | Action ID | Description | Typical Mapping |
| :--- | :--- | :--- | :--- |
| **Intercom & Voice** | `INTERCOM_PTT_GATE` | Push-to-Talk active while held (Sena / Cardo / OMM / PMR446) | Left: `HOLD_GATE` |
| | `INTERCOM_TOGGLE` | Click once = mic open, click again = mic closed | Alternative |
| | `VOICE_ASSISTANT` | Triggers Siri / Google Assistant via Bluetooth HFP on `FSC-BT802` (`U9`) | Left: `TRIPLE_CLICK` |
| | `MIC_MUTE_TOGGLE` | Immediately mutes helmet microphone | User choice |
| | `MESH_CHANNEL_NEXT` | Cycles Open Mesh group channels (Channels 1 to 9) | Left: `DOUBLE_CLICK` |
| **Action-Cam & Media** | `CAM_HIGHLIGHT_TAG` | Sends BLE bookmark to Insta360, GoPro, or DJI (highlight tag in video) | Right: `SHORT_CLICK` |
| | `CAM_RECORD_TOGGLE` | Starts or stops Action-Cam video recording via BLE | Right: `LONG_PRESS` |
| | `CAM_PHOTO_SNAP` | Instantly takes a high-resolution still image | Alternative |
| | `MEDIA_PLAY_PAUSE` | Pause / resume music playback | User choice |
| | `MEDIA_TRACK_NEXT` | Skip to next music track in CarPlay / Android Auto audio stream | User choice |
| **Navigation & Community**| `HAZARD_PIN_DROP` | **1-Click Hazard Pin Drop:** Instantly drops GPS marker and reports road hazards (pothole, oil slick, speed trap, breakdown) to Waze, Apple Maps, or OpenTrafficMap via companion app | User choice |
| | `NAV_ZOOM_IN` / `OUT` | Incremental zooming of cockpit map view | User choice |
| | `NAV_MUTE_PROMPTS` | Mute voice navigation prompts for 10 minutes | User choice |
| **Safety & Radar** | `RADAR_MUTE_30S` | Temporarily mutes acoustic radar collision alerts for 30s during stop-and-go | User choice |
| | `EMERGENCY_SOS_BROADCAST`| Broadcasts 868 MHz LoRa emergency beacon with GPS coordinates to convoy members | Right: 3s `LONG_PRESS` |
| **Smart Vehicle / Home** | `GARAGE_DOOR_TRIGGER` | Sends webhook / BLE impulse to Home Assistant or Shelly relay to open garage door | User choice |
| | `AUX_LIGHTS_TOGGLE` | Toggles accessory high-beam/fog lights via switched Front Node output | User choice |
| | `HEATED_GRIPS_CYCLE` | Cycles heated grip power levels (0% $\rightarrow$ 33% $\rightarrow$ 66% $\rightarrow$ 100%) | User choice |

* **Factory Default Profile:**
  * **Left Button:** `HOLD_GATE` $\rightarrow$ `INTERCOM_PTT_GATE`; `TRIPLE_CLICK` $\rightarrow$ `VOICE_ASSISTANT`; `DOUBLE_CLICK` $\rightarrow$ `MESH_CHANNEL_NEXT`.
  * **Right Button:** `SHORT_CLICK` $\rightarrow$ `CAM_HIGHLIGHT_TAG`; `LONG_PRESS` $\rightarrow$ `CAM_RECORD_TOGGLE`; 3s Hold $\rightarrow$ `EMERGENCY_SOS_BROADCAST`.

### 8.2 Blind Spot Detection (BSD) Mirror Indicator Pod (`bsd_mirror_indicator_pod.scad`) [Optional / Legacy Clamp]

> [!NOTE]
> **Obsolete in v10.0 Standard Architecture:** The clamp-on enclosure `bsd_mirror_indicator_pod.scad` is **fully superseded in the v10 standard architecture by the Symmetrical Dual Under-Perch Mirror Pod ([Section 8.1](08_enclosures_mechanics_cad.md#81-symmetrical-dual-under-perch-mirror-pods-under_perch_mirror_podscad) / PCBA 05C)**. The Under-Perch Pod unifies the 38° upward blind-spot warning LED (`LED1`) and tactile glove button (`SW1`) directly under the mirror perch stud (M8/M10) connected to Front Node `J_POD_L` / `J_POD_R`.
> The clamp pod `bsd_mirror_indicator_pod.scad` remains available as an optional retrofit accessory strictly for motorcycles where perch mounting is not possible (e.g. bar-end clamp mirrors).

The **BSD Mirror Indicator Pod** ([`bsd_mirror_indicator_pod.scad`](../../hardware/cad/scad/05_accessories/bsd_mirror_indicator_pod.scad)) aerodynamically integrates rear radar alerts via a mirror stem clamp into the rider's peripheral cockpit vision:

![Blind Spot Detection Mirror Indicator Pod 3D CAD](../images/cad/bsd_mirror_indicator_pod_cad.png)

*Figure 8.37: 3D CAD view of the aerodynamic BSD Mirror Indicator Pod (`bsd_mirror_indicator_pod_cad.png`). Visible: low-drag teardrop shape on the Ø 10 mm mirror stem, 2-point M3 stainless clamp collar, 38° inward-angled anti-glare visor hood, and amber translucent diffuser lens.*

### 8.3 Radar 2.0 mmWave Winged Housing & Garmin Bayonet (`radar_mr20_housing.scad`)

The **Radar 2.0 Winged Housing** ([`radar_mr20_housing.scad`](../../hardware/cad/scad/05_accessories/radar_mr20_housing.scad)) integrates the Wheeltec MR20 77-GHz mmWave radar transceiver, the routed carrier board PCBA 08 (featuring 36-LED visual warning wings and ESP32-C5 Dual-Band Sub-MCU), the Garmin Quarter-Turn Bayonet interface, and an autonomous 5.9 GHz ITS-G5 (V2X) ceramic patch antenna:

![Radar 2.0 Winged Housing 3D CAD](../images/cad/radar_mr20_housing_cad.png)

*Figure 8.38: 3D CAD front view of the Radar 2.0 Winged Housing (`radar_mr20_housing_cad.png`). Visible: symmetrical $121 \times 71 \times 34\,\text{mm}$ PA12-MJF monocoque enclosure, flat optical polycarbonate radome window ($116 \times 66 \times 1.6\,\text{mm}$) with 4x M2.5 Torx corner fasteners, centered $61 \times 51\,\text{mm}$ radar cutout for the MR20 77-GHz horn array, dual-side LED warning wing chambers, and left-side dedicated antenna cradle for the 5.9 GHz V2X ceramic patch antenna.*

![Radar 2.0 Garmin Bayonet & Anti-Theft Latch](../images/cad/radar_mr20_housing_bayonet_cad.png)

*Figure 8.38b: 3D CAD rear view of the Radar 2.0 Housing (`radar_mr20_housing_bayonet_cad.png`). Depicted are the monolithic Garmin Quarter-Turn male bayonet lug (compatible with `radar_varia_gopro_lock_dock.scad` and standard Garmin Varia mounts), the compliant snap-lock anti-theft detent, the symmetrical M4 threaded insert bolt pattern ($40\,\text{mm}$ center spacing), and the centered Binder Series 707 M5 IP67 bulkhead connector bore on the floor.*

* **Key Architectural & RF Features:**
  * **Symmetrical Winged Rectangle ($121.0 \times 71.0 \times 34.0\,\text{mm}$):** Aerodynamic airfoil profile blending seamlessly with motorcycle license plate brackets and rear fender arches.
  * **Garmin Quarter-Turn Bayonet with Anti-Theft Snap Lock:** Tool-free 90° twist lock. An integrated compliant latch detent prevents accidental road-vibration twist-off and deters casual opportunistic theft.
  * **5.9 GHz V2X Ceramic Patch Antenna Chamber:** Monolithically molded cradle on the left flank houses either $20 \times 20\,\text{mm}$ or $25 \times 25\,\text{mm}$ ceramic patch antennas. Guarantees maximum antenna gain with zero enclosure attenuation and zero internal PCB antenna ground detuning.
  * **Generous Cavity for Cable Adapter & Harness Loops ($112 \times 62 \times 17\,\text{mm}$):** Seamlessly encloses the original MR20 in-line breakout board and harness loops with zero wire pinching.
  * **Optical Polycarbonate Radome & IP67 Sealing:** Flat, untextured PC radome ($116 \times 66 \times 1.6\,\text{mm}$) with perimeter EPDM cord groove provides zero RF insertion loss at 77 GHz and IK08 impact resistance.

![Radar 2.0 Heavy-Duty Swivel Tilt Cradle CAD](../images/cad/radar_swivel_tilt_cradle_cad.png)

*Figure 8.38c: 3D CAD view of the Heavy-Duty Swivel Tilt Cradle (`radar_swivel_tilt_cradle_cad.png`). Visible: massive $58 \times 40 \times 8.5\,\text{mm}$ PA12 adapter plate with 2x M4 counterbores ($40\,\text{mm}$ bolt pattern), centered $\varnothing 34\,\text{mm}$ Garmin clearance, bionic 36-tooth Hirth index tongue aligned at center of gravity ($Z = 0$), and integrated zip-tie strain relief.*

![Radar 2.0 Vibration Isolation Pad CAD](../images/cad/radar_vibration_damping_pad_cad.png)

*Figure 8.38d: 3D CAD view of the elastomeric vibration isolation pad (`radar_vibration_damping_pad_cad.png`, $58 \times 40 \times 2.0\,\text{mm}$, Shore 60A/70A EPDM or TPU 85A). Sandwiched between the PA12 adapter plate and radar housing backwall to decouple high-frequency engine harmonics ($50\dots 250\,\text{Hz}$) from the 77-GHz radar sensor.*

![Radar 2.0 Complete Assembly CAD](../images/cad/radar_tilt_mount_assembly_cad.png)

*Figure 8.38e: 3D CAD assembly view (`radar_tilt_mount_assembly_cad.png`): Complete two-tier mount consisting of license plate bracket (`radar_license_plate_bracket.scad`), form-fit 36-tooth Hirth pivot joint (pitch-rigid against wind/bumps), black EPDM vibration isolation pad, and bolted Radar 2.0 housing.*

### 8.4 Harley Touring: 5-Port Glove Box USB-C Media & Power-Hub (`glovebox_power_injection_hub.scad`) & Cockpit Periphery

The **5-Port Glove Box USB-C Media & Power-Injection Hub** ([`glovebox_power_injection_hub.scad`](../../hardware/cad/scad/04_front_node/glovebox_power_injection_hub.scad), housing `PCBA 05B` $50 \times 20\,\text{mm}$) solves power delivery and infotainment stability issues inside the right glove compartment (media compartment) of Harley-Davidson Touring Baggers (Street Glide, Road Glide, CVO, CVO ST) **with 100% zero drilled holes and zero paint damage**:

#### 8.4.1 System Architecture & Clean Power-Injection (`PCBA 05B`, `J1..J5`)

```text
 +-------------------------------------------------------------------------+
 | HARLEY TOURING RIGHT GLOVE COMPARTMENT (CVO / ST / RG / SG)             |
 |                                                                         |
 |  +-------------------------------------------------------------------+  |
 |  | 5-PORT COMPARTMENT USB-C HUB (glovebox_power_injection_hub.scad)  |  |
 |  | * J2 (FRONT, North): Downstream feed from Front Node PCBA 05 J7   |  |
 |  | * J1 (HOST, North): Uplink to OEM Head Unit (Skyline / Boom! GTS) |  |
 |  | * J3 (PHONE, South): 15W/30W Fast-Charge smartphone in pocket     |  |
 |  | * J4 (DONGLE, South): 10W switched VBUS for Wireless CP/AA Dongle |  |
 |  | * J5 (MEDIA, South): High-Speed USB 2.0 media stick / diagnostics |  |
 |  +-----------------------------------+-------------------------------+  |
 |                                      ^                                  |
 |                                      | Factory Bottom Rubber Grommet    |
 =======================================|===================================
   Glove Compartment Floor (100% Zero-Drill! Door perimeter seal unpinched)
                                        |
       Single Combined Feed Line from Front Node PCBA 05 (Power & USB 2.0)
       [Action-Cam & Navi connect DIRECTLY at Front Node - zero compartment pass-through!]
```

1. **Mechanical Design & Zero-Drill Installation:**
   * **Form-Fitted Base Cradle:** The compact dual-edge enclosure ([`glovebox_power_injection_hub.stl`](../../hardware/cad/stl/04_front_node/glovebox_power_injection_hub.stl)) rests vibration-isolated at the floor of the right glove box.
   * **Bottom OEM Grommet Entry:** Wiring (`J1`) feeds strictly from *below* through the factory Harley rubber grommet. The door perimeter gasket remains completely unpinched, ensuring 100% watertight door closure.
2. **Infotainment Clean-Power Injection & Harley Headset Emulation via USB:**
   * **Harley Headset Emulation via USB (`J2`):** Over the integrated High-Speed data pair (`FE1.1s` USB 2.0 Hub IC `U1` on `PCBA 05B`), OpenMotorBridge connects to the head unit (Skyline OS / Boom! Box GTS) as a fully compliant MFi / USB Audio Class headset. Apple CarPlay is unlocked immediately; voice commands and helmet microphone streams route digitally without analog hum or engine noise.
   * **Eliminates Head Unit Bootloops (`J3`):** Commercial Wireless CarPlay / Android Auto dongles (Ottocast U2-Air, Carlinkit 5.0, AAWireless) routinely overload the weak 500 mA factory USB port on the head unit (Skyline OS / Boom! Box GTS), causing random reboot loops. The OMB Hub isolates the power pin and supplies a clean, regulated 5V rail while passing high-speed USB data (`D+`, `D-`) transparently to the head unit.
   * **Smartphone Charging & Media (`J4`, `J5`):** Two additional USB-C ports power the stored smartphone (15W via polyfuse `F1`) and a USB media drive.
3. **Direct Action-Cam Lead at Front Node (Power-Only / BC 1.2 DCP):**
   * Rather than suffering high thermal losses through 2.8 mm ABS fairing shells with inductive Qi coils, the system delivers a **direct, weather-sealed 10W USB-C cable (Power-Only / BC 1.2 DCP)** from the Front Node's 60W engine directly to the camera (Insta360 X3/X4, GoPro Hero, DJI Osmo Action) at the handlebar or fairing.
   * **Zero Glovebox Detour:** The action cam lead connects directly at the cockpit, eliminating redundant cabling into and out of the glovebox floor grommet.
   * **PC Mode Prevention:** Data lines `D+` and `D-` are shorted ($R < 200\,\Omega$) inside the camera connector with zero host connection, ensuring the camera starts loop recording upon ignition ON and never freezes in a PC connection / webcam dialog!
   * On-handlebar smartphone Qi charging is handled via proven COTS brackets (SP Connect / QuadLock Wireless Charging Head).
4. **Modular Snap-On Environmental Sensor Puck ("Körbchen", `sensor_puck_environmental.scad`, `PCBA 05D`):**
   * High-accuracy environmental sensing on the 4-layer `PCBA 05D` ($34 \times 34\,\text{mm}$: u-blox SAM-M10Q GNSS `U1`, thermally isolated TI TMP117 temperature sensor `U2`, TI OPT3001 ambient light sensor `U3`, and Bosch BMP390 altimeter `U4` via 8-pin JST-GH `J1`) is housed in a **two-piece modular snap-on puck** ([`sensor_puck_environmental.stl`](../../hardware/cad/stl/04_front_node/sensor_puck_environmental.stl) / [`sensor_puck_bottom.stl`](../../hardware/cad/stl/05_accessories/sensor_puck_bottom.stl) & [`sensor_puck_top.stl`](../../hardware/cad/stl/05_accessories/sensor_puck_top.stl)), while the Knowles I2S MEMS microphone (`MK1`) sits directly behind the acoustic floor vent on `PCBA 05`.
   * On motorcycles, it clicks securely onto the Front Node slide lid via dual bottom snap arms.
   * In support vehicles (Car-Kit) or custom builds, it unclips in one second and connects via a 1.5 m 8-pin JST-GH lead to an ideal windshield location ([`car_dashboard_wedge_dock.scad`](../../hardware/cad/scad/05_accessories/car_dashboard_wedge_dock.scad)).

---

## 9. CAD File Structure & OpenSCAD Parametric Library (v10.0 STL Library)

> 📋 **Moved to Appendix C:** The complete OpenSCAD parametric library and STL directory index is maintained in **[Appendix C – CAD File Structure & STL Catalog](appendix/C_vehicle_mounting_kits_cad.md#2-cad-file-structure--openscad-parametric-library-v100-stl-library)**.

---

## 10. Manufacturing Specifications & 3D Printing Parameters (HP MJF vs. FDM)

### 10.1 Industrial Production (HP MJF PA12)
* **Process:** HP Multi Jet Fusion (MJF), dyed black, glass-bead blasted, and chemically vapor smoothed.
* **Tolerances:** $\pm 0{,}15\,\text{mm}$ (DIN ISO 2768-m).
* **Mechanical Properties:** Isotropic tensile strength $48\,\text{MPa}$, heat deflection temperature $+95\,^\circ\text{C}$, 100% airtight and watertight.

### 10.2 Prototyping on Desktop FDM (Bambu Lab / Prusa / Voron)
* **Filaments:** ASA or PETG (PLA strictly prohibited due to heat distortion under seat).
* **Perimeters:** 4 to 5 wall lines ($1{,}6\dots 2{,}0\,\text{mm}$ solid shell).
* **Infill:** $25\dots 40\,\%$ Gyroid pattern.
* **Extrusion Multiplier:** $102\dots 104\,\%$ to seal layer micro-porosity.
