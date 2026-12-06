# Anhang C – Fahrzeugspezifische Referenz-Montagekits & CAD/STL-Katalog

> **Hauptkapitel:** [Kapitel 08 – Gehäuse, Mechanik & CAD](../08_enclosures_mechanics_cad.md)  
> **CAD-Quellordner:** [`hardware/cad/`](../../../hardware/cad/)

Dieser Anhang bündelt die fahrzeugspezifischen Zero-Drill-Montagekits (Harley-Davidson, BMW GS/GSA, Naked/Sport, Begleitfahrzeug) sowie den vollständigen OpenSCAD- & STL-Dateikatalog.

---

## 1. Fahrzeugspezifische Referenz-Montagekits (Zero-Drill / Bolt-On)

Während die 5 Hardware-Gehäuse (Typ A bis E) zu **100 % universell und einheitlich standardisiert** sind, liefert OpenMotorBridge für ausgewählte Motorradplattformen komplett durchentwickelte, schraub- und klebefreie Referenz-Montagekits. Diese nutzen originale Werksbefestigungspunkte oder elastische Spannsysteme, um das Gesamtsystem ohne Lackschäden oder irreversible Karosseriebohrungen perfekt ins Fahrzeug zu integrieren.

---

### 6.1 Referenz-Kit 1: Harley-Davidson CVO Road Glide ST (2024+) & New Touring Platform (v10.0)

Für High-Performance Bagger mit werkseitiger Einzelsitzbank und Forged-Carbon-Hutze (FLTRXSTSE):
Aufgrund der werkseitigen Showa Inverted-Remote-Reservoir-Stoßdämpfer mit dicken Hydraulikleitungen und des 2024er Heckabschlusses integriert das v10.0 Referenzkit alle Knoten zu 100 % zerstörungsfrei und ohne Verkleidungs- oder Tankdemontage:

```
          CVO ROAD GLIDE ST (2024+) GESAMTSYSTEM-INTEGRATION (v10.0)
+-----------------------------------------------------------------------------+
| 1. COCKPIT (Lenker-Riser, Spiegelfuß & Lautsprecher-Ecken):                 |
|    * Front-Node (PCBA 05) am Riser / Gabelbrücke (Zero Fairing Removal)     |
|    * Symmetrische Dual Under-Perch Spiegel-Pods (PTT & BSD-Warn-LEDs)        |
|    * Dual Speaker Corner-Pods: 2x Cockpit-Displays an Rockford-Gittern      |
|      (Radar-Balken, Turn-by-Turn, TPMS, Akku - 0 cm sichtbares Kabel)       |
|    * Handschuhfach-Hub: 4-Port Media- & Power-Hub (PCBA 05B, 5x USB-C)        |
|    * Sensor-Puck (PCBA 05D): SAM-M10Q GNSS + TMP117 + Knowles MEMS            |
+-----------------------------------------------------------------------------+
| 2. VERKABELUNG (Backbone Wire Caddy - Zero Tank Lifting):                   |
|    * 4-Draht Automotive Bus (USB-PD & USB 2.0) verlegt per Nylon-Einzug     |
|      in 5 Minuten durch den offenen Rahmentunnel unter der Tankkonsole      |
|    * Zero Tank-Demontage, Zero Tank-Anheben!                                |
+-----------------------------------------------------------------------------+
| 3. MITTE (Unter Sitzbank):                                                  |
|    * Zentralbox mittig auf Batteriebrücke (ESP32-S31 AI-Host, 3x FSC-BT802 Audio,|
|      SX1262 LoRa 868 MHz & Multi-Port Automotive USB-PD Engine bis 60 W)   |
|    * USV-Pufferung via 1S LiPo (2.200 mAh) für 24/7 Diebstahl-Sentry        |
+-----------------------------------------------------------------------------+
| 4. HECK (Unter Forged Carbon Hutze & Kennzeichen):                          |
|    * Forged-Carbon-Hutze schließt plan mit OEM-Rändelschraube ab (100% frei |
|      von Elektronik/Kabeln - keine Quetschungen an der Rändelschraube!)     |
|    * Radar mittig unter dem Kennzeichen (radar_license_plate_bracket.scad)  |
|      gespeist über 4-Draht Bus, mit Abtropfschlaufe (Drip-Loop) & Deflector |
+-----------------------------------------------------------------------------+
| 5. KOFFER (100% Zero-Drill OEM Ø 19 mm Egress & Magnet-Abreißkupplung):     |
|    * Pod 1 (Sena) im linken Koffer, Pod 2 (Cardo) im rechten Koffer         |
|    * Vorkonfektionierter Stecker gleitet durch nackte OEM Ø 19 mm Bohrung   |
|    * Geteilte TPU-Dichtung (010_saddlebag_hole_grommet_split.scad)          |
|    * U-geschlitzte C-Tunnel-Distanzscheibe (360° Hebel-Drehung, 0 Quetschung|
|    * 2-Pin/4-Pin IP68 Magnet-Abreißkupplung am Rahmen (werkzeugloses Lösen) |
|    * Integrierte Koffer-USB-Ladedose (5V/12V PD bis 30W) zum Laden im Koffer|
+-----------------------------------------------------------------------------+
```

#### A. Heck-Integration: 100 % OEM-Bündigkeit & Freigängigkeit
* **Original Forged-Carbon-Hutze bleibt unberührt:** In v10.0 entfällt der Heck-Pod 3 und das interne Skeleton Dock ersatzlos. Die originale Forged-Carbon-Hutze der CVO ST schließt mit ihrer umlaufenden Dichtlippe vollkommen plan auf dem Heckkotflügel ab und wird mit der werksseitigen Rändelschraube wackelfrei gehalten. Da kein Kabel darunter gequetscht werden muss, bleibt der Lack zu 100 % geschützt.
* **Außentemperatur- & GNSS-Sensorik:** Liegt thermisch vollkommen entkoppelt von Auspuff- und Motorwärme im laminaren Fahrtwindkanal am Riser-Frontknoten mit dem NIST-Präzisionssensor TI TMP117 ($\pm 0{,}1\,^\circ\text{C}$) und dem u-blox SAM-M10Q Multi-GNSS mit freier Zenit-Sicht.
* **Radar-Montage:** Erfolgt mittig unter dem Kennzeichen über den vibrationsfesten Kennzeichenträger ([`radar_license_plate_bracket.scad`](../../../hardware/cad/scad/02_pod_base/radar_license_plate_bracket.scad)), gespeist über Strang 3 mit Abtropfschlaufe. Vollständige Freigängigkeit zu den Showa Inverted-Remote-Reservoirs garantiert.

#### B. Koffer-Integration: 100 % Zero-Drill Durchführung (OEM Ø 19 mm) & Magnet-Abreißkupplung
* **100 % Zero-Drill Durchgang:** Weder Kofferboden noch Kofferwände werden angebohrt. Nach Entnahme der werkseitigen OEM-Vollgummitülle bietet die vordere Kofferbohrung einen freien Durchgang von **$\varnothing 19{,}0\,\text{mm}$**.
* **Werkzeuglose Stecker-Durchführung:** Der fertig vorkonfektionierte Stecker des Kabelbaums (USB-C / JST-GH) gleitet berührungsfrei durch das freie $\varnothing 19\,\text{mm}$ Loch. Kein Auspinnen, kein Drahtabschneiden, kein Löten!
* **Geteilte TPU-Dichtung & U-Tunnel-Distanzscheibe:** Die zweischalige EPDM/TPU-Dichtung ([`010_saddlebag_hole_grommet_split.scad`](../../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad)) schließt das Loch wasserdicht (IP67) um Kabel und M8-Stahlhülse ab. Unter der OEM-$\varnothing 25\,\text{mm}$-Unterlegscheibe sitzt die seitlich geschlitzte 4 mm PA12-CF/Alu Distanzscheibe (C-Clip): Sie leitet 100 % der Anzugskraft metallisch auf die Hülse, während das Kabel druckfrei durch den Tunnel austritt und der OEM-Spannhebel 360° frei rotieren kann.
* **Werkzeuglose Kofferdemontage (Magnet-Abreißfunktion):** Am Rahmen sitzt die HytePro Magnetkupplung (`cots_pogo_magnetic_2pin`, IP68). Beim Lösen der OEM-Hebel trennt sich die Verbindung bei $10\dots 15\,\text{N}$ selbsttätig. Im Kofferinneren wird kein Stecker angefasst!
* **Slide-in Deckel & FOB-Magnetverriegelung:** Beide Pods sitzen vorzugsweise im Kofferdeckel. Der Deckel schließt formschlüssig und wird bei Annäherung des OMB Smart-Keyfobs magnetisch entriegelt.
* **Zwischendeckel (Dry-Flap):** Eine nach innen federnde Spritzschutzklappe hält Elektronik und Intercoms auch bei geöffnetem Kofferdeckel im Starkregen absolut trocken.
* **Koffer-USB-Ladedose:** Jeder Pod stellt im Kofferinneren eine vollwertige USB-C Buchse (5V/12V PD bis 30W) bereit, um Actioncams, Smartphones oder Helmpolster-Trockner während der Fahrt zu laden.
* **Maximale HF-Isolation ($> 40\,\text{dB}$):** Sena (links) und Cardo (rechts) sind über $60\,\text{cm}$ voneinander getrennt, mit Heckfender und Rahmen als HF-Schild.

---

### 6.2 Referenz-Kit 2: Harley-Davidson Bagger (FL Touring) vs. Cruiser (Softail Plattform)

OpenMotorBridge v10.0 differenziert strikt und präzise zwischen der **FL Touring Plattform (Bagger)** und der **Softail Plattform (Cruiser)**:

```
    HARLEY-DAVIDSON TOURING-BAGGER VS. SOFTAIL-CRUISER ARCHITEKTUR
+-----------------------------------------------------------------------------+
| A. TOURING-BAGGER (Road Glide, Street Glide, CVO, CVO ST, Road King Special):|
|    * KOFFER: 100% IDENTISCHE werksseitige Hartschalenkoffer (Saddlebags).   |
|      Zero-Drill OEM Ø 19 mm Egress (010_saddlebag_hole_grommet_split.scad), |
|      U-Tunnel-Distanzscheibe (360° Hebel-Freilauf) & Magnet-Abreißkupplung. |
|      2x Intercom-Pods (30W PD) mit Universal-Aktorik ("One Size Fits All").   |
|    * MITTE: Zentralbox auf Batteriebrücke, Backbone im Rahmentunnel-Caddy.  |
|    * DIE 2 SYSTEMUNTERSCHIEDE:                                               |
|      1. Faired Bagger (RG/SG/CVO): Front-Node in Verkleidung, Dual Speaker   |
|         Corner Pods (Displays), 5-Port Handschuhfach Hub (30W PD + Dongle). |
|      2. Road King Special (RKS): Unverkleideter Bagger. Smartphone/Garmin   |
|         direkt am Lenker, Front-Node im "Front-to-Back Flip" an Nacelle/Riser|
|         (kein Handschuhfach-Hub erforderlich).                              |
+-----------------------------------------------------------------------------+
| B. SOFTAIL-CRUISER (Low Rider ST, Fat Bob, Breakout, Heritage Classic):     |
|    * RAHMEN-MONTAGE: Modelle ohne Koffer montieren Pod 1 & 2 extern an      |
|      Rahmenrohren / Heckstreben (analog zum BMW GS Rohrkäfig-Dock).         |
|      Wetterfester Outdoor-USB-Port mit IP68 Kappe & Starkregen-Manschette.  |
|    * KOFFER-CRUISER: Heritage Classic / Sport Glide nutzen Intercom-Pods.     |
|    * HECK-RADAR: Optionaler Under-Fender Radar-Mount mit Spritzwasserschirm |
|      (radar_center_underfender_mount.scad) für gecleante Custom/Bobber-Hecks|
+-----------------------------------------------------------------------------+
```

#### 6.2.1 Cockpit-Halterungen: Smartphone, Navi & Action-Cam Stromversorgung (60W Front Engine)

Für alle Harley-Davidson Cockpit-Konzepte stehen robuste, vibrationsentkoppelte Lösungen zur Verfügung:

1. **Smartphone- & Navihalterung (COTS SP Connect / QuadLock & Garmin Zūmo):**
   * **Montage:** Über universelle 1-Zoll / 1,25-Zoll Lenkerklemme oder AMPS-4-Loch-Flansch an den Risern oder der inneren Verkleidungsstrebe.
   * **Speisung:** Direkt angebunden an den 60W USB-PD Zweig des Front-Knotens (`PCBA 05`). Liefert bis zu **27W USB-PD Fast Charging** für das Smartphone am Lenker sowie **15W Dauerleistung (Power-Only)** für dedizierte Motorrad-Navis (Garmin Zūmo XT2 / Tread / Chigee AIO-5 / Carpuride). Da keine USB-Host Datenleitungen anliegen, bootet das Navi sofort in den Routenbetrieb ohne PC-Verbindungsdialog.
   * **Handschuhfach-Laden (Faired Bagger):** Alternativ lädt das Smartphone wetter- und vibrationsgeschützt im rechten Handschuhfach über den **4-Port Handschuhfach Hub** ([`glovebox_power_injection_hub.scad`](../../../hardware/cad/scad/04_front_node/glovebox_power_injection_hub.scad)) mit thermisch begrenzten **30W USB-PD**.

2. **Action-Cam Dauerstromversorgung (10W Power-Only via wetterfestem USB-C):**
   * **Reales Bordnetz statt induktiver Verluste:** Auf verkleidungsinterne Qi-Kamera-Docks wird bewusst verzichtet (hohe thermische Verluste durch dicke ABS-Wände, Ineffizienz).
   * **Direkte Front-Node Anbindung:** Eine wetterfeste, formschlüssig dichtende USB-C Zuleitung führt direkt von Port `J8` des Front-Knotens zur Action-Cam (GoPro Hero 12/13, Insta360 X3/X4, DJI Osmo) am Lenker oder Verkleidungsbug. Das Kabel muss nicht umständlich durch das Handschuhfach und dessen Bodentülle geführt werden.
   * **Power-Only / BC 1.2 DCP Beschaltung:** Die Datenleitungen `D+` und `D-` sind im Kamerastecker kurzgeschlossen ($R < 200\,\Omega$) und besitzen null Verbindung zum `USB2514B` Host-Controller. Die Action-Cam erkennt ein Hochstrom-Ladegerät und verharrt niemals im PC-Verbindungs- oder Webcam-Modus.
   * **Automatischer BLE-Shutter:** Startet und stoppt die Kameraaufzeichnung automatisch bei Zündung EIN/AUS und setzt Video-Bookmarks per Doppelklick am rechten Under-Perch Taster.

3. **5-Port Handschuhfach Media & Power-Injection Hub (`PCBA 05B`, `glovebox_power_injection_hub.scad`):**
   * Kompaktes Gehäuse ($82{,}0 \times 54{,}0 \times 15{,}0\,\text{mm}$) mit **5× USB-C Buchsen (`J1..J5`)** für das rechte Medienfach von Touring-Baggern.
   * Gespeist vom Front-Node (`PCBA 05`) an **`J1` (`FRONT`)** über ein kombiniertes High-Power & USB 2.0 High-Speed Kabel.
   * Tappt an **`J2` (`HOST`)** den werksseitigen OEM USB-C Port zur Head Unit (Skyline OS / Boom! Box GTS) inkl. digitaler Harley Headset-Emulation via USB.
   * Bietet auf der Südseite:
     - **`J3` (`PHONE`):** **30W USB-PD Schnellladeport** für Smartphone (thermisch optimiert gegen Akkuhitzestau).
     - **`J4` (`DONGLE`):** **10W geschalteter Dongle-Port** für Wireless CarPlay / Android Auto (Ottocast / CarlinKit) mit Kaltstart-Reset via `TPS2051B`.
     - **`J5` (`MEDIA`):** **Freier USB 2.0 Media-Port** für USB-Sticks mit FLAC/MP3-Musik oder OEM-Softwareupdates.
   * **Ergebnis:** Alle angeschlossenen Geräte verbleiben zu 100 % im Handschuhfach. Null externe Kabeldurchzüge!

4. **Modularer Snap-On Environmental Sensor-Puck ("Körbchen" / `sensor_puck_environmental.scad`, `PCBA 05D`):**
   * Kompakte Schnapp-Kapsel ($38{,}0 \times 38{,}0 \times 15{,}0\,\text{mm}$ Unterschale, $17{,}2\,\text{mm}$ Bauhöhe mit flacher 2,2-mm-Deckelplatte, $21{,}7\,\text{mm}$ gesamte Bauhülle inkl. Rastfüßen), passgenau für die $34 \times 34\,\text{mm}$ `PCBA 05D`, die u-blox SAM-M10Q Multi-GNSS, TI TMP117 Präzisionsthermometer und OPT3001 Umgebungslichtsensor beherbergt (das Knowles MEMS-Mikrofon `MK1` sitzt im Boden des Front-Nodes vor dem ePTFE-Akustikvent).
   * **Am Motorrad:** Rastet formschlüssig direkt oben auf den Deckel des Front-Node Monocoques ein.
   * **Im Auto / Support-Van:** Unclip mit einem Handgriff; wird über ein 1,5m Verlängerungskabel an den Dashboard-/Windschutzscheiben-Adapter ([`car_dashboard_wedge_dock.scad`](../../../hardware/cad/scad/05_accessories/car_dashboard_wedge_dock.scad)) angedockt.

5. **Universal Doppel-Schiebeschlitten Mechatronik-Aktorik ("One Size Fits All" / `012_universal_actuator_slide_bracket.scad`):**
   * Universeller Montageeinsatz im Boden der Intercom-Pods (Pod 1 & Pod 2).
   * Zwei unabhängige Schiebeschlitten auf Längsnuten erlauben die stufenlose X-Justage von **15 mm bis 85 mm** Tastenabstand.
   * Klemmt zwei 5V Mini-Hubmagnete mit weichen Shore A50 Silikon-Puffern direkt über die OEM-Einschalttasten beliebiger Headsets (z. B. Cardo Packtalk Edge Intercom + Media bei 50 mm Distanz, Sena 50S/Spider, Midland).
   * **Vorteil:** Eliminiert individuelle 3D-Druck-Kassetten für jedes Headsetmodell. Löst den Kaltstart bei Zündung-AN durch 2,0s Simultanimpuls absolut verlässlich – **ohne Standby-Batteriefraß, ohne Platinenlöten und ohne Pod-Ausbau!**

