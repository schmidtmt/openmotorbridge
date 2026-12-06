# Appendix C – Vehicle-Specific Reference Mounting Kits & CAD/STL Catalog

> **Main Chapter:** [Chapter 08 – Enclosures, Mechanics & CAD](../08_enclosures_mechanics_cad.md)  
> **CAD Source Directory:** [`hardware/cad/`](../../../hardware/cad/)

This appendix consolidates all vehicle-specific zero-drill reference mounting kits (Harley-Davidson, BMW GS/GSA, Naked/Sport, Support Van) and the complete OpenSCAD & STL library catalog.

---

## 1. Vehicle-Specific Reference Mounting Kits (Zero-Drill / Bolt-On)

While the 5 hardware units (Type A through E) are **100% universally standardized**, OpenMotorBridge delivers fully engineered, non-destructive bolt-on mounting kits for selected motorcycle platforms. These kits exploit OEM factory mounting points or elastic clamping systems to integrate the system into the vehicle without paint damage or irreversible body drilling.

---

### 6.1 Reference Kit 1: Harley-Davidson CVO Road Glide ST (2024+) & New Touring Platform (v10.0)

For high-performance baggers with factory solo seat and forged carbon tail cowl (FLTRXSTSE):
Due to factory Showa inverted remote-reservoir shock absorbers with heavy hydraulic lines and the 2024 tail section, the v10.0 reference kit integrates all nodes 100% non-destructively without outer fairing removal or fuel tank lifting:

```
          CVO ROAD GLIDE ST (2024+) COMPLETE SYSTEM INTEGRATION (v10.0)
+-----------------------------------------------------------------------------+
| 1. COCKPIT (Handlebar Riser, Mirror Perch & Speaker Corners):               |
|    * Front Node (PCBA 05) at Riser / Triple Tree (Zero Fairing Removal)     |
|    * Symmetrical Dual Under-Perch Mirror Pods (PTT & BSD Warning LEDs)      |
|    * Dual Speaker Corner-Pods: 2x Cockpit Displays on Rockford Grilles      |
|      (Radar Bar, Turn-by-Turn, TPMS, Battery - 0 cm visible cable!)         |
|    * Glove Box Hub: 4-Port Media & Power Hub (PCBA 05B, 5x USB-C)            |
|    * Sensor Puck (PCBA 05D): SAM-M10Q GNSS + TMP117 + Knowles MEMS           |
+-----------------------------------------------------------------------------+
| 2. WIRING (Backbone Wire Caddy - Zero Tank Lifting):                        |
|    * 4-Wire Automotive Bus (USB-PD & USB 2.0) pulled via nylon fish tape    |
|      in 5 minutes through the open frame caddy under the tank console       |
|    * Zero tank removal, zero tank unbolting or lifting!                     |
+-----------------------------------------------------------------------------+
| 3. CENTER (Under Rider Seat):                                               |
|    * Central Box centered on battery bridge (ESP32-S31 AI Host, 3x FSC-BT802 |
|      Audio, SX1262 LoRa 868 MHz & Multi-Port Automotive USB-PD up to 60 W)  |
|    * UPS buffering via 1S LiPo (2,200 mAh) for 24/7 theft sentry            |
+-----------------------------------------------------------------------------+
| 4. REAR (Beneath Forged Carbon Cowl & License Plate):                       |
|    * Forged carbon cowl seats completely flush with OEM thumbscrew (100%    |
|      free of electronics/cables - zero pinching at thumbscrew!)             |
|    * Radar centered below license plate (radar_license_plate_bracket.scad)  |
|      fed via 4-wire bus, with downward drip-loop and roost deflector        |
+-----------------------------------------------------------------------------+
| 5. SADDLEBAGS (100% Zero-Drill OEM Ø 19 mm Egress & Magnetic Breakaway):     |
|    * Pod 1 (Sena) in left saddlebag, Pod 2 (Cardo) in right saddlebag       |
|    * Pre-assembled plug slides through bare OEM Ø 19.0 mm wall bore         |
|    * Split TPU Grommet (010_saddlebag_hole_grommet_split.scad)              |
|    * C-slotted tunnel-spacer ring (360° lever rotation, 0 cable pinch)      |
|    * 2-Pin/4-Pin IP68 magnetic breakaway coupling on frame (hands-free)     |
|    * Integrated in-bag USB-C charging port (5V/12V PD up to 30W)            |
+-----------------------------------------------------------------------------+
```

#### A. Rear Integration: 100% OEM Flush-Fit & Clearance
* **Original Forged Carbon Cowl Remains Untouched:** In v10.0, rear Pod 3 and the internal skeleton dock are deleted without replacement. The factory CVO ST forged carbon cowl rests completely flush on the rear fender with its perimeter rubber gasket, clamped securely by the OEM knurled thumbscrew. Because no wires are pinched beneath it, the factory paint is 100% protected.
* **Ambient Air & GNSS Sensing:** Thermally decoupled from engine and exhaust heat, positioned inside the undisturbed laminar oncoming airflow at the riser Front Node featuring the NIST-grade TI TMP117 precision sensor ($\pm 0.1\,^\circ\text{C}$) and the u-blox SAM-M10Q Multi-GNSS with unobstructed zenith sky view.
* **Radar Mounting:** Centered below the license plate via the vibration-proof bracket ([`radar_license_plate_bracket.scad`](../../../hardware/cad/scad/02_pod_base/radar_license_plate_bracket.scad)), powered via branch 3 with a downward drip loop. Uncompromised clearance to Showa inverted remote reservoirs guaranteed.

#### B. Saddlebag Integration: 100% Zero-Drill Egress (OEM Ø 19 mm) & Magnetic Breakaway
* **100% Zero-Drill Feedthrough:** Neither the saddlebag floor nor the side walls are drilled. Removing the factory OEM rubber isolator exposes a bare ABS through-hole of **$\varnothing 19.0\,\text{mm}$**.
* **Tool-Free Pre-Assembled Plug Passage:** The pre-terminated harness plug (USB-C / JST-GH) glides through the bare $\varnothing 19\,\text{mm}$ hole with zero de-pinning, zero cutting, and zero soldering.
* **Split TPU Grommet & C-Slotted Tunnel Spacer Ring:** The two-piece EPDM/TPU grommet ([`010_saddlebag_hole_grommet_split.scad`](../../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad)) seals water-tight (IP67) around cable and M8 steel sleeve. Beneath the OEM $\varnothing 25\,\text{mm}$ washer, a C-slotted 4 mm PA12-CF/Alu spacer ring transfers 100% of the bolt's axial clamping force directly into the sleeve while the cable exits uncompressed through the tunnel and the OEM lever knob retains full 360° rotation.
* **Hands-Free Saddlebag Removal (Magnetic Breakaway):** Detaching the bags simply requires loosening the two OEM lever knobs and lifting the bag. The external HytePro magnetic pogo coupling (`cots_pogo_magnetic_2pin`, IP68) separates cleanly at $10\dots 15\,\text{N}$ axial pull. No internal connectors are touched!
* **Slide-in Lid & FOB Magnetic Latch:** Both pods mount preferably to the saddlebag lids. The slide-in lid provides a positive mechanical seal and releases instantly upon proximity of the OMB Smart Keyfob.
* **Intermediate Dry-Flap Guard:** A seated TPU intermediate splash shield ([`014_pod_dry_flap.scad`](../../../hardware/cad/scad/02_pod_base/parts/014_pod_dry_flap.scad)) protects internal electronics and intercom cradles even if the saddlebag lid is opened during torrential downpours.
* **Integrated In-Bag USB Charging Port:** Each pod provides a ruggedized USB-C charging port (5V/12V PD up to 30W) inside the bag, allowing action cams, smartphones, or helmet dryers to charge on the move.
* **Maximum RF Isolation ($> 40\,\text{dB}$):** Sena (left) and Cardo (right) are separated by over $60\,\text{cm}$, using rear fender and chassis as an RF shield.

---

### 6.2 Reference Kit 2: Harley-Davidson Bagger (FL Touring) vs. Cruiser (Softail Platform)

OpenMotorBridge v10.0 strictly differentiates between the **FL Touring Platform (Bagger)** and the **Softail Platform (Cruiser)**:

```
    HARLEY-DAVIDSON TOURING-BAGGER VS. SOFTAIL-CRUISER ARCHITECTURE
+-----------------------------------------------------------------------------+
| A. TOURING BAGGERS (Road Glide, Street Glide, CVO, CVO ST, Road King Special):|
|    * SADDLEBAGS: 100% IDENTICAL factory hard cases across all models.       |
|      Zero-Drill OEM Ø 19 mm egress (010_saddlebag_hole_grommet_split.scad), |
|      U-tunnel spacer (360° lever clearance) & magnetic breakaway coupling.  |
|      2x Intercom Pods (30W PD) with universal actuation ("One Size Fits All")|
|    * CENTER: Central Box on battery bridge, backbone inside frame tunnel caddy|
|    * THE 2 ARCHITECTURAL DIFFERENCES:                                       |
|      1. Faired Baggers (RG/SG/CVO): Front Node in fairing, Dual Speaker      |
|         Corner Pods (Displays), 5-Port Glovebox Hub (30W PD + Dongle).      |
|      2. Road King Special (RKS): Unfaired bagger. Smartphone/Garmin mounted |
|         on handlebar, Front Node in "Front-to-Back Flip" at nacelle/riser   |
|         (no glovebox hub required).                                         |
+-----------------------------------------------------------------------------+
| B. SOFTAIL CRUISERS (Low Rider ST, Fat Bob, Breakout, Heritage Classic):     |
|    * FRAME DOCKS: Models without bags mount Pods 1 & 2 externally on frame  |
|      tubes or fender struts (analogous to BMW GS cage dock). Weatherproof   |
|      outdoor USB port with IP68 cap and rain charging gasket collar.        |
|    * BAGGED CRUISERS: Heritage Classic / Sport Glide utilize saddlebag pods. |
|    * REAR RADAR: Optional under-fender radar mount with roost deflector     |
|      (radar_center_underfender_mount.scad) for clean custom/bobber tails.   |
+-----------------------------------------------------------------------------+
```

#### 6.2.1 Cockpit Mounts: Smartphone, Navigation & Action-Cam Power Supply (60W Front Engine)

For all Harley-Davidson cockpit concepts, robust, vibration-isolated solutions are provided:

1. **Smartphone & Navigation Mount (COTS SP Connect / QuadLock & Garmin Zūmo):**
   * **Mounting:** Clamped via 1-inch / 1.25-inch handlebar clamp or AMPS 4-hole flange on risers or inner fairing stay.
   * **Power:** Direct feed from the 60W USB-PD branch of Front Node (`PCBA 05`). Supplies up to **27W USB-PD Fast Charging** to phone on handlebars and **15W continuous power (Power-Only)** to dedicated motorcycle GPS (Garmin Zūmo XT2 / Tread / Chigee AIO-5 / Carpuride). Devoid of USB host data lines, the GPS starts navigation immediately on ignition ON without prompt dialogs.
   * **Glove Box Charging (Faired Baggers):** Alternatively, phone charges vibration- and weather-protected in right glove box via the **4-Port Glovebox Hub** ([`glovebox_power_injection_hub.scad`](../../../hardware/cad/scad/04_front_node/glovebox_power_injection_hub.scad)) with thermally clamped **30W USB-PD**.

2. **Action-Cam Continuous Power Feed (10W Power-Only via Weather-Sealed USB-C):**
   * **Real Vehicle Power vs. Inductive Losses:** Avoids through-fairing inductive Qi docks (which suffer heavy heat build-up through thick ABS panels and poor efficiency).
   * **Direct Front Node Cabling:** A weather-sealed, form-fitting USB-C lead routes directly from Front Node Port `J8` to action cam (GoPro Hero 12/13, Insta360 X3/X4, DJI Osmo) on handlebar or fairing beak. Avoids cumbersome routing in and out of the glovebox.
   * **Power-Only / BC 1.2 DCP Wiring:** Data lines `D+` and `D-` are shorted ($R < 200\,\Omega$) inside the camera connector with zero connection to the `USB2514B` host hub. The camera detects a dedicated high-current bike charger and never halts in PC connection, MTP, or webcam mode!
   * **Automated BLE Shutter:** Starts and stops recording automatically on ignition ON/OFF and marks video highlight tags on double-clicking the right under-perch switch.

3. **5-Port Glovebox USB-C Media & Power-Injection Hub (`glovebox_power_injection_hub.scad`):**
   * Compact enclosure ($82.0 \times 54.0 \times 15.0\,\text{mm}$, PCB $50 \times 20\,\text{mm}$ with **5x USB-C ports `J1..J5`**) tailored for the right media compartment of Touring baggers.
   * **`J1` (Upstream In):** Powered from Front Node (`PCBA 05`) via a combined High-Power & USB 2.0 High-Speed cable.
   * **`J2` (Headunit Out & Harley Headset Emulation via USB):** Connects to the OEM Harley USB-C port of the head unit (Skyline OS / Boom! Box GTS) for native Apple CarPlay activation and digital helmet mic streaming.
   * **`J3` (Switched 10W Dongle Port):** For Wireless CarPlay / Android Auto (Ottocast / CarlinKit) with remote reset.
   * **`J4` (15W/30W USB-PD Fast-Charging Port):** For the stored smartphone (thermally optimized against heat trap).
   * **`J5` (Free USB-C Media / Service Port):** For FLAC/MP3 USB sticks and dealer software updates.
   * **Result:** All connected devices stay 100% inside the compartment. Zero external cable egress!