#### 6.2.2 Front-Node Montage an der Road King Special ("Front-to-Back Flip" & GNSS-Puck Dock)

Bei unverkleideten Custom- und Bagger-Bikes wie der **Harley-Davidson Road King Special (FLHRXS)** existiert kein geschützter Verkleidungsraum vor dem Fahrer. Eine intuitive Montage mit Kabelauslässen zum Fahrer hin würde den Cockpitbereich optisch zerstören und Befestigungsbügel ins Sichtfeld rücken. OpenMotorBridge löst dies über das **„Front-to-Back Flip“-Montageprinzip**:

```
            ROAD KING SPECIAL "FRONT-TO-BACK FLIP" MONTAGE
                 (Blick von oben auf die Gabelbrücke)

                 FAHRTRICHTUNG / NACH VORNE
               [ SCHEINWERFER-NACELLE (SCHATTEN) ]
                               ^
                               |
               Multi-Port Dichtleisten treten NACH VORNE / UNTEN aus:
               * Cockpit-Ports (CKPT 1, SENSOR, CKPT 2) -> Nacelle
               * Fahrzeug-Ports (MAIN, DONGLE, AUX, NAV, CAM) -> Nacelle
                 +--------------------------------+
                 |    FRONT-NODE GEHÄUSEWANNE     |
                 |  (180° um die Z-Achse gedreht) |
                 +--------------------------------+
                 | [SAM-M10Q GNSS-PUCK DOCK]      |  <-- Fahrer sieht nur das
                 +--------------------------------+      flache GNSS-Auge!
                               ^
                  VÖLLIG GESCHLOSSENE DESIGNWAND
                    (Keine Stecker, keine Bügel)
                               |
                        FAHRER-BLICKFELD
                    [ LENKER / RISER-BASIS ]
```

1. **Montageort & Orientierung:**
   - Der Front-Node wird tief an der **Lenker-Riser-Basis bzw. der oberen Gabelbrücke** direkt vor dem Lenker montiert.
   - Das Gehäuse wird um **$180^\circ$ gedreht** verbaut: Die bündig abschließenden TPU-Dichtmanschetten treten **nach vorne / unten** in den toten optischen Schatten der massiven Scheinwerfer-Nacelle aus.
2. **Die fahrerseitige Sichtblende mit GNSS-Puck-Dock (`sam_m10q_rks_puck_dock.scad`):**
   - Die dem Fahrer zugewandte Gehäusewand ist eine vollkommen geschlossene, plane Designfläche ohne sichtbare Stecker, Buchsen oder Schraubenköpfe.
   - In diese Wand ist eine formschöne **Mikro-Halterung für den externen u-blox SAM-M10Q GNSS-Puck** integriert. Der Puck wird über ein ultrakurzes, verdeckt verlegtes Sensorkabel direkt am Port `SENSOR` des Front-Knotens angebunden.
   - **Ergebnis:** Anstelle von Haltebügeln oder Kabelsalat blickt der Fahrer auf eine minimalistische, hochwertige Instrumentenfläche mit integriertem GNSS-Auge.
3. **Direkte Leitungsführung (Zero Satelliten-Gehäuse):**
   - **Lenker-Peripherie:** Die Zuleitungen für den Smartphone-Halter (SP Connect / QuadLock) und die Under-Perch Spiegel-Pods (Warn-LED & PTT-Taster) führen direkt von den Ports `CKPT 1` und `CKPT 2` verdeckt zum Lenker.
   - **Fahrzeug- & Scheinwerferbereich:** In der Lampen-Nacelle wird Zündungsplus (KL15 Standlicht) und Masse für den Front-Node bereitgestellt; Zusatzscheinwerfer docken bündig am Port `AUX 12V` an.
   - **Zero CAN über den Tank:** Da die Road King Special kein CAN-Cockpit-Display besitzt, wird **kein CAN-Bus-Kabel nach vorne** verlegt. Die Zentralbox unter der Sitzbank greift den CAN-Bus direkt am 6-poligen Harley-Diagnosestecker ab.

---

### 6.3 Referenz-Kit 3: Adventure & Touring Enduros (BMW GS / GSA, KTM Adventure, Africa Twin) (v10.0)

Für großvolumige Reiseenduros und Offroad-Tourer mit offenem Gitterrohr-Heckrahmen, Rohrgepäckbrücke und optionalem Aluminium-3-Koffersystem (z. B. Touratech Zega Pro/Evo, BMW Adventure oder Wunderlich):

```
            ADVENTURE BIKE (BMW GS / KTM / AFRICA TWIN) INTEGRATION (v10.0)
+-----------------------------------------------------------------------------+
| 1. COCKPIT (Windschild / Navigationsstrebe / Spiegelfuß):                   |
|    * Front-Node (PCBA 05) via 2-teiliger Klemmschelle an Ø 12 mm GPS-Strebe|
|      über TFT-Display oder am Schnabel-Subframe                             |
|    * All-in-One Under-Perch Spiegel-Pod am linken Spiegelfuß: Taktiler      |
|      PTT-Taster & gerichtete bernsteinfarbene BSD-Radar-Warn-LED            |
|    * SAM-M10Q GNSS + TMP117 Glatteis-Wächter im laminaren Fahrtwind        |
+-----------------------------------------------------------------------------+
| 2. VERKABELUNG (Das GS-Telelever-Dilemma vs. Harley-Kanal):                 |
|    * 4-Draht Automotive Bus (USB-PD & USB 2.0) von Zentralbox zum Cockpit   |
|    * Erfordert 20 min sorgfältige Verlegung: Tankseitenblende anheben,      |
|      Parallellauf zum BMW-Hauptkabelbaum, Telelever-Bogen am Steuerkopf     |
|      mit 50 mm Bewegungsschlaufe (verhindert Abscheren beim Einfedern!)     |
+-----------------------------------------------------------------------------+
| 3. MITTE (Unter Fahrersitz / Werkzeugfach):                                 |
|    * Zentralbox spritzwassergeschützt auf 4x M4 Silentblöcken               |
|    * ESP32-S31 AI-Host, 3x FSC-BT802 Audio, SX1262 LoRa 868/869 MHz & USB-PD |
|    * 12V Speisung direkt von Batterie & OBD-2 Diagnosestecker unter Sitzbank|
+-----------------------------------------------------------------------------+
| 4. VORDERER HECKRAHMEN / SEITENBEREICH (Intercom-Pods 1 & 2):                 |
|    * Variante A (GSA & Heavy Duty): An der Innenseite der Rundrohr-         |
|      Kofferträger (Ø 18 mm) im geschützten GSA Cage Dock (45 mm Totraum)    |
|    * Variante B (Standard-GS ohne Koffer): Im Transition Dock unter der     |
|      Sitzbank in der optischen "Bügelfalte" am Fahrer-/Sozius-Übergang       |
|    * Slide-in Deckel mit FOB-Magnetriegel, Dry-Flap & interner USB-Ladedose |
|    * Strikt fahrzeugfest montiert (niemals im Inneren von Alukoffern!)      |
+-----------------------------------------------------------------------------+
| 5. HECK (Minimaler Radarträger unter Gepäckbrücke):                         |
|    * Minimaler "Adventure Rack Radar Mount" unter der Gepäckbrücke          |
|    * Schwenkbare Hirth-Aufnahme für Wheeltec MR20 77 GHz mit 45°-Spoiler    |
|    * Gespeist über 4-Draht Bus; Topcases bleiben uneingeschränkt abnehmbar  |
+-----------------------------------------------------------------------------+
```

#### 6.3.1 Front-Node Montage am BMW GS Verkleidungsgeweih & Telelever-Kabelführung

Auf der BMW R 1200 / 1250 / 1300 GS und GS Adventure wird der Front-Node nach dem Vorbild professioneller Zusatzsteuergeräte (Hex ezCAN, Denali CANsmart) vibrations- und witterungsgeschützt montiert:

1. **Montageort an der Navigationsstrebe:**
   - Der Front-Node wird über die 2-teilige Rohrschelle direkt an der serienmäßigen $\varnothing 12\,\text{mm}$ Navigationsstrebe über dem 6.5" TFT-Display befestigt.
   - Liefert ungestörte Zenitsicht für das u-blox SAM-M10Q GNSS, Kaltluft-Sensorik (TMP117) und versorgt Smartphone-Halterungen (QuadLock Wireless Head) oder Garmin Zūmo Cradles.
2. **Die GS/GSA-Kabelführung im Praxis-Vergleich zur Harley:**
   - Während das 4-Draht-Kabel bei der Harley Touring in 5 Minuten per Einzugsfeder durch den offenen Rahmentunnel geschoben werden kann, erfordert die BMW GS/GSA durch ihren 20L/30L-Tank und die **Telelever-Vorderradführung** eine sorgfältigere Verlegung:
   - Die obere Tankseitenblende (Torx T25) wird gelöst und leicht angehoben. Das geschirmte 4-adrige Kabel wird parallel zum originalen BMW-Kabelbaum an den Rahmenrohren nach vorne geführt.
   - **Crucial Telelever Loop:** Am Lenkkopf muss das Kabel **exakt dem Radius der werksseitigen Bremsleitungen** folgen. Vor dem Festziehen der Kabelbinder wird die Lenkung von Anschlag zu Anschlag gedreht und die Federung komprimiert: Das Kabel darf weder auf Zug geraten noch zwischen Gabelbrücke und Telelever-Längslenker eingeklemmt werden!
3. **Symmetrische Dual Under-Perch Spiegel-Pods (Links & Rechts):**
   - Jeweils formschlüssig unter die linke und rechte Spiegelschraube der BMW-Armatur geklemmt.
   - **Links:** Der linke Daumen bedient den PTT-Taster blind; die bernsteinfarbene Warn-LED strahlt direkt in den linken Rückspiegel (Überholverkehr links).
   - **Rechts:** Der rechte Daumen markiert Action-Cam Highlights / Bookmarks; die bernsteinfarbene Warn-LED strahlt in den rechten Rückspiegel (Verkehr rechts beim Wiedereinscheren).
   - Echte 360° bilaterale Totwinkel-Überwachung ohne Blickabwendung.

#### 6.3.2 Satelliten-Pods 1 & 2 (Seitenmodule) - Die zwei Montage-Varianten

Auf Reiseenduros existieren je nach Einsatzzweck und Koffersystem zwei grundverschiedene Montagepositionen:

* **Variante A: BMW F850 GSA / R 1200 / R 1250 / R 1300 GS Adventure & Heavy-Duty Rohrträger (Touratech, Givi Outback, Hepco&Becker): Das "GSA Cage Dock"**
  * **Montage:** An den Innenseiten der massiven $\varnothing 18\,\text{mm}$ Edelstahl-Kofferträger im geschützten Rahmendreieck über das hochbelastbare **GSA Cage Dock** ([`adventure_gsa_cage_dock.scad`](../../../hardware/cad/scad/02_pod_base/adventure_gsa_cage_dock.scad)).
  * **Design-Philosophie (Expedition Armor + Stealth Niche):**
    Kombiniert die unzerstörbare Optik professioneller Rallye- & Expeditions-Ausrüstung mit einer vollständigen Nischen-Integration: Der Pod wandert tief in den ca. $45\,\text{mm}$ breiten, sonst ungenutzten Totraum zwischen Alukoffer-Wand und Heckrahmen/Radkasten.
  * **4x Spanngurt-Freisparungen für Pod-Außenlaschen:**
    Das Pod-Grundgehäuse (`pod_base_housing.scad`) besitzt 4x außenliegende Spanngurt-Ösen ($X = 25{,}0\,\text{mm}$ und $X = 125{,}0\,\text{mm}$, Kragweite $3{,}0\,\text{mm}$). Im $176{,}0\,\text{mm}$ langen GSA Cage Dock (`CADDY_TOTAL_L`) sind 4x korrespondierende Freisparungstaschen ($14{,}0 \times 4{,}0 \times 8{,}5\,\text{mm}$) bei $X = 37{,}0\,\text{mm}$ und $X = 137{,}0\,\text{mm}$ in die Seitenwangen eingeformt. Das Gehäuse gleitet saugend und ohne Klemmen formschlüssig bis auf den Dockboden.
  * **Erweiterter Querkabelkanal & 4-Draht Automotive-Bus-Zugentlastung:**
    Der stirnseitige Kabelkanal ist exakt auf die vertikal bei **$Y = 35{,}0\,\text{mm}$** zentrierte v10.0 Port-Geometrie (**Port A** Bus-Schnittstelle oben bei $Z = 26{,}5\,\text{mm}$, **Port B** 30W USB-C Ladedose unten bei $Z = 11{,}5\,\text{mm}$) abgestimmt. Eine integrierte Mini-Kabelbinderbrücke ($2{,}5 \times 1{,}2\,\text{mm}$) im geschützten Rohrsattelschatten fängt das geschirmte **4-adrige Automotive-Backbone-Kabel** (`+12V_BUS`, `GND`, `USB_D+`, `USB_D-`) vibrationsfest ab und führt es scheuerfrei im Rohrschatten zur Zentralbox.

![OpenMotorBridge GSA Cage Dock Detailansicht](../../images/cad/gsa_cage_dock_cad.png)

*Abbildung 8.29-A: CAD-Detailansicht des Heavy-Duty GSA Cage Docks (`adventure_gsa_cage_dock.scad`). Zu sehen sind der tief eingelassene Sena SPIDER X Slim Pod 1 im schützenden PA12-CF-Panzerkäfig, die 4x Spanngurt-Freisparungstaschen in den Seitenwangen, die breite 95 mm Doppel-Rohrsattelbasis für Ø 18 mm Edelstahlrohre mit 4x M5 V4A-Verschraubung und DIN 985 Stoppmuttertaschen, die 45°-Schotter-Abweiserkeile gegen Steinschlag vom Hinterrad sowie die verdeckte 4-Draht Bus-Kabelrinne mit Kabelbinderbrücke im Rohrschatten.*

* **Variante B: Standard-BMW GS und nackte Reiseenduros (ohne Rohr-Kofferträger)**
  * **Montage:** Über ein zweiteiliges, aerodynamisch skulpturiertes **Transition Dock** ([`adventure_transition_dock.scad`](../../../hardware/cad/scad/02_pod_base/adventure_transition_dock.scad)) in Kombination mit einer verdeckten **Unter-Sitzbank-Sattelbrücke** ([`adventure_underseat_cross_rail.scad`](../../../hardware/cad/scad/02_pod_base/adventure_underseat_cross_rail.scad)).
  * **Positionierung:** Exakt in der optischen "Bügelfalte" am Übergang von der Fahrer- zur Soziussitzbank entlang des $\varnothing 28\,\text{mm}$ Heckrahmenrohrs.
  * **Zweiteilige Shell-Architektur (Basis-Wanne & Bügelfalten-Deckel):**
    - **Untere Trägerbasis (`adventure_transition_dock_base.stl`):** Nimmt das Standard-Pod-Gehäuse (`pod_base_housing.stl`) formschlüssig auf. 4x laterale Taschen ($X = 25{,}0\,\text{mm}$ und $X = 125{,}0\,\text{mm}$) betten die Spanngurt-Ösen des $150\,\text{mm}$ Pods in der $151\,\text{mm}$ Trägerbasis bündig ein (Gesamtlänge $207{,}0\,\text{mm}$). Die monolithische Inboard-Zunge greift mit 2x M4-Verschraubungen direkt in die Unter-Sitzbank-Sattelbrücke (`adventure_underseat_cross_rail.scad`), wodurch jegliches Verdrehmoment neutralisiert wird (Zero-Torque / Zero-Drill).
    - **Aerodynamischer Bügelfalten-Deckel (`adventure_transition_dock_lid.stl`):** Schließt die Kontur der GS-Karosserie nahtlos ab. Die Trennfuge zwischen Basis und Deckel liegt unsichtbar exakt auf dem scharfen Scheitel der seitlichen Bügelfalten-Charakterlinie ($Z_{\text{crease}} = 22{,}0\,\text{mm}$). Ein $22^\circ$-Keil an der Stirnseite geht bündig in das Sitzbankpolster über – kein Verhaken mit Motorradhose, Knieschleifern oder Stiefeln beim Aufsteigen.
    - **Zwei parametrische Deckel-Varianten (`lid_mode`):**
      1. `"open_intercom"`: Präzise ausgeformte Sicht- und Bedienblende, die die Tasten von Sena SPIDER X Slim oder Cardo Packtalk Edge bündig auf OEM-Niveau einrahmt.
      2. `"closed_smooth"`: Vollständig geschlossener, fugenloser Aerodynamik-Cowl für den Einsatz mit IP67-Dry-Box oder autarken OMM-Transceivern.
    - **Verschraubung:** 4x M3 Torx-Zylinderschrauben (DIN 7985 / ISO 7380) sichern den Deckel schwingungsfest von oben in Messing-Gewindeeinsätze der Basiswanne.
  * **Integrierte 4-Draht Bus-Führung zur Sattelbrücke:**
    Die vordere Schnauzenkammer nimmt das 4-adrige Automotive-Buskabel (Port A bei $Y = 35{,}0\,\text{mm}, Z = 26{,}5\,\text{mm}$) formschlüssig auf und leitet es über die rahmenseitige Brückenzunge nahtlos in die Kabelrinne der Unter-Sitzbank-Sattelbrücke (`adventure_underseat_cross_rail.stl`) – unsichtbar unter dem Sitzbankschaum direkt zur Zentralbox verlegt.

![OpenMotorBridge GS Transition Dock & Unter-Sitzbank-Sattelbrücke](../../images/cad/adventure_transition_dock_cad.png)

*Abbildung 8.29-B: CAD-Detailansicht des GS Transition Docks mit Unter-Sitzbank-Sattelbrücke. Erkennbar sind die aerodynamische Bügelfalten-Halbschale (`adventure_transition_dock_base.stl`), der aufgesetzte Styling-Deckel (`adventure_transition_dock_lid.stl`), die Freisparungen für die Pod-Spanngurtlaschen, die M4-Sattelbrückenanbindung und die geschützte 4-Draht Bus-Kabelüberleitung zur Unter-Sitzbank-Sattelbrücke.*

---

#### 6.4.2 Standalone Heck-Radar - Der minimale "Adventure Rack Radar Mount" (`adventure_rack_radar_mount.scad`)

Da der Heck-Pod 3 und dessen große Balkonwanne vollständig entfallen sind, benötigt die Reiseenduro am Heck lediglich einen **minimalen, hochfesten und schottergeschützten Radarträger**:

![Adventure Rack Radar Mount CAD](../../images/cad/adventure_rack_radar_mount_cad.png)

*Abbildung 8.29-B: 3D-CAD-Modell des Adventure Rack Radar Mounts (`adventure_rack_radar_mount.scad`). Sichtbar sind der $\varnothing 18{,}2\,\text{mm}$ Rohrsattel für Standard-Gepäckbrückenrohre, die von unten zugänglichen M5-Verschraubungen, der integrierte $45^\circ$-Offroad-Steinschlag- und Schmutzfänger-Spoiler, die $7{,}0\,\text{mm}$ Clevis-Gabel mit radialer 36-Zahn Hirth-Formschlussverzahnung ($10^\circ$-Rastung) sowie die DIN 934 M5 Sechskantmutter-Tasche.*

![Adventure Rack Radar Mount Assembly CAD](../../images/cad/adventure_rack_radar_assembly_cad.png)

*Abbildung 8.29-C: Vollständige 3D-Baugruppe der Adventure-Gepäckbrücken-Radarmontage. Zu sehen sind das $\varnothing 18\,\text{mm}$ Edelstahlrohr der Gepäckbrücke, die obere Klemmschellen-Kappe (`adventure_rack_radar_clamp_cap.stl`), der Unterzugsträger mit Schotterschutz-Keil, die 2x M4 verschraubte Schwerlast-Neigungswiege (`radar_swivel_tilt_cradle.scad`) sowie das hermetisch abgedichtete Radar 2.0 Gehäuse (`radar_mr20_housing.scad`).*

1. **Direkte Gepäckbrücken-Unterzugsmontage ($\varnothing 18{,}0\,\text{mm}$ Rohre):**
   * Der schlanke Halter ([`adventure_rack_radar_mount.scad`](../../../hardware/cad/scad/02_pod_base/adventure_rack_radar_mount.scad)) klemmt direkt an die hinteren Querrohre ($\varnothing 18\,\text{mm}$) der originalen BMW GS/GSA-Gepäckbrücke sowie Zubehörträgern von Touratech, Wunderlich, Hepco&Becker oder Givi.
   * Zweiteilige Klemmschellen-Architektur: Untere Trägerbasis + obere Klemmschellen-Kappe ([`adventure_rack_radar_clamp_cap.stl`](../../../hardware/cad/stl/02_pod_base/adventure_rack_radar_clamp_cap.stl)).
2. **100 % Lötkolbenfrei & Wartung von unten (Topcase-Baseplate-Kompatibilität):**
   * Die Verschraubung erfolgt über 2x M5 Zylinderschrauben (DIN 912), die in **versenkte DIN 934 M5 Sechskant-Muttertaschen** in der oberen Kappe greifen (keine anfälligen Messing-Schmelzgewinde).
   * **Montagefreundlicher Schraubenzugang von unten:** Die Schraubenköpfe sitzen versenkt auf der Unterseite der Trägerbasis. Dadurch kann der Halter gelöst, ausgerichtet oder demontiert werden, **ohne** eine darüber montierte Aluminium-Topcase-Trägerplatte abnehmen zu müssen.
3. **Optimierte Schwerpunkt-Gelenkhöhe ($Z_{\text{drop}} = 46{,}0\,\text{mm}$):**
   * Das ca. $180\,\text{g}$ schwere Radar 2.0 Gehäuse ($71\,\text{mm}$ Bauhöhe) benötigt ausreichend Schwenkraum unterhalb der Gepäckbrückenrohre.
   * Der definierte Tiefgang von $46\,\text{mm}$ stellt einen Schwenkbereich von $\pm 18^\circ$ Neigungswinkel sicher (Nivellierung bei wechselnder Sozius- und Kofferbeladung), ohne dass das Gehäuse an Gepäckbrücke oder Topcase-Boden anstößt.
4. **Schlagfester $45^\circ$-Offroad-Schotterschutz (Roost & Mud Deflector):**
   * Bei grobstolligen Enduroreifen (z. B. Continental TKC 80, Michelin Anakee Wild) wird Schotter und Schlamm mit hoher Geschwindigkeit vom Hinterrad nach oben gegen das Heck geschleudert.
   * Ein massiver, nach vorne gerichteter $45^\circ$-Abweiserkeil (Breite $34\,\text{mm}$) schirmt das Hirth-Gelenk, die Neigungswiege und die unterseitige M8-Kabelverschraubung wirksam gegen Steinschlag und Schlammbeschuss ab.
5. **Formschlüssiges Hirth-Zahnscheiben-Gelenk & Universelle M4-Schwerlastwiege:**
   * Die $7{,}0\,\text{mm}$ Clevis-Gabel nimmt die zentrale Actioncam-Zunge der universellen Neigungswiege ([`radar_swivel_tilt_cradle.scad`](../../../hardware/cad/scad/02_pod_base/radar_swivel_tilt_cradle.scad)) spielfrei auf.
   * Zwei beidseitige 36-Zahn Hirth-Rosetten ($10^\circ$-Raster) garantieren absoluten Formschluss – ein vibrationsbedingtes Absacken oder Nachgeben über Wellblechpisten und Schlaglöcher ist physikalisch ausgeschlossen.
   * Das Radar 2.0 Gehäuse wird über 2x M4 V4A-Schrauben direkt von vorne in die internen DIN 934 M4 Muttern des Gehäuses geklemmt.
6. **Geschützte Kabelverbindung im Rohrschatten:**
   * Das M8-Sensorkabel tritt durch einen verdeckten $\varnothing 6{,}0\,\text{mm}$ Führungskanal unmittelbar hinter dem Trägerrohr aus und wird im Rohrschatten entlang des Heckrahmens zur Zentralbox geführt. Direkt gespeist über Strang 4 des 16-Pin Automotive Kabelbaums (Radar-Telemetrie über isolierten High-Speed Bus/UART).

---

#### 6.4.3 Unsichtbarer Magnet-Diebstahlschutz im Fernreise-Einsatz

Auf frei zugänglichen Reiseenduros und bei Zwischenstopps auf Fernreisen schützt der hermetisch gekapselte Magnetverschluss des Slide-in-Deckels den Satelliten-Pod und die integrierten Funkgeräte zuverlässig gegen Gelegenheitsdiebstahl:
* **100 % Schlamm-, Staub- & Eissicherheit:** Hermetisch ohne Schlüsselloch im Inneren des Pods gekapselt.
* **Verdeckte Entriegelung:** Kontaktlos in Sekundenbruchteilen über den N52-Magnetschlüssel des Smart-Keyfobs.

---

### 6.5 Universal Kofferdeckel-Dock (`saddlebag_lid_dock.scad`)

Das universelle Kofferdeckel-Dock ([`saddlebag_lid_dock.scad`](../../../hardware/cad/scad/02_pod_base/saddlebag_lid_dock.scad)) wurde speziell für die geschützte, vibrationsfeste und 100 % zerstörungsfreie Innenmontage der Satelliten-Pods 1 (Sena Mesh) und 2 (Cardo DMC) in Motorrad-Seitenkoffern entwickelt (Referenz: Harley-Davidson One-Touch Hartschalenkoffer 2014-2024+):

![Universal Saddlebag Lid Dock CAD](../../images/cad/saddlebag_lid_dock_cad.png)

*Abbildung 8.30: 3D-CAD-Visualisierung des Kofferdeckel-Docks (`saddlebag_lid_dock.scad`) mit eingesetztem transluzentem Satelliten-Pod (1:1 Passung im $151 \times 71\,\text{mm}$ Innenbett). Sichtbar sind der inboard gerichtete $22\,\text{mm}$ breite Torx-Montageflansch für die originalen Harley-Scharnierschrauben (Lochabstand $52\,\text{mm}$), die frontale Kabelschnauze mit integrierter Zugentlastung für den 4-Draht Automotive-Bus (Port A oben bei $Z = 26{,}5\,\text{mm}$ und Port B 30W USB-C unten bei $Z = 11{,}5\,\text{mm}$, zentriert bei $Y = 35{,}0\,\text{mm}$), die umlaufende Halbschale mit EPDM-Spannbandschlitzen und die obere Tropfkante über der Deckel-Einschubschiene.*

#### 6.5.1 Zero-Drill-Befestigung & Mechanisches Konzept
1. **Nutzung originaler Befestigungspunkte (Zero-Drill):**
   * Der $4\,\text{mm}$ dicke Montageflansch greift die beiden werksseitigen M5 / Torx T20-Schrauben des Scharnier- bzw. Fangbandbeschlags ab (Lochabstand $52\,\text{mm}$).
   * Großzügige Langlöcher ($\varnothing 5{,}6 \times 9{,}0\,\text{mm}$) ermöglichen den Ausgleich von Fertigungstoleranzen der ABS-Koffer.
   * **Keine Bohrungen im Koffer:** Das Motorrad und die Koffer bleiben zu 100 % im unversehrten Originalzustand (Werterhalt & Dichtigkeit garantiert).
2. **Alternative / Zusätzliche Klebemontage (3M VHB):**
   * Auf der Unterseite sind vier definierte Taschen ($18 \times 12 \times 0{,}8\,\text{mm}$) für 3M VHB Hochleistungs-Acrylatschaum-Klebebänder eingelassen, um eine optionale Montage an glatten Kofferinnenwänden von Kunststoff-Koffersystemen (z. B. BMW Vario-Kunststoffkoffer) zu ermöglichen.

> [!CAUTION]
> **Striktes Montageverbot im Inneren von Aluminium-Koffern (Faradayscher Käfig!):**  
> * **HF-Physik:** Aluminiumbleche schirmen 2,4-GHz-Funkwellen (Sena Mesh, Cardo DMC, OMM 2.4 GHz, Bluetooth) mit $> 60\dots 80\,\text{dB}$ Dämpfung fast vollständig ab. Ein Pod im geschlossenen Alukoffer leidet unter einem **vollständigen Funk-Blackout**!
> * **Gepäck-Abtrennung bei Reiseenduros:** Alukoffer (BMW GS Adventure, Touratech Zega, Givi Trekker Outback) werden im Camp, Hotel oder vor anspruchsvollen Offroad-Etappen regelmäßig komplett vom Fahrzeug abgenommen. Wären Pod 1 und 2 am oder im Koffer montiert, verliert das Motorrad beim Abstellen des Gepäcks seine gesamte Kommunikations- und Intercom-Infrastruktur!
> * **Die verbindliche Lösung für Reiseenduros:** Bei Aluminium-Koffersystemen werden Pod 1 und 2 **stets fahrzeugfest am Motorrad montiert**:
>   1. **Variante A (Edelstahl-Rohrkofferträger):** Heavy-Duty GSA Cage Dock ([`adventure_gsa_cage_dock.scad`](../../../hardware/cad/scad/02_pod_base/adventure_gsa_cage_dock.scad)) im geschützten $45\,\text{mm}$ Totraum zwischen Kofferinnenwand und Heckrahmen. Der Pod strahlt ungehindert nach oben und vorn ab und verbleibt bei Kofferabnahme sicher am Bike!
>   2. **Variante B (Nackte Heckrahmen):** Aerodynamisches Transition Dock ([`adventure_transition_dock.scad`](../../../hardware/cad/scad/02_pod_base/adventure_transition_dock.scad)) in der Sitzbank-Bügelfalte entlang des Heckrahmenrohrs.
> * *Kofferdeckel-Docks (`saddlebag_lid_dock.scad`) sind ausschließlich für funkdurchlässige ABS-/Kunststoffkoffer (z. B. Harley-Davidson Touring, BMW Vario-Kunststoffschalen) vorgesehen.*
3. **Halbschalen-Architektur ($H = 26\,\text{mm}$):**
   * Die $3\,\text{mm}$ dicke PA12-Wanne ($151{,}0 \times 71{,}0\,\text{mm}$ Innenmaß, $154{,}0\,\text{mm}$ Wannen-Außenlänge, Gesamtlänge inkl. Flansch und Snout $174\,\text{mm}$) umschließt das Pod-Gehäuse ($150 \times 70 \times 38\,\text{mm}$) formschlüssig bis auf halbe Höhe. Sie nutzt die großzügigen Platzverhältnisse in Harley-Davidson Touring Kofferdeckeln ($> 450\,\text{mm}$ lichte Länge) optimal aus.
   * Der Slide-in Deckel bleibt von hinten voll zugänglich und kann mit dem Smart-Keyfob in Sekunden entriegelt und geöffnet werden, ohne das Dock zu demontieren.
4. **Schutz vor Tropfwasser (Overhead Drip Lip):**
   * Über dem Gehäuseeingang kragt eine integrierte **Tropfkante ($16 \times 2\,\text{mm}$ mit $30^\circ$-Dachschräge)** aus. Sie leitet Kondenswasser oder herablaufende Regentropfen beim Öffnen des Kofferdeckels zuverlässig seitlich an der Gehäuse-Dichtfuge vorbei.
5. **Vibrationsfeste EPDM-Sicherung:**
   * Zwei seitliche Durchbrüche ($25 \times 3\,\text{mm}$) nehmen ein elastisches Spannband auf, das den Pod bei harten Fahrbahnschlägen spielfrei in der Wanne arretiert.
6. **4x Spanngurt-Freisparungstaschen ($X = 26{,}0\,\text{mm}$ und $X = 126{,}0\,\text{mm}$):**
   * Das Pod-Grundgehäuse (`pod_base_housing.scad`) besitzt 4x seitlich um $3{,}0\,\text{mm}$ auskragende Spanngurt-Ösen (Gesamtbreite $76\,\text{mm}$ gegenüber nominal $70\,\text{mm}$).
   * In die Seitenwände des Kofferdeckel-Docks sind 4x korrespondierende Freisparungstaschen ($14{,}0 \times 4{,}0 \times 8{,}5\,\text{mm}$) eingeformt.
   * Der Pod lässt sich vollkommen plan und ohne Zwangskräfte bis auf den Dockboden einsetzen; die Wannenstruktur bleibt maximal formstabil.

#### 6.5.2 Kabelführung, Zündungsplus & Werkstattsichere MagSafe-Abreißkupplung

Die Verkabelung der Kofferdeckel-Pods löst das fundamentale Praxiskriterium des Alltags- und Werkstattbetriebs: **Zündungsgesteuerter Dauerstrom ohne Akku-Sorgen bei gleichzeitiger 100 % zerstörungsfreier Kofferdemontage ("Mechaniker-Sicherheit")**.

![OpenMotorBridge Koffer-Verkabelung & MagSafe-Abreiß-Schnittstelle](../../images/cad/saddlebag_magsafe_wiring_cad.png)

*Abbildung 8.30b: CAD-Systemarchitektur der Koffer-Verkabelung mit selbstzentrierender MagSafe-Abreißkupplung (IP67). Dargestellt sind die zündungsgesteuerte 5V-Versorgung über die Zentralbox (KL15/USV-Pufferung), das rahmenfeste MagSafe-Dock (`009_magsafe_frame_dock.scad`) mit PCBA 06 TVS-Schutz, die zerstörungsfreie magnetische Abreißtrennung (~10-15 N) bei Kofferabnahme durch Werkstattmechaniker, die 100 % bohrfreie Durchführung an der Koffer-Vorderwand (oberhalb des Schwingenlagers) über die OEM Ø 19,0 mm Bohrung mit geteilter TPU-Dichtung (`010_saddlebag_hole_grommet_split.scad`) und U-geschlitzter Tunnel-Distanzscheibe (Kofferboden und Kofferwände bleiben 100 % intakt und ungebohrt), die lastfreie Flachkabelführung parallel zum Deckel-Fangband sowie die Stufe-2-Zugentlastung am Kofferdeckel-Dock mit 0 Newton Zugkraft am USB-C Port B.*

1. **Intelligente Stromversorgung & USV-Pufferung über die Zentralbox (Klemme 15 / BQ24075 USV):**
   * Die Intercom-Pods werden **nicht direkt unreguliert** aus dem Bordnetz gespeist, sondern zentral und konditioniert von der **Zentralbox** unter der Sitzbank versorgt.
   * **Zündungsgesteuerter Wake-Up & USV-Pufferung:** Die Zentralbox erfasst das Zündungsplus (Klemme 15, z. B. am Harley P&A-Zubehörstecker). Bei Zündung EIN regelt der LM5164-Q1 Step-Down auf saubere $5{,}0\,\text{V}$ herunter und der integrierte **LiPo-USV-Pufferakku (BQ24075)** fängt selbst härteste Startspannungseinbrüche (Cold Crank bis $6{,}5\,\text{V}$) unterbrechungsfrei in $< 10\,\mu\text{s}$ ab - die Zentralbox, Intercom-Pods und Funkmodule rebooten niemals beim Anlassen des Motors.
   * **Automatisierter OEM-Boot per Optokoppler:** Sobald die Versorgungsspannung steht, triggert die Zentralbox über galvanisch getrennte **Toshiba TLP222A Optokoppler** die Tasten-/Power-Einschaltsequenz der OEM-Headset-Adapter (Sena Mesh / Cardo DMC) im Pod-Gehäuse.
   * **Null Akku-Wartung & automatischer Shutdown:** Die Intercom-Module schalten vollautomatisch mit der Fahrzeugzündung ein und aus. Das Risiko, vor der Fahrt das Laden zu vergessen oder mit leerem Headset-Akku dazustehen, ist zu 100 % eliminiert.