4. **Modular Snap-On Environmental Sensor-Puck ("Basket" / `sensor_puck_environmental.scad`):**
   * Compact aerodynamic enclosure ($38.0 \times 38.0 \times 15.0\,\text{mm}$ snap base with $\varnothing\,28.0 \times 14.0\,\text{mm}$ dome, tailored for $34 \times 34\,\text{mm}$ PCBA 05D) housing u-blox SAM-M10Q Multi-GNSS, TI TMP117 thermometer, and OPT3001 light sensor (while the Knowles MEMS wind microphone sits behind the acoustic floor vent on `PCBA 05`).
   * **On Motorcycle:** Snaps securely onto upper lid of Front Node monocoque.
   * **In Car / Support Van:** Unclips with one thumb gesture and docks onto windshield/dashboard wedge dock ([`car_dashboard_wedge_dock.scad`](../../../hardware/cad/scad/05_accessories/car_dashboard_wedge_dock.scad)) via 1.5m extension lead.

5. **Universal Dual-Carriage Slide Bracket ("One Size Fits All" / `012_universal_actuator_slide_bracket.scad`):**
   * Universal internal chassis mounted at bottom of saddlebag pods (Pod 1 & Pod 2).
   * Two independent sliding carriages on longitudinal slotted rails allow continuous X-adjustment from **15 mm to 85 mm** button span.
   * Clamps two 5V miniature push-pull solenoids with soft Shore A50 silicone plunger tips directly over OEM power buttons of any headset (e.g. Cardo Packtalk Edge Intercom + Media with 50 mm distance, Sena 50S/Spider, Midland).
   * **Advantage:** Eliminates individual 3D printed cassettes for each intercom model. Resolves cold boot upon ignition ON via 2.0s simultaneous impulse – **zero marketing standby battery drain, zero warranty-voiding soldering, zero pod disassembly before rides!**

#### 6.2.1 Front Node Mounting on Road King Special ("Front-to-Back Flip" & GNSS-Puck Dock)

On unfaired custom and bagger models such as the **Harley-Davidson Road King Special (FLHRXS)**, no enclosed fairing cavity exists ahead of the rider. Intuitively routing cable exits rearwards toward the rider would clutter the triple clamp area and expose brackets directly in sight. OpenMotorBridge resolves this via the **"Front-to-Back Flip" mounting concept**:

```
            ROAD KING SPECIAL "FRONT-TO-BACK FLIP" MOUNTING
                    (Top view onto upper triple tree)

                 FORWARD DIRECTION / TOWARDS ROAD
               [ HEADLIGHT NACELLE (SHADOW ZONE) ]
                               ^
                               |
               Multi-Port sealing grommets exit FORWARD / DOWNWARD:
               * Cockpit ports (CKPT 1, SENSOR, CKPT 2) -> Nacelle
               * Vehicle ports (MAIN, DONGLE, AUX, NAV, CAM) -> Nacelle
                 +--------------------------------+
                 |      FRONT NODE LOWER TUB      |
                 |     (Rotated 180° on Z-axis)   |
                 +--------------------------------+
                 | [SAM-M10Q GNSS PUCK DOCK]      |  <-- Rider sees only the
                 +--------------------------------+      low-profile GPS eye!
                               ^
                  COMPLETELY SOLID DESIGN WALL
                   (No plugs, no exposed screws)
                               |
                        RIDER'S VIEWPOINT
                    [ HANDLEBAR / RISER BASE ]
```

1. **Mounting Location & Orientation:**
   - The Front Node is mounted low on the **handlebar riser base or upper triple tree** immediately forward of the handlebar clamp.
   - The enclosure is installed **rotated $180^\circ$**: The flush TPU sealing grommets exit **forward / downward** into the dead optical shadow of the massive headlight nacelle and fork tin cowls.
2. **Rider-Facing Solid Wall with GNSS-Puck Dock (`sam_m10q_rks_puck_dock.scad`):**
   - The wall facing the rider is a completely clean, solid, aesthetically pleasing surface without exposed plugs, sockets, or screws.
   - Integrated into this surface is a sleek **micro-dock for the external u-blox SAM-M10Q GNSS puck**. The puck connects via an ultra-short, concealed sensor lead directly to port `SENSOR` of the Front Node.
   - **Result:** Instead of unsightly brackets and wire bundles, the rider sees a sleek, intentional instrument surface with an integrated GNSS receiver eye.
3. **Direct Cable Routing (Zero Satellite Enclosures):**
   - **Handlebar Peripherals:** Wires for the smartphone mount (SP Connect / QuadLock) and under-perch mirror pods (warning LED & PTT button) route directly from ports `CKPT 1` and `CKPT 2` concealed to the handlebar.
   - **Vehicle & Headlight Area:** Switched 12V (KL15 running light) and chassis ground feed the Front Node inside the nacelle; auxiliary driving lights dock flush at port `AUX 12V`.
   - **Zero CAN Wiring Across the Tank:** Because the Road King Special lacks a cockpit CAN display, **no CAN bus wiring is routed forward**. The Central Box under the seat handles CAN logging directly at the 6-pin HD diagnostic port.

---

### 6.3 Reference Kit 3: Adventure & Touring Enduros (BMW GS / GSA, KTM Adventure, Africa Twin) (v10.0)

For high-displacement dual-sport and overland adventure bikes featuring open tubular subframes, tubular luggage racks, and aluminum 3-case systems (e.g. Touratech Zega Pro/Evo, BMW Adventure, or Wunderlich):

```
            ADVENTURE BIKE (BMW GS / KTM / AFRICA TWIN) INTEGRATION (v10.0)
+-----------------------------------------------------------------------------+
| 1. COCKPIT (Windscreen / Navigation Bar / Mirror Perch):                    |
|    * Front Node (PCBA 05) via 2-piece clamp on Ø 12 mm GPS navigation bar    |
|      above TFT display or on beak subframe                                  |
|    * All-in-One Under-Perch Mirror Pod on left mirror stem: Tactile PTT     |
|      thumb switch & upward-directed amber BSD radar alert LED               |
|    * SAM-M10Q GNSS + TMP117 black ice sentry in laminar cooling airflow     |
+-----------------------------------------------------------------------------+
| 2. WIRING (The GS Telelever Reality vs. Harley Backbone Caddy):             |
|    * 4-Wire Automotive Bus (USB-PD & USB 2.0) from Central Box to Cockpit   |
|    * Requires 20 min deliberate routing: Loosen upper tank side panel,      |
|      route parallel to factory BMW main harness, form Telelever swing loop  |
|      at steering head with 50 mm flex radius (prevents pinch on compression!)|
+-----------------------------------------------------------------------------+
| 3. CENTER (Under Rider Seat / Tool Bay):                                    |
|    * Central Box splash-proof on 4x M4 vibration bobbins                    |
|    * ESP32-S31 AI Host, 3x FSC-BT802 Audio, SX1262 LoRa 868/869 MHz & PD   |
|    * 12V power tapped directly from battery & OBD-2 diagnostic under seat   |
+-----------------------------------------------------------------------------+
| 4. FORWARD SUBFRAME / FLANKS (Intercom Pods 1 & 2):                        |
|    * Option A (GSA & Heavy Duty): Inside tubular pannier racks (Ø 18 mm)    |
|      inside protected GSA Cage Dock (45 mm dead space)                      |
|    * Option B (Standard GS without racks): In Transition Dock under seat    |
|      along optical "waist crease" between rider and pillion                 |
|    * Slide-in lid with FOB magnetic latch, dry-flap & internal USB charger  |
|    * Strictly vehicle-fixed mounted (never inside aluminum cases!)          |
+-----------------------------------------------------------------------------+
| 5. REAR (Minimal Radar Mount Under Luggage Rack):                           |
|    * Minimal "Adventure Rack Radar Mount" under luggage bridge              |
|    * Swiveling Hirth mount for Wheeltec MR20 77 GHz with 45° roost deflector|
|    * Fed via 4-wire bus; topcases remain 100% quick-detachable              |
+-----------------------------------------------------------------------------+
```

#### 6.3.1 Front Node Mounting on BMW GS Subframe & Telelever Cable Routing

On the BMW R 1200 / 1250 / 1300 GS and GS Adventure, the Front Node is packaged following the proven paradigm of professional auxiliary electronics modules (Hex ezCAN, Denali CANsmart):

1. **Mounting on the Navigation Crossbar:**
   - The Front Node clamps directly to the OEM $\varnothing 12\,\text{mm}$ navigation bar above the 6.5" TFT display via the 2-piece clamp.
   - Provides clear zenith sky view for the u-blox SAM-M10Q GNSS, ambient temperature sensing (TMP117), and power for phone/navigation docks (QuadLock / SP Connect).
2. **GS/GSA Cable Routing Reality vs. Harley:**
   - While the 4-wire cable slips through Harley's open backbone caddy in 5 minutes via fish tape, the BMW GS/GSA features a 20L/30L wraparound tank and the **Telelever front suspension (A-arm trailing link)**:
   - The upper tank side panel (Torx T25) is loosened and slightly lifted. The shielded 4-wire cable runs along the frame tubes parallel to the factory BMW harness.
   - **Crucial Telelever Loop:** At the steering head, the cable must **strictly follow the curvature of the OEM brake lines**. Before securing zip-ties, cycle the steering lock-to-lock and compress the front suspension: the cable must never bind under tension or pinch between fork crowns and the Telelever A-arm!
3. **Symmetrical Dual Under-Perch Mirror Pods (Left & Right):**
   - Clamped cleanly under both the left and right mirror perch nuts on the BMW switchgear.
   - **Left Pod:** Rider's left thumb accesses the tactile PTT button blindly; directed amber BSD LED illuminates the left mirror (left overtaking traffic).
   - **Right Pod:** Rider's right thumb bookmarks action-cam highlights / tags; directed amber BSD LED illuminates the right mirror (right merging traffic).
   - True bilateral blind-spot awareness without taking eyes off the road.

#### 6.3.2 Satellite Pods 1 & 2 (Lateral Modules) - The Dual Mounting Options

Depending on luggage configurations, adventure bikes deploy two specialized mounting options:

* **Option A: BMW F850 GSA / R 1200 / R 1250 / R 1300 GS Adventure & Heavy-Duty Tubular Racks (Touratech, Givi Outback, Hepco&Becker): The "GSA Cage Dock"**
  * **Mounting:** Mounted on the inside of the massive $\varnothing 18\,\text{mm}$ stainless steel pannier rack structure inside the protected frame triangle via the heavy-duty **GSA Cage Dock** ([`adventure_gsa_cage_dock.scad`](../../../hardware/cad/scad/02_pod_base/adventure_gsa_cage_dock.scad)).
  * **Design Philosophy (Expedition Armor + Stealth Niche):**
    Blends the indestructible aesthetic of professional rally raid and overland gear with stealth niche packaging: The pod is deeply recessed into the approx. $45\,\text{mm}$ wide dead space between the aluminum pannier case inner wall and the motorcycle subframe/wheel arch.
  * **4x Strap Hook Clearance Pockets:**
    The pod base housing (`pod_base_housing.scad`) integrates 4x lateral strap hook lugs ($X = 25.0\,\text{mm}$ and $X = 125.0\,\text{mm}$, protruding $3.0\,\text{mm}$). The $176.0\,\text{mm}$ long GSA Cage Dock (`CADDY_TOTAL_L`) features 4x matching clearance pockets ($14.0 \times 4.0 \times 8.5\,\text{mm}$) at $X = 37.0\,\text{mm}$ and $X = 137.0\,\text{mm}$ in its side flank walls, ensuring the pod drops in completely flush and bind-free without stressing the dock structure.
  * **Expanded Transverse Conduit & 4-Wire Automotive Bus Strain Relief:**
    The front wiring conduit spans across the vertically stacked bulkhead ports centered at $Y = 35.0\,\text{mm}$ (**Port A** at $Z = 26.5\,\text{mm}$ and **Port B** at $Z = 11.5\,\text{mm}$). An integrated mini zip-tie tie-down bridge ($2.5 \times 1.2\,\text{mm}$) sheltered inside the tube clamp shadow anchors the **4-wire automotive bus harness (`VCC_BUS`, `GND`, `USB_D+`, `USB_D-`)** vibration-free, routing cleanly along the rack tube to the Central Box.

![OpenMotorBridge GSA Cage Dock Detailed View](../../images/cad/gsa_cage_dock_cad.png)