2. **Werkstattsichere 4-Pin Magnet-Pogo Abreißkupplung (IP67 COTS):**
   * In Vertragswerkstätten lösen Mechaniker bei Inspektionen, Reifen- oder Bremsenwechseln die Kofferbefestigungen und heben den Koffer in Sekunden ab, ohne nach nachgerüsteten Kabeln zu suchen. Eine feste Schraub- oder Klickverbindung würde hier unweigerlich abreißen.
   * Die **4-polige IP67-Magnet-Pogo-Abreißkupplung mit N52-Neodym-Magneten und vergoldeten Federkontakten** trennt sich bei ca. $10\dots 15\,\text{N}$ axialer Zugkraft **völlig verschleiß- und zerstörungsfrei**.
   * Beim Wiedereinsetzen des Koffers zieht sich die Kupplung durch die magnetische Polung vollautomatisch zentrierend zusammen (*Klack*) – der 4-Draht Automotive-Bus steht sofort wieder unterbrechungsfrei zur Verfügung.
3. **Zwei-Zonen-Kabelarchitektur (4-Draht Automotive-Bus):**
   * **Zone 1 (Außen am Bike):** Robustes 4-Draht Automotive-Kabel ($4 \times 0{,}34\,\text{mm}^2$ FLRY-B) von der Zentralbox (16-Pin Automotive Kabelbaum Strang 2 & 3) zum stationären Rahmendock.
   * **Zone 2 (Im Koffer):** Da der Kofferinnenraum trocken, sauber und witterungsgeschützt ist, kommt ein extrem schlankes, leichtes 4-adriges Flachbandkabel ($< 2\,\text{mm}$ Dicke) zum Einsatz. Es trägt nicht auf, nimmt kein Koffervolumen weg und beansprucht die Dichtkanten nicht.
4. **Direktanschluss an die Trägerplatine des Pods:**
   * Das schlanke Koffer-Kabel läuft parallel zum textilen Deckel-Fangband in den Kofferdeckel und führt über Port A direkt zum Header `J_BUS` auf `PCBA 03` im Pod.
   * Im Kofferinneren befinden sich **keinerlei zusätzliche Adapterplatinen, Zwischenstecker oder Lötstellen**.
5. **100 % Zero-Drill Durchführung & 2-Stufen-Zugentlastung ([`010_saddlebag_hole_grommet_split.scad`](../../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad)):**
   * **Montageort (100 % Bohrungsfrei):** Der Kabelausgang nutzt die originale vordere Befestigungsbohrung an der Koffer-Vorderwand (oberhalb des Schwingenlagers, zum Fahrzeugrahmen gewandt). Weder Kofferboden noch Kofferwände werden gebohrt (Werterhalt & Rissvermeidung!).
   * **Vorteile gegenüber Kofferboden:**
     - **100 % Spritzwasser- & Dreckschutz:** Am Kofferboden sammelt sich Regenwasser und Straßengischt vom Hinterrad. Die vordere OEM-Verschraubung liegt im absoluten Wind- und Gischt-Schatten des Rahmens.
     - **Kein Scheuern oder Quetschen bei Bodenkontakt:** Auf den unteren Gummi-Auflagern lastet das gesamte dynamische Koffergewicht. Die obere Befestigung trägt kein Fahrbahngewicht.
   * **Stufe 1 (OEM Ø 19,0 mm Bohrung, Geteilte TPU-Dichtung & U-Tunnel-Distanzscheibe):**
     - *Stecker-Durchgang:* Nach Entnahme der werkseitigen OEM-Vollgummitülle bietet die Kofferbohrung **$\varnothing 19{,}0\,\text{mm}$ lichten Durchgang**. Das vorkonfektionierte Kabel samt Stecker (USB-C / JST-GH) gleitet berührungsfrei durch die freie Bohrung (kein Auspinnen, kein Drahtabschneiden, kein Löten).
     - *Geteilte TPU-Dichtung:* Die zweischalige EPDM/TPU-Dichtung ([`010_saddlebag_hole_grommet_split.scad`](../../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad)) dichtet die $\varnothing 19\,\text{mm}$ Wandbohrung mit umlaufenden Doppellippen zuverlässig ab (IP67). Durch den Achsversatz des Kabelkanals ($Y = 6{,}0\,\text{mm}$) bleibt ein massiver Dichtsteg zur M8-Stahlhülsen-Verschraubung ($Y = -2{,}0\,\text{mm}$) erhalten.
     - *U-Tunnel-Distanzscheibe:* Unter der $\varnothing 25\,\text{mm}$ OEM-Stahlunterlegscheibe wird eine C-förmig geschlitzte 4 mm PA12-CF/Alu Distanzscheibe seitlich über das Kabel geschoben. Sie leitet den axialen Spanndruck des OEM-Bolzens zu 100 % metallisch auf die Hülse ab, während das Kabel quetschfrei im 4 mm Tunnel verläuft und der OEM-Spannhebel 360° frei rotieren kann.
     - *Integrierter Klemmturm:* Sichert das Kabel formschlüssig gegen Axialzug ($10\dots 15\,\text{N}$ Magnet-Abreißkraft).
   * **Stufe 2 (Kofferdeckel & 4-Draht Bus-Schnauze):** Im Schnauz des Kofferdeckel-Docks ([`saddlebag_lid_dock.scad`](../../../hardware/cad/scad/02_pod_base/saddlebag_lid_dock.scad)) sind dedizierte $\varnothing 4{,}4\,\text{mm}$ Klemmkanäle und Kabelbinder-Rillen integriert, die das 4-adrige Automotive-Buskabel vibrationsfest und zugentlastet vor Port A ($Y = 35{,}0\,\text{mm}, Z = 26{,}5\,\text{mm}$) fixieren.
   * **Ergebnis:** Die interne Verkabelung und die Pod-Kontakte unterliegen **0 Newton dynamischer oder statischer Zugkraft**.

#### 6.5.3 HF-Physik: Warum Kofferdeckel statt Kofferboden?

Die Platzierung der Intercom-Pods im Kofferdeckel ($\approx 70\dots 75\,\text{cm}$ über Fahrbahnniveau) löst fundamentale hochfrequenztechnische Probleme:

| Kriterium | Montage am Kofferboden / Seitenwand | Montage im Kofferdeckel (OpenMotorBridge) | Physikalische Begründung |
| :--- | :--- | :--- | :--- |
| **Flüssigkeitsdämpfung** | **Massive Dämpfung ($> 20\,\text{dB}$)** | **Keine Dämpfung ($0\,\text{dB}$)** | 2,4 GHz ist die Resonanzfrequenz von Wasser ($2\dots 4\,\text{dB/cm}$ Verlust). Kalte Getränkedosen / Wasserflaschen liegen am Boden und blockieren die Line-of-Sight (LOS). Im Deckel liegt der Pod weit über dem Gepäck. |
| **Fresnel-Zonen-Höhe** | Bodennah ($30\,\text{cm}$), starke Reflexion an Asphalt | Optimal ($70\dots 75\,\text{cm}$ über Asphalt) | Die erste Fresnel-Zone zu Gruppenmitgliedern (Helme auf $1{,}2\dots 1{,}5\,\text{m}$) bleibt frei von Bodenhindernissen und Fahrbahninterferenzen. |
| **Gehäuse-Dämpfung** | ABS-Kofferwand ($< 0{,}2\,\text{dB}$) | ABS-Kofferdeckel ($< 0{,}2\,\text{dB}$) | ABS-Kunststoff ist für 2,4 GHz dielektrisch nahezu transparent ($\epsilon_r \approx 2{,}6$, $\tan\delta \approx 0{,}005$). |
| **Schließgestänge** | Im Schwenkbereich | $> 15\,\text{cm}$ Abstand zum Gestänge | Die metallische One-Touch Striker Bar reflektiert nur lokal und verursacht bei $\lambda = 12{,}5\,\text{cm}$ keinerlei Abschattung nach vorne/oben. |
| **HF-Entkopplung** | $< 20\,\text{dB}$ bei benachbarter Montage | **$> 40\,\text{dB}$ Raumdiversität** | Sena (linker Koffer) und Cardo (rechter Koffer) sind $> 60\,\text{cm}$ getrennt; Heckfender und Rahmen dienen als HF-Schirm $\implies$ 0 De-Sensing. |

#### 6.5.4 Das COTS 2-Pin Magnet-Rahmendock (`cots_magnetic_frame_dock.scad`) & Befestigungskonzepte

Mit der Umstellung auf die **reine 4-Ader Automotive-Bus-Architektur** (`VCC_BUS`, `GND`, `USB_D-`, `USB_D+`) und dem Entfall der proprietären Platine `PCBA 06` wird die Koffer-Trennstelle über einen industriellen COTS Magnet-Pogo-Steckverbinder (IP68 COTS) oder eine robuste Rundsteckverbindung realisiert.

> [!IMPORTANT]
> **Warum das alte Rahmendock (`009_magsafe_frame_dock.scad`) NICHT für COTS-Stecker passt:**
> * Das historische Gehäuse `009_magsafe_frame_dock.scad` wurde exklusiv um die Platine `PCBA 06` ($28{,}0 \times 11{,}5\,\text{mm}$) herum konstruiert. Es besaß eine zentrale Schraubsäule, die **mitten durch das Bohrloch der Platine** führte, sowie rückseitig eine Aufnahme für M8-Rundstecker und vorderseitig einen 5-Pin Apple-MagSafe-Ausschnitt.
> * Ein industrieller COTS 2-Pin Magnetstecker besitzt **weder eine Platine noch eine zentrale Schraubenbohrung** und hat völlig andere Außenmaße ($12{,}4 \times 5{,}4\,\text{mm}$ Front bzw. $\varnothing 10\,\text{mm}$). Er kann mechanisch unmöglich in das alte `009_magsafe_frame_dock.scad` eingesetzt werden!
> * Für COTS-Steckverbinder existieren daher **zwei praxiserprobte Montagekonzepte**:

---

##### Konzept A: Der elastische Inline-Breakaway-Kabelstrang (Standard für Adventure & Touring)
* **Mechanischer Aufbau:** Die 4-Pin COTS-Magnetkupplung sitzt als **fliegende Kabelkupplung (Inline Breakaway)** direkt im Leitungsverlauf zwischen fahrzeugseitigem Strang (vom 16-Pin Automotive Hauptkabelbaum) und Koffer-Vorderwand.
* **Zugentlastung & Schutz:** Die Lötstellen an den Pogo-Pins sind mit 2-Komponenten-Polyurethan oder Epoxidharz vergossen und mit doppelwandigem, innenklebendem Schrumpfschlauch (Polyolefin 3:1 mit Heißschmelzkleber) mechanisch armiert.
* **Fahrzeugführung:** Ein flexibler EPDM-Clip oder Mini-Kabelbinder an der Soziusfußrasten-Aufnahme oder am Heckrahmenrohr hält die fahrzeugseitige Buchse schwingungsfrei im Wind- und Spritzwasserschatten.
* **Funktion:** Beim Abnehmen des Koffers reißt die Magnetkupplung bei ca. $10\dots 15\,\text{N}$ axialer Zugkraft zerstörungsfrei und werkzeuglos ab – ohne starre Gehäuseschale am Rahmen!

---

##### Konzept B: Das dedizierte COTS-Rahmendock (`cots_magnetic_frame_dock.scad`)
Für Motorräder (z. B. Harley-Davidson Touring, CVO ST oder Bagger), bei denen eine **dauerhaft feste, formschöne und starre Rahmenmontage** am $\varnothing 25{,}4\dots 28{,}6\,\text{mm}$ ($1"\dots 1{,}125"$) Rahmenrohr unter der Sitzbank gewünscht ist, steht das neu konstruierte **COTS 2-Pin Magnet-Rahmendock** ([`cots_magnetic_frame_dock.scad`](../../../hardware/cad/scad/02_pod_base/parts/cots_magnetic_frame_dock.scad)) zur Verfügung:

1. **Formschlüssiges COTS-Nest OHNE Platine:**
   * Die vordere Kammer ($12{,}8 \times 5{,}8 \times 8{,}5\,\text{mm}$) bettet die COTS 2-Pin Magnet-Pogo Buchse (HytePro M411) spielfrei ein.
   * **Integrierter Haltekragen (Positive Retaining Shoulder):** Ein hinter dem Steckerkopf liegender, umlaufender Hinterschnitt ($14{,}8 \times 7{,}2 \times 2{,}2\,\text{mm}$) stützt den Flansch des Steckverbinders formschlüssig gegen das Gehäuse ab. Zieht der Mechaniker den Koffer ab, werden die $10\dots 15\,\text{N}$ Abreißkraft direkt in das massive Dockgehäuse eingeleitet – der Stecker kann physikalisch nicht aus dem Dock herausgezogen werden.
2. **Integrierte Stufe-1 Kabel-Zugentlastung:**
   * Hinter der Kontaktkammer führt ein $\varnothing 4{,}4\,\text{mm}$ Kabeltunnel das 2-adrige Versorgungskabel ($2 \times 0{,}5\,\text{mm}^2$ PUR/FLRY) nach hinten.
   * Ein integrierter Querschlitz ($2{,}8 \times 1{,}5\,\text{mm}$) nimmt einen Mini-Kabelbinder auf, der die Kabelummantelung schwingungsfest und vibrationssicher festklemmt.
3. **Zweiteilige Rohrklemmschelle (100 % lötkolbenfrei mit Captive Nuts):**
   * **Untere Trägerbasis (`cots_magnetic_frame_dock_body.stl`):** Beherbergt die $\varnothing 26\,\text{mm}$ Rohrsattelkehle, die Steckerkammer und vier **versenkte DIN 934 M3 Sechskant-Muttertaschen** auf der Unterseite.
   * **Obere Klemmschellen-Kappe (`cots_magnetic_frame_clamp.stl`):** Umgreift das Rahmenrohr von oben und wird mit 4x M3 Zylinderschrauben (DIN 912 M3 $\times$ 16 mm) von oben verschraubt.
   * Vier innere Reibungsrippen ($0{,}6\,\text{mm}$) verhindern jedes Verdrehen auf dem pulverbeschichteten Rahmenrohr.

---

##### Hinweis zu Legacy-Aufbauten (`009_magsafe_frame_dock.scad` [Legacy])
Die historische Konstruktion [`009_magsafe_frame_dock.scad`](../../../hardware/cad/scad/02_pod_base/parts/009_magsafe_frame_dock.scad) verbleibt ausschließlich als Legacy-Referenz für Bestandsaufbauten, die noch die proprietäre Platine `PCBA 06` mit M8-Schraubstecker und zentraler M2.5 Schraube verwenden. Bei Neuaufbauten ist für Festmontagen zwingend [`cots_magnetic_frame_dock.scad`](../../../hardware/cad/scad/02_pod_base/parts/cots_magnetic_frame_dock.scad) einzusetzen!

---

### 6.6 Entkoppeltes Kennzeichen-Radar-Bracket & Dual-Radar-Optionen

Auf Cruisern und Baggern wird das Heckradar diskret und mittig unter dem Kennzeichen an der Kennzeichen-Radarhalterung ([`radar_license_plate_bracket.scad`](../../../hardware/cad/scad/02_pod_base/radar_license_plate_bracket.scad)) montiert:

![Radar License Plate Bracket CAD](../../images/cad/radar_license_plate_bracket_cad.png)

*Abbildung 8.32: 3D-CAD-Modell des entkoppelten Kennzeichen-Radarhalters mit M6-Klemmung, M5-Schwenkscharnier, bionischer 36-Zahn Hirth-Verzahnung und verdecktem rückseitigem M8/M5-Kabelkanal.*

* **Rechtliche Vorschrift (§ 10 Abs. 6 FZV / ECE R138):**
  Das Kennzeichen muss von oben in einem vertikalen Winkel von **mindestens $+30^\circ$ vollständig und ohne Verdeckung** einsehbar sein.
* **Vermeidung des Dachüberstand-Problems:**
  Durch die Platzierung des Radars **unter** dem Kennzeichen muss die obere Pod-Konsole nicht weit nach hinten auskragen. Der $+30^\circ$-Sichtbereich auf die Zulassungs- und TÜV-Plaketten bleibt zu $100\,\%$ frei.
* **Schwingungs- und Vibrationsfestigkeit (Formschluss-Hirth-Gelenk):**
  Das Radar sitzt direkt an der massiven Grundplatte ohne langen Hebelarm. Die Gabelwangen besitzen eine integrierte formschlüssige 36-Zahn Hirth-Rosette ([`011_gopro_hirth_lock.scad`](../../../hardware/cad/scad/02_pod_base/parts/011_gopro_hirth_lock.scad)).

#### Option 1: Legacy Garmin Varia mmWave-Radar (24 GHz)
* Verwendet das diebstahlhemmende Garmin Varia Dock ([`radar_varia_gopro_lock_dock.scad`](../../../hardware/cad/scad/02_pod_base/radar_varia_gopro_lock_dock.scad)) mit Bajonettverschluss und verdeckter M3-Sicherheitsmadenschraube.

#### Option 2: Radar 2.0 - 77 GHz mmWave (Wheeltec MR20) & 36-LED Warnflügel (`radar_mr20_housing.scad`)
Für maximale Reichweite ($90\,\text{m}$), weite $\pm 60^\circ$ ($120^\circ$) Winkelerfassung, autarke optische Warnung und 5.9 GHz ITS-G5 (V2X) Car-to-X Vernetzung steht das dedizierte Radar 2.0 Flügel-Gehäuse zur Verfügung:
1. **Formschlüssiges PA12-MJF Flügel-Gehäuse:**
   * Außenmaße: $121{,}0 \times 71{,}0 \times 34{,}0\,\text{mm}$ (Breite x Höhe x Tiefe).
   * Rückseitige Aufnahme: Symmetrisches $40\,\text{mm}$ DIN 934 M4-Mutterntaschen-Lochbild (100 % lötkolbenfrei) für das **Schwerlast-Neigegelenk** ([`radar_swivel_tilt_cradle.scad`](../../../hardware/cad/scad/02_pod_base/radar_swivel_tilt_cradle.scad)), monolithischer Garmin Quarter-Turn Bajonett-Zapfen (kompatibel mit `radar_varia_gopro_lock_dock.scad` und Standard-Varia-Haltern) sowie untere Hirth-Gelenklasche.