*Figure 8.29-A: CAD detailed view of the heavy-duty GSA Cage Dock (`adventure_gsa_cage_dock.scad`). Depicted are the deeply recessed Sena SPIDER X Slim Pod 1 nestled within the protective PA12-CF armor cage, the 4x strap hook clearance pockets in the flank walls, the broad 95 mm dual-saddle clamping base for Ø 18 mm stainless steel tubes with 4x M5 V4A socket bolts and DIN 985 locknut retention pockets, the 45° faceted deflection skid plate shielding against gravel roost from the rear wheel, and the concealed 4-wire automotive bus conduit with zip-tie anchor in the tube's shadow.*

* **Option B: Standard BMW GS & Naked Adventure Bikes (Without Luggage Racks):**
  * **Mounting:** Mounted via a two-piece, aerodynamically sculpted **Transition Dock** ([`adventure_transition_dock.scad`](../../../hardware/cad/scad/02_pod_base/adventure_transition_dock.scad)) in combination with a concealed **Under-Seat Saddle Bridge** ([`adventure_underseat_cross_rail.scad`](../../../hardware/cad/scad/02_pod_base/adventure_underseat_cross_rail.scad)).
  * **Positioning:** Directly inside the optical waist crease ("Bügelfalte") at the transition between rider and passenger seats along the $\varnothing 28\,\text{mm}$ subframe tube.
  * **4x Clearance Pockets for Pod Lugs:**
    The Transition Dock base (`adventure_transition_dock_base.stl`) features 4x lateral relief pockets ($X = 25.0\,\text{mm}$ and $X = 125.0\,\text{mm}$) allowing the $150\,\text{mm}$ pod to nestle flush inside the $151\,\text{mm}$ aerodynamic cradle ($207.0\,\text{mm}$ total console length).
  * **Integrated 4-Wire Automotive Bus Channel to Saddle Bridge:**
    The nose wiring chamber captures the **4-wire automotive bus cable (`VCC_BUS`, `GND`, `USB_D+`, `USB_D-`)** form-fittingly and routes it through the inboard bridge tongue directly into the under-seat saddle bridge (`adventure_underseat_cross_rail.stl`)--routed invisibly under the seat foam to the Central Box.

![OpenMotorBridge GS Transition Dock & Under-Seat Saddle Bridge](../../images/cad/adventure_transition_dock_cad.png)

*Figure 8.29-B: CAD detailed view of the GS Transition Dock with Under-Seat Saddle Bridge. Visible are the aerodynamic body shell with strap hook clearance pockets, M5 subframe clamp, and the shielded 4-wire automotive bus conduit transitioning into the under-seat cross-rail.*

---

#### 6.4.2 Standalone Rear Radar - The Minimal "Adventure Rack Radar Mount" (`adventure_rack_radar_mount.scad`)

Because rear Pod 3 and its large balcony tray have been completely eliminated, adventure bikes require only a **minimal, heavy-duty, roost-shielded radar carrier** at the rear:

![Adventure Rack Radar Mount CAD](../../images/cad/adventure_rack_radar_mount_cad.png)

*Figure 8.29-B: 3D CAD model of the Adventure Rack Radar Mount (`adventure_rack_radar_mount.scad`). Visible: $\varnothing 18.2\,\text{mm}$ tube saddle for standard luggage rack tubes, bottom-accessible M5 clamping bores, integrated $45^\circ$ offroad stone/roost deflector wedge, $7.0\,\text{mm}$ clevis with dual 36-tooth radial Hirth rosettes ($10^\circ$ positive locking), and DIN 934 M5 hex nut pocket.*

![Adventure Rack Radar Mount Assembly CAD](../../images/cad/adventure_rack_radar_assembly_cad.png)

*Figure 8.29-C: Complete 3D CAD assembly of the Adventure luggage bridge radar installation. Shown: $\varnothing 18\,\text{mm}$ stainless luggage rack tube, upper clamp cap (`adventure_rack_radar_clamp_cap.stl`), drop truss base with stone-deflector wedge, bolted 2x M4 heavy-duty swivel tilt cradle (`radar_swivel_tilt_cradle.scad`), and hermetically sealed Radar 2.0 housing (`radar_mr20_housing.scad`).*

1. **Direct Under-Bridge Tube Clamping ($\varnothing 18.0\,\text{mm}$ Tubes):**
   * The sleek mount ([`adventure_rack_radar_mount.scad`](../../../hardware/cad/scad/02_pod_base/adventure_rack_radar_mount.scad)) clamps directly beneath the rear cross-tubes ($\varnothing 18\,\text{mm}$) of OEM BMW GS/GSA luggage bridges as well as Touratech, Wunderlich, Hepco&Becker, and Givi racks.
   * Two-piece clamp architecture: Lower Base Mount + Upper Clamp Cap ([`adventure_rack_radar_clamp_cap.stl`](../../../hardware/cad/stl/02_pod_base/adventure_rack_radar_clamp_cap.stl)).
2. **100% Soldering-Iron Free & Bottom-Accessible Screws (Topcase-Baseplate Compatible):**
   * Fastened by 2x M5 socket head cap screws (DIN 912) tightening into **recessed DIN 934 M5 hex nut pockets** in the upper cap (zero heat-set brass inserts).
   * **Bottom Screw Head Access:** Screw heads are recessed on the underside of the base mount. Riders can adjust or remove the radar bracket from underneath **without** having to unbolt topcase adapter plates.
3. **Optimized Center-of-Gravity Drop ($Z_{\text{drop}} = 46.0\,\text{mm}$):**
   * The ~180 g Radar 2.0 housing ($71\,\text{mm}$ height) requires sufficient articulation clearance beneath luggage rack tubes.
   * The engineered $46\,\text{mm}$ drop provides full $\pm 18^\circ$ pitch adjustment (leveling across varied passenger and luggage loads) without contacting luggage bridge tubes or topcase bottoms.
4. **Heavy-Duty $45^\circ$ Offroad Stone & Roost Deflector Wedge:**
   * Knobby adventure tires (e.g., Continental TKC 80, Michelin Anakee Wild) fling gravel and wet slurry backward and upward toward the tail.
   * A solid forward-facing $45^\circ$ deflector wedge ($34\,\text{mm}$ width) shields the Hirth joint, swivel cradle, bottom M8 cable gland, and wiring against stone impacts.
5. **Form-Fit Hirth Rosette Joint & Universal M4 Swivel Tilt Cradle:**
   * The $7.0\,\text{mm}$ clevis mates seamlessly with the central Actioncam tongue of the interchangeable cradle ([`radar_swivel_tilt_cradle.scad`](../../../hardware/cad/scad/02_pod_base/radar_swivel_tilt_cradle.scad)).
   * Dual 36-tooth radial Hirth rosettes ($10^\circ$ steps) provide 100% positive anti-vibration locking over washboard gravel tracks.
   * The Radar 2.0 housing is clamped with 2x M4 screws directly into its internal DIN 934 M4 captive nuts.
6. **Concealed Cable Routing in Tube Shadow:**
   * The M8 sensor cable routes upward through an integrated $\varnothing 6.0\,\text{mm}$ conduit directly behind the rack tube, hidden in the tube shadow along the subframe to the central controller box. Direct power from Branch 4 of the 16-Pin Automotive harness; radar cluster telemetry via isolated high-speed bus/UART.

---

#### 6.4.3 Invisible Magnetic Anti-Theft Lock on Expeditions

On exposed adventure bikes and remote expedition tracks (e.g. TET routes, alpine gravel passes, unattended fuel stops), the invisible magnetic locking mechanism safeguards the pods (Sena, Cardo, OMM) against opportunistic theft:
* **100% Mud, Dust & Ice Proof:** Hermetically sealed inside the pod wall with zero keyholes.
* **Concealed Rapid Release:** Contactless in fractions of a second using the N52 neodymium key of the Smart-Keyfob.

---

### 6.5 Universal Saddlebag Lid Dock (`saddlebag_lid_dock.scad`)

The universal Saddlebag Lid Dock ([`saddlebag_lid_dock.scad`](../../../hardware/cad/scad/02_pod_base/saddlebag_lid_dock.scad)) was specifically developed for protected, vibration-proof, and 100% non-destructive interior mounting of satellite Pods 1 (Sena Mesh) and 2 (Cardo DMC) in hard saddlebags (Reference: Harley-Davidson One-Touch hard saddlebags 2014-2024+):

![Universal Saddlebag Lid Dock CAD](../../images/cad/saddlebag_lid_dock_cad.png)

*Figure 8.30: 3D CAD visualization of the Saddlebag Lid Dock (`saddlebag_lid_dock.scad`) with seated translucent satellite pod (1:1 fit in $151 \times 71\,\text{mm}$ cradle cavity). Visible are the inboard-oriented $22\,\text{mm}$ wide Torx mounting flange for OEM Harley hinge screws ($52\,\text{mm}$ hole pitch), forward cable snout with integrated strain relief for the 4-wire automotive harness (routed along the check strap to the magnetic breakaway coupler), perimeter half-shell with EPDM strap slots, and upper drip lip shielding the pod entrance.*

#### 6.5.1 Zero-Drill Mounting & Mechanical Design
1. **OEM Mounting Point Utilization (Zero-Drill):**
   * The $4\,\text{mm}$ thick mounting flange picks up the two factory M5 / Torx T20 screws of the hinge/check-strap bracket (hole center spacing $52\,\text{mm}$).
   * Generous slotted holes ($\varnothing 5.6 \times 9.0\,\text{mm}$) accommodate manufacturing tolerances across ABS saddlebags.
   * **Zero holes drilled in the saddlebag:** The motorcycle and luggage remain 100% unmarred in original factory condition.
2. **Alternative / Additional Adhesive Mounting (3M VHB):**
   * Underside features four defined pockets ($18 \times 12 \times 0.8\,\text{mm}$) for 3M VHB acrylic foam tape.
3. **Half-Shell Architecture ($H = 26\,\text{mm}$):**
   * The $3\,\text{mm}$ thick PA12 cradle ($151.0 \times 71.0\,\text{mm}$ interior cavity, $154.0\,\text{mm}$ cradle outer length, $174.0\,\text{mm}$ total length incl. flange and snout) encloses the Pod housing ($150 \times 70 \times 38\,\text{mm}$) form-fittingly up to half its height. It provides expansive clearance inside Harley-Davidson Touring saddlebag lids (> 450 mm available length).
4. **Overhead Drip Lip Protection:**
   * An integrated **drip lip ($16 \times 2\,\text{mm}$ with $30^\circ$ roof angle)** deflects condensation or rainwater sideways when opening the lid in rain.
5. **Vibration-Proof EPDM Retention Strap:**
   * Two lateral slots ($25 \times 3\,\text{mm}$) accept an elastic retention strap that firmly secures the pod against harsh road impacts.
6. **4x Strap Hook Clearance Pockets ($X = 26.0\,\text{mm}$ and $X = 126.0\,\text{mm}$):**
   * The pod base housing (`pod_base_housing.scad`) features 4x exterior strap hook lugs protruding $3.0\,\text{mm}$ laterally (overall width $76\,\text{mm}$ vs. nominal $70\,\text{mm}$).
   * Four matching pockets ($14.0 \times 4.0 \times 8.5\,\text{mm}$) are molded into the dock walls, enabling full flush seating without wedging or binding.

#### 6.5.2 Cable Routing, Switched Power & Mechanic-Proof MagSafe Breakaway

Wiring the saddlebag lid pods resolves the quintessential operational requirement of daily riding and dealership maintenance: **Switched continuous power without battery anxiety coupled with 100% non-destructive saddlebag removal ("Mechanic Safety")**.

![OpenMotorBridge Saddlebag Cable Routing & MagSafe Breakaway Interface](../../images/cad/saddlebag_magsafe_wiring_cad.png)

*Figure 8.30b: CAD system architecture of the saddlebag cable routing with self-centering MagSafe breakaway interface (IP67). Depicted are the switched 5V power supply from the Central Box (KL15/UPS Buffering), the stationary frame dock (`009_magsafe_frame_dock.scad`) with PCBA 06 TVS protection, the non-destructive magnetic breakaway separation (~10-15 N) during bag detachment, the 100% zero-drill feedthrough on the forward bag wall (above the swingarm pivot) via OEM Ø 19.0 mm bore with split TPU grommet (`010_saddlebag_hole_grommet_split.scad`) and U-slotted tunnel-spacer ring (leaving saddlebag floor and walls 100% intact and unpierced), the zero-load ribbon cable routing along the check strap, and the Stage 2 strain relief at the lid dock ensuring 0 Newton dynamic load on USB-C Port B.*

1. **Intelligent Power Delivery & UPS Buffering via Central Box (Ignition KL15 / BQ24075 UPS):**
   * Saddlebag pods are fed over the **4-wire automotive bus (`VCC_BUS` 12V, `GND`, `USB_D+`, `USB_D-`)** from the Central Box beneath the seat; inside each pod, the local `SW3516P` buck stage on `PCBA 03` generates clean 5V/9V/12V/20V USB-PD (up to 30W) and regulated 5V for the intercom and cold-start actuators.
   * **Ignition-Switched Wake-Up & Cold-Crank Buffering:** The Central Box senses switched 12V (KL15). The integrated **LiPo UPS (BQ24075)** buffers the logic and USB hubs seamlessly in $< 10\,\mu\text{s}$ during severe starter crank dips (down to 6.5V)--Central Box, pods, and transceivers never reboot during engine start.
   * **Automated OEM Headset Cold-Boot:** The `AO3400A` MOSFET array on `PCBA 03` drives the universal cold-start actuators (`012_universal_actuator_slide_bracket.scad`) for 2.0 s automatically upon ignition ON.
2. **Mechanic-Proof 4-Pin Magnetic Breakaway Coupling (IP67 COTS):**
   * During routine service (tires, brakes, belt tensioning), dealership technicians unbolt the saddlebags and lift them off in seconds without checking for aftermarket wiring. A rigid plug would shear or tear immediately.
   * The **4-pin IP67 magnetic coupling with N52 neodymium magnets and gold-plated pogo pins** releases cleanly at approx. $10\dots 15\,\text{N}$ axial tension with **zero mechanical damage**.
   * Re-installing the saddlebag pulls the coupling self-centering back together with a magnetic snap (*"Klack"*), instantly restoring power and USB.
3. **Two-Zone Cable Architecture (Automotive Bus):**
   * **Zone 1 (External Bike Chassis):** Heavy-duty 4-wire automotive cable ($4 \times 0.34\,\text{mm}^2$ FLRY-B) from Central Box (16-Pin Automotive Header Branches 2 & 3) to the frame dock.
   * **Zone 2 (Inside Saddlebag):** Flexible 4-wire ribbon harness running in the dry interior, taking zero luggage space.
4. **Direct Connection to Pod Headers:**
   * The internal saddlebag cable routes along the textile check strap straight into the pod base, connecting directly to `PCBA 03`--zero redundant adapter boards or intermediate solder joints inside the bag.
5. **100% Zero-Drill Feedthrough & Two-Stage Strain Relief ([`010_saddlebag_hole_grommet_split.scad`](../../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad)):**
   * **Mounting Location (100% Drill-Free):** Cable routing utilizes the factory forward mounting bore on the saddlebag front wall (above the swingarm pivot, facing the frame). Neither the saddlebag floor nor the side walls are drilled (preserving resale value and avoiding stress cracks).
   * **Advantages over Floor Exit:**
     - **100% Spray & Dirt Protection:** Road spray and water puddle at the pannier floor. The forward mounting bore sits in the deep aerodynamic and splash-water shadow of the frame.
     - **Zero Abrasion on Ground Contact:** The bottom rubber cushions carry the entire dynamic luggage weight. The upper mounting stud carries zero vertical road impact weight.
   * **Stage 1 (OEM Ø 19.0 mm Bore, Split TPU Grommet & U-Tunnel Spacer Ring):**
     - *Pre-Assembled Connector Passage:* Removing the factory OEM solid rubber grommet exposes a bare through-hole of **$\varnothing 19.0\,\text{mm}$**. The pre-terminated OMB harness with connector plug (USB-C / JST-GH) glides through the bare opening with zero cutting, zero de-pinning, and zero soldering.
     - *Split TPU Grommet:* The two-piece EPDM/TPU grommet ([`010_saddlebag_hole_grommet_split.scad`](../../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad)) seals the $\varnothing 19\,\text{mm}$ wall bore with circumferential dual sealing lips (IP67). The offset cable conduit ($Y = 6.0\,\text{mm}$) preserves a solid elastomeric sealing bridge to the M8 steel sleeve bore ($Y = -2.0\,\text{mm}$).
     - *U-Tunnel Spacer Ring:* A C-slotted 4 mm PA12-CF/Alu spacer ring slides laterally over the cable beneath the OEM $\varnothing 25\,\text{mm}$ steel washer. It transfers 100% of the bolt's axial clamping force directly into the sleeve, allowing the cable to exit uncompressed through the 4 mm tunnel and the OEM lever knob to rotate 360° freely.
     - *Integrated Clamp Tower:* Anchors the cable securely against axial pull forces ($10\dots 15\,\text{N}$ magnetic breakaway tension).
   * **Stage 2 (Lid Dock 4-Wire Bus Snout):** Dedicated $\varnothing 4.4\,\text{mm}$ clamping channels and zip-tie ribs in the snout of [`saddlebag_lid_dock.scad`](../../../hardware/cad/scad/02_pod_base/saddlebag_lid_dock.scad) capture the 4-wire automotive bus cable vibration-free.
   * **Result:** Internal wiring and pod contacts experience strictly **0 Newton dynamic or static strain**.

#### 6.5.3 RF Physics: Why Saddlebag Lids Beat Bag Floors
Mounting in the lid provides a $> 25\,\text{cm}$ elevated ground clearance, line-of-sight radiation through composite bag lids, and complete isolation from road heat.

#### 6.5.4 The COTS 4-Pin Magnetic Frame Dock (`cots_magnetic_frame_dock.scad`) & Mounting Architecture

With the transition to the **pure 4-wire automotive bus architecture** (`VCC_BUS`, `GND`, `USB_D-`, `USB_D+`) and the deprecation of the proprietary `PCBA 06`, the saddlebag breakaway disconnect is realized via an industrial 4-pin COTS magnetic pogo-pin connector (HytePro M411 IP68 COTS) or a rugged circular disconnect.

> [!IMPORTANT]
> **Why the Legacy Frame Dock (`009_magsafe_frame_dock.scad`) is NOT Suitable for COTS Connectors:**
> * The legacy housing was custom-designed exclusively around `PCBA 06` ($28.0 \times 11.5\,\text{mm}$), featuring a central screw pillar passing directly through the PCB bore, an M8 rear socket, and a 5-pin Apple MagSafe cutout.
> * Modern COTS magnetic connectors do not use a PCB and have different dimensions ($12.4 \times 5.4\,\text{mm}$ face, $\varnothing 10\,\text{mm}$ body).
> * Two proven mounting concepts are provided:
>   1. **Concept A: Inline Floating Breakaway Harness (Standard for Adventure & Touring):** Flying magnetic pogo coupler sealed with polyolefin 3:1 adhesive heat shrink and secured with an EPDM frame clip. Tool-free release at $10\dots 15\,\text{N}$ axial pull.
>   2. **Concept B: Dedicated COTS Frame Dock ([`cots_magnetic_frame_dock.scad`](../../../hardware/cad/scad/02_pod_base/parts/cots_magnetic_frame_dock.scad)):** Rigid MJF PA12 clamp on the $\varnothing 25.4\dots 28.6\,\text{mm}$ ($1"\dots 1.125"$) frame tube beneath the seat, featuring a positive retaining shoulder to absorb the $10\dots 15\,\text{N}$ pull force and integrated captive nut pockets.

---

### 6.6 Decoupled License Plate Radar Bracket & Legal Compliance

![Decoupled License Plate Radar Bracket CAD](../../images/cad/radar_license_plate_bracket_cad.png)

*Figure 8.32: 3D CAD model of the decoupled license plate radar bracket with M6 clamping, M5 swivel hinge, bionic 36-tooth Hirth rosette, and concealed rear M8 cable channel.*

* **Legal Compliance (§ 10 Para. 6 FZV / ECE R138):**
  The license plate must remain fully visible from above at a vertical angle of at least $+30^\circ$. Suspending the radar directly below the plate preserves $100\%$ visibility of registration seals.
* **Heavy-Duty Center-of-Gravity Swivel Tilt Cradle (`radar_swivel_tilt_cradle.scad`):**
  * **Why Rigid Mounting Fails in Practice:** License plate bracket angles vary widely across motorcycle models ($20^\circ$ to $> 45^\circ$). Furthermore, rear suspension compression varies based on rider weight, baggage, and pillion passenger. A 77-GHz radar sensor with $90\,\text{m}$ detection range requires precise horizontal beam alignment ($\pm 2^\circ$). Rigid mounting without pitch tilt adjustment is practically non-viable.
  * **Bolted Enclosure + Actioncam Swivel Joint:** The $\approx 180\,\text{g}$ Radar 2.0 housing is bolted from behind using two DIN 912 M4 $\times$ 12 mm steel screws directly into internal captive DIN 934 M4 nuts in the rear wall of the housing, clamping into [`radar_swivel_tilt_cradle.scad`](../../../hardware/cad/scad/02_pod_base/radar_swivel_tilt_cradle.scad). Solid shear register bosses absorb all dynamic impact loads.
  * **Positive Form-Fit Locking at Center of Gravity ($Z = 0$):** A 6.0 mm wide GoPro/Actioncam tongue on the cradle features dual 36-tooth radial Hirth rosettes ($10^\circ$ positive indexing) mating into the 7.0 mm clevis fork of the license plate bracket. A single through-bolt (DIN 912 M5 with DIN 934 nut) locks the elevation angle securely against 25g road shocks.
  * **Road Shock & Pothole Immunity:** Although the cradle adds $\approx 18\,\text{mm}$ of depth, suspending the radar at its center of mass completely prevents fatigue fractures and lost radar boxes.
* **Rear-Wheel Spray & Water Protection Architecture:**
  * **Monolithic Roost Deflector Shroud:** An aerodynamic PA12 shroud is molded directly in front of the bottom M8 cable gland on [`radar_mr20_housing.scad`](../../../hardware/cad/scad/05_accessories/radar_mr20_housing.scad), deflecting high-velocity water roost and gravel thrown by the rear tire.
  * **IP68/IP69K EPDM O-Ring Chamber:** An enclosed $\varnothing 11.5 \times 2.2\,\text{mm}$ sealing chamber captures the gland O-ring with 100% radial confinement.
  * **Internal JST-JWPF 2-Pin Waterproof Connector:** The FLRY-B harness terminates in a submersible silicone-sealed JST-JWPF connector inside the housing.
  * **Spine Cable Conduit & Drip Loop:** The cable runs down the protected rear channel of the bracket spine and loops upward into the bottom gland, allowing water to drip off safely.

![Radar 2.0 Full Assembly at License Plate Bracket](../../images/cad/radar_tilt_mount_assembly_cad.png)

*Figure 8.32b: 3D CAD view of the complete Radar 2.0 assembly (`radar_tilt_mount_assembly_cad.png`). The Radar 2.0 housing is suspended below the license plate bracket via the heavy-duty swivel tilt cradle.*

![Radar 2.0 Heavy-Duty Cradle Rear View](../../images/cad/radar_tilt_mount_assembly_rear_cad.png)

*Figure 8.32c: 3D CAD rear isometric view of the swivel tilt cradle (`radar_tilt_mount_assembly_rear_cad.png`), showing the 2x M4 housing bolting, 36-tooth Hirth rosette, and M5 clamping bolt.*

---

### 6.7 Custom Bikes & Bobbers: Stealth Center Under-Fender Mount vs. Side License Plate Bracket

![Stealth Center Under-Fender Radar Mount CAD](../../images/cad/radar_center_underfender_mount_cad.png)

*Figure 8.33: 3D CAD model of the Stealth Center Under-Fender Mount (`radar_center_underfender_mount.scad`). Visible: curved base flange saddle plate ($R = 210\,\text{mm}$), lower drop neck ($Z_{\text{drop}} = 46\,\text{mm}$), forward-facing $42\,\text{mm}$ roost deflector shield against high-speed rear tire spray, ultra-compact clevis with radial 36-tooth Hirth rosettes ($10^\circ$ indexing), DIN 934 M5 nut pocket, and concealed M8 cable pass-through.*

![Stealth Center Under-Fender Mount Assembly CAD](../../images/cad/radar_underfender_assembly_cad.png)

*Figure 8.33-B: 3D CAD assembly view of the Stealth Under-Fender Mount installation. Visible: rear fender sheet segment, underfender mount with integrated roost deflector shield, bolted 2x M4 heavy-duty swivel tilt cradle (`radar_swivel_tilt_cradle.scad`), M5 clamping hardware with DIN 934 captive nut, and weather-sealed Radar 2.0 housing (`radar_mr20_housing.scad`).*

#### 6.7.1 Why Side-Mounted Radar Is Inherently Hazardous (The 3 Critical Flaws)
1. Asymmetric detection blind spots on the offside.
2. Severe lean-angle ground dip (multipath reflections and false alarms in left-hand turns).
3. Extreme vibration amplification on long unsprung bracket arms ($25\,g$ shocks).

#### 6.7.2 OpenMotorBridge Architecture: Rigid Centerline Alignment & Stealth Under-Fender Mount
The radar is strictly centered on the vehicle longitudinal symmetry axis and attached to the sprung chassis:
1. **Seamless Stealth Aesthetic:** Tucked directly under the trailing edge of the rear fender, keeping the wide rear tire 100% visible and unencumbered.
2. **Sprung Mass Vibration Damping:** Reduces road impacts from $25\,g$ down to $2\dots 4\,g$.
3. **Engineered Drop ($Z_{\text{drop}} = 46.0\,\text{mm}$):** Leaves $10.5\,\text{mm}$ clearance to the fender arch, enabling $\pm 20^\circ$ elevation leveling for lowered bobbers or varied spring preload.
4. **Integrated Roost Deflector Shield:** A monolithic $42\,\text{mm}$ wide apron deflector protects the pivot joint, cradle, and bottom M8 cable gland against high-velocity tire spray and mud.
5. **Formschluss Hirth Joint & Universal M4 Cradle (100% Soldering-Iron Free):** Mates with `radar_swivel_tilt_cradle.scad` via dual 36-tooth radial Hirth rosettes ($10^\circ$ indexing), clamping into internal DIN 934 captive nuts inside the radar housing.
6. **Flexible Installation:** Supports both 3M VHB 5952 adhesive tape (for pristine show-bike fenders) and 2x M4/M5 countersunk screws ($26\,\text{mm}$ pitch).
7. **Concealed Cable Routing:** Internal $\varnothing 6.0\,\text{mm}$ conduit routes the M8 cable into the fender under-belly channel directly forward to the central box.