2. **Glattes dielektrisches Polycarbonat-Radom-Sichtfenster:**
   * Vor dem Horn-Array des MR20, den beiden 18-LED Neopixel-Warnflügeln und der 5.9 GHz V2X-Patchantenne sitzt ein transparentes, planes $116 \times 66 \times 1{,}6\,\text{mm}$ PC-Sichtfenster mit 4x M2.5 Torx-Eckverschraubung.
   * Absolut ruß-, graphit- und metallfrei zur Gewährleistung von 100 % HF-Transparenz bei 77 GHz und 5.9 GHz.
3. **Interner Splitter- & Kabelbaum-Hohlraum:**
   * Der originale Kabelstrang des MR20 und das Signal-/Strom-Adaptermodul finden **vollständig im inneren Gehäusehohlraum ($108 \times 58 \times 20\,\text{mm}$)** hinter der PCBA 08 Platz.
   * Keine unschönen externen Kabelpeitschen oder DC-Hohlstecker außerhalb des Gehäuses!
4. **Schwerlast-Neigegelenk & Actioncam-Hirth-System (`radar_swivel_tilt_cradle.scad`):**
   * **Warum eine komplett starre Montage in der Praxis unmöglich ist:** Gesetzliche Kennzeichenwinkel variieren fahrzeugspezifisch zwischen $20^\circ$ und $> 45^\circ$, und das Fahrwerkniveau verändert sich durch Fahrergewicht, Gepäckbeladung und Soziusbetrieb. Ein 77-GHz-Radarsensor benötigt zur Erzielung seiner vollen $90\,\text{m}$-Erfassungsreichweite eine präzise waagerechte Ausrichtung der Hauptabstrahlachse ($\pm 2^\circ$). Eine starre Halterung ohne Nickwinkel-Justage würde bei vielen Motorrädern direkt in den Asphalt oder nutzlos in den Himmel strahlen.
   * **Die OMB-Lösung (Verschraubte Gehäusebasis + Actioncam-Gelenk):** Das $180\,\text{g}$ schwere Radar 2.0 Gehäuse wird von der Rückseite her über zwei **M4-Stahlschrauben** ($40\,\text{mm}$ Stichmaß) unlösbar mit der Adapterplatte [`radar_swivel_tilt_cradle.scad`](../../../hardware/cad/scad/02_pod_base/radar_swivel_tilt_cradle.scad) verschraubt. Zwei zylindrische Passungs-Bosse nehmen 100 % der Scherkräfte auf.
   * **Formschluss-Arretierung im Schwerpunkt:** Direkt auf Höhe des Massenschwerpunkts ($Z = 0$) ragt eine $6{,}0\,\text{mm}$ Actioncam/GoPro-Zunge mit beidseitiger 36-Zahn Hirth-Verzahnung nach hinten in die $7{,}0\,\text{mm}$ Gabel des Kennzeichenträgers. Eine einzige durchgehende M5-Klemmschraube (DIN 912 mit DIN 934 M5 Mutter) verriegelt den Nickwinkel unlösbar in $10^\circ$-Schritten.
   * **Sicherheits-Vorteil:** Durch die Adapterplatte baut das System zwar ca. $18\,\text{mm}$ tiefer nach hinten auf, doch im harten Fahrbetrieb (Bodenwellen, Bahnübergänge, Schlaglöcher mit $> 25\,g$) ist ein Abreißen, Ausrasten oder Schwingbruch absolut physikalisch ausgeschlossen!
5. **Wasser- & Gischt-Dichtigkeit von unten (Schutz gegen Reifenspritzwasser):**
   * **Monolithische Spritzwasser-Schutzhaube (Roost-Deflector):** Da die Unterseite bei Montage unter dem Fender oder Kennzeichen im direkten Wurfbereich des vom Hinterrad aufgewirbelten Wassers liegt, besitzt das Gehäuse vor der M8-Kabelverschraubung eine angeformte Schutzschürze mit scharfer Abtropfkante. Hochgeschwindigkeits-Gischt und Steinschlag prallen an der Wandung ab und erreichen die Dichtmanschette gar nicht erst.
   * **IP68/IP69K EPDM-O-Ring-Kammer:** Die M8-Bohrung besitzt eine zylindrische $\varnothing 11{,}5 \times 2{,}2\,\text{mm}$ Dichtkammer, die den EPDM-Dichtring der Kabelverschraubung allseitig umschließt und Verdrängung unter Vibration verhindert.
   * **JST-JWPF 2-Pin Steckverbinder:** Im Gehäuseinneren ist das 2-adrige FLRY-B Kabel über einen wasserdichten JST-JWPF Stecker redundanz-gesichert.
   * **Abtropfschlaufe (Drip-Loop):** Das Zuleitungskabel verläuft geschützt im rückseitigen Kanal der Trägerwirbelsäule und wird in einem nach unten hängenden Bogen von unten in die Verschraubung geführt. Oberflächenwasser tropft durch die Schwerkraft vor dem Eintritt ab.

![Radar 2.0 Gesamt-Baugruppe am Kennzeichenträger](../../images/cad/radar_tilt_mount_assembly_cad.png)

*Abbildung 8.32b: 3D-CAD-Ansicht der fertigen Radar 2.0 Gesamt-Baugruppe (`radar_tilt_mount_assembly_cad.png`). Das Radar 2.0 Flügel-Gehäuse ist über die Schwerlast-Cradle und das Hirth-Neigegelenk mittig unter dem Kennzeichenträger aufgehängt. Die Hauptabstrahlachse und die optischen 36-LED-Warnflügel sind optimal auf den nachfolgenden Verkehr ausgerichtet, während das Kennzeichen nach oben $100\,\%$ frei bleibt.*

![Radar 2.0 Schwerlast-Neigegelenk Rückansicht](../../images/cad/radar_tilt_mount_assembly_rear_cad.png)

*Abbildung 8.32c: 3D-CAD-Rückansicht des Schwerlast-Neigegelenks (`radar_tilt_mount_assembly_rear_cad.png`). Sichtbar sind die unlösbare 2x M4 Gehäuseverschraubung, die bionische 36-Zahn Hirth-Formschluss-Rastung in der Gabel des Trägers sowie die M5-Klemmschraube mit versenktem DIN 934 Schrauben- und Mutternsitz.*

---

### 6.7 Custom-Bikes & Bobber: Stealth Center-Underfender Mount vs. Seitlicher Kennzeichenhalter

Auf vielen Custom-Bikes, Bobbern, Choppern und modifizierten Softails (z. B. Breakout, Fat Boy, Sportster S, Indian Scout) montieren Besitzer einen **seitlichen Kennzeichenhalter**, um den breiten Hinterreifen ($180\dots 260\,\text{mm}$) optisch vollständig freizulegen und den Heckfender extrem kurz ("Short-Cut") zu halten. 

Obwohl diese Lösung ästhetisch oft kritisiert wird (asymmetrische Störung der Linienführung), stellt sich in der Praxis die entscheidende Frage: **Wo wird bei solchen Maschinen das Garmin Varia mmWave-Radar platziert?**

#### 6.7.1 Warum Radar am seitlichen Kennzeichenhalter lebensgefährlich ist (Die 3 K.O.-Kriterien)

Das mmWave-Radar darf **unter keinen Umständen** an den seitlichen Kennzeichenhalter montiert werden:

1. **Tödliche RF-Abschattung (Blind Spot im rechten Hecksektor):**
   * Das mmWave-Radar (24 GHz / 77 GHz) sendet in einem horizontalen Fächer von ca. $\pm 20^\circ$ bis $\pm 22{,}5^\circ$ ($40^\circ\dots 45^\circ$ Gesamtkegel).
   * Bei einer linken Achsmontage ($25\dots 35\,\text{cm}$ Versatz zur Fahrzeuglängsachse) verdeckt der breite Hinterreifen ($200\dots 260\,\text{mm}$ Karkasse + Felge) den gesamten Signalpfad nach rechts-hinten.
   * **Konsequenz:** Fahrzeuge, die auf mehrspurigen Straßen oder Autobahnen von rechts hinten auflaufen, rechts überholen oder im toten Winkel mitschwimmen, werden vom Radar **vollständig übersehen**.
2. **100 % ungefederte Massen ($20\dots 30\,g$ Schockbelastung):**
   * Seitliche Halter sind starr an der Schwinge oder direkt auf der Radachse verschraubt.
   * Jeder Schlaglochstoß hämmert mit $20\dots 30\,g$ ungedämpft in den Ausleger. Durch den langen Hebelarm entstehen immense dynamische Biegemomente (Kuhschwanz-Vibrationen), die Bajonettverschlüsse und Leiterplatten-Lötstellen in kürzester Zeit zerstören.
3. **Schräglagen-Asymmetrie & Boden-Clutter:**
   * In Linkskurven sinkt das Radar durch den $30\,\text{cm}$-Hebelarm extrem nah an den Asphalt ab (führt zu Multipath-Bodenreflexionen und Falschalarmen), während es in Rechtskurven steil in den Himmel gerichtet ist.

#### 6.7.2 Die OpenMotorBridge-Architektur: Striktes Entkopplungsprinzip & Stealth Center-Underfender Mount

Für OpenMotorBridge gilt das fundamentale Sicherheitsprinzip: **Das Radar sitzt IMMER zentriert in der Fahrzeug-Symmetrieachse und an der gefederten Masse.**

Hierfür wurde der **Stealth Center Under-Fender Mount** ([`02_pod_base/radar_center_underfender_mount.scad`](../../../hardware/cad/scad/02_pod_base/radar_center_underfender_mount.scad)) entwickelt:

![Stealth Center Under-Fender Mount CAD](../../images/cad/radar_center_underfender_mount_cad.png)

*Abbildung 8.33: 3D-CAD-Modell des Stealth Center Under-Fender Mounts (`radar_center_underfender_mount.scad`). Sichtbar sind die gewölbte Basisflansch-Sattelplatte ($R = 210\,\text{mm}$) für Schraub- oder 3M-VHB-Klebemontage, der tiefergesetzte Tragarm ($Z_{\text{drop}} = 46\,\text{mm}$), der nach vorne gerichtete $42\,\text{mm}$ breite Schmutzfänger-Spoiler gegen direktes Hinterrad-Spritzwasser, die Clevis-Gabel mit radialer 36-Zahn Hirth-Formschluss-Rastung ($10^\circ$-Ausrichtung) und der verdeckte M8-Kabelschacht zur Kotflügel-Innenseite.*

![Stealth Center Under-Fender Mount Assembly CAD](../../images/cad/radar_underfender_assembly_cad.png)

*Abbildung 8.33-B: 3D-CAD-Baugruppe der Stealth-Underfender-Montage. Sichtbar sind das Heckkotflügel-Segment, der Stealth Under-Fender Mount mit integriertem Spritzwasser-Schmutzfänger-Spoiler, die 2x M4 verschraubte Schwerlast-Neigungswiege (`radar_swivel_tilt_cradle.scad`), die M5-Klemmschraube mit DIN 934 Stoppmuttertasche und das spritzwassergeschützte Radar 2.0 Gehäuse (`radar_mr20_housing.scad`).*

1. **Nahtlose Stealth-Ästhetik für Custom-Hecks:**
   * Der Halter sitzt direkt mittig unter der Abschlusskante des Heckkotflügels oder an den inneren Fender-Struts. Von hinten ist das Radar im Schatten des Kotflügels kaum wahrnehmbar und wirkt wie eine winzige, edle Designer-Rückleuchte. Der breite Hinterreifen bleibt optisch zu $100\,\%$ frei.
2. **Gefederte Masse & Schwingungsschutz:**
   * Da die Montage am Fender / Rahmen (gefederte Masse) erfolgt, reduzieren sich Fahrbahnschläge von $25\,g$ auf unkritische $2\dots 4\,g$.
3. **Optimierte Schwerpunkt-Gelenkhöhe ($Z_{\text{drop}} = 46{,}0\,\text{mm}$):**
   * Das $180\,\text{g}$ schwere Radar 2.0 Gehäuse ($71\,\text{mm}$ Bauhöhe) benötigt ausreichend Schwenkraum unter der Kotflügelwölbung.
   * Durch den auf $46\,\text{mm}$ dimensionierten Tiefgang verbleiben $10{,}5\,\text{mm}$ Resthöhe zur Kotflügelunterseite, was einen Schwenkbereich von $\pm 20^\circ$ für die Fahrbahnausrichtung bei tiefergelegten Bobbern oder wechselnder Dämpfervorspannung ermöglicht.
4. **Integrierter Schmutzfänger-Spoiler (Roost Deflector Shield):**
   * Bei Montage direkt im Kotflügel wirbelt der rotierende Hinterreifen Wasser und Schlamm mit hoher Umfangsgeschwindigkeit direkt gegen die Vorderseite des Halters.
   * Ein monolithisch angeformter, $42\,\text{mm}$ breiter Schutzschild (Schmutzfänger-Spoiler) schirmt das Drehgelenk, die Neigungswiege und die unterseitige M8-Kabelverschraubung zu $100\,\%$ gegen den direkten Reifen-Wasserstrahl ab.
5. **Formschluss-Hirth-Gelenk & Universelle M4-Neigungswiege (100 % Lötkolbenfrei):**
   * Die $7{,}0\,\text{mm}$ Clevis-Gabel nimmt die zentrale Actioncam-Zunge der universellen Neigungswiege ([`radar_swivel_tilt_cradle.scad`](../../../hardware/cad/scad/02_pod_base/radar_swivel_tilt_cradle.scad)) auf.
   * Zwei beidseitige 36-Zahn Hirth-Rosetten ($10^\circ$-Raster) garantieren absoluten Formschluss gegen vibrationsbedingtes Absacken der Neigung.
   * Auf der rechten Clevis-Wange ist eine Sechskant-Muttertasche für eine DIN 934 M5 Mutter integriert; auf der linken Wange sitzt eine Zylindersenkung für den M5 Schraubenkopf.
   * Das Radar 2.0 Gehäuse wird über 2x M4 Schrauben direkt in die internen DIN 934 M4 Muttern des Gehäuses verschraubt – vollkommen lötkolbenfrei und schlaglochfest.
6. **Flexible Montage (Kleben oder Schrauben):**
   * **3M VHB 5952:** Breite plane Auflagefläche für bohrungsfreie Montage auf makellosen Custom-Lackierungen.
   * **2x M4/M5 Senkkopfschrauben:** Zentraler Bohrungsabstand von $26\,\text{mm}$ für formschlüssige Verschraubung an vorhandenen Fender-Bohrungen.
7. **Verdeckte M8-Kabelführung:**
   * Das M8-Kabel verschwindet sofort nach oben durch einen integrierten $\varnothing 6{,}0\,\text{mm}$ Schacht an die Kotflügelinnenseite und läuft dort geschützt im serienmäßigen Kabelkanal nach vorne zur Zentralbox.

---

### 6.8 Begleitfahrzeug-, Support-Van- & Rallye-Kit (Referenz-Kit 5: Car Support Kit)

Für den professionellen Einsatz in Begleitfahrzeugen (Support-Vans bei geführten Motorrad-Touren, Besenfahrzeugen, Orga-Transportern bei Alpentouren) sowie in Pkw-Kolonnen (z. B. Sportwagen-Rallyes) bildet das **Referenz-Kit 5** ein autarkes Gesamtsystem. Es ermöglicht die lückenlose Überwachung aller Teilnehmer-Bikes über das 868-MHz-LoRa-Mesh ohne jede Mobilfunk- oder Cloud-Abhängigkeit.

Mechanisch und fahrzeugintegrativ basiert das Car Support Kit auf durchdachten, schraub- und bohrungsfreien Komponenten:
1. Dem **Universal Sonnenblenden-Clip für Pod 1 & 2 (2x)** ([`car_sun_visor_pod_clip.scad`](../../../hardware/cad/scad/05_accessories/car_sun_visor_pod_clip.scad) / [`car_sun_visor_pod_clip.stl`](../../../hardware/cad/stl/05_accessories/car_sun_visor_pod_clip.stl)) zur reflexionsfreien Abstrahlung durch die Frontscheibe.
2. Dem kompakten **Handschuhfach- / Mittelkonsolen-Hub (`PCBA 05B`)** in der Mittelkonsole / Armlehne mit $75\,\text{cm}$ Schleppketten-Kabel zum Front-Node unterm Fahrersitz.
3. Der **Unter-Sitz-Montage** von Front-Node (Fahrersitz) und Zentralbox (Beifahrersitz) mit thermischem Schutz und kreuzungsfreier Leitungsführung.
4. Der **externen 868-MHz-Magnetfuß-Dachantenne** mit $2{,}5\,\text{m}$ RG-174 Koaxialkabel für ungehinderte $360^\circ$-Rundumreichweite ($15\dots 25\,\text{km}$) zur Motorradgruppe.
5. Dem abgesetzten **SAM-M10Q Multi-GNSS-Puck** an der A-Säule / Scheibenbasis.

---

#### 6.8.1 Universal Sonnenblenden-Clip für Pod 1 & Pod 2 (`car_sun_visor_pod_clip.scad`)

Moderne Automobile besitzen selten feste Heck-Hutablagen, und die geschlossene Blechkarosserie dämpft Funkwellen wie ein Faradayscher Käfig. Das Car Support Kit nutzt daher **zwei baugleiche Universal-Clips** an beiden Sonnenblenden:
* **Fahrer-Sonnenblende:** Nimmt **Pod 1** auf (z. B. Sena SPIDER X Slim oder OMM 2.4 GHz Transceiver).
* **Beifahrer-Sonnenblende:** Nimmt **Pod 2** auf (z. B. Cardo Packtalk Edge oder Midland PMR446).