---

### 6.8 Support Vehicle, Van & Rally Kit (Reference Kit 5: Car Support Kit)

For professional deployment in support vehicles (sweep vans on guided motorcycle tours, breakdown service vehicles, organizer vans on Alpine passes) and automotive convoys (e.g., sports car rallies), **Reference Kit 5** constitutes an autonomous fleet management setup. It enables real-time monitoring of all participating motorcycles via the 868 MHz LoRa mesh without requiring cellular reception or cloud services.

Mechanically and ergonomically, the Car Support Kit relies on well-engineered, non-destructive components:
1. The **Universal Sun Visor Clip for Pods 1 & 2 (2x)** ([`car_sun_visor_pod_clip.scad`](../../../hardware/cad/scad/05_accessories/car_sun_visor_pod_clip.scad) / [`car_sun_visor_pod_clip.stl`](../../../hardware/cad/stl/05_accessories/car_sun_visor_pod_clip.stl)) providing unobstructed forward RF radiation through the front windshield glass.
2. The compact **Glovebox / Center Console Hub (`PCBA 05B`)** in the center console / armrest storage bin with a $75\,\text{cm}$ drag-chain jacket cable routing to the Front Node under the driver seat.
3. The **Under-Seat Mounting Architecture** with the Front Node under the driver seat and the Central Box under the passenger seat, delivering thermal protection and cross-free cable routing.
4. The **External 868 MHz Magnetic Mount Roof Antenna** with $2.5\,\text{m}$ RG-174 coaxial cable for omnidirectional $360^\circ$ line-of-sight range ($15\dots 25\,\text{km}$) to the motorcycle group.
5. The remote **SAM-M10Q Multi-GNSS Puck** mounted near the base of the windshield / A-pillar.

---

#### 6.8.1 Universal Sun Visor Clip for Pod 1 & Pod 2 (`car_sun_visor_pod_clip.scad`)

Modern passenger cars (wagons, SUVs, sedans, vans) rarely feature rigid rear parcel shelves, and their closed metal bodywork attenuates RF signals like a Faraday cage. The Car Support Kit deploys **two identical universal clips** on both sun visors:
* **Driver Sun Visor:** Holds **Pod 1** (e.g., Sena SPIDER X Slim or OMM 2.4 GHz Transceiver).
* **Passenger Sun Visor:** Holds **Pod 2** (e.g., Cardo Packtalk Edge or Midland PMR446).

```text
OPERATING MODES OF THE CAR SUPPORT KIT:
* Mode A (Sweep / Chase Vehicle for Motorcycle Group):
  - Driver Sun Visor: Pod 1 with Sena SPIDER X Slim (Mesh 3.0 / 2.0 Channels 1-9)
  - Passenger Sun Visor: Pod 2 with Cardo Packtalk Edge (DMC Gen 2 Group)
  - Grants tour guides and sweep drivers simultaneous voice communications into both intercom worlds!
* Mode B (Pure Automobile Convoy / Sports Car Rally):
  - Driver Sun Visor: Pod 1 with OMM 2.4 GHz Transceiver (Channel-hopping Mesh)
  - Passenger Sun Visor: Pod 2 with Midland PMR446 (Civilian radio / analog fallback)
```

![Universal Sun Visor Clip for Pods 1 & 2 Dual View](../../images/cad/car_sun_visor_pod3_clip_cad.png)

*Figure 8.33b: 3D CAD dual-perspective view of the Universal Sun Visor Clip for Pods 1 & 2 (`car_sun_visor_pod_clip.scad`). Right: Upper Pod docking cradle ($139 \times 73\,\text{mm}$) with lateral retention walls, corner spherical snap detents for positive vibration-proof retention, and forward cable exit channel. Left: Underside view depicting the solid U-channel bridge, compliant spring clamp tongue (14.5 mm rest gap for 14-22 mm visor thickness), transverse non-marring grip ribs, and 30° flared lead-in lip.*

* **Strict Separation of Docking Cavity and Clamp Tongue (100% Unobstructed Cavity):**
  * In the final geometry, the compliant spring clamp tongue is located strictly on the **exterior underside** ($Z \le 0$).
  * The upper receiving bed for Pod 1 or Pod 2 is 100% open and unobstructed. The pod presses into the cradle from above and locks securely into the lateral retaining lips and snap detents.
* **Universal Fit for All Automobile Sun Visors ($14\dots 22\,\text{mm}$):**
  * Printed in ductile PETG or tough PA12-MJF, the clamping tongue provides a $58\,\text{mm}$ reach and $42\,\text{mm}$ width.
  * A flared $30^\circ$ lead-in lip permits effortless one-handed sliding onto the visor without tools or paint risk.
  * Three rounded grip ridges guarantee zero slippage under chassis vibration without damaging delicate leather or fabric upholstery.
* **Hemispherical RF Line-of-Sight ($180^\circ$ Forward & Up):**
  * Stationed at the upper windshield margin, the mesh and Bluetooth antennas transmit unobstructed through windshield glass forward and upward.
  * Zero attenuation or reflections from metal roof skins or roof racks.
* **Stealth Anti-Theft Profile:**
  * Viewed from outside through tinted automotive glass, the clip and docked pod resemble a standard toll transponder (Telepass / FasTrak) or factory garage door opener, offering zero temptation to opportunistic thieves.

---

#### 6.8.2 Front Node & Central Box Mounting in Cars (The v10.0 All-in-One Core Unit)

In v10.0, the previous constraint requiring the Central Box and Front Node to be split between the driver and passenger seats is completely eliminated:  
Since Ultra-Wideband (UWB) is replaced by the wired 4-wire Automotive USB-PD bus, **zero near-field RF de-sensing exists**. In support vehicles, chase vans, and passenger cars, the Central Box (`PCBA 01`) and Front Node (`PCBA 05`) are now co-located into a **compact, unified "All-in-One Car Support Core Unit"**!

> [!NOTE]
> **Why the Dashboard Stays Clear, but Both Modules Unite:**
> 1. **Thermal Protection ($< 35\,^\circ\text{C}$):** Dashboard surfaces behind the windshield reach $85\dots 95\,^\circ\text{C}$ in summer sun. The unified Core Unit is placed in the cool footwell under the passenger seat or inside the center console tunnel.
> 2. **Single 12V Power Connection:** A single 12V automotive power lead feeds both boards (auxiliary cigarette socket or fuse tap). No messy Y-cable splitters running between seats!
> 3. **Direct Bus:** The 4-wire connection between Central Box and Front Node shrinks to an ultra-short $10\,\text{cm}$ internal patch lead.

```
            v10.0 CAR ALL-IN-ONE CORE UNIT & SATELLITE TOPOLOGY
+-----------------------------------------------------------------------------------------+
| WINDSHIELD BASE / A-PILLAR:                    SUN VISORS:                              |
| [ SAM-M10Q GPS Puck at Windshield Base ]       [ Pod 1 (Driver) & Pod 2 (Passenger) ]   |
| (Clear line-of-sight in toll aperture)         (2.4 GHz radiates unobstructed forward)  |
+-----------------------------------------------------------------------------------------+
       ^                                                        ^
       | Thin I2C Sensor Cable                                  | 2x 4-Wire USB-PD Leads
+---------------------------------------------------------------+-------------------------+
| UNDER PASSENGER SEAT OR INSIDE CENTER CONSOLE:                                          |
| [ UNIFIED CAR SUPPORT CORE UNIT (PCBA 01 + PCBA 05) ]                                   |
| * Central Box (ESP32-S31 AI Host, 3x FSC-BT802 Audio, SX1262 LoRa SOS, LiPo UPS)         |
| * Front Node (Automotive USB Hub, 20W PD Ottocast Bypass, Cockpit Audio Routing)       |
| * Internal 10 cm 4-Wire Bus (USB-PD / USB 2.0); unified 12V vehicle power feed          |
| * SMA Output: 2.5 m RG-174 coaxial cable to rear 868 MHz magnetic roof antenna         |
+-----------------------------------------------------------------------------------------+
       |
       v 75 cm shielded cable
+-----------------------------------------------------------------------------------------+
| CENTER CONSOLE / ARMREST (The Single Visible Touchpoint):                               |
| [ COCKPIT CONTROLS & AAWIRELESS / CARPLAY CLEAN POWER-INJECTION ]                       |
| * [ HOST ]: USB cable to factory radio (pure high-speed data D+/D-, VBUS blocked)       |
| * [ DONGLE 5V/3A ]: AAWireless / Ottocast / Carlinkit with clean 5V 3A (zero crashes!)  |
| * [ PHONE 20W ]: USB-PD Fast-Charge cable for smartphone                                |
| * [ BTN_PTT ]: Tactile switch mounted on gear shift lever or handbrake                  |
+-----------------------------------------------------------------------------------------+
```

1. **Advantages of the Unified Core Unit:**
   * **10-Minute Rapid Setup:** The entire system deploys in any support van, rental car, or sweep vehicle in under 10 minutes without tools.
   * **Radial Clean Wiring:** All harnesses radiate from a single hidden location (up to roof/windshield, forward to center console, up to sun visors).
   * **Optimal Thermal Protection:** Under the passenger seat is the coolest cabin spot--shielded from direct sunlight and constantly cooled by footwell AC vents, preserving the 2,200 mAh LiPo UPS battery.
   * **Rock-Solid AAWireless / CarPlay Power-Bypass:** The internal 12V switching buck delivers clean, stable $5\,\text{V}\,/\,3\,\text{A}$ ($15\,\text{W}$) power directly to the AAWireless / Ottocast adapter. The pure data cable (`D+`, `D-`, `GND` with isolated `VBUS`) feeds into the car's OEM Media USB socket, completely eliminating brownouts and bootloops caused by weak factory $500\,\text{mA}$ car USB ports!

---

#### 6.8.3 RF Architecture in Car Kit: External Magnetic Roof Antenna as Default

Inside a car cabin, the steel chassis (Faraday cage) attenuates RF transmissions by $20\dots 30\,\text{dB}$. An internal LoRa antenna under the seat achieves an effective range of only $500\dots 1,000\,\text{m}$--on guided motorcycle tours or rallies, the chase vehicle drops communication behind the first ridge.

Therefore, **Reference Kit 5 (Car Support Kit)** includes the **external magnetic roof antenna as standard equipment (Default)**:
1. **Rear SMA Port on Central Box:** The $0.4\,\text{mm}$ knockout membrane on the rear of the Central Box is punched out and fitted with an IP67 SMA bulkhead connector linked to `ANT1` on `PCBA 01`.
2. **Compact 868 MHz Magnetic Mount on Vehicle Roof:**
   - A rubberized mini-magnetic base ($\varnothing 30\,\text{mm}$) with an $8\,\text{cm}$ flexible stainless steel whip adheres scratch-free to the roof.
   - The entire vehicle roof serves as a large metallic ground plane ($+3\,\text{dBi}$ gain, $360^\circ$ omnidirectional radiation).
   - Delivers **$15\dots 25\,\text{km}$ true LoRa range** to the motorcycle group--even across alpine passes!
3. **Weatherproof Cable Pass-Through:**
   - The $2.5\,\text{m}$ long, $2.8\,\text{mm}$ thin RG-174 coaxial cable routes concealed under interior carpet and through the rubber weatherstrip of the rear tailgate or door. The seal compresses around the cable without leaks or wind noise.

---

#### 6.8.4 Telemetry: Autonomous Bluetooth OBD2 Coupling vs. Hardwired CAN

For vehicle telemetry (speed, RPM, fuel level, coolant temperature per ISO 15765-4), the system supports dual operation:
1. **Hardwired 90° Flat Cable to Central Box / Core Unit (Affordable, Robust & Pedal-Safe):**
   - An ultra-flat, $80\,\text{cm}$ right-angle cable ([`cable_obd2_flat_jwpf_3p`](../../../data/bom_parts.json)) protrudes merely $10\,\text{mm}$ from the OBD2 port, routing CAN lines (Pin 6 CAN_H, Pin 14 CAN_L, Pin 4/5 GND) safely behind rocker trim and floor carpet directly to the Central Box at the driver/passenger seat base.
   - **Advantage:** No expensive dongle required, zero wireless dropouts, and zero foot/clutch interference while driving.
2. **Wireless BLE Dongle (Rapid Swap / Rental Cars):**
   - Suitable when the diagnostic port is in an unencumbered position (e.g. glove compartment or center console) or no wiring is desired. The Central Box acts as the autonomous BLE Master, pairing automatically with an off-the-shelf *vGate iCar Pro BLE 4.0* or *OBDLink CX*. (Pro-tip: If a bulky 7.5 cm BT dongle conflicts with the clutch pedal, a flat 10 cm ribbon extension allows tucking the dongle behind knee bolster trim).
3. **Live Fleet Mesh Broadcasting:**
   - Vehicle telemetry is automatically multiplexed into the 25-byte OMM radar packets, keeping the motorcycle convoy informed of the chase vehicle's location and fuel status in real time.

---

---

## 2. CAD File Structure & OpenSCAD Parametric Library (v10.0 STL Library)

The OpenMotorBridge CAD repository (`hardware/cad/scad/` and `hardware/cad/stl/`) follows the **v10.0 Monocoque & Standardized Node Architecture** and is compiled automatically via [`hardware/scripts/build_cad_from_openscad.py`](../../../hardware/scripts/build_cad_from_openscad.py) (`python3 tools/render_all_cad.py`):

* **`00_common/` & `00_common/dummies/`**: Global parametric dimensional kernel (`parameters.scad`, `screw_bosses.scad`) and 1:1 3D inspection dummies for all PCBs (`PCBA 01`, `PCBA 03`, `PCBA 05`, `PCBA 09`, `PCBA 10`), the 2,200 mAh flat LiPo battery, M8 connectors, and commercial OEM intercoms (Cardo Packtalk Edge, Sena Spider X Slim).
* **Root Directories (`01_main_box/`, `02_pod_base/`, `03_pod_cartridges/`, `04_front_node/`, `05_accessories/`)**: Contain **directly 3D-printable production STLs** (100% single-manifold, watertight, soldering-iron-free DIN 934 hex nut pockets or screwless v10.0 Dual-Rail Monocoque slide-in parts).
* **Subdirectories (`parts/` in SCAD tree and `components/` in STL tree)**: Contain all isolated CSG subcomponents, uncut base bodies, sealing tools, dovetail/Hirth locks, and exported 3D inspection dummies for clearance verification, exploded views, and custom vehicle adaptations.

### 9.1 Ready-to-Print Production STLs (Root Folders)

| Assembly | Component / Function | Ready-to-Print STL (`hardware/cad/stl/`) | Parametric OpenSCAD Source (`hardware/cad/scad/`) |
| :--- | :--- | :--- | :--- |
| **Central Box (`PCBA 01`)** | Monolithic Dual-Rail Monocoque Tub (Type A, $110 \times 74 \times 38\,\text{mm}$) with 4x M4 silentblock ears | [`01_main_box/000_monocoque_tub.stl`](../../../hardware/cad/stl/01_main_box/000_monocoque_tub.stl) (`main_box_lower_case.stl`) | [`01_main_box/00_lower_deck.scad`](../../../hardware/cad/scad/01_main_box/00_lower_deck.scad) (`parts/000_monocoque_tub.scad`) |
| **Central Box (`PCBA 01`)** | Tool-less Slide-In Tray (Rail 1: 2,200 mAh LiPo cradle & FXP895/FXP73 antenna nests) | [`01_main_box/010_slide_tray.stl`](../../../hardware/cad/stl/01_main_box/010_slide_tray.stl) (`main_box_mid_tray.stl`) | [`01_main_box/01_upper_deck.scad`](../../../hardware/cad/scad/01_main_box/01_upper_deck.scad) (`parts/010_slide_tray.scad`) |
| **Central Box (`PCBA 01`)** | L-Slide Lid with wedge lock, Gore vent & Slam-to-Shut rear wall (Rail 2) | [`01_main_box/020_slide_lid.stl`](../../../hardware/cad/stl/01_main_box/020_slide_lid.stl) (`main_box_lid.stl`) | [`01_main_box/02_colsure.scad`](../../../hardware/cad/scad/01_main_box/02_colsure.scad) (`parts/020_slide_lid.scad`) |
| **Central Box (`PCBA 01`)** | Optional Battery Retention Bridge & Coax Routing Guide | [`01_main_box/main_box_battery_bridge.stl`](../../../hardware/cad/stl/01_main_box/main_box_battery_bridge.stl) | [`01_main_box/parts/013_battery_antenna_bridge.scad`](../../../hardware/cad/scad/01_main_box/parts/013_battery_antenna_bridge.scad) |
| **Satellite Pod (`PCBA 03`)** | Monolithic Monocoque Tub (Type B, $150 \times 70 \times 38\,\text{mm}$) with C-groove rails (`Rail 1` & `Rail 2`) and fixed $14\,\text{mm}$ rear wall with optional SMA knockout | [`02_pod_base/002_pod_housing_base.stl`](../../../hardware/cad/stl/02_pod_base/002_pod_housing_base.stl) (`015_pod_monocoque_tub.stl`) | [`02_pod_base/parts/015_pod_monocoque_tub.scad`](../../../hardware/cad/scad/02_pod_base/parts/015_pod_monocoque_tub.scad) |
| **Satellite Pod (`PCBA 03`)** | Seated TPU/PA12 Intermediate Dry-Flap Splash Shield ($48 \times 56\,\text{mm}$ on $Z = 14.5\,\text{mm}$ step) | [`02_pod_base/014_pod_dry_flap.stl`](../../../hardware/cad/stl/02_pod_base/014_pod_dry_flap.stl) (`pod_dry_flap.stl`) | [`02_pod_base/parts/014_pod_dry_flap.scad`](../../../hardware/cad/scad/02_pod_base/parts/014_pod_dry_flap.scad) |
| **Satellite Pod (`PCBA 03`)** | L-Slide-In Lid with integrated FOB magnetic latch, downward-gripping PA12 plastic claws ("Plastikkrallen") & Slam-to-Shut rear wall (`Rail 2`) | [`02_pod_base/021_pod_slide_lid.stl`](../../../hardware/cad/stl/02_pod_base/021_pod_slide_lid.stl) (`013_pod_slide_lid.stl`) | [`02_pod_base/parts/013_pod_slide_lid.scad`](../../../hardware/cad/scad/02_pod_base/parts/013_pod_slide_lid.scad) |
| **Satellite Pod (`PCBA 03`)** | Universal Dual-Carriage Actuator Slide Bracket (wall-guided in `Rail 1` at $Z = 21.5\dots 24.5\,\text{mm}$, 15–85 mm span for `JF-0530B`) | [`02_pod_base/012_universal_actuator_slide_bracket.stl`](../../../hardware/cad/stl/02_pod_base/012_universal_actuator_slide_bracket.stl) | [`02_pod_base/parts/012_universal_actuator_slide_bracket.scad`](../../../hardware/cad/scad/02_pod_base/parts/012_universal_actuator_slide_bracket.scad) |
| **Satellite Pod (`PCBA 03`)** | Split Zero-Drill TPU Saddlebag Grommet (Ø 19 mm OEM bore) | [`02_pod_base/010_saddlebag_hole_grommet_split.stl`](../../../hardware/cad/stl/02_pod_base/010_saddlebag_hole_grommet_split.stl) | [`02_pod_base/parts/010_saddlebag_hole_grommet_split.scad`](../../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad) |
| **Adventure Radar** | Luggage bridge radar mount base & clamp cap (Ø 18 mm tube) | [`02_pod_base/adventure_rack_radar_mount.stl`](../../../hardware/cad/stl/02_pod_base/adventure_rack_radar_mount.stl) / [`adventure_rack_radar_clamp_cap.stl`](../../../hardware/cad/stl/02_pod_base/adventure_rack_radar_clamp_cap.stl) | [`02_pod_base/adventure_rack_radar_mount.scad`](../../../hardware/cad/scad/02_pod_base/adventure_rack_radar_mount.scad) |
| **Adventure Tail** | Luggage bridge tail mount base & aerodynamic cowl | [`02_pod_base/adventure_rack_tail_mount_base.stl`](../../../hardware/cad/stl/02_pod_base/adventure_rack_tail_mount_base.stl) / [`adventure_rack_tail_cowl.stl`](../../../hardware/cad/stl/02_pod_base/adventure_rack_tail_cowl.stl) | [`02_pod_base/adventure_rack_tail_mount.scad`](../../../hardware/cad/scad/02_pod_base/adventure_rack_tail_mount.scad) |
| **Adventure Pods 1/2** | GS Transition Dock Base Cradle & Bodywork Cowl | [`02_pod_base/adventure_transition_dock_base.stl`](../../../hardware/cad/stl/02_pod_base/adventure_transition_dock_base.stl) / [`adventure_transition_dock_lid.stl`](../../../hardware/cad/stl/02_pod_base/adventure_transition_dock_lid.stl) | [`02_pod_base/adventure_transition_dock.scad`](../../../hardware/cad/scad/02_pod_base/adventure_transition_dock.scad) |
| **Adventure-Kit** | Under-seat saddle bridge rail (Left-right cross rail) | [`02_pod_base/adventure_underseat_cross_rail.stl`](../../../hardware/cad/stl/02_pod_base/adventure_underseat_cross_rail.stl) | [`02_pod_base/adventure_underseat_cross_rail.scad`](../../../hardware/cad/scad/02_pod_base/adventure_underseat_cross_rail.scad) |
| **Adventure Pods 1/2** | GSA Heavy-Duty Cage Dock Body & Clamp Cap (Ø 18 mm tube) | [`02_pod_base/adventure_gsa_cage_dock_body.stl`](../../../hardware/cad/stl/02_pod_base/adventure_gsa_cage_dock_body.stl) / [`adventure_gsa_clamp_cap.stl`](../../../hardware/cad/stl/02_pod_base/adventure_gsa_clamp_cap.stl) | [`02_pod_base/adventure_gsa_cage_dock.scad`](../../../hardware/cad/scad/02_pod_base/adventure_gsa_cage_dock.scad) |
| **Adventure Pods 1/2** | GSA Pannier Rack Clamp Base & Cap (Minimal Option) | [`02_pod_base/adventure_pannier_rack_clamp_base.stl`](../../../hardware/cad/stl/02_pod_base/adventure_pannier_rack_clamp_base.stl) / [`adventure_pannier_rack_clamp_cap.stl`](../../../hardware/cad/stl/02_pod_base/adventure_pannier_rack_clamp_cap.stl) | [`02_pod_base/adventure_pannier_rack_clamp.scad`](../../../hardware/cad/scad/02_pod_base/adventure_pannier_rack_clamp.scad) |
| **Frame Dock** | COTS 2-Pin Magnetic Frame Dock Base & Tube Clamp (PCB-free) | [`02_pod_base/cots_magnetic_frame_dock.stl`](../../../hardware/cad/stl/02_pod_base/cots_magnetic_frame_dock.stl) | [`02_pod_base/parts/cots_magnetic_frame_dock.scad`](../../../hardware/cad/scad/02_pod_base/parts/cots_magnetic_frame_dock.scad) |
| **Saddlebag & Tail Docks** | Harley One-Touch Saddlebag Lid Dock, Touring Fender Console & CVO ST Docks | [`02_pod_base/saddlebag_lid_dock.stl`](../../../hardware/cad/stl/02_pod_base/saddlebag_lid_dock.stl), [`pod3_touring_fender_console.stl`](../../../hardware/cad/stl/02_pod_base/pod3_touring_fender_console.stl), [`cvo_st_undercowl_skeleton_dock.stl`](../../../hardware/cad/stl/02_pod_base/cvo_st_undercowl_skeleton_dock.stl), [`cvo_st_telemetry_fin.stl`](../../../hardware/cad/stl/02_pod_base/cvo_st_telemetry_fin.stl) | `02_pod_base/*.scad` |
| **Radar Mounts & Swivel** | License-Plate Bracket, Under-Fender Mount, Heavy-Duty Swivel Cradle & Varia Lock Dock | [`02_pod_base/radar_license_plate_bracket.stl`](../../../hardware/cad/stl/02_pod_base/radar_license_plate_bracket.stl), [`radar_center_underfender_mount.stl`](../../../hardware/cad/stl/02_pod_base/radar_center_underfender_mount.stl), [`radar_swivel_tilt_cradle.stl`](../../../hardware/cad/stl/02_pod_base/radar_swivel_tilt_cradle.stl), [`radar_varia_gopro_lock_dock.stl`](../../../hardware/cad/stl/02_pod_base/radar_varia_gopro_lock_dock.stl) | `02_pod_base/radar_*.scad` |
| **Pod Cartridges (`PCBA 03`)** | Cartridge Base Sled, Universal Actuator Rails, Magnetic Latch & Inserts (Sena, Cardo, OMM UCS, Blind) | [`03_pod_cartridges/cartridge_base_sled.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_base_sled.stl), [`cartridge_universal_actuator_rails.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_universal_actuator_rails.stl), [`cartridge_magnetic_lock_latch.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_magnetic_lock_latch.stl), [`cartridge_insert_sena.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_insert_sena.stl), [`cartridge_insert_cardo.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_insert_cardo.stl), [`cartridge_insert_omm_ucs.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_insert_omm_ucs.stl), [`cartridge_insert_blindkassette.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_insert_blindkassette.stl), [`cartridge_antenna_bracket_omm.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_antenna_bracket_omm.stl) | `03_pod_cartridges/*.scad` & `parts/*.scad` |
| **OMM UCS Module (`PCBA 09/10`)** | 3-Piece ECE 22.06 Universal Tri-Band OMM UCS Enclosure ($68 \times 36 \times 16.0\,\text{mm}$ for 1000 mAh LiPo: Top Shell $5.5\,\text{mm}$, Bottom Shell $10.5\,\text{mm}$, Silicone Keypad) | [`03_pod_cartridges/omm_ucs_top_shell.stl`](../../../hardware/cad/stl/03_pod_cartridges/omm_ucs_top_shell.stl), [`omm_ucs_bottom_shell.stl`](../../../hardware/cad/stl/03_pod_cartridges/omm_ucs_bottom_shell.stl), [`omm_ucs_silicone_keypad.stl`](../../../hardware/cad/stl/03_pod_cartridges/omm_ucs_silicone_keypad.stl) | `03_pod_cartridges/parts/omm_ucs_*.scad` |
| **Front Node (`PCBA 05`)** | Monolithic Monocoque Tub (Type C, $98 \times 68 \times 22\,\text{mm}$) with 4-in-1 floor & acoustic vent | [`04_front_node/001_front_node_monocoque_tub.stl`](../../../hardware/cad/stl/04_front_node/001_front_node_monocoque_tub.stl) (`front_node_lower_tub.stl`) | [`04_front_node/00_front_node_tub.scad`](../../../hardware/cad/scad/04_front_node/00_front_node_tub.scad) |
| **Front Node (`PCBA 05`)** | L-Slide Lid with wedge lock, Slam-to-Shut latches, 2.4/5 GHz antenna clips & puck snap dock | [`04_front_node/020_front_node_slide_lid.stl`](../../../hardware/cad/stl/04_front_node/020_front_node_slide_lid.stl) (`front_node_upper_lid.stl`) | [`04_front_node/01_front_node_lid.scad`](../../../hardware/cad/scad/04_front_node/01_front_node_lid.scad) |
| **Front Node (`PCBA 05`)** | EPDM/TPU Cable Glands Pair & TPU USB-C Sealing Plug | [`04_front_node/front_node_cable_glands_tpu.stl`](../../../hardware/cad/stl/04_front_node/front_node_cable_glands_tpu.stl), [`front_node_usbc_cap_tpu.stl`](../../../hardware/cad/stl/04_front_node/front_node_usbc_cap_tpu.stl) | [`04_front_node/02_front_node_cable_glands.scad`](../../../hardware/cad/scad/04_front_node/02_front_node_cable_glands.scad), [`03_front_node_usbc_plug.scad`](../../../hardware/cad/scad/04_front_node/03_front_node_usbc_plug.scad) |
| **Front Node (`PCBA 05`)** | Fairing Tube Clamp (Ø 12–22 mm, AMPS: Plate, Base & Cap) | [`04_front_node/front_node_fairing_tube_clamp.stl`](../../../hardware/cad/stl/04_front_node/front_node_fairing_tube_clamp.stl) (`_base.stl` / `_cap.stl`) | [`04_front_node/front_node_fairing_tube_clamp.scad`](../../../hardware/cad/scad/04_front_node/front_node_fairing_tube_clamp.scad) |
| **Glovebox Hub (`PCBA 05B`)** | Form-Fitting 5-Port USB-C Media & Power-Injection Hub ($82 \times 54 \times 15\,\text{mm}$ housing, PCB $50 \times 20\,\text{mm}$, `J1..J5`) | [`04_front_node/glovebox_power_injection_hub.stl`](../../../hardware/cad/stl/04_front_node/glovebox_power_injection_hub.stl) | [`04_front_node/glovebox_power_injection_hub.scad`](../../../hardware/cad/scad/04_front_node/glovebox_power_injection_hub.scad) |
| **Sensor Puck (`PCBA 05D`)** | Modular Snap-On Environmental Sensor Puck ($38 \times 38 \times 15\,\text{mm}$ snap base tailored to $34 \times 34\,\text{mm}$ PCBA 05D: Assembly, Bottom & Top Cap) | [`04_front_node/sensor_puck_environmental.stl`](../../../hardware/cad/stl/04_front_node/sensor_puck_environmental.stl), [`05_accessories/sensor_puck_bottom.stl`](../../../hardware/cad/stl/05_accessories/sensor_puck_bottom.stl), [`05_accessories/sensor_puck_top.stl`](../../../hardware/cad/stl/05_accessories/sensor_puck_top.stl) | [`04_front_node/parts/sensor_puck_environmental.scad`](../../../hardware/cad/scad/04_front_node/parts/sensor_puck_environmental.scad) |
| **Smart-Keyfob (`PCBA 07`)** | 4-Piece 2-in-1 LoRa Smart-Keyfob Housing (Type D: Lower Shell, Upper Shell, TPU Rim, Silicone Keypad) | [`05_accessories/smart_keyfob_lower_shell.stl`](../../../hardware/cad/stl/05_accessories/smart_keyfob_lower_shell.stl), [`smart_keyfob_upper_shell.stl`](../../../hardware/cad/stl/05_accessories/smart_keyfob_upper_shell.stl), [`smart_keyfob_tpu_rim.stl`](../../../hardware/cad/stl/05_accessories/smart_keyfob_tpu_rim.stl), [`smart_keyfob_silicone_keypad.stl`](../../../hardware/cad/stl/05_accessories/smart_keyfob_silicone_keypad.stl) | [`05_accessories/smart_keyfob_pager.scad`](../../../hardware/cad/scad/05_accessories/smart_keyfob_pager.scad) |
| **Mirror Pod (`PCBA 05C`)** | 100% Symmetrical 4-Piece Under-Perch Mirror Pod (Base, Cover, 45° Thumb Rocker, Angled TIR Prism) | [`05_accessories/under_perch_mirror_pod.stl`](../../../hardware/cad/stl/05_accessories/under_perch_mirror_pod.stl), [`under_perch_mirror_pod_base.stl`](../../../hardware/cad/stl/05_accessories/under_perch_mirror_pod_base.stl), [`under_perch_mirror_pod_cover.stl`](../../../hardware/cad/stl/05_accessories/under_perch_mirror_pod_cover.stl), [`under_perch_mirror_pod_button.stl`](../../../hardware/cad/stl/05_accessories/under_perch_mirror_pod_button.stl), [`under_perch_mirror_pod_lens.stl`](../../../hardware/cad/stl/05_accessories/under_perch_mirror_pod_lens.stl) | [`05_accessories/under_perch_mirror_pod.scad`](../../../hardware/cad/scad/05_accessories/under_perch_mirror_pod.scad) |
| **Rear Radar 2.0 (`PCBA 08`)** | 77-GHz MR20 Winged Monocoque Tub (with V2X chamber, Garmin bayonet, M4 pockets) & PC Radome Window | [`05_accessories/radar_mr20_housing.stl`](../../../hardware/cad/stl/05_accessories/radar_mr20_housing.stl), [`05_accessories/radar_mr20_radome.stl`](../../../hardware/cad/stl/05_accessories/radar_mr20_radome.stl) | [`05_accessories/radar_mr20_housing.scad`](../../../hardware/cad/scad/05_accessories/radar_mr20_housing.scad) |
| **Support Vehicle (Car-Kit)** | Universal Sun Visor Clip for Pods 1/2 & Dashboard Wedge Dock for Sensor Puck (`PCBA 05D`) | [`05_accessories/car_sun_visor_pod3_clip.stl`](../../../hardware/cad/stl/05_accessories/car_sun_visor_pod3_clip.stl), [`05_accessories/car_dashboard_wedge_dock.stl`](../../../hardware/cad/stl/05_accessories/car_dashboard_wedge_dock.stl) | [`05_accessories/car_sun_visor_pod3_clip.scad`](../../../hardware/cad/scad/05_accessories/car_sun_visor_pod3_clip.scad), [`car_dashboard_wedge_dock.scad`](../../../hardware/cad/scad/05_accessories/car_dashboard_wedge_dock.scad) |