```text
EINSATZMODI DES CAR-SUPPORT-KITS:
* Modus A (Begleitwagen für Motorrad-Gruppe):
  - Fahrer-Sonnenblende: Pod 1 mit Sena SPIDER X Slim (Mesh 3.0 / 2.0 Kanal 1-9)
  - Beifahrer-Sonnenblende: Pod 2 mit Cardo Packtalk Edge (DMC Gen 2 Gruppe)
  - Ermöglicht dem Tourguide/Besenfahrer die simultane Sprachverbindung in beide Welten!
* Modus B (Reine Autokolonne / Rallye):
  - Fahrer-Sonnenblende: Pod 1 mit OMM 2.4 GHz Transceiver (Kanal-Hopping Mesh)
  - Beifahrer-Sonnenblende: Pod 2 mit Midland PMR446 (Jedermannfunk / analoger Fallback)
```

![Universal Sonnenblenden-Clip für Pods 1 & 2 Dual-Ansicht](../../images/cad/car_sun_visor_pod3_clip_cad.png)

*Abbildung 8.33b: 3D-CAD-Ansicht des Universal Sonnenblenden-Clips für Pod 1 & 2 (`car_sun_visor_pod_clip.scad`). Rechts: Obere Pod-Aufnahmewanne ($139 \times 73\,\text{mm}$) mit seitlichen Haltebacken, Eck-Kugelrastungen für vibrationsfesten Formschluss und stirnseitigem Kabelauslass. Links: Ansicht der Gehäuseunterseite mit solidem U-Kanal-Verbindungssteg, flexibler Federspange (14,5 mm Ruheschlitz für 14-22 mm Sonnenblendendicke), transversalen Anti-Rutsch-Rippen und 30°-Einführschräge.*

* **Strikte Trennung von Aufnahmewanne und Klemmfeder (100 % freier Bauraum):**
  * In der finalen Geometrie sitzt die elastische Federspange strikt auf der **Außen-Unterseite** ($Z \le 0$). 
  * Das obere Aufnahmefach für Pod 1 oder Pod 2 ist zu $100\,\%$ frei und ungehindert zugänglich. Der Pod wird flach von oben eingedrückt und rastet an den seitlichen Gehäuselippen formschlüssig ein.
* **Universelle Passform für alle Kfz-Sonnenblenden ($14\dots 22\,\text{mm}$):**
  * Der Federbügel aus PETG oder zähem PA12-MJF besitzt eine Tiefe von $58\,\text{mm}$ und eine Breite von $42\,\text{mm}$.
  * Eine aufgewölbte $30^\circ$-Einführlippe erlaubt das einhändige Aufschieben auf die Blende ohne Kraftaufwand oder Werkzeug.
  * Drei abgerundete Rippen verhindern zuverlässig ein Verrutschen bei Fahrzeugerschütterungen, ohne das empfindliche Leder oder Textil der Sonnenblende zu beschädigen.
* **Hemisphärische HF-Freisicht ($180^\circ$ zum Himmel):**
  * An der oberen Windschutzscheibenkante platziert, strahlen die Mesh- und Bluetooth-Antennen ungedämpft durch das Glas nach vorne und oben ab.
  * Keine Reflexionen an metallischen Karosserieblechen oder Dachträgern.
* **Diebstahlschutz durch Tarnoptik:**
  * Von außen durch die getönte Frontscheibe betrachtet, wirkt der Clip wie eine unauffällige Maut-Box (Telepass / Bip&Go / Toll Collect) oder ein werkseitiger Garagentor-Transponder.

---

#### 6.8.2 Front-Node & Zentralbox Montage im Pkw (Die v10.0 All-in-One Core Unit)

In v10.0 entfällt der frühere Zwang, Zentralbox und Front-Node im Auto zwingend getrennt auf Fahrer- und Beifahrersitz zu verteilen:  
Da Ultra-Wideband (UWB) komplett durch den drahtgebundenen 4-Draht Automotive USB-PD Bus ersetzt wurde, gibt es **keine HF-Nahfeld-Übersteuerung (De-Sensing)** mehr. Zentralbox (`PCBA 01`) und Front-Node (`PCBA 05`) werden im Begleitfahrzeug ab sofort als **kompakte, gemeinsame „All-in-One Car Support Core Unit“** zusammen montiert!

> [!NOTE]
> **Warum das Armaturenbrett tabu bleibt, aber beide Boxen zusammenrücken:**
> 1. **Die thermische Schonung ($< 35\,^\circ\text{C}$):** Auf dem Armaturenbrett herrschen im Sommer hinter der Windschutzscheibe $85\dots 95\,^\circ\text{C}$. Die gemeinsame Core Unit wird daher im thermisch kühlen Fußraum unter dem Beifahrersitz oder im Mitteltunnel platziert.
> 2. **Gemeinsame 12V-Einspeisung:** Es wird nur noch eine einzige 12V-Zuleitung (Zigarettenanzünder oder Bordnetz-Zündungsplus) benötigt. Kein Y-Kabel-Wirrwarr quer durch den Fahrzeuginnenraum!
> 3. **Direkt-Bus:** Die 4-Draht-Verbindung zwischen Zentralbox und Front-Node schrumpft auf ein ultrakurzes $10\,\text{cm}$ internes Patchkabel.

```
            v10.0 PKW ALL-IN-ONE CORE-UNIT & SATELLITEN-TOPOLOGIE
+-----------------------------------------------------------------------------------------+
| WINDSCHUTZSCHEIBE / A-SÄULE OBEN:              SONNENBLENDEN:                           |
| [ SAM-M10Q GPS-Puck an Scheibenbasis ]         [ Pod 1 (Fahrer) & Pod 2 (Beifahrer) ]   |
| (Freie Sicht im Mautbox-Scheibenfenster)       (2.4 GHz strahlt unbedämpft nach vorn)   |
+-----------------------------------------------------------------------------------------+
       ^                                                        ^
       | Dünnes I2C-Sensorkabel                                 | 2x 4-Draht USB-PD Zuleitungen
+---------------------------------------------------------------+-------------------------+
| UNTERM BEIFAHRERSITZ ODER IM MITTELTUNNEL:                                              |
| [ GEMEINSAME CAR SUPPORT CORE UNIT (PCBA 01 + PCBA 05) ]                                |
| * Zentralbox (ESP32-S31 AI-Host, 3x FSC-BT802 Audio, SX1262 LoRa Notfunk, LiPo-USV)     |
| * Front-Node (Automotive USB-Hub, 20W PD Ottocast-Bypass, Cockpit-Audio-Routing)       |
| * Interner 10 cm 4-Draht Bus (USB-PD / USB 2.0); gemeinsame 12V-Bordnetzeinspeisung     |
| * SMA-Ausgang: 2,5 m RG-174 Koaxialkabel nach hinten zur 868-MHz-Magnetfuß-Dachantenne  |
+-----------------------------------------------------------------------------------------+
       |
       v 75 cm geschirmtes Kabel
+-----------------------------------------------------------------------------------------+
| MITTELKONSOLE / MITTELARMLEHNE (Der einzige sichtbare Bedienpunkt):                     |
| [ COCKPIT-BEDIENBLOCK & AAWIRELESS / CARPLAY CLEAN POWER-INJECTION ]                    |
| * [ HOST ]: USB-Kabel zum Werks-Radio (Reine Datenverbindung D+/D-, VBUS blockiert)     |
| * [ DONGLE 5V/3A ]: AAWireless / Ottocast / Carlinkit sauber versorgt (keine Reboots!)  |
| * [ PHONE 20W ]: USB-PD Schnellladekabel für Smartphone                                 |
| * [ BTN_PTT ]: Taster an Schalthebel oder Handbremse                                    |
+-----------------------------------------------------------------------------------------+
```

1. **Vorteile der zusammengefassten Core Unit:**
   * **10-Minuten-Rüstzeit:** Das Gesamtsystem lässt sich in jedem Begleitwagen, Mietfahrzeug oder Rallye-Van in 10 Minuten ohne Werkzeug installieren.
   * **Sternförmige Leitungsführung:** Alle Leitungen gehen von einem einzigen Punkt aus (nach oben zur Scheibe/Dach, zur Mittelkonsole und zu den Sonnenblenden).
   * **Optimaler Hitzeschutz:** Unterm Beifahrersitz herrscht der kühlste Bereich der Fahrgastzelle – kein Sonnenlicht, ständige Kühlung durch die Fußraum-Klimadüsen. Der 2.200-mAh LiPo-USV-Akku wird thermisch geschont.
   * **Stabile Stromversorgung & AAWireless / CarPlay Power-Bypass:** Der interne 12V-Schaltregler liefert saubere $5\,\text{V}\,/\,3\,\text{A}$ ($15\,\text{W}$) an den AAWireless- / Ottocast-Adapter. Zum OEM-Media-Port des Autos führt nur ein reines USB-Datenkabel (`D+`, `D-`, `GND` bei getrenntem `VBUS`). Dadurch entfallen die gefürchteten Abstürze und Bootloops durch überlastete Werks-USB-Buchsen ($500\,\text{mA}$) vollständig!

---

#### 6.8.3 Funk-Architektur im Auto-Kit: Externe Magnetfuß-Dachantenne als Default

Im Pkw-Einsatz dämpft die Stahlkarosserie (Faradayscher Käfig) Funkwellen im Innenraum um $20\dots 30\,\text{dB}$. Eine interne LoRa-Antenne unterm Sitz erreicht real nur $500\dots 1.000\,\text{m}$ – bei einer geführten Motorradtour oder Rallye verliert der Begleitwagen die Gruppe hinter der ersten Bergkuppe sofort.

Daher ist im **Referenz-Kit 5 (Car Support Kit)** die **externe Magnetfuß-Dachantenne standardmäßiger Lieferumfang (Default)**:
1. **Rückseitiger SMA-Anschluss an der Zentralbox:** Die $0{,}4\,\text{mm}$ Knockout-Membran auf der Rückseite der Zentralbox wird durchstoßen und eine IP67 SMA-Einbaubuchse mit U.FL-Pigtail zu `ANT1` auf `PCBA 01` montiert.
2. **Kompakter 868-MHz-Magnetfuß auf dem Autodach:**
   - Ein gummierter Miniatur-Magnetfuß ($\varnothing 30\,\text{mm}$) mit $8\,\text{cm}$ flexiblem Edelstahlstrahler haftet kratzfrei auf dem Fahrzeugdach.
   - Das gesamte Fahrzeugdach dient als ideale, metallische HF-Groundplane ($+3\,\text{dBi}$ Gewinn, $360^\circ$ Rundumabstrahlung).
   - **$15\dots 25\,\text{km}$ echte LoRa-Reichweite** zur Motorradgruppe – selbst über Gebirgspässe hinweg!
3. **Flüsterleise Kabeldurchführung:**
   - Das $2{,}5\,\text{m}$ lange, nur $2{,}8\,\text{mm}$ dünne RG-174 Koaxialkabel wird unterm Teppich nach hinten geführt und einfach durch die elastische Gummidichtung der Heckklappe nach außen gelegt. Die Dichtung schließt absolut wasser- und windgeräuschfrei ab.

---

#### 6.8.4 Telemetrie: Autarke Bluetooth-OBD2-Kopplung vs. Festverdrahtung

Für die Fahrzeugdaten (Geschwindigkeit, Drehzahl, Tankstand, Kühlmitteltemperatur nach ISO 15765-4) unterstützt das System zwei praxiserprobte Wege:
1. **Kabelgebundenes 90°-Flachbandkabel zur Zentralbox / Core Unit (Günstig, robust & pedalfrei):**
   - Ein ultraflaches, $80\,\text{cm}$ langes $90^\circ$-Winkelkabel ([`cable_obd2_flat_jwpf_3p`](../../../data/bom_parts.json)) baut an der OBD2-Buchse nur ca. $10\,\text{mm}$ auf und führt die Leitungen (Pin 6 CAN_H, Pin 14 CAN_L, Pin 4/5 GND) direkt hinter die Schweller-/Teppichverkleidung zur Zentralbox an der Fahrersitzbasis.
   - **Vorteil:** Kein teurer Zusatz-Dongle nötig, absolut null Funkstrecke, und keine Kollisionsgefahr mit der Kupplung beim Schalten.
2. **Drahtloser BLE-Dongle (Plug & Play / Mietwagen):**
   - Für Fahrzeuge, bei denen die OBD2-Buchse frei liegt (z. B. Handschuhfach, Mittelkonsole) oder kein Kabel gelegt werden soll. Die Zentralbox fungiert als BLE-Master und koppelt sich autark mit einem *vGate iCar Pro BLE 4.0* oder *OBDLink CX*. (Tipp bei beengtem Pedalraum: Falls ein vorhandener langer BT-Dongle stört, kann ein ultraflaches 10-cm-Flachband-Verlängerungskabel genutzt werden, um den Dongle hinter die Fußraumverkleidung zu legen).
3. **Live-Broadcasting im OMM-Mesh:**
   - Die erfasste Pkw-Telemetrie wird automatisch in die 25-Byte OMM-Radar-Pings eingespeist. Alle Motorradfahrer sehen Tankstand und Position des Begleitwagens live auf ihren Displays.

---

---

## 2. CAD-Dateistruktur & OpenSCAD-Modulbaukasten (v10.0 STL-Bibliothek)

Die CAD-Dateistruktur von OpenMotorBridge (`hardware/cad/scad/` und `hardware/cad/stl/`) ist in der **v10.0 Monocoque- & Standardisierten Knoten-Architektur** streng modular aufgebaut und wird vollständig automatisiert über [`hardware/scripts/build_cad_from_openscad.py`](../../../hardware/scripts/build_cad_from_openscad.py) (`python3 tools/render_all_cad.py`) kompiliert:

* **`00_common/` & `00_common/dummies/`**: Zentraler parametrischer Maßkern (`parameters.scad`, `screw_bosses.scad`) sowie maßhaltige 3D-Prüfdummies aller Platinen (`PCBA 01`, `PCBA 03`, `PCBA 05`, `PCBA 09`, `PCBA 10`), des 2.200 mAh LiPo-Akkus, der M8-Steckverbinder und der OEM-Intercoms (Cardo Packtalk Edge, Sena Spider X Slim).
* **Hauptverzeichnisse (`01_main_box/`, `02_pod_base/`, `03_pod_cartridges/`, `04_front_node/`, `05_accessories/`)**: Enthalten die **direkt 3D-druckbaren Produktions-STLs** (100 % single-manifold, wasserdicht, lötkolbenfreie DIN 934 Sechskant-Mutterntaschen bzw. schraubenlose v10.0 Dual-Rail Monocoque-Einschübe).
* **Unterverzeichnisse (`parts/` im SCAD-Baum bzw. `components/` im STL-Baum)**: Enthalten sämtliche isolierten CSG-Einzelkomponenten, Vorstufen-Basiskörper, Dichtungswerkzeuge, Schwalbenschwanz-/Hirth-Verriegelungen und exportierten 3D-Prüfdummies für Kollisionsprüfungen, Explosionszeichnungen und kundenspezifische Fahrzeugadaptionen.

### 9.1 Druckfertige Produktions-STLs (Hauptverzeichnisse)