---

### 9.2 Modular Component Breakdowns, CSG Submodules & 3D Inspection Dummies (`components/` & `00_common/`)

The `components/` subdirectories (compiled from `parts/` and `00_common/dummies/`) host all modular CSG base primitives, locking mechanisms, sealing profiles, and 1:1 3D PCB/device inspection dummies of the v10.0 architecture:

#### 9.2.1 Global Parametric Kernel & 3D Electronics/Headset Dummies (`00_common/`)

| Module / Dummy | OpenSCAD Source (`hardware/cad/scad/00_common/`) | Exported STL (`hardware/cad/stl/`) | Description & v10.0 Specification |
| :--- | :--- | :--- | :--- |
| **Global System Parameters** | [`00_common/parameters.scad`](../../../hardware/cad/scad/00_common/parameters.scad) | *(Header Include)* | Master wall thicknesses, MJF clearances ($\pm 0.15\,\text{mm}$), Dual-Rail track heights, and outer dimensions across all nodes |
| **Screw Bosses & Nut Pockets** | [`00_common/screw_bosses.scad`](../../../hardware/cad/scad/00_common/screw_bosses.scad) | *(Header Include)* | Soldering-iron-free DIN 934 hex nut pockets (M2, M2.5, M3, M4, M5), standoffs, and M4 silentblock mounting ears |
| **Dummy `PCBA 01` (Main Box)** | [`00_common/dummies/dummy_main_pcb.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_main_pcb.scad) | [`01_main_box/components/dummy_main_pcb.stl`](../../../hardware/cad/stl/01_main_box/components/dummy_main_pcb.stl) | 3D inspection dummy of 4-layer `PCBA 01` ($85 \times 55\,\text{mm}$, $77 \times 47\,\text{mm}$ hole pitch) with `ESP32-S31`, `3× FSC-BT802`, `USB2517I`, `SX1262` LoRa, DTM-6, 16-pin periphery & MicroSD slot |
| **Dummy Flat-LiPo Battery** | [`00_common/dummies/dummy_lipo_battery.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_lipo_battery.scad) | [`01_main_box/components/dummy_lipo_battery.stl`](../../../hardware/cad/stl/01_main_box/components/dummy_lipo_battery.stl) | 3D inspection dummy of the 2,200 mAh 1S1P LiPo backup battery ($67 \times 38 \times 5.0\,\text{mm}$) with NTC lead and Molex Micro-Fit plug |
| **Dummy `PCBA 03` (Smart Cartridge)** | [`00_common/dummies/dummy_adapter_pcb.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_adapter_pcb.scad) | [`03_pod_cartridges/components/dummy_adapter_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_adapter_pcb.stl) | 3D inspection dummy of `PCBA 03` ($42 \times 48\,\text{mm}$, $36 \times 42\,\text{mm}$ hole pitch) with `ESP32-C6`, `SW3516` 30W USB-PD buck, `ES8388` codec, `CH554E`, `TS5A23157`, `FSC-BT802`+`PE4312` (`B.Cu`) & 4x MOSFET drivers |
| **Dummy OEM Intercoms & Booster** | [`00_common/dummies/dummy_intercom_units.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_intercom_units.scad) | *(Assembly Include)* | Photorealistic 3D reference models for **Cardo Packtalk Edge** ($84 \times 46\,\text{mm}$ with Air-Mount & roller wheel), **Sena Spider X Slim** (with Quick-Clamp), and 5V RF booster |
| **Dummy `PCBA 09` (OMM UCS 2.4 GHz)** | [`00_common/dummies/dummy_omm_ucs_pcb.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_omm_ucs_pcb.scad) | [`03_pod_cartridges/components/dummy_omm_ucs_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm_ucs_pcb.stl) | 3D inspection dummy of `PCBA 09` (`ESP32-C6`, `ESP32-PICO-V3-02`, `ES8388`, USB-C `J1`, `BAT1` on `B.Cu` directly under `J1`, `J_HELMET` right & 1000 mAh LiPo `Type 603040`) |
| **Dummy `PCBA 10` (OMM Universal Tri-Band)** | [`00_common/dummies/dummy_omm446_ucs_pcb.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_omm446_ucs_pcb.scad) | [`03_pod_cartridges/components/dummy_omm446_ucs_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm446_ucs_pcb.stl) | 3D inspection dummy of unified `PCBA 10` (Tri-Band 2.4 GHz OMM + BT-Mesh/Bridge + `NiceRF DMR818S` PMR446/DMR, `BAT1` under `J1` & 1000 mAh LiPo) |
| **Dummy OMM Transceiver Board** | [`00_common/dummies/dummy_omm_transceiver_pcb.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_omm_transceiver_pcb.scad) | [`03_pod_cartridges/components/dummy_omm_transceiver_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm_transceiver_pcb.stl) | 3D inspection dummy for stationary cartridge transceiver layout with coax pigtails |
| **Dummy M8 Bus Connector** | [`00_common/dummies/dummy_m8_connector.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_m8_connector.scad) | [`02_pod_base/components/dummy_m8_connector.stl`](../../../hardware/cad/stl/02_pod_base/components/dummy_m8_connector.stl) | 3D inspection dummy of the waterproof M8 / JST-JWPF bus bulkhead gland |

#### 9.2.2 Central Box Components (`01_main_box/components/`)