| Baugruppe | Funktion / Bauteil | Druckfertige STL-Datei (`hardware/cad/stl/`) | Parametrischer OpenSCAD Code (`hardware/cad/scad/`) |
| :--- | :--- | :--- | :--- |
| **Zentralbox (`PCBA 01`)** | Monolithische Dual-Rail Monocoque-Wanne (Typ A, $110 \times 74 \times 38\,\text{mm}$) mit 4x M4 Silentblock-Ohren | [`01_main_box/000_monocoque_tub.stl`](../../../hardware/cad/stl/01_main_box/000_monocoque_tub.stl) (`main_box_lower_case.stl`) | [`01_main_box/00_lower_deck.scad`](../../../hardware/cad/scad/01_main_box/00_lower_deck.scad) (`parts/000_monocoque_tub.scad`) |
| **Zentralbox (`PCBA 01`)** | Werkzeugloser Einschub-Zwischenboden (Rail 1: 2.200 mAh LiPo-Bett & FXP895/FXP73 Antennen) | [`01_main_box/010_slide_tray.stl`](../../../hardware/cad/stl/01_main_box/010_slide_tray.stl) (`main_box_mid_tray.stl`) | [`01_main_box/01_upper_deck.scad`](../../../hardware/cad/scad/01_main_box/01_upper_deck.scad) (`parts/010_slide_tray.scad`) |
| **Zentralbox (`PCBA 01`)** | L-Schiebedeckel mit Keilanzug, Gore-Vent & Slam-to-Shut Heckwand (Rail 2) | [`01_main_box/020_slide_lid.stl`](../../../hardware/cad/stl/01_main_box/020_slide_lid.stl) (`main_box_lid.stl`) | [`01_main_box/02_colsure.scad`](../../../hardware/cad/scad/01_main_box/02_colsure.scad) (`parts/020_slide_lid.scad`) |
| **Zentralbox (`PCBA 01`)** | Optionale Akku-Haltebrücke & Koax-Kabelführung | [`01_main_box/main_box_battery_bridge.stl`](../../../hardware/cad/stl/01_main_box/main_box_battery_bridge.stl) | [`01_main_box/parts/013_battery_antenna_bridge.scad`](../../../hardware/cad/scad/01_main_box/parts/013_battery_antenna_bridge.scad) |
| **Satelliten-Pod (`PCBA 03`)** | Monolithische Monocoque-Wanne (Typ B, $150 \times 70 \times 38\,\text{mm}$) mit C-Führungsnuten | [`02_pod_base/002_pod_housing_base.stl`](../../../hardware/cad/stl/02_pod_base/002_pod_housing_base.stl) (`015_pod_monocoque_tub.stl`) | [`02_pod_base/parts/015_pod_monocoque_tub.scad`](../../../hardware/cad/scad/02_pod_base/parts/015_pod_monocoque_tub.scad) |
| **Satelliten-Pod (`PCBA 03`)** | Eingelegter TPU/EPDM Zwischendeckel / Dry-Flap Spritzschutz ($48 \times 56\,\text{mm}$ auf Absatz $Z = 14{,}5\,\text{mm}$) | [`02_pod_base/014_pod_dry_flap.stl`](../../../hardware/cad/stl/02_pod_base/014_pod_dry_flap.stl) (`pod_dry_flap.stl`) | [`02_pod_base/parts/014_pod_dry_flap.scad`](../../../hardware/cad/scad/02_pod_base/parts/014_pod_dry_flap.scad) |
| **Satelliten-Pod (`PCBA 03`)** | L-Schiebedeckel mit integriertem FOB-Magnetriegel & Slam-to-Shut Heckwand (Rail 2) | [`02_pod_base/021_pod_slide_lid.stl`](../../../hardware/cad/stl/02_pod_base/021_pod_slide_lid.stl) (`013_pod_slide_lid.stl`) | [`02_pod_base/parts/013_pod_slide_lid.scad`](../../../hardware/cad/scad/02_pod_base/parts/013_pod_slide_lid.scad) |
| **Satelliten-Pod (`PCBA 03`)** | Universelle 2-fach Aktuator-Schlittenschiene (15–85 mm stufenlos für `JF-0530B`) | [`02_pod_base/012_universal_actuator_slide_bracket.stl`](../../../hardware/cad/stl/02_pod_base/012_universal_actuator_slide_bracket.stl) | [`02_pod_base/parts/012_universal_actuator_slide_bracket.scad`](../../../hardware/cad/scad/02_pod_base/parts/012_universal_actuator_slide_bracket.scad) |
| **Satelliten-Pod (`PCBA 03`)** | Geteilte Zero-Drill TPU-Kofferdichtung (Ø 19 mm OEM-Bohrung) | [`02_pod_base/010_saddlebag_hole_grommet_split.stl`](../../../hardware/cad/stl/02_pod_base/010_saddlebag_hole_grommet_split.stl) | [`02_pod_base/parts/010_saddlebag_hole_grommet_split.scad`](../../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad) |
| **Adventure Radar** | Gepäckbrücken-Radarträger Basis & Klemmschelle (Ø 18 mm Rohr) | [`02_pod_base/adventure_rack_radar_mount.stl`](../../../hardware/cad/stl/02_pod_base/adventure_rack_radar_mount.stl) / [`adventure_rack_radar_clamp_cap.stl`](../../../hardware/cad/stl/02_pod_base/adventure_rack_radar_clamp_cap.stl) | [`02_pod_base/adventure_rack_radar_mount.scad`](../../../hardware/cad/scad/02_pod_base/adventure_rack_radar_mount.scad) |
| **Adventure Heck** | Gepäckbrücken-Heckträger Basis & Aerodynamik-Haube | [`02_pod_base/adventure_rack_tail_mount_base.stl`](../../../hardware/cad/stl/02_pod_base/adventure_rack_tail_mount_base.stl) / [`adventure_rack_tail_cowl.stl`](../../../hardware/cad/stl/02_pod_base/adventure_rack_tail_cowl.stl) | [`02_pod_base/adventure_rack_tail_mount.scad`](../../../hardware/cad/scad/02_pod_base/adventure_rack_tail_mount.scad) |
| **Adventure Pods 1/2** | GS Transition Dock Basis-Wanne & Karosserie-Deckel (Bügelfalte) | [`02_pod_base/adventure_transition_dock_base.stl`](../../../hardware/cad/stl/02_pod_base/adventure_transition_dock_base.stl) / [`adventure_transition_dock_lid.stl`](../../../hardware/cad/stl/02_pod_base/adventure_transition_dock_lid.stl) | [`02_pod_base/adventure_transition_dock.scad`](../../../hardware/cad/scad/02_pod_base/adventure_transition_dock.scad) |
| **Adventure-Kit** | Unter-Sitzbank-Sattelbrücke (Traverse links-rechts) | [`02_pod_base/adventure_underseat_cross_rail.stl`](../../../hardware/cad/stl/02_pod_base/adventure_underseat_cross_rail.stl) | [`02_pod_base/adventure_underseat_cross_rail.scad`](../../../hardware/cad/scad/02_pod_base/adventure_underseat_cross_rail.scad) |
| **Adventure Pods 1/2** | GSA Heavy-Duty Cage Dock Korpus & Klemmschelle (Ø 18 mm Rohr) | [`02_pod_base/adventure_gsa_cage_dock_body.stl`](../../../hardware/cad/stl/02_pod_base/adventure_gsa_cage_dock_body.stl) / [`adventure_gsa_clamp_cap.stl`](../../../hardware/cad/stl/02_pod_base/adventure_gsa_clamp_cap.stl) | [`02_pod_base/adventure_gsa_cage_dock.scad`](../../../hardware/cad/scad/02_pod_base/adventure_gsa_cage_dock.scad) |
| **Adventure Pods 1/2** | GSA Rohrträger-Klemmschelle Basis & Kappe (Minimal-Option) | [`02_pod_base/adventure_pannier_rack_clamp_base.stl`](../../../hardware/cad/stl/02_pod_base/adventure_pannier_rack_clamp_base.stl) / [`adventure_pannier_rack_clamp_cap.stl`](../../../hardware/cad/stl/02_pod_base/adventure_pannier_rack_clamp_cap.stl) | [`02_pod_base/adventure_pannier_rack_clamp.scad`](../../../hardware/cad/scad/02_pod_base/adventure_pannier_rack_clamp.scad) |
| **Rahmendock** | COTS 2-Pin Magnet-Rahmendock Basis & Rohrschelle (platinenlos) | [`02_pod_base/cots_magnetic_frame_dock.stl`](../../../hardware/cad/stl/02_pod_base/cots_magnetic_frame_dock.stl) | [`02_pod_base/parts/cots_magnetic_frame_dock.scad`](../../../hardware/cad/scad/02_pod_base/parts/cots_magnetic_frame_dock.scad) |
| **Koffer-/Heck-Docks** | Harley One-Touch Kofferdeckel-Dock, Touring Fender-Konsole & CVO ST Docks | [`02_pod_base/saddlebag_lid_dock.stl`](../../../hardware/cad/stl/02_pod_base/saddlebag_lid_dock.stl), [`pod3_touring_fender_console.stl`](../../../hardware/cad/stl/02_pod_base/pod3_touring_fender_console.stl), [`cvo_st_undercowl_skeleton_dock.stl`](../../../hardware/cad/stl/02_pod_base/cvo_st_undercowl_skeleton_dock.stl), [`cvo_st_telemetry_fin.stl`](../../../hardware/cad/stl/02_pod_base/cvo_st_telemetry_fin.stl) | `02_pod_base/*.scad` |
| **Radarhalter, Gelenk & Dämpfung** | Kennzeichen-Radarhalterung, Under-Fender Mount, Schwerlast-Neigegelenk, Schwingungsdämpfer-Pad & Varia Lock Dock | [`02_pod_base/radar_license_plate_bracket.stl`](../../../hardware/cad/stl/02_pod_base/radar_license_plate_bracket.stl), [`radar_center_underfender_mount.stl`](../../../hardware/cad/stl/02_pod_base/radar_center_underfender_mount.stl), [`radar_swivel_tilt_cradle.stl`](../../../hardware/cad/stl/02_pod_base/radar_swivel_tilt_cradle.stl), [`radar_vibration_damping_pad.stl`](../../../hardware/cad/stl/02_pod_base/radar_vibration_damping_pad.stl), [`radar_varia_gopro_lock_dock.stl`](../../../hardware/cad/stl/02_pod_base/radar_varia_gopro_lock_dock.stl) | `02_pod_base/radar_*.scad` |
| **Pod-Kassetten (`PCBA 03`)** | Kassetten-Trägerschlitten, Universelle Aktuator-Schienen, Magnetriegel & Inlays (Sena, Cardo, OMM UCS, Blind) | [`03_pod_cartridges/cartridge_base_sled.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_base_sled.stl), [`cartridge_universal_actuator_rails.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_universal_actuator_rails.stl), [`cartridge_magnetic_lock_latch.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_magnetic_lock_latch.stl), [`cartridge_insert_sena.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_insert_sena.stl), [`cartridge_insert_cardo.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_insert_cardo.stl), [`cartridge_insert_omm_ucs.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_insert_omm_ucs.stl), [`cartridge_insert_blindkassette.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_insert_blindkassette.stl), [`cartridge_antenna_bracket_omm.stl`](../../../hardware/cad/stl/03_pod_cartridges/cartridge_antenna_bracket_omm.stl) | `03_pod_cartridges/*.scad` & `parts/*.scad` |
| **OMM UCS Modul (`PCBA 09/10`)** | 3-teiliges ECE 22.06 Universal Tri-Band OMM UCS Gehäuse ($68 \times 36 \times 16{,}0\,\text{mm}$ für 1000 mAh LiPo: Oberschale $5{,}5\,\text{mm}$, Unterschale $10{,}5\,\text{mm}$, Silikon-Tastmatte) | [`03_pod_cartridges/omm_ucs_top_shell.stl`](../../../hardware/cad/stl/03_pod_cartridges/omm_ucs_top_shell.stl), [`omm_ucs_bottom_shell.stl`](../../../hardware/cad/stl/03_pod_cartridges/omm_ucs_bottom_shell.stl), [`omm_ucs_silicone_keypad.stl`](../../../hardware/cad/stl/03_pod_cartridges/omm_ucs_silicone_keypad.stl) | `03_pod_cartridges/parts/omm_ucs_*.scad` |
| **Front-Knoten (`PCBA 05`)** | Monolithische Monocoque-Wanne (Typ C, $98 \times 68 \times 22\,\text{mm}$) mit 4-in-1 Boden & Akustik-Vent | [`04_front_node/001_front_node_monocoque_tub.stl`](../../../hardware/cad/stl/04_front_node/001_front_node_monocoque_tub.stl) (`front_node_lower_tub.stl`) | [`04_front_node/00_front_node_tub.scad`](../../../hardware/cad/scad/04_front_node/00_front_node_tub.scad) |
| **Front-Knoten (`PCBA 05`)** | L-Schiebedeckel mit Keilanzug, Slam-to-Shut Riegeln, 2.4/5 GHz Antennen-Clips & Puck-Rastung | [`04_front_node/020_front_node_slide_lid.stl`](../../../hardware/cad/stl/04_front_node/020_front_node_slide_lid.stl) (`front_node_upper_lid.stl`) | [`04_front_node/01_front_node_lid.scad`](../../../hardware/cad/scad/04_front_node/01_front_node_lid.scad) |
| **Front-Knoten (`PCBA 05`)** | EPDM/TPU Dichtkamm-Paar & TPU USB-C Staubschutzstopfen | [`04_front_node/front_node_cable_glands_tpu.stl`](../../../hardware/cad/stl/04_front_node/front_node_cable_glands_tpu.stl), [`front_node_usbc_cap_tpu.stl`](../../../hardware/cad/stl/04_front_node/front_node_usbc_cap_tpu.stl) | [`04_front_node/02_front_node_cable_glands.scad`](../../../hardware/cad/scad/04_front_node/02_front_node_cable_glands.scad), [`03_front_node_usbc_plug.scad`](../../../hardware/cad/scad/04_front_node/03_front_node_usbc_plug.scad) |
| **Front-Knoten (`PCBA 05`)** | Verkleidungs-Rohrschelle (Ø 12–22 mm, AMPS: Druckplatte, Basis & Kappe) | [`04_front_node/front_node_fairing_tube_clamp.stl`](../../../hardware/cad/stl/04_front_node/front_node_fairing_tube_clamp.stl) (`_base.stl` / `_cap.stl`) | [`04_front_node/front_node_fairing_tube_clamp.scad`](../../../hardware/cad/scad/04_front_node/front_node_fairing_tube_clamp.scad) |
| **Handschuhfach-Hub (`PCBA 05B`)** | *(Historisch archiviert / Ersetzt durch 30W Qi-Puck)* 5-Port USB-C Media- & Power-Hub ($82 \times 54 \times 15\,\text{mm}$) | [`04_front_node/glovebox_power_injection_hub.stl`](../../../hardware/cad/stl/04_front_node/glovebox_power_injection_hub.stl) | [`04_front_node/glovebox_power_injection_hub.scad`](../../../hardware/cad/scad/04_front_node/glovebox_power_injection_hub.scad) |
| **Sensor-Puck (`PCBA 05D`)** | Modulares Snap-On Sensor-Puck Gehäuse ($38 \times 38 \times 15\,\text{mm}$ Basis passgenau für $34 \times 34\,\text{mm}$ PCBA 05D: Assembly, Unterteil & Lichtkappe) | [`04_front_node/sensor_puck_environmental.stl`](../../../hardware/cad/stl/04_front_node/sensor_puck_environmental.stl), [`05_accessories/sensor_puck_bottom.stl`](../../../hardware/cad/stl/05_accessories/sensor_puck_bottom.stl), [`05_accessories/sensor_puck_top.stl`](../../../hardware/cad/stl/05_accessories/sensor_puck_top.stl) | [`04_front_node/parts/sensor_puck_environmental.scad`](../../../hardware/cad/scad/04_front_node/parts/sensor_puck_environmental.scad) |
| **Smart-Keyfob (`PCBA 07`)** | 4-teiliges 2-in-1 LoRa Smart-Keyfob Gehäuse (Typ D: Unterschale, Oberschale, TPU-Rim, Silikon-Tastmatte) | [`05_accessories/smart_keyfob_lower_shell.stl`](../../../hardware/cad/stl/05_accessories/smart_keyfob_lower_shell.stl), [`smart_keyfob_upper_shell.stl`](../../../hardware/cad/stl/05_accessories/smart_keyfob_upper_shell.stl), [`smart_keyfob_tpu_rim.stl`](../../../hardware/cad/stl/05_accessories/smart_keyfob_tpu_rim.stl), [`smart_keyfob_silicone_keypad.stl`](../../../hardware/cad/stl/05_accessories/smart_keyfob_silicone_keypad.stl) | [`05_accessories/smart_keyfob_pager.scad`](../../../hardware/cad/scad/05_accessories/smart_keyfob_pager.scad) |
| **Spiegel-Pod (`PCBA 05C`)** | 100 % symmetrisches 4-teiliges Under-Perch Spiegel-Pod Gehäuse (Basis, Deckel, 45°-Schaltwippe, abgeknicktes TIR-Prisma) | [`05_accessories/under_perch_mirror_pod.stl`](../../../hardware/cad/stl/05_accessories/under_perch_mirror_pod.stl), [`under_perch_mirror_pod_base.stl`](../../../hardware/cad/stl/05_accessories/under_perch_mirror_pod_base.stl), [`under_perch_mirror_pod_cover.stl`](../../../hardware/cad/stl/05_accessories/under_perch_mirror_pod_cover.stl), [`under_perch_mirror_pod_button.stl`](../../../hardware/cad/stl/05_accessories/under_perch_mirror_pod_button.stl), [`under_perch_mirror_pod_lens.stl`](../../../hardware/cad/stl/05_accessories/under_perch_mirror_pod_lens.stl) | [`05_accessories/under_perch_mirror_pod.scad`](../../../hardware/cad/scad/05_accessories/under_perch_mirror_pod.scad) |
| **Heck-Radar 2.0 (`PCBA 08`)** | 77-GHz MR20 Flügel-Monocoque-Wanne (inkl. V2X-Kammer, Garmin-Bajonett, M4-Taschen) & PC-Radomfenster | [`05_accessories/radar_mr20_housing.stl`](../../../hardware/cad/stl/05_accessories/radar_mr20_housing.stl), [`05_accessories/radar_mr20_radome.stl`](../../../hardware/cad/stl/05_accessories/radar_mr20_radome.stl) | [`05_accessories/radar_mr20_housing.scad`](../../../hardware/cad/scad/05_accessories/radar_mr20_housing.scad) |
| **Begleitfahrzeug (Car-Kit)** | Universal Sonnenblenden-Clip für Pod 1/2 & Armaturenbrett-Keildock für Sensor-Puck (`PCBA 05D`) | [`05_accessories/car_sun_visor_pod3_clip.stl`](../../../hardware/cad/stl/05_accessories/car_sun_visor_pod3_clip.stl), [`05_accessories/car_dashboard_wedge_dock.stl`](../../../hardware/cad/stl/05_accessories/car_dashboard_wedge_dock.stl) | [`05_accessories/car_sun_visor_pod3_clip.scad`](../../../hardware/cad/scad/05_accessories/car_sun_visor_pod3_clip.scad), [`car_dashboard_wedge_dock.scad`](../../../hardware/cad/scad/05_accessories/car_dashboard_wedge_dock.scad) |

---

### 9.2 Baukasten-Komponenten, CSG-Submodule & 3D-Prüfdummies (`components/` & `00_common/`)

In den `components/`-Unterverzeichnissen (kompiliert aus `parts/` und `00_common/dummies/`) liegen sämtliche modularen CSG-Grundkörper, Verriegelungsmechanismen, Dichtungsprofile und maßhaltigen 3D-Platinen-/Geräte-Dummies der v10.0 Architektur:

#### 9.2.1 Globale Parametrik & 3D-Elektronik-/Headset-Dummies (`00_common/`)

| Modul / Dummy | OpenSCAD Quelle (`hardware/cad/scad/00_common/`) | Exportierte STL (`hardware/cad/stl/`) | Beschreibung & v10.0 Spezifikation |
| :--- | :--- | :--- | :--- |
| **Globale System-Parameter** | [`00_common/parameters.scad`](../../../hardware/cad/scad/00_common/parameters.scad) | *(Header-Include)* | Zentrale Wandstärken, Spaltmaße ($\pm 0{,}15\,\text{mm}$ MJF), Dual-Rail Schienenhöhen und Gehäuse-Außenmaße für alle Knoten |
| **Schraubdome & Mutterntaschen** | [`00_common/screw_bosses.scad`](../../../hardware/cad/scad/00_common/screw_bosses.scad) | *(Header-Include)* | Lötkolbenfreie DIN 934 Sechskant-Mutterntaschen (M2, M2.5, M3, M4, M5), Standoffs und M4-Silentblock-Montageohren |
| **Dummy `PCBA 01` (Main Box)** | [`00_common/dummies/dummy_main_pcb.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_main_pcb.scad) | [`01_main_box/components/dummy_main_pcb.stl`](../../../hardware/cad/stl/01_main_box/components/dummy_main_pcb.stl) | 3D-Prüfdummy der 4-Lagen `PCBA 01` ($85 \times 55\,\text{mm}$, $77 \times 47\,\text{mm}$ Lochbild) inkl. `ESP32-S31`, `3× FSC-BT802`, `USB2517I`, `SX1262` LoRa, DTM-6, 16-Pin Peripherie & MicroSD-Slot |
| **Dummy Flat-LiPo Akku** | [`00_common/dummies/dummy_lipo_battery.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_lipo_battery.scad) | [`01_main_box/components/dummy_lipo_battery.stl`](../../../hardware/cad/stl/01_main_box/components/dummy_lipo_battery.stl) | 3D-Prüfdummy des 2.200 mAh 1S1P LiPo-Notstromakkus ($67 \times 38 \times 5{,}0\,\text{mm}$) mit NTC-Zuleitung und Molex Micro-Fit Stecker |
| **Dummy `PCBA 03` (Smart Cartridge)** | [`00_common/dummies/dummy_adapter_pcb.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_adapter_pcb.scad) | [`03_pod_cartridges/components/dummy_adapter_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_adapter_pcb.stl) | 3D-Prüfdummy der `PCBA 03` ($42 \times 48\,\text{mm}$, $36 \times 42\,\text{mm}$ Lochbild) inkl. `ESP32-C6`, `SW3516` 30W USB-PD Buck, `ES8388` Codec, `CH554E`, `TS5A23157`, `FSC-BT802`+`PE4312` (`B.Cu`) & 4x MOSFET-Endstufen |
| **Dummy OEM-Intercoms & Booster** | [`00_common/dummies/dummy_intercom_units.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_intercom_units.scad) | *(Baugruppen-Include)* | Photorealistische 3D-Referenzmodelle für **Cardo Packtalk Edge** ($84 \times 46\,\text{mm}$ mit Air-Mount & Drehrad), **Sena Spider X Slim** (mit Quick-Clamp) und 5V HF-Booster |
| **Dummy `PCBA 09` (OMM UCS 2.4 GHz)** | [`00_common/dummies/dummy_omm_ucs_pcb.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_omm_ucs_pcb.scad) | [`03_pod_cartridges/components/dummy_omm_ucs_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm_ucs_pcb.stl) | 3D-Prüfdummy der `PCBA 09` (`ESP32-C6`, `ESP32-PICO-V3-02`, `ES8388`, USB-C `J1`, `BAT1` auf `B.Cu` direkt unter `J1`, `J_HELMET` rechts & 1000 mAh LiPo `Typ 603040`) |
| **Dummy `PCBA 10` (OMM Universal Tri-Band)** | [`00_common/dummies/dummy_omm446_ucs_pcb.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_omm446_ucs_pcb.scad) | [`03_pod_cartridges/components/dummy_omm446_ucs_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm446_ucs_pcb.stl) | 3D-Prüfdummy der Universal-Platine `PCBA 10` (Tri-Band 2.4 GHz OMM + BT-Mesh/Bridge + `NiceRF DMR818S` PMR446/DMR, `BAT1` unter `J1` & 1000 mAh LiPo) |
| **Dummy OMM Transceiver-Platine** | [`00_common/dummies/dummy_omm_transceiver_pcb.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_omm_transceiver_pcb.scad) | [`03_pod_cartridges/components/dummy_omm_transceiver_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm_transceiver_pcb.stl) | 3D-Prüfdummy für stationären Kassetten-Transceiver-Ausbau mit Koax-Pigtails |
| **Dummy M8 Bordnetzstecker** | [`00_common/dummies/dummy_m8_connector.scad`](../../../hardware/cad/scad/00_common/dummies/dummy_m8_connector.scad) | [`02_pod_base/components/dummy_m8_connector.stl`](../../../hardware/cad/stl/02_pod_base/components/dummy_m8_connector.stl) | 3D-Prüfdummy der wasserdichten M8 / JST-JWPF Bordnetz-Flanschverschraubung |

#### 9.2.2 Zentralbox-Komponenten (`01_main_box/components/`)

* [`000_monocoque_tub.stl`](../../../hardware/cad/stl/01_main_box/components/000_monocoque_tub.stl) ([`parts/000_monocoque_tub.scad`](../../../hardware/cad/scad/01_main_box/parts/000_monocoque_tub.scad)): Isolierter v10.0 Dual-Rail Monocoque-Wannenkörper ($110 \times 74 \times 38\,\text{mm}$) mit Rail 1 ($Z = 18{,}0\,\text{mm}$), Rail 2 C-Nuten ($Z = 33{,}0\,\text{mm}$) und Keilanzug-Tasche.
* [`010_slide_tray.stl`](../../../hardware/cad/stl/01_main_box/components/010_slide_tray.stl) ([`parts/010_slide_tray.scad`](../../../hardware/cad/scad/01_main_box/parts/010_slide_tray.scad)): Isolierter v10.0 Einschub-Zwischenboden ($104{,}4 \times 68{,}0\,\text{mm}$) mit LiPo-Wanne, Taoglas Antennen-Nestern und Konvektionsschlitzen.
* [`020_slide_lid.stl`](../../../hardware/cad/stl/01_main_box/components/020_slide_lid.stl) ([`parts/020_slide_lid.scad`](../../../hardware/cad/scad/01_main_box/parts/020_slide_lid.scad)): Isolierter v10.0 L-Schiebedeckel mit Keilanzug-Nase, Gore ePTFE-Membransitz, Tropfnase und Slam-to-Shut Riegeln.
* [`01_lower_tub_empty.stl`](../../../hardware/cad/stl/01_main_box/components/01_lower_tub_empty.stl) ([`parts/000_lower_base.scad`](../../../hardware/cad/scad/01_main_box/parts/000_lower_base.scad)) & [`02_corner_screws_enclosure.stl`](../../../hardware/cad/stl/01_main_box/components/02_corner_screws_enclosure.stl) ([`parts/001_lower_screws_enclosure.scad`](../../../hardware/cad/scad/01_main_box/parts/001_lower_screws_enclosure.scad)): Unbeschnittener Basis-Wannenrohling & Eckpfeiler für CSG-Differenzstufen.
* [`03_pcb_standoffs.stl`](../../../hardware/cad/stl/01_main_box/components/03_pcb_standoffs.stl) ([`parts/002_pcb_standoffs.scad`](../../../hardware/cad/scad/01_main_box/parts/002_pcb_standoffs.scad)): 4x M2.5/M3 Platinen-Abstandshalter ($77{,}0 \times 47{,}0\,\text{mm}$ Stichmaß für `PCBA 01`).
* [`04_mounting_ears.stl`](../../../hardware/cad/stl/01_main_box/components/04_mounting_ears.stl) ([`parts/004_mounting_ears.scad`](../../../hardware/cad/scad/01_main_box/parts/004_mounting_ears.scad)): 4x Äußere M4 Silentblock-Flanschohren ($128 \times 46\dots 56\,\text{mm}$ Stichmaß).
* [`05_sealing_groove.stl`](../../../hardware/cad/stl/01_main_box/components/05_sealing_groove.stl) ([`parts/005_sealing_groove.scad`](../../../hardware/cad/scad/01_main_box/parts/005_sealing_groove.scad)), [`06_mid_tray_frame.stl`](../../../hardware/cad/stl/01_main_box/components/06_mid_tray_frame.stl) ([`parts/010_mid_tray_frame.scad`](../../../hardware/cad/scad/01_main_box/parts/010_mid_tray_frame.scad)), [`07_mid_partition_floor.stl`](../../../hardware/cad/stl/01_main_box/components/07_mid_partition_floor.stl) ([`parts/011_mid_partition_floor.scad`](../../../hardware/cad/scad/01_main_box/parts/011_mid_partition_floor.scad)), [`08_lid_plate.stl`](../../../hardware/cad/stl/01_main_box/components/08_lid_plate.stl) ([`parts/020_lid_plate.scad`](../../../hardware/cad/scad/01_main_box/parts/020_lid_plate.scad)) & [`09_battery_antenna_bridge.stl`](../../../hardware/cad/stl/01_main_box/components/09_battery_antenna_bridge.stl) ([`parts/013_battery_antenna_bridge.scad`](../../../hardware/cad/scad/01_main_box/parts/013_battery_antenna_bridge.scad)): Modulare CSG-Teilgeometrien (inkl. [`parts/012_front_cutouts.scad`](../../../hardware/cad/scad/01_main_box/parts/012_front_cutouts.scad) Frontwand-Stanzwerkzeug).

#### 9.2.3 Satelliten-Pod & Halterungs-Komponenten (`02_pod_base/components/`)

* [`002_pod_housing_base.stl`](../../../hardware/cad/stl/02_pod_base/components/002_pod_housing_base.stl) ([`parts/015_pod_monocoque_tub.scad`](../../../hardware/cad/scad/02_pod_base/parts/015_pod_monocoque_tub.scad)), [`011_pod_slide_tray.stl`](../../../hardware/cad/stl/02_pod_base/components/011_pod_slide_tray.stl) ([`parts/014_pod_dry_flap.scad`](../../../hardware/cad/scad/02_pod_base/parts/014_pod_dry_flap.scad)) & [`021_pod_slide_lid.stl`](../../../hardware/cad/stl/02_pod_base/components/021_pod_slide_lid.stl) ([`parts/013_pod_slide_lid.scad`](../../../hardware/cad/scad/02_pod_base/parts/013_pod_slide_lid.scad)): Isolierte v10.0 Monocoque-Komponenten des Satelliten-Pods (Typ B).
* [`012_universal_actuator_slide_bracket.stl`](../../../hardware/cad/stl/02_pod_base/components/012_universal_actuator_slide_bracket.stl) ([`parts/012_universal_actuator_slide_bracket.scad`](../../../hardware/cad/scad/02_pod_base/parts/012_universal_actuator_slide_bracket.scad)): Stufenlos verstellbare 2-fach Aktuator-Schlittenschiene (15–85 mm) mit EPDM-Endstopfen.
* [`016_fob_magnetic_lock_mechanism.stl`](../../../hardware/cad/stl/02_pod_base/components/016_fob_magnetic_lock_mechanism.stl) ([`parts/016_fob_magnetic_lock_mechanism.scad`](../../../hardware/cad/scad/02_pod_base/parts/016_fob_magnetic_lock_mechanism.scad)): Bistabiler magnetischer Diebstahlschutz-Verriegelungsmechanismus (Schnittmodell zur Prüfung der Polorientierung mit dem Smart-Keyfob).
* [`008_pod_base_usbc_cap_tpu.stl`](../../../hardware/cad/stl/02_pod_base/components/008_pod_base_usbc_cap_tpu.stl) ([`parts/008_pod_base_usbc_cap_tpu.scad`](../../../hardware/cad/scad/02_pod_base/parts/008_pod_base_usbc_cap_tpu.scad)): Wasserdichter TPU-Staubschutzstopfen mit Fangleine für den rückwärtigen USB-C Port B.
* [`010_saddlebag_hole_grommet_split.stl`](../../../hardware/cad/stl/02_pod_base/components/010_saddlebag_hole_grommet_split.stl) ([`parts/010_saddlebag_hole_grommet_split.scad`](../../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad)): Zweiteilige Zero-Drill TPU-Kofferdurchführung für $\varnothing 19\,\text{mm}$ OEM-Durchbrüche.
* [`011_gopro_hirth_lock.stl`](../../../hardware/cad/stl/02_pod_base/components/011_gopro_hirth_lock.stl) ([`parts/011_gopro_hirth_lock.scad`](../../../hardware/cad/scad/02_pod_base/parts/011_gopro_hirth_lock.scad)): Radiale 36-Zahn Actioncam/Hirth-Stirnverzahnung ($10^\circ$-Rastung) für [`radar_swivel_tilt_cradle.scad`](../../../hardware/cad/scad/02_pod_base/radar_swivel_tilt_cradle.scad).
* [`cots_magnetic_frame_dock_body.stl`](../../../hardware/cad/stl/02_pod_base/components/cots_magnetic_frame_dock_body.stl) & [`cots_magnetic_frame_clamp.stl`](../../../hardware/cad/stl/02_pod_base/components/cots_magnetic_frame_clamp.stl) ([`parts/cots_magnetic_frame_dock.scad`](../../../hardware/cad/scad/02_pod_base/parts/cots_magnetic_frame_dock.scad)): Einzelteile des platinenlosen 2-Pin COTS Magnet-Rahmendocks (sowie [`009_magsafe_frame_dock.stl`](../../../hardware/cad/stl/02_pod_base/components/009_magsafe_frame_dock.stl), `_lid.stl`, `_clamp.stl` aus [`parts/009_magsafe_frame_dock.scad`](../../../hardware/cad/scad/02_pod_base/parts/009_magsafe_frame_dock.scad)).
* [`01_pod_tunnel_base.stl`](../../../hardware/cad/stl/02_pod_base/components/01_pod_tunnel_base.stl), [`02_pod_rear_m8_gland.stl`](../../../hardware/cad/stl/02_pod_base/components/02_pod_rear_m8_gland.stl), [`03_pod_bulkhead_partition.stl`](../../../hardware/cad/stl/02_pod_base/components/03_pod_bulkhead_partition.stl), [`04_pod_guide_grooves.stl`](../../../hardware/cad/stl/02_pod_base/components/04_pod_guide_grooves.stl), [`05_pod_strap_hooks.stl`](../../../hardware/cad/stl/02_pod_base/components/05_pod_strap_hooks.stl), [`06_fender_curved_saddle.stl`](../../../hardware/cad/stl/02_pod_base/components/06_fender_curved_saddle.stl) & [`07_pod_slide_dock_core.stl`](../../../hardware/cad/stl/02_pod_base/components/07_pod_slide_dock_core.stl): Modulare CSG-Teilgeometrien des Pod-Gehäuses und der Fender-Adaption.

#### 9.2.4 Pod-Kassetten & OMM-Komponenten (`03_pod_cartridges/components/` & `parts/`)

* [`cartridge_insert_omm_ucs.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/cartridge_insert_omm_ucs.stl) ([`parts/06_insert_omm_ucs.scad`](../../../hardware/cad/scad/03_pod_cartridges/parts/06_insert_omm_ucs.scad)): Formschlüssiges Kassetten-Inlay zur Aufnahme des OMM UCS / OMM-446 Moduls im Satelliten-Pod.
* [`dummy_adapter_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_adapter_pcb.stl), [`dummy_omm_ucs_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm_ucs_pcb.stl), [`dummy_omm446_ucs_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm446_ucs_pcb.stl) & [`dummy_omm_transceiver_pcb.stl`](../../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm_transceiver_pcb.stl): Exportierte 3D-Platinendummies für `PCBA 03`, `PCBA 09` und `PCBA 10`.

#### 9.2.5 Front-Knoten & Cockpit-Komponenten (`04_front_node/components/` & `parts/`)

* [`001_front_node_monocoque_tub.stl`](../../../hardware/cad/stl/04_front_node/components/001_front_node_monocoque_tub.stl) / [`01_front_node_base_tub.stl`](../../../hardware/cad/stl/04_front_node/components/01_front_node_base_tub.stl) ([`parts/000_front_node_base_tub.scad`](../../../hardware/cad/scad/04_front_node/parts/000_front_node_base_tub.scad)): Unbeschnittener v10.0 Monocoque-Wannenrohling ($98 \times 68 \times 22\,\text{mm}$) mit längsseitigen C-Führungsnuten ($Z = 16{,}5\,\text{mm}$), vorderer Keilanzug-Tasche und Heckportal.
* [`02_pcb_standoffs.stl`](../../../hardware/cad/stl/04_front_node/components/02_pcb_standoffs.stl) ([`parts/001_pcb_standoffs.scad`](../../../hardware/cad/scad/04_front_node/parts/001_pcb_standoffs.scad)): 4x Interne M2.5 Platinen-Abstandshalter ($75{,}0 \times 43{,}0\,\text{mm}$ Stichmaß für `PCBA 05`).
* [`03_mounting_ears.stl`](../../../hardware/cad/stl/04_front_node/components/03_mounting_ears.stl) ([`parts/004_mounting_system.scad`](../../../hardware/cad/scad/04_front_node/parts/004_mounting_system.scad)): 4-in-1 Universal-Montagesystem (2x M4/M5 Silentblock-Flanschohren, AMPS 4-Loch-Senkungen $38 \times 30\,\text{mm}$, gekreuzte Kabelbinder-Tunnel und 3M Dual-Lock-Vertiefung).
* [`04_cable_combs.stl`](../../../hardware/cad/stl/04_front_node/components/04_cable_combs.stl) ([`parts/005_cable_combs.scad`](../../../hardware/cad/scad/04_front_node/parts/005_cable_combs.scad)): Mehrkanal-Kabeldurchführungs-Kämme und Poka-Yoke Beschriftungswerkzeuge (zusammen mit [`parts/002_acoustic_vent.scad`](../../../hardware/cad/scad/04_front_node/parts/002_acoustic_vent.scad) Knowles MEMS Schallkanal & [`parts/003_sealing_system.scad`](../../../hardware/cad/scad/04_front_node/parts/003_sealing_system.scad) Dichtungssystem).
* [`dummy_front_node_pcb.stl`](../../../hardware/cad/stl/04_front_node/components/dummy_front_node_pcb.stl) ([`parts/006_dummy_front_node_pcb.scad`](../../../hardware/cad/scad/04_front_node/parts/006_dummy_front_node_pcb.scad)): Maßhaltiger 3D-Prüfdummy der 4-Lagen `PCBA 05` ($82 \times 50\,\text{mm}$) inkl. `ESP32-S31-WROOM-1U`, `ESP32-C5-WROOM-1U` (`ANT1` U.FL), `FSC-BT802` (`ANT3`), `SW3526` und sämtlicher Randsteckverbinder.

---