* [`000_monocoque_tub.stl`](../../../hardware/cad/stl/01_main_box/components/000_monocoque_tub.stl) ([`parts/000_monocoque_tub.scad`](../../../hardware/cad/scad/01_main_box/parts/000_monocoque_tub.scad)): Isolated v10.0 Dual-Rail Monocoque tub body ($110 \times 74 \times 38\,\text{mm}$) with Rail 1 ($Z = 18.0\,\text{mm}$), Rail 2 C-grooves ($Z = 33.0\,\text{mm}$), and front wedge pocket.
* [`010_slide_tray.stl`](../../../hardware/cad/stl/01_main_box/components/010_slide_tray.stl) ([`parts/010_slide_tray.scad`](../../../hardware/cad/scad/01_main_box/parts/010_slide_tray.scad)): Isolated v10.0 Slide-In intermediate tray ($104.4 \times 68.0\,\text{mm}$) with LiPo cradle, Taoglas antenna nests, and convection slots.
* [`020_slide_lid.stl`](../../../hardware/cad/stl/01_main_box/components/020_slide_lid.stl) ([`parts/020_slide_lid.scad`](../../../hardware/cad/scad/01_main_box/parts/020_slide_lid.scad)): Isolated v10.0 L-Slide Lid with front wedge nose, Gore ePTFE membrane seat, drip apron, and Slam-to-Shut deadbolt legs.
* [`01_lower_tub_empty.stl`](../../../hardware/cad/stl/01_main_box/components/01_lower_tub_empty.stl) ([`parts/000_lower_base.scad`](../../../hardware/cad/scad/01_main_box/parts/000_lower_base.scad)) & [`02_corner_screws_enclosure.stl`](../../../hardware/cad/stl/01_main_box/components/02_corner_screws_enclosure.stl) ([`parts/001_lower_screws_enclosure.scad`](../../../hardware/cad/scad/01_main_box/parts/001_lower_screws_enclosure.scad)): Uncut base tub blank & corner posts for CSG boolean stages.
* [`03_pcb_standoffs.stl`](../../../hardware/cad/stl/01_main_box/components/03_pcb_standoffs.stl) ([`parts/002_pcb_standoffs.scad`](../../../hardware/cad/scad/01_main_box/parts/002_pcb_standoffs.scad)): 4x M2.5/M3 PCB standoffs ($77.0 \times 47.0\,\text{mm}$ pitch for `PCBA 01`).
* [`04_mounting_ears.stl`](../../../hardware/cad/stl/01_main_box/components/04_mounting_ears.stl) ([`parts/004_mounting_ears.scad`](../../../hardware/cad/scad/01_main_box/parts/004_mounting_ears.scad)): 4x Outer M4 silentblock mounting ears ($128 \times 46\dots 56\,\text{mm}$ pitch).
* [`05_sealing_groove.stl`](../../../hardware/cad/stl/01_main_box/components/05_sealing_groove.stl) ([`parts/005_sealing_groove.scad`](../../../hardware/cad/scad/01_main_box/parts/005_sealing_groove.scad)), [`06_mid_tray_frame.stl`](../../../hardware/cad/stl/01_main_box/components/06_mid_tray_frame.stl) ([`parts/010_mid_tray_frame.scad`](../../../hardware/cad/scad/01_main_box/parts/010_mid_tray_frame.scad)), [`07_mid_partition_floor.stl`](../../../hardware/cad/stl/01_main_box/components/07_mid_partition_floor.stl) ([`parts/011_mid_partition_floor.scad`](../../../hardware/cad/scad/01_main_box/parts/011_mid_partition_floor.scad)), [`08_lid_plate.stl`](../../../hardware/cad/stl/01_main_box/components/08_lid_plate.stl) ([`parts/020_lid_plate.scad`](../../../hardware/cad/scad/01_main_box/parts/020_lid_plate.scad)) & [`09_battery_antenna_bridge.stl`](../../../hardware/cad/stl/01_main_box/components/09_battery_antenna_bridge.stl) ([`parts/013_battery_antenna_bridge.scad`](../../../hardware/cad/scad/01_main_box/parts/013_battery_antenna_bridge.scad)): Modular CSG sub-primitives (including [`parts/012_front_cutouts.scad`](../../../hardware/cad/scad/01_main_box/parts/012_front_cutouts.scad) front bulkhead punch tool).

#### 9.2.3 Satellite Pod & Mounting Components (`02_pod_base/components/`)

* [`002_pod_housing_base.stl`](../../../hardware/cad/stl/02_pod_base/components/002_pod_housing_base.stl) ([`parts/015_pod_monocoque_tub.scad`](../../../hardware/cad/scad/02_pod_base/parts/015_pod_monocoque_tub.scad)), [`011_pod_slide_tray.stl`](../../../hardware/cad/stl/02_pod_base/components/011_pod_slide_tray.stl) ([`parts/014_pod_dry_flap.scad`](../../../hardware/cad/scad/02_pod_base/parts/014_pod_dry_flap.scad)) & [`021_pod_slide_lid.stl`](../../../hardware/cad/stl/02_pod_base/components/021_pod_slide_lid.stl) ([`parts/013_pod_slide_lid.scad`](../../../hardware/cad/scad/02_pod_base/parts/013_pod_slide_lid.scad)): Isolated v10.0 Monocoque components of the Satellite Pod (Type B).
* [`012_universal_actuator_slide_bracket.stl`](../../../hardware/cad/stl/02_pod_base/components/012_universal_actuator_slide_bracket.stl) ([`parts/012_universal_actuator_slide_bracket.scad`](../../../hardware/cad/scad/02_pod_base/parts/012_universal_actuator_slide_bracket.scad)): Continuously adjustable dual-carriage actuator slide bracket (15–85 mm) with EPDM rail plugs.
* [`016_fob_magnetic_lock_mechanism.stl`](../../../hardware/cad/stl/02_pod_base/components/016_fob_magnetic_lock_mechanism.stl) ([`parts/016_fob_magnetic_lock_mechanism.scad`](../../../hardware/cad/scad/02_pod_base/parts/016_fob_magnetic_lock_mechanism.scad)): Bistable magnetic anti-theft lock mechanism (cross-section model for verifying magnet pole alignment with the Smart-Keyfob).
* [`008_pod_base_usbc_cap_tpu.stl`](../../../hardware/cad/stl/02_pod_base/components/008_pod_base_usbc_cap_tpu.stl) ([`parts/008_pod_base_usbc_cap_tpu.scad`](../../../hardware/cad/scad/02_pod_base/parts/008_pod_base_usbc_cap_tpu.scad)): Waterproof TPU sealing cap with retaining tether for rear USB-C Port B.
* [`010_saddlebag_hole_grommet_split.stl`](../../../hardware/cad/stl/02_pod_base/components/010_saddlebag_hole_grommet_split.stl) ([`parts/010_saddlebag_hole_grommet_split.scad`](../../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad)): Split Zero-Drill TPU saddlebag grommet for $\varnothing 19\,\text{mm}$ OEM knockouts.
* [`011_gopro_hirth_lock.stl`](../../../hardware/cad/stl/02_pod_base/components/011_gopro_hirth_lock.stl) ([`parts/011_gopro_hirth_lock.scad`](../../../hardware/cad/scad/02_pod_base/parts/011_gopro_hirth_lock.scad)): Radial 36-tooth Actioncam/Hirth face spline ($10^\circ$ indexing) for [`radar_swivel_tilt_cradle.scad`](../../../hardware/cad/scad/02_pod_base/radar_swivel_tilt_cradle.scad).
* [`cots_magnetic_frame_dock_body.stl`](../../../hardware/cad/stl/02_pod_base/components/cots_magnetic_frame_dock_body.stl) & [`cots_magnetic_frame_clamp.stl`](../../../hardware/cad/stl/02_pod_base/components/cots_magnetic_frame_clamp.stl) ([`parts/cots_magnetic_frame_dock.scad`](../../../hardware/cad/scad/02_pod_base/parts/cots_magnetic_frame_dock.scad)): Subparts of the PCB-free 2-pin COTS magnetic frame dock (plus [`009_magsafe_frame_dock.stl`](../../../hardware/cad/stl/02_pod_base/components/009_magsafe_frame_dock.stl), `_lid.stl`, `_clamp.stl` from [`parts/009_magsafe_frame_dock.scad`](../../../hardware/cad/scad/02_pod_base/parts/009_magsafe_frame_dock.scad)).
* [`01_pod_tunnel_base.stl`](../../../hardware/cad/stl/02_pod_base/components/01_pod_tunnel_base.stl), [`02_pod_rear_m8_gland.stl`](../../../hardware/cad/stl/02_pod_base/components/02_pod_rear_m8_gland.stl), [`03_pod_bulkhead_partition.stl`](../../../hardware/cad/stl/02_pod_base/components/03_pod_bulkhead_partition.stl), [`04_pod_guide_grooves.stl`](../../../hardware/cad/stl/02_pod_base/components/04_pod_guide_grooves.stl), [`05_pod_strap_hooks.stl`](../../../hardware/cad/stl/02_pod_base/components/05_pod_strap_hooks.stl), [`06_fender_curved_saddle.stl`](../../../hardware/cad/stl/02_pod_base/components/06_fender_curved_saddle.stl) & [`07_pod_slide_dock_core.stl`](../../../hardware/cad/stl/02_pod_base/components/07_pod_slide_dock_core.stl): Modular CSG sub-geometries of the pod body and fender adapters.

#### 9.2.4 Pod Cartridges & OMM Components (`03_pod_cartridges/components/` & `parts/`)

* [`cartridge_insert_omm_ucs.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/cartridge_insert_omm_ucs.stl) ([`parts/06_insert_omm_ucs.scad`](../../../hardware/cad/scad/03_pod_cartridges/parts/06_insert_omm_ucs.scad)): Form-fitted cartridge inlay holding the OMM UCS / OMM-446 module inside the Satellite Pod.
* [`dummy_adapter_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_adapter_pcb.stl), [`dummy_omm_ucs_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm_ucs_pcb.stl), [`dummy_omm446_ucs_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm446_ucs_pcb.stl) & [`dummy_omm_transceiver_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm_transceiver_pcb.stl): Exported 3D PCB inspection dummies for `PCBA 03`, `PCBA 09`, and `PCBA 10`.

#### 9.2.5 Front Node & Cockpit Components (`04_front_node/components/` & `parts/`)

* [`001_front_node_monocoque_tub.stl`](../../../hardware/cad/stl/04_front_node/components/001_front_node_monocoque_tub.stl) / [`01_front_node_base_tub.stl`](../../../hardware/cad/stl/04_front_node/components/01_front_node_base_tub.stl) ([`parts/000_front_node_base_tub.scad`](../../../hardware/cad/scad/04_front_node/parts/000_front_node_base_tub.scad)): Uncut v10.0 Monocoque tub blank ($98 \times 58 \times 22\,\text{mm}$) with longitudinal C-groove guide rails ($Z = 16.5\,\text{mm}$), front wedge lock pocket, and rear insertion portal.
* [`02_pcb_standoffs.stl`](../../../hardware/cad/stl/04_front_node/components/02_pcb_standoffs.stl) ([`parts/001_pcb_standoffs.scad`](../../../hardware/cad/scad/04_front_node/parts/001_pcb_standoffs.scad)): 4x Internal M2.5 PCB standoffs ($75.0 \times 43.0\,\text{mm}$ pitch for `PCBA 05`).
* [`03_mounting_ears.stl`](../../../hardware/cad/stl/04_front_node/components/03_mounting_ears.stl) ([`parts/004_mounting_system.scad`](../../../hardware/cad/scad/04_front_node/parts/004_mounting_system.scad)): 4-in-1 Universal Mounting System (2x M4/M5 silentblock flange ears, AMPS 4-hole counterbores $38 \times 30\,\text{mm}$, crossed zip-tie tunnels, and 3M Dual-Lock recess).
* [`04_cable_combs.stl`](../../../hardware/cad/stl/04_front_node/components/04_cable_combs.stl) ([`parts/005_cable_combs.scad`](../../../hardware/cad/scad/04_front_node/parts/005_cable_combs.scad)): Multi-port cable gland combs and Poka-Yoke deboss tools (along with [`parts/002_acoustic_vent.scad`](../../../hardware/cad/scad/04_front_node/parts/002_acoustic_vent.scad) Knowles MEMS sound canal & [`parts/003_sealing_system.scad`](../../../hardware/cad/scad/04_front_node/parts/003_sealing_system.scad) sealing geometry).
* [`dummy_front_node_pcb.stl`](../../../hardware/cad/stl/04_front_node/components/dummy_front_node_pcb.stl) ([`parts/006_dummy_front_node_pcb.scad`](../../../hardware/cad/scad/04_front_node/parts/006_dummy_front_node_pcb.scad)): 1:1 3D inspection dummy of the 4-layer `PCBA 05` ($82 \times 50\,\text{mm}$) including `ESP32-S31-WROOM-1U`, `ESP32-C5-WROOM-1U` (`ANT1` U.FL), `FSC-BT802` (`ANT3`), `SW3526`, and all edge connectors.

---
