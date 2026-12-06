# 08 - Mechanische Gehäuse, CAD-Konstruktion & Dichtungssystem (Alle Baugruppen)

*(Hinweis: Sämtliche CAD- und 3D-Baugruppenansichten werden im Zuge der finalen Render-Phase aktualisiert).*

Dieses Dokument spezifiziert die mechanische Konstruktion, das Thermomanagement, das IP67/IP69K-Gehäusedesign, die Kinematik des Auto-Eject-Schnellwechselsystems sowie alle CAD- und STL-Modelle aller Gehäuse-Baugruppen der OpenMotorBridge v10.0 Standardized Node Architecture:
1. **Zentrale Steuerbox (Typ A):** v10 Dual-Rail Monocoque Slide-In Plattform (`000_monocoque_tub.scad`, `010_slide_tray.scad`, `020_slide_lid.scad`) mit 5-seitig geschlossener Monocoque-Wanne, schraubenlos einschiebbarem Zwischenboden (Rail 1 bei $Z = 18{,}0\,\text{mm}$ mit integriertem 1S LiPo-Akkubett sowie vertieften Klebenestern für Taoglas FXP895 LoRa-868 und Taoglas FXP73 2.4-GHz), 100 % kabelfreiem L-Schiebedeckel (Rail 2 bei $Z = 33{,}0\,\text{mm}$ mit Slam-to-Shut PA12-Schnappriegeln), rückseitigem MicroSD-Wartungsfenster und optionalem SMA-Antennendurchgang in der festen Wannenschwelle sowie planarem 4-Layer Kupfer-Wärmespreader.
2. **Universeller Koffer-Satelliten-Pod (Typ B):** Baugleiches Monocoque-Gehäuse (`015_pod_monocoque_tub.scad`, `014_pod_dry_flap.scad`, `013_pod_slide_lid.scad`, `016_fob_magnetic_lock_mechanism.scad`) für beide Satelliten-Pods (Pod 1 & 2 Audio/Intercom, 2x symmetrisch) mit werkzeuglosem L-förmigem Slide-in Deckel, fester $14{,}0\,\text{mm}$ Rückwand (mit festem optionalem SMA-Antennendurchbruch), verdeckter PA12 U-Joch FOB-Magnetverriegelung mit nach unten greifenden **PA12-Plastikkrallen** (Öffnen über Smart-Keyfob), eingelegter TPU-Spritzschutzklappe (Dry-Flap), integrierter Koffer-USB-Ladebuchse (5V/12V PD bis zu 30W), direkter EPDM-Nestaufnahme mit wandgeführten Aktuator-Querstreben (`012_universal_actuator_slide_bracket.scad` in `Rail 1`) für OEM-Intercoms (Sena SPIDER X Slim, Cardo Packtalk Edge, OMM 2.4 GHz UCS, Midland PMR446) oder 100 % wasserdichter Dry-Box sowie 4-Draht-Automotive-Bus mit 4-Pin IP67 Magnet-Abrissschnittstelle.
3. **Universal Front-Knoten (Typ C):** Ultrakompakter Cockpit- & Sensor-Hub ($98{,}0 \times 68{,}0 \times 22{,}0\,\text{mm}$) in der v10 Monocoque-Architektur (`00_front_node_tub.scad`, `01_front_node_lid.scad`) für die $82 \times 50\,\text{mm}$ 4-Lagen `PCBA 05` mit 4-in-1 Universal-Befestigungssystem (AMPS, Riser-Klemme, Silentblöcke, 3M Dual-Lock), Direktanbindung an die symmetrischen Dual Under-Perch Spiegel-Pods (`PCBA 05C`), 5-Port USB-C Handschuhfach-Hub (`PCBA 05B`, $82 \times 54 \times 15\,\text{mm}$), 4-adrigem Automotive-Backbone (ohne Tankdemontage!) und abgesetztem aerodynamischem Sensor-Puck (`PCBA 05D`, $38 \times 38 \times 15\,\text{mm}$ modularer Schnapp-Rastbasis für die $34 \times 34\,\text{mm}$ PCBA 05D mit u-blox SAM-M10Q GNSS und TI TMP117 / OPT3001 Sensoren im Anströmbereich).
4. **2-in-1 LoRa Smart-Keyfob & Pager (Typ D):** Ultrakompakter Taschenbegleiter ($58{,}0 \times 34{,}0 \times 13{,}0\,\text{mm}$) aus PA12-MJF mit umlaufendem TPU-Kantenschutz, integriertem N52-Neodym-Auswerferschlüssel, $0{,}5\,\text{mm}$ Mu-Metall-Flussschirmung, MagSafe/Qi-Induktionsladeaufnahme, LRA-Haptikmotor und drahtlosem SX1262 LoRa/BLE Alarm-Pager.
5. **Fahrzeugspezifische Referenz-Montagekits (Zero-Drill):** Vollständig konstruierte, zerstörungsfreie Bolt-On Montagekits für CVO Road Glide ST (Kit 1), Road King Special (Kit 2), Classic Bagger & Cruiser (Kit 3) sowie Adventure & Touring Enduros (BMW GS, KTM Adventure, Africa Twin - Kit 4 mit minimalem Unterbrücken-Radarträger).

---

## 1. Gehäuse Typ A: Zentrale Steuerbox (v10 Dual-Rail Monocoque Slide-In Plattform)

> [!IMPORTANT]
> **v10 Architektur-Standard: Dual-Rail Monocoque Slide-In Plattform (Vollständige Parität zum Pod-Prinzip)**  
> Die Zentralbox (Typ A) ist von der historischen 3-Teile-Sandwich-Verschraubung (4 lange Eckschrauben durch Kamine) auf die **v10 Dual-Rail Monocoque Slide-In Plattform** umgestellt:
> 1. **Monolithische Monocoque-Wanne (`000_monocoque_tub.scad`):** Einteiliger, 5-seitig geschlossener PA12-MJF-Wannenkörper mit 100 % dichtem, homogenem Boden (2,5 mm Wandstärke) und 4x M4 Silentblock-Ohren ($128 \times 46\dots 56\,\text{mm}$). Die Platine PCBA 01 ($85 \times 55\,\text{mm}$) wird bei offenem Gehäuse direkt von oben auf 4x integrierte M2.5/M3-Dome ($77 \times 47\,\text{mm}$ Raster) mit rückseitig versenkten DIN 934 Mutterntaschen verschraubt. Alle vorderen Anschlüsse (Deutsch DTM-6, 16-Pin Peripherie, USB-C und SW1-Taster) sitzen fest in der vorderen Stirnwand.
> 2. **Mittlere Führungsebene Rail 1 ($Z = 18{,}0\,\text{mm}$, `010_slide_tray.scad`):** Werkzeuglos einschiebbarer Zwischenboden (Slide-In Tray). Führt formschlüssig in Längsnuten der Wannenseitenwände und trennt die Platinenkammer hermetisch vom Akku- und Antennendeck – komplett ohne zusätzliche Schrauben. Hält den 1S LiPo-Pufferakku (67 x 38 x 5 mm) in integrierter Wanne, Taoglas FXP895 (LoRa 868 MHz) und FXP73 (2.4 GHz) in vertieften Klebenestern, verfügt über Kabeldurchführungen (J7 Akku, U.FL Koax) und Konvektionsschlitze zur Kamin-Entwärmung der PCBA 01 Leistungsstufe.
> 3. **Obere Führungsebene Rail 2 ($Z = 33{,}0\,\text{mm}$, `020_slide_lid.scad`):** L-förmiger Schiebedeckel (L-Slide Lid). Die seitlichen Führungszungen gleiten in tiefe C-Nuten unter einem massiven PA12-Dachüberstand ($Z = 35{,}5\dots 38{,}0\,\text{mm}$), was ein vertikales Aufhebeln unter Vibrationen absolut unmöglich macht. Beim Einschieben nach vorne greift die Keilnase (15° Keilanzug) in die vordere Stirnwandtasche und komprimiert die Dichtung hermetisch.
> 4. **Integrierte Heckwand mit Slam-to-Shut Verriegelung:** Der vertikale Schenkel des L-Deckels schließt das rückseitige Einschubportal oberhalb der $15{,}0\,\text{mm}$ Wannen-Schwelle und überlappt diese mit einer abtropfenden Labyrinth-Schürze. Zwei nicht-metallische PA12-Schnappriegel an den Ecken rasten beim Einschieben formschlüssig in die Schwellentaschen ein (Entriegelung werkzeuglos oder über Münz-/Hebelschlitz an der Heckseite).
> 5. **Rückseitige Schwelle & Servicezugang:** Die feste untere Wannen-Schwelle ($Z = 0\dots 15{,}0\,\text{mm}$) beherbergt ein direkt von außen zugängliches MicroSD-Wartungsfenster (wasserdichte Silikonkappe) und einen optionalen SMA-Antennenport.

Das Gehäuse der Zentralbox ist als ultravibrationsfestes IP67/IP69K-Gehäuse aus **PA12 (MJF-Verfahren)** gefertigt:

- **Außenabmessungen:** $110{,}0 \times 74{,}0 \times 38{,}0\,\text{mm}$ (L x B x H; monolithischer Wannenkörper $38{,}0\,\text{mm}$ mit L-Schiebedeckel).
- **Befestigung:** 4x integrierte Außenlaschen an der Wanne mit **Lochabstand $128{,}0 \times 46\dots 56\,\text{mm}$** für schwingungsdämpfende **M4 Silentblöcke (Shore 50A EPDM)** zur Entkopplung hochfrequenter Motorvibrationen.
- **Lichte Innenmaße:** $105{,}0 \times 69{,}0 \times 35{,}5\,\text{mm}$ (optimiert für die $85{,}0 \times 55{,}0\,\text{mm}$ 4-Layer Hauptplatine PCBA 01 mit symmetrischem Randabstand von $10{,}0\,\text{mm}$ in X und $7{,}0\,\text{mm}$ in Y).
- **Material & Fertigung:** PA12 im HP Multi Jet Fusion (MJF) 3D-Druck (min. $2{,}5\,\text{mm}$ Wandstärke), kugelgestrahlt, im Heißbad chemisch geglättet und hydrophob versiegelt.
- **Schutzart:** IP67 / IP69K (strahlwasser- und tauchdicht bis $1\,\text{m}$ Wassertiefe sowie dampfstrahlbeständig).
- **100% Schraubenlose Kappendemontage & Beliebig Oft Wiederverschließbar:** Der gesamte obere Gehäuseverbund (Zwischenboden und Deckel) kommt ohne eine einzige vertikale Gehäuseschraube aus. Die Platine ist über formschlüssig ins PA12 eingedruckte **DIN 934 Sechskantmutter-Taschen** verschraubt. Messing-Gewindeeinsätze oder selbstschneidende Schrauben in Kunststoff sind eliminiert.

### 1.1 3D-CAD-Modell & Dual-Rail Monocoque Schichtaufbau

![OpenMotorBridge Zentralbox Geschlossenes 3D Gehäuse](../images/cad/main_box_enclosure_cad.png)

*Abbildung 8.1: Photorealistisches 3D-CAD-Modell der geschlossenen Zentralbox (Typ A) in der v10 Dual-Rail Monocoque-Konstruktion mit vorderen Schnittstellen (DTM-6, 16-Pin Peripherie, USB-C Kappe, SW1 Taster mit RGB-Linse) und zentralem Gore ePTFE Druckausgleichsventil.*

```
+------------------------------------------------------------+  ^
| 1. L-SCHIEBEDECKEL (Rail 2 C-Nut Führung bei Z = 33,0 mm)  |  |
|    * Gore ePTFE Druckausgleichsmembran (Ø 11,5 mm)         |  | 38,0 mm
|    * 15° Keilnase an der Front für Keilanzug-Dichtungsdruck|  | Gesamt-
|    * Integrierte Heckwand mit abtropfender Labyrinth-Schürze|  | höhe
|    * 2x Slam-to-Shut PA12-Schnappriegel in die Heckschwelle |  | (PA12-
|    * 100% kabelfreier Deckel (keine Antennen im Deckel;    |  |  Wanne)
|      vollkommen stressfreies Einschieben & Warten)         |  |
+------------------------------------------------------------+  |
| 2. EINSCHIEBBARER ZWISCHENBODEN (Rail 1 bei Z = 18,0 mm)   |  |
|    * Integriertes Akkubett für 1S LiPo (67 x 38 x 5 mm)    |  |
|    * Vertieftes Klebenest für Taoglas FXP895 (LoRa 868 MHz)|  |
|    * Vertieftes Klebenest für Taoglas FXP73 (2.4 GHz)      |  |
|    * Konvektionsschlitze für Kamin-Entwärmung der Platine  |  |
|    * Scheuerfreie Kabeldurchführungen (J7 Akku, U.FL Koax) |  |
|    * Ergonomischer Heck-Ziehgriff für werkzeuglosen Service|  |
+------------------------------------------------------------+  |
| 3. MONOLITHISCHE MONOCOQUE-WANNE (Z = 0..38,0 mm)          |  |
|    * 4-Layer Hauptplatine PCBA 01 (85 x 55 mm) auf 3,5 mm  |  |
|      Domen (77 x 47 mm Lochabstand, DIN 934 M2.5/M3 Taschen)|  |
|    * Feste vordere Stirnwand für DTM-6, 16-Pin, USB-C, SW1 |  |
|    * Feste hintere Schwelle (Z = 0..15 mm) mit MicroSD-Slot|  |
|      und Schnappriegeltaschen für die Heckwand             |  |
|    * 4x M4 Silentblock-Befestigungsohren (128 x 46..56 mm) |  |
|    * 100% geschlossener, leckagefreier Boden (2,5 mm Wand) |  |
+------------------------------------------------------------+  v
```

### 1.2 3D-Explosionsdarstellung & Schichtaufbau (CAD Fitting)

![OpenMotorBridge Zentralbox Exploded 3D CAD Fitting](../images/cad/main_box_full_assembly_exploded_3d.png)

*Abbildung 8.2: Maßstabsgetreue 3D-CAD-Explosionsdarstellung der Zentralbox entlang der vertikalen Z-Achse. Sichtbar sind: Monocoque-Wanne mit integrierten Domen und Stirnwandports, bestückte PCBA 01 v10 (ESP32-S31 mit On-Board Johanson Keramikantenne ANT3, Triple-FSC-BT802 Bluetooth 5.1 Audio-Transceiver für Fahrer, Sozius und Smartphone, USB2517I 7-Port Hub, SX1262 LoRa mit ANT1 U.FL Port, U12 Quad Power Switch), einschiebbarer Zwischenboden mit LiPo-Akkubett und Taoglas Dual-Flexantennen sowie der L-Schiebedeckel mit Gore-Membran und integrierter Heckwand.*

### 1.3 3D-Röntgenansicht & Zusammenbau-Fitting

![OpenMotorBridge Zentralbox Mated 3D X-Ray CAD Fitting](../images/cad/main_box_assembly_mated_3d.png)

*Abbildung 8.3: Transparente 3D-Röntgenansicht der vollständig geschlossenen Zentralbox. Erkennbar sind die spielfreien Bauteilfreiräume, die geschützte Akku-Lagerung auf dem Zwischenboden, die durchgängige Konvektion über die Zwischenbodenschlitze, der scheuerfreie Kabelverlauf zur Frontstirnwand und das rückseitige MicroSD-Wartungsfenster in der unteren Schwelle.*

### 1.4 Maßstabsgetreuer Längs- & Querschnitt (X-Z Thermik & Y-Z Kabelführung)

![OpenMotorBridge Zentralbox Cross Sections](../images/cad/main_box_assembly_cross_section.png)

*Abbildung 8.5: Exakte 2D-Schnittansichten der Zentralbox (X-Z und Y-Z Ebenen).*

---

## 2. Thermomanagement & Planare PCB-Entwärmung (Kupferbolzenfrei)

Die Gesamtabwärme der Zentralbox liegt im normalen Fahrbetrieb bei lediglich **$\approx 1{,}5\,\text{W}$** (Peak bei maximaler Schnellladung: $2{,}45\,\text{W}$).

```
       4-LAYER LEITERPLATTE (PLANARER KUPFER-WÄRMESPREADER)
+--------------------------------------------------------+
| [ LM5164 Buck ]     [ BQ24075 UPS ]     [ ESP32-S31 ]  | <-- Bauelemente (SMD)
|   (100V DCDC)       (Power-Path)        (Dual-Core)    |
+--------------------------------------------------------+
| ####################################################### | <-- Layer 2: Durchgehende Solid GND Plane
+--------------------------------------------------------+
| ####################################################### | <-- Layer 3: Split Power / GND Planes
+--------------------------+-----------------------------+     (JLC04161H-7628 Standard, 93.5 cm² Fläche)
                           |
 +-------------------------v-----------------------------+
 | 11x ZWISCHENBODEN-KONVEKTIONSSCHLITZE & INNENLUFT     | <-- Freie Zirkulation in 210 cm³
 | (Wärme verteilt sich homogen im gesamten Gehäuse)     |     Luftvolumen & Gore ePTFE-Vent
 +-------------------------+-----------------------------+
                           v
          Abgabe über PA12-Gehäuseoberfläche (300 cm²) an Fahrtwind
```

1. **Planare 4-Layer PCB-Entwärmung ($85 \times 55\,\text{mm}$):** Die durchgehenden Kupfer-Innenlagen der FR4-Platine (JLC04161H-7628 Standard mit $17{,}5\,\mu\text{m}$ bzw. optional $35\,\mu\text{m}$) leiten die geringe Abwärme von $\approx 1{,}5\,\text{W}$ blitzschnell ab ($\lambda = 390\,\text{W/(m}\cdot\text{K)}$) und verteilen sie homogen über die gesamte Platinenfläche - ganz ohne mechanische Kühlkörper oder Kupferbolzen.
2. **11x Optimierte Konvektionsschlitze im Zwischenboden:** 5 Schlitze an der Rückkante ($Y = 58\,\text{mm}$), 4 an den Flanken und 2 an der Front lassen die Luft ungehindert in die Deckelkammer aufsteigen.
3. **Thermische Sicherheitsmargen im Extrem-Stresstest (Stau bei $45\,^\circ\text{C}$ Hitze + $13\,^\circ\text{C}$ Motorwärme = $58\,^\circ\text{C}$ unter Sitz):**
   * **LM5164-Q1:** $T_j = 93{,}8\,^\circ\text{C}$ (Zulässig bis $+150\,^\circ\text{C}$ $\rightarrow$ $+56{,}2\,^\circ\text{C}$ Reserve).
   * **ESP32-S31:** $T_j = 90{,}2\,^\circ\text{C}$ (Zulässig bis $+105\,^\circ\text{C}$ $\rightarrow$ $+14{,}8\,^\circ\text{C}$ Reserve).
   * **3.3V LDO:** $T_j = 110{,}4\,^\circ\text{C}$ (Zulässig bis $+125\,^\circ\text{C}$).
   * **1S LiPo Akku:** Verbleibt in der oberen Kammer sicher unter $60\,^\circ\text{C}$ (JEITA-NTC pausiert Ladevorgang bei $> 45\,^\circ\text{C}$).

### 2.2 Einschiebbarer Zwischenboden (`010_slide_tray.scad`): 1S LiPo-Akkuaufnahme & Antennennester
* **Integrierte LiPo-Akkutasche:** Auf der Oberseite des einschiebbaren Zwischenbodens (`010_slide_tray.scad`, Rail 1 bei $Z = 18{,}0\,\text{mm}$) sitzt eine formschlüssige Aussparung ($68{,}0 \times 39{,}0 \times 5{,}0\,\text{mm}$) für eine ultra-flache **2.200 mAh 1S LiPo-Pufferzelle** (Typ 504068 oder 503870). Durch die gezielte Vergrößerung der horizontalen Grundfläche statt der Bauhöhe bleibt die gesamte Gehäusehöhe der Zentralbox strikt bei **$38{,}0\,\text{mm}$**, sodass unter der Motorradsitzbank kein einziger Millimeter Freigang verloren geht.
* **100 % freier Querschnitt aller 11 Konvektionsschlitze:** Das Akkubett ist zentral bei $X = 17{,}0\dots 88{,}0\,\text{mm}$ und $Y = 13{,}0\dots 55{,}0\,\text{mm}$ platziert. Dadurch halten alle 11 Lüftungsschlitze (5 an der Rückkante, 4 an den Flanken, 2 an der Front) mindestens $2{,}5\dots 4{,}5\,\text{mm}$ Randabstand ein. Die Kaminwirkung und Innenluft-Zirkulation für die Abwärme von LM5164-Q1 und BQ24075 im Unterdeck bleibt uneingeschränkt erhalten.
* **Vibrationssicherung im Slide-In Tray:** Die LiPo-Zelle ruht auf einem $1{,}0\,\text{mm}$ EPDM-Moosgummistreifen im Akkubett des Zwischenbodens (`010_slide_tray.stl`) und wird über ein elastisches EPDM-Spannband bzw. die integrierten Haltezungen vibrationsfest (geprüft bis $20\,\text{g}$) gesichert – komplett schrauben- und werkzeuglos entnehmbar.
* **Integrierte Antennennester & Zugsicherung:** Auf dem Zwischenboden sitzen vertiefte Klebenester für die Taoglas FXP895 (LoRa 868 MHz) und Taoglas FXP73 (2.4 GHz). Gerundete Kabeldurchführungen (`J7` Akku, U.FL Koax) leiten die Anschlussleitungen scheuerfrei in die untere Platinenkammer.
* **Molex Micro-Fit 3.0 Akkuanschluss (`J_BAT` / `J7`):**
  * Pin 1: `VBAT+` ($+3{,}7\,\text{V}$ LiPo Pluspol über BQ24075)
  * Pin 2: `GND` (LiPo Masse mit integriertem Murata 10k NTC Temperaturfühler für JEITA-Ladeüberwachung)
* **Offene Stirnseiten-Kabelbucht ($70{,}0 \times 10{,}0\,\text{mm}$):**
  * Großzügige, zur Front ($Y=0\,\text{mm}$) hin vollkommen offene Ausklinkung ($X = 18\dots 88\,\text{mm}$) im Zwischenboden.
  * Lässt sämtliche Leitungen (Automotive Flachbandkabel, 16-Pin Peripherie-Harness, 12V Strom, LiPo-Akkukabel, 868 MHz LoRa Koax und 2.4 GHz Koax) beim Einschieben des Zwischenbodens völlig frei und ohne Fädel- oder Quetschgefahr passieren.

---

## 3. Stirnseitige Anschlüsse, Antennen-Aufnahmen & Rückwand-Option

```
                VORDERE STIRNWAND DER MONOCOQUE-WANNE
+-------------------------------------------------------------+
| +------------+  +--------+  +----------+  +---------------+ |
| | 1. USB-C   |  | 2. RGB |  | 3. SW1   |  | 4. Deutsch    | |
| |    Service |  |    LED |  |    Pair/ |  |    Automotive | |
| |    Alukappe|  |  Ø3.2mm|  |    Reset |  |    Flansch    | |
| +------------+  +--------+  +----------+  +---------------+ |
+-------------------------------------------------------------+
```

1. **Automotive Flansch (Zwei-Kabel-Architektur J1 & J6):** Automotive-Flansch mit integrierter Silikondichtung und 2x M3-Verschraubung ($28{,}0\,\text{mm}$ Lochabstand). Führt die Zwei-Kabel-Architektur der Zentralbox nach außen: Kabel 1 (6-Pin Deutsch DTM06-6S zur internen Silikon-Kabelpeitsche auf den vertikalen Platinen-Header `J1` Molex Micro-Lock Plus 1.25mm: KL30, KL15, GND, CAN-H, CAN-L, Shield) und Kabel 2 (16-Pin Automotive-Steckverbinder zur internen Kabelpeitsche auf den vertikalen Platinen-Header `J6` Molex Picoflex 1.27mm 2x08: 4 Stränge à 4 Adern für Front-Knoten 60W, Pod 1 30W, Pod 2 30W und Heck-Radar MR20 12V/Telemetrie). Sämtliche Anschlüsse auf PCBA 01 ragen vertikal nach oben (Pointing UP) in den gehäuseseitigen Kabelkanal, wodurch scharfkantige Biegeschleifen an den Platinenrändern eliminiert werden.
2. **Taster SW1 (`SW_PAIR_RESET`):** Wasserdichter IP67-Minitaster mit Silikon-Dichtkappe und M7-Gewindehülse. Dient dem Bluetooth/Audio-Pairing (3s Betätigung) sowie dem vollständigen Werksreset & NVS Key Purge (10s Betätigung).
3. **USB-C Service-Port:** Wasserdichte Rundflansch-Buchse mit unverlierbarer blau eloxierter Aluminium-Schraubkappe und EPDM-O-Ring, verbunden mit Buchse `J3` auf PCBA 01 für Firmware-Updates, ESP-IDF Telemetrie und Notfall-Diagnose.
4. **RGB-Status-LED Sichtfenster:** Diffuser PMMA-Linsenkörper ($\varnothing\,3{,}2\,\text{mm}$) mit umlaufendem O-Ring, gespeist über den 3-Pin Vertikal-Header `J4` auf PCBA 01 bzw. optische Lichtleiter-Kopplung der onboard WS2812B RGB-LED direkt auf die Frontblende (Zustandsanzeige: Grün = Betrieb/Mesh OK, Blau = BT Audio Stream, Orange = Warnung/Radar aktiv, Rot = Sabotage/Alarm).

### 3.1 Integrierte Antennen-Aufnahmen & HF-Transparenz

OpenMotorBridge nutzt ein duales, vollständig gehäuseintegriertes Antennenkonzept ohne störende äußere Antennenstummel bei maximaler Reichweite:
1. **LoRa 868 MHz Primärantenne (Taoglas FXP895):**
   * Formschlüssig in die Oberseite des einschiebbaren Zwischenbodens (`010_slide_tray.scad`) eingelassenes Antennennest ($86{,}0 \times 16{,}0 \times 1{,}0\,\text{mm}$).
   * Die Antenne strahlt horizontal polarisiert nach oben durch den $2{,}5\,\text{mm}$ dünnen, HF-neutralen PA12-L-Schiebedeckel (`020_slide_lid.scad`, $\varepsilon_r \approx 2{,}3\dots 2{,}7$, $\tan\delta \approx 0{,}015$). Dies garantiert eine maximale Rundum-Reichweite von bis zu $15\,\text{km}$ im OMM-Mesh.
   * Der L-Schiebedeckel (`020_slide_lid.scad`) bleibt hierbei zu 100 % passiv und kabelfrei – bei Wartungsarbeiten kann er gefahrlos nach hinten abgezogen werden, ohne U.FL-Koaxialleitungen zu belasten oder abzureißen.
2. **Wi-Fi / BLE 5.x Antenne für `ESP32-S31` (Taoglas FXP73):**
   * Ebenfalls formschlüssig auf dem Zwischenboden (`010_slide_tray.scad`) gelagert ($47{,}0 \times 7{,}5 \times 0{,}8\,\text{mm}$). Sie versorgt das ESP32-S31-WROOM-1U Modul (`U2`) verlustfrei mit 2.4-GHz-HF für das Web-Interface und OTA-Firmware-Updates.
3. **LoRa 868/869 MHz Sekundäroption (SMA-Bulkhead in der festen Wannenschwelle mit 0,4 mm Knockout-Membran für Carbon-Bikes & Rallye):**
   * In der festen hinteren Wannenschwelle (`000_monocoque_tub.scad`, $Z = 0\dots 15{,}0\,\text{mm}$) befindet sich an $X = 85{,}0\,\text{mm}$ ein vorbereiteter SMA-Antennenanschluss ($\varnothing\,6{,}5\,\text{mm}$ Durchbruch mit $\varnothing\,9{,}5 \times 1{,}2\,\text{mm}$ O-Ring-Senkung).
   * **Ab Werk 100 % hermetisch dicht (IP68/IP69K):** Eine integrierte $0{,}4\,\text{mm}$ dünne PA12-Knockout-Membran versiegelt das Gehäuse standardmäßig vollständig.
   * **Werkzeugloses Durchstoßen bei Bedarf:** Wird für Carbon-Heckverkleidungen oder Rallye-Einsätze eine externe Whip-Antenne benötigt, lässt sich die $0{,}4\,\text{mm}$ Membran mit einem kleinen Dorn/Schraubendreher sauber herausdrücken und eine IP67 SMA-Einbaubuchse mit O-Ring montieren. Da die Buchse in der festen Schwelle sitzt, bleibt die Antenne beim Abziehen des L-Deckels unberührt am Gehäuse.
4. **100 % geschlossener Monocoque-Wannenboden (Entfall der historischen UWB-Antennentasche):**
   * Der Boden der Monocoque-Wanne (`000_monocoque_tub.scad`) ist in v10.0 als durchgehend homogene, $2{,}5\,\text{mm}$ starke PA12-Wandung ohne Aussparungen für das entfallene UWB-System ausgeführt. Sämtliche fahrzeuginterne Daten- und Audioverbindungen laufen über den geschirmten 4-Ader Automotive-Bus.
5. **Bluetooth 5.1 Audio (3× Feasycom `FSC-BT802`, CSR8670):**
   * Nutzen onboard 2.4-GHz-Keramik-Chipantennen mit optimiertem Keepout-Bereich auf `PCBA 01`. Die Abstrahlung erfolgt verlustfrei durch die PA12-Wandungen und den Zwischenboden zu den Helm-Headsets und Smartphone-Docks.

---

## 4. Gehäusesystem Typ B: Universeller Satelliten-Pod (Slide-in Deckel & Integrierte Dry-Box)

In OpenMotorBridge v10.0 entfällt das frühere System modularer Wechselkassetten (mit doppeltem Gehäusetunnel, Poka-Yoke-Führungsschienen, V4A-Auswerferfedern und elektromechanischen Tauchanker-Stößeln) vollständig.

Stattdessen setzen die beiden Satelliten-Pods (Pod 1 im linken Seitenkoffer, Pod 2 im rechten Seitenkoffer) auf ein **ultrakompaktes, direktes Monocoque-Gehäuse mit werkzeuglosem Slide-in Deckel, verdeckter FOB-Magnetverriegelung, schützendem Zwischendeckel (Dry-Flap) und integrierter Koffer-USB-Ladebuchse**:

1. **Typ B (Universelles Monocoque-Pod-Gehäuse):** Ein zu 100 % bilaterales Monocoque-Gehäuse ($150{,}0 \times 70{,}0 \times 38{,}0\,\text{mm}$ Außenmaß mit $141{,}0 \times 61{,}0\,\text{mm}$ durchgehendem inneren Wannenboden und $93{,}5 \times 61{,}0\,\text{mm}$ freier Gerätekammer hinter der Elektronikbucht – **über 40 % mehr Nutzvolumen** als die früheren Kassetten), das dauerhaft im Seitenkoffer, am Heckrahmen oder an Sturzbügeln montiert wird.
2. **L-förmiger Slot-in Schiebedeckel (`013_pod_slide_lid.scad`) mit nach unten greifenden PA12-Plastikkrallen & fester unterer Rückwand (`Z = 0..14 mm`):**
   * Der einteilige **L-förmige Schiebedeckel** ($146{,}5 \times 60{,}5\,\text{mm}$ Deckelplatte, $64{,}9\,\text{mm}$ über Führungszungen) kombiniert die horizontale Deckelplatte (geführt in den seitlichen C-Nuten bei $Z = 32{,}0\dots 35{,}6\,\text{mm}$, Deckelplatte $Z = 32{,}3\dots 35{,}1\,\text{mm}$ mit $0{,}5\,\text{mm}$ Spiel zum Nutdach) monolithisch mit der oberen vertikalen **Deckelrückwand (`Heckwand`, $Z = 14{,}0\dots 38{,}0\,\text{mm}$ inkl. $3{,}5\,\text{mm}$ Tropfnase)**.
   * Die **untere Rückwand der Monocoque-Wanne (`015_pod_monocoque_tub.scad`) ist bis auf $Z = 14{,}0\,\text{mm}$ hochgezogen**, sodass der optionale **SMA-Antennendurchbruch ($Z = 7{,}5\,\text{mm}, Y = 35{,}0\,\text{mm}$)** dauerhaft fest in der Wanne verbleibt – eine montierte Außenantenne bewegt sich beim Aufschieben des Deckels keinen Millimeter!
   * Im Inneren der Deckelrückwand sitzt ein **100 % metallfreier PA12 U-Bügel ($52{,}0\,\text{mm}$ Spannweite)**, dessen zwei seitliche **PA12-Plastikkrallen** ($Y = 8{,}5\dots 14{,}5\,\text{mm}$ und $Y = 55{,}5\dots 61{,}5\,\text{mm}$) von der Deckelrückwand **nach unten** in die korrespondierenden Rasttaschen ($Z = 9{,}8\dots 14{,}2\,\text{mm}$) der niedrigen festen Rückwand greifen und dabei den mittleren SMA-Antennenbereich als Torbogen komplett freilassen.
3. **Unsichtbare FOB-Magnetentriegelung (`3,2 mm` Vertikalhub):** Bei Annäherung des Smart-Keyfobs (`PCBA 07` mit N52-Neodym-Magnet) an die Außenseite der Deckelrückwand zieht das Magnetfeld die im U-Bügel eingelassene N52-Münze ($\varnothing\,6{,}0 \times 2{,}0\,\text{mm}$) um **$3{,}2\,\text{mm}$ nach oben**, hebt beide Plastikkrallen synchron aus der festen unteren Rückwand und gibt den L-Deckel zum Abziehen nach hinten ($+X$) frei – 100 % werkzeuglos, ohne sichtbare Schlösser, funktransparent und diebstahlsicher.
4. **Zweizonen-Aufbau mit Zwischendeckel (Dry-Flap):**
   * **Untere Zone:** Beherbergt die Trägerplatine `PCBA 03` ($42{,}0 \times 48{,}0\,\text{mm}$) mit lokalem `SW3516H` 30W USB-PD Regler und dem 4-Draht Automotive-Backbone.
   * **Chassis-montierte Buchsen an der kurzen Gehäusestirnwand (Port A & Port B):** Beide Schnittstellen sitzen horizontal exakt mittig ($Y = 35{,}0\,\text{mm}$) auf der kurzen vorderen Gehäuseseite ($X = 0\,\text{mm}$) und sind vertikal übereinander gestapelt:
     * **Port A (Bus-Schnittstelle, oben bei $Z = 26{,}5\,\text{mm}$):** Wettergeschützte formbündige 4-Pin IP67 Magnet-Abrissschnittstelle (HytePro Style), die über ein internes 4-adriges Silikon-Flachbandkabel (`VCC_BUS`, `USB_D-`, `USB_D+`, `GND`) direkt mit dem Header `J_BUS` auf `PCBA 03` verbunden ist.
     * **Port B (USB-C Ladedose, unten bei $Z = 11{,}5\,\text{mm}$):** Tief eingelassene ($7{,}0\,\text{mm}$), formschlüssige USB-C Buchse (30W USB-PD), die über ein 4-adriges internes Silikonkabel mit dem Header `J_USB_OUT` auf `PCBA 03` verbunden ist.
     * Dies garantiert 100 % bilaterale Symmetrie (linke und rechte Intercom-Pods ergonomisch identisch) und fängt sämtliche mechanische Steck- und Zugkräfte direkt im PA12-Gehäuse ab – die Platine bleibt völlig zug- und schwingungsfrei.
   * **Zwischendeckel-Spritzschutzblende (`014_pod_dry_flap.scad`):** Eine auf dem umlaufenden Absatz ($Z = 14{,}0\,\text{mm}$) aufliegende Silikon-/TPU-Zwischenblende ($48{,}0 \times 56{,}0\,\text{mm}$) schirmt die Platine `PCBA 03` vollständig gegen Schmutz und Nässe ab.
   * **Obere Zone / Gerätekammer ($93{,}5 \times 61{,}0\,\text{mm}$ freie Bodenfläche ab $X = 52{,}0\,\text{mm}$ hinter der Elektronikbucht, lichter Gesamtausschnitt $141{,}0 \times 61{,}0\,\text{mm}$):** Bietet direkten Raum für Sena SPIDER X Slim, Cardo Packtalk Edge, OMM 2.4 GHz UCS / OMM-446 oder Midland PMR446. Wird kein Intercom genutzt, fungiert das gesamte Fach als hermetische **Mini-Dry-Box** für Fahrzeugpapiere, Bargeld und Notfallschlüssel.

---

### 4.1 3D-CAD-Modell & Anschnitt des Satelliten-Pods (Typ B)

![OpenMotorBridge Satelliten-Pod 3D-Anschnitt CAD](../images/cad/pod_monocoque_assembly_cutaway_3d.png)

*Abbildung 8.6: Photorealistischer 3D-CAD-Schräganschnitt des universellen Satelliten-Pods (Typ B). Deutlich erkennbar ist die echte Slot-In Führungsmechanik: Die Gehäusewände laufen bis zur vollen Gehäusehöhe von $Z = 38{,}0\,\text{mm}$ durch. Auf der Innenseite beider Seitenwände befindet sich eine tiefe horizontale C-Nut (Führungsrille bei $Z = 32{,}0\dots 35{,}2\,\text{mm}$), in welcher die Führungsfedern des Slide-In Deckels gleiten. Darüber befindet sich eine massive, $2{,}8\,\text{mm}$ starke obere Haltenase (Dach/Hinterschnitt der Wand), die den Deckel nach oben hin formschlüssig sperrt – ein Abheben oder Aushebeln nach oben ist physisch unmöglich (kein Auflegedeckel!). Der Deckel kann ausschließlich horizontal über den hinteren Einschubschlitz ein- und ausgefahren werden. Im Inneren sichtbar: die tiefliegende PCBA 03 unter der EPDM-Dry-Flap, stirnseitig Port A (oben) und Port B (unten) sowie das modulare Doppel-Traversen-Aktuatorsystem (`012_universal_actuator_slide_bracket.scad`) über dem Cardo Packtalk Edge. Durch die untergehängten Schlitten und 100 % bündig versenkten DIN 7991 Torx-Schrauben verbleibt ein großzügiger lichter Luftraum von über $8\,\text{mm}$ ($6{,}2\,\text{mm}$ zur Dichtlippe) bis zur Deckelunterkante – absolut freigängig und berührungslos.*

![OpenMotorBridge Satelliten-Pod Explosionsdarstellung CAD](../images/cad/pod_monocoque_assembly_exploded_3d.png)

*Abbildung 8.7: 3D-CAD-Teileübersicht (Explosionsdarstellung aller Komponenten) des universellen Satelliten-Pods: Die visuelle Spreizung in Z dient der eindeutigen Kennzeichnung aller inneren Funktionselemente. Im realen Einbauzustand verläuft die Kinematik rein horizontal: Der L-Slide-in Deckel wird nach hinten entlang der X-Achse in die C-Führungsnuten eingeschoben. Erkennbar sind die durchgehenden seitlichen Führungsfedern des Deckels, die tiefen C-Profil-Führungsnuten der Gehäusewände mit oberer Haltenase, die Monocoque-Wanne mit Rohrsattel, Port A Magnetkupplung und Port B USB-C Buchse, PCBA 03 Trägerplatine auf M2.5 Elastomer-Dämpfern, EPDM-Dry-Flap Schutzblende, die zwei unabhängigen Quertraversen der modularen Aktuatorschiene mit bündig versenkten DIN 7991 Torx-Klemmschrauben, das Cardo Packtalk Edge im OEM Air-Mount Cradle sowie die hinteren EPDM-Dichtstopfen für die C-Führungsnuten.*

### 4.2 Kinematik des L-Slide-in Deckels (L-Profil, metallfreier PA12 U-Bügel & 100 % innenliegender FOB-Diebstahlschutz)

Das Öffnen und Verschließen des Satelliten-Pods erfolgt über einen **einteiligen L-förmigen Schiebedeckel** (horizontaler Deckel + obere Heckwand als monolithisches Bauteil), der horizontal entlang verdeckter C-Führungsrillen gleitet und beim Schließen vollautomatisch über einen **100 % metallfreien PA12 U-Bügel** in die feste untere Wannenschwelle einschnappt:

![OpenMotorBridge Magnetische FOB-Verriegelung CAD](../images/cad/pod_slide_lid_magnetic_lock_3d.png)

*Abbildung 8.8: 3D-CAD-Schnittansicht des 100 % innenliegenden FOB-Verriegelungsmechanismus an der Heckwand: Aus Sicherheits-, Ergonomie- und Funkgründen ist der Verriegelungsriegel als weit gestreckter, umgedrehter U-Bügel aus PA12 ausgeführt. Dadurch existieren im Inneren keinerlei störende Metallflächen, die 868 MHz LoRa, 2.4 GHz BLE oder Mesh abschirmen könnten. In der Mitte des oberen Querstegs sitzt ein kleiner N52-Neodym-Magnet (Silber, $\varnothing\,6{,}0 \times 2{,}0\,\text{mm}$). Zwei vertikale Riegelbeine an den Außenecken schnappen über $45^\circ$-Einlaufschrägen in Sacklöcher der festen unteren Wannenschwelle ein. Der freie Torbogen in der Mitte des U-Bügels lässt die feste SMA-Antennenbuchse komplett frei. Nähert sich der Smart-Keyfob (PCBA 07) der außen markierten RFID-Zone an der Heckwand, hebt die Magnetkraft den U-Bügel um $3{,}2\,\text{mm}$ an – beide Eckriegel geben die Wannenschwelle synchron frei und der L-Deckel kann nach hinten abgezogen werden.*

```
                 L-SLIDE-IN DECKEL: HECKWAND-U-BÜGEL MIT SMA-TORBOGEN
=================================================================================

                     AUSSENBEREICH (GLATTE HECKWAND MIT RFID-ZIELZONE)
  ------------------------------------+------------------------------------------
   [SMART-KEYFOB PCBA 07]             |  GLATTE HECKWANDFLÄCHE MIT TROPFNASE
    (N52 Neodym-Magnet)               |  (3,5 mm Überlappung über Wannenschwelle)
             v                        |
       +-----------+                  |    +-----------------------------+
       | N52 MAGNET|                  |    | OBERE WAND-HALTENASE (DACH) | (Z=35.2..38mm)
       |   (Key)   |                  |    | Sperrt Deckel nach OBEN!    |
       +-----+-----+                  |    +--------------+--------------+
  ===========|========================+===================|======================
   L-DECKEL  | (Magnetfeld zieht      |  L-SLIDE DECKEL   | [C-FÜHRUNGSRILLE]
   HECKWAND  v  U-Bügel nach oben)    |  (100% planer     v  (Z=32.0..35.2mm)
        +----+----+                   |   Unterboden!)
        |N52 COIN | (Ø 6 x 2 mm)      |
   +====+=========+====+              |   [FEDER 1 / FEDER 2 an den Ecken]
   | PA12 U-QUERSTEG   |              |   (drücken U-Bügel nach unten)
   | (RF-transparent!) |              |
   +--+-------------+--+              |
      |             |                 |
   [RIEGEL 1]    [RIEGEL 2]           |
   (Ecke links)  (Ecke rechts)        |   FREIER MITTLERER TORBOGEN:
      |             |                 |   Lässt feste SMA-Buchse komplett frei!
  ----+-------------+-----------------+------------------------------------------
   FESTE WANNENSCHWELLE (Z = 0..14 mm)|
      v             v                 |
  [RASTLOCH 1]  [RASTLOCH 2]          |   ( O ) FESTE SMA-DURCHFÜHRUNG
  <-- 100 % INNENLIEGEND!             |   (Antenne bleibt beim Öffnen am Motorrad!)
```

1. **Vollkommen planer Deckel-Unterboden (Zero Collisions):**
   * Durch die Verlagerung des Schlosses in die obere Heckwand entfallen sämtliche nach unten ragenden Dome oder Nocken an der Deckelunterseite.
   * Der Deckel gleitet völlig berührungslos und freigängig über OEM-Intercoms, Ladekabel und Aktuatortraversen hinweg.

2. **100 % RF-Transparenter PA12-U-Bügel (Keine Antennen-Abschirmung):**
   * Kein massives Metallblech: Der U-Bügel besteht vollständig aus PA12 (Multi Jet Fusion) und dämpft weder LoRa- noch Bluetooth-Funkwellen.
   * Lediglich in der Bogenmitte sitzt eine winzige N52-Neodym-Münze ($\varnothing\,6{,}0 \times 2{,}0\,\text{mm}$), die minimalste Masse bei maximaler magnetischer Kopplung zum Keyfob garantiert.

3. **Slam-to-Shut Zweipunkt-Verriegelung:**
   * An den beiden Außenecken ($Y = 8{,}5\,\text{mm}$ und $Y = 55{,}5\,\text{mm}$) tauchen die Riegelbeine über $45^\circ$-Einlaufschrägen beim Einschieben federnd in die Wannenschwelle ein.
   * Zweipunkt-Arretierung verhindert jegliches Klappern, Verziehen oder Aushebeln der Flanken.

4. **Dachziegel-Dichtprinzip (IP67 Tropfnase) & Feste SMA-Buchse:**
   * Die Heckwand des L-Deckels überlappt die untere Wannenschwelle mit einer $3{,}5\,\text{mm}$ tiefen Tropfnase nach unten. Spritzwasser kann nicht entgegen der Schwerkraft eindringen.
   * Die optionale SMA-Antennendurchführung sitzt dauerhaft in der festen unteren Wannenschwelle ($Z = 7{,}5\,\text{mm}$). Beim Abziehen des Deckels verbleiben Antenne und Koaxkabel unberührt und stressfrei am Fahrzeug.
   * Die Befestigungsschrauben des Pods sitzen geschützt im Inneren des Gehäuses unterhalb der Elektronikbucht. Bei geschlossenem und verriegeltem Deckel sind die Schrauben für Werkzeuge physisch unzugänglich.
   * Jeder Versuch, den Pod gewaltsam abzureißen, wird über die 6-Achs-IMU der Zentralbox erkannt und alarmiert den Fahrer in $< 50\,\text{ms}$ über LoRa (868 MHz) auf dem Taschen-Pager.

---

### 4.3 Innenarchitektur: Zweizonen-Aufbau, Zwischendeckel & Koffer-USB

Das Innere des Satelliten-Pods ist modular in zwei vertikal getrennte Ebenen gegliedert:

![OpenMotorBridge Satelliten-Pod Röntgen- & Innenansicht](../images/cad/pod_monocoque_xray_assembly_3d.png)

*Abbildung 8.9: Transparente 3D-Röntgen- und Kinematikansicht des Monocoque-Satelliten-Pods mit zur Demonstration nach rechts (hinten) ausgefahrenem Slide-In Deckel: Deutlich erkennbar ist die geöffnete rechte Einschuböffnung (Portal an der hinteren Stirnwand), durch welche der Deckel horizontal in die seitlichen C-Führungsrillen eingeschoben wird. Im freigelegten vorderen Bereich sichtbar: die tiefliegende 4-Lagen Trägerplatine PCBA 03 unter der EPDM-Dry-Flap, die stirnseitige Leitungsführung zu Port A (oben) und Port B (unten), sowie im oberen Geräteraum das Cardo Packtalk Edge mit dem universellen Doppel-Traversen-Aktuatorsystem mit bündigen Torx-Schrauben.*

```
            POD-INNENAUFBAU: ZWEIZONEN-ARCHITEKTUR & DRY-FLAP
+-----------------------------------------------------------------------------+
| SLIDE-IN DECKEL (Formschlüssig geführt, Silikondichtung IP67, FOB-Rastung)  |
+-----------------------------------------------------------------------------+
| OBERE ZONE: GERÄTEKAMMER / DRY-BOX                                          |
| * OEM-Intercom (Sena SPIDER X Slim, Cardo Packtalk Edge, OMM UCS, Midland)  |
| * ODER: 100% wasserdichte Mini-Dry-Box für Papiere, Geld, Schlüssel         |
+ - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - +
| ZWISCHENDECKEL / DRY-FLAP (Aufklappbare EPDM/Silikon-Schutzblende)         |
+ - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - +
| UNTERE ZONE: ELEKTRONIK & VERSORGUNG                                        |
| * PCBA 03 Trägerplatine (42x48 mm, MCU, ES8388, SW3516 30W PD, 4-Ader-Bus)  |
| * Port A Bus-Buchse an Stirnwand oben (M8/Verschraubung, internes Silikonkabel) |
| * Port B USB-PD Ladedose an Stirnwand unten (30W PD, internes Silikonkabel)   |
+-----------------------------------------------------------------------------+
```

1. **Untere Elektronik-Zone (`PCBA 03`):**
   * Die Platine [PCBA 03](07_pcba_hardware_architecture.md#5-pcba-03-satelliten-pod-interface-board-openmotorbridge_pod_interface) ($42{,}0 \times 48{,}0\,\text{mm}$) ist auf 4x M2.5 Schwingungsdämpfern direkt am Gehäuseboden verschraubt ($36{,}0 \times 42{,}0\,\text{mm}$ Lochabstand).
   * **Front-Begrenzung in X ($42{,}0\,\text{mm}$):** Nutzt ausschließlich den durch den Wegfall der früheren Kassettenfront gewonnenen Bauraum nach vorne. Der gesamte hintere Gehäuseraum ($88\,\text{mm}$ Restlänge) bleibt uneingeschränkt für OEM-Cradles (Cardo Air-Mount, Sena SPIDER-Schale, OMM) und die universelle Doppel-Schiebeschlitten-Aktuatorschiene (`012_universal_actuator_slide_bracket.scad`) reserviert.
   * **Breite in Y ($48{,}0\,\text{mm}$):** Schöpft die lichte Wannenbreite ($63\,\text{mm}$) optimal aus, verdoppelt die Platinenfläche und ermöglicht massives 4-Lagen-Routing mit großzügigen Masseflächen zur Wärmeabfuhr des 30W Step-Down Wandlers.
   * **Kurze Gehäusestirnwand (Fahrzeugschnittstellen):**
     * Beide Buchsen sind horizontal exakt mittig auf der kurzen Stirnseite platziert ($Y = 35{,}0\,\text{mm}$) und vertikal übereinander angeordnet:
     * **Port A (oben, $Z = 26{,}5\,\text{mm}$):** Chassis-montierte Bus-Buchse (4-Draht Automotive Backbone `VCC_BUS`, `GND`, `USB_D+`, `USB_D-`), angebunden über ein internes 4-adriges Silikon-Flachbandkabel an den Header `J_BUS` (4-Pin JST-GH).
     * **Port B (unten, $Z = 11{,}5\,\text{mm}$):** Chassis-montierte USB-C Ladebuchse (30W USB-PD), angebunden über ein 4-adriges flexibles Silikonkabel an den Platinen-Header `J_USB_OUT` (4-Pin JST-GH). Gewährleistet 100 % bilaterale Symmetrie für linken und rechten Intercom-Pod und schützt die Leiterplatte vollständig vor Zug- und Hebelkräften.
   * **Rückwärtige Schnittstellen (Gerätekammer):**
     * **`J_AUDIO_PWR` (8-Pin JST-SH, oben rechts):** Verbindung zur OEM-Kabelpeitsche des Intercoms (`AUDIO_IN_L/R`, `AUDIO_IO_P`, `OMM_DETECT`, `PTT_BTN`, `VCC_5V_PROT`, `GND`).
     * **`J_ACT` (8-Pin JST-SH, unten rechts):** Ansteuerung der 5V Kaltstart-Hubmagnete auf der Aktuatorschiene (4 Kanäle `ACT_1`..`ACT_4` mit Flyback-Dioden `D1`..`D4`, dualem `VCC_5V_PROT` und dualem `GND`).
     * Durch räumlichen Abstand sind Audio- und Aktuatorleitungen optimal entkoppelt; beide Kabelstränge laufen parallel nach hinten ab.

![PCBA 03 Satelliten-Pod Interface Board 3D Rendering](../images/pcba/pcba03_pod_cartridge_3d.png)

*Abbildung 8.10: Photorealistisches 3D-CAD-Rendering der Trägerplatine PCBA 03 ($42{,}0 \times 48{,}0\,\text{mm}$) mit 100 % Bestückung auf der Top-Layer F.Cu: 30W USB-PD Schnellladezone mit SW3516 und 7x7 mm Power-Induktor, ESP32-C6-MINI-1U Host-MCU, ES8388 24-Bit Stereo-Codec, 4-Kanal Aktuator-MOSFET-Array (Q1..Q4) sowie stirnseitigen JST-GH Headern `J_BUS` und `J_USB_OUT`.*

![PCBA 03 Satelliten-Pod Interface Board Draufsicht Top](../images/pcba/pcba03_pod_cartridge_top.png)

*Abbildung 8.11: Orthografische Draufsicht (Top-Layer F.Cu) der PCBA 03 mit 1,0 mm Eckenfasen, 4x M2.5 Entkopplungsbohrungen ($36{,}0 \times 42{,}0\,\text{mm}$ Raster) und klarer Zonierung in Stromversorgung, Signalverarbeitung und Automotive-Schnittstellen.*

2. **Zwischendeckel-Spritzschutzblende (Dry-Flap):**
   * Über der `PCBA 03` sitzt eine schwenkbare oder einschiebbare Zwischenblende aus hochflexiblem Shore 50A Silikon/EPDM.
   * Sie dichtet die Platine, Lötanschlüsse und Stecker hermetisch gegen die obere Kammer ab.
   * Beim Öffnen des Slide-in Deckels im Regen oder bei nassen Gepäckstücken kann kein Tropfwasser auf die empfindliche Leiterplatte gelangen.

3. **Obere Gerätekammer & Hermetische Dry-Box:**
   * **Mit Intercom:** Dient als passgenaues Nest für das jeweilige Kommunikationsmodul. Das Modul ruht auf vibrationsdämpfenden EPDM-Schaumpolstern und wird über eine kurze, vorkonfektionierte OEM-Kabelpeitsche direkt an `PCBA 03` angesteckt.
   * **Ohne Intercom (Dry-Box-Modus):** Bleibt die Kammer leer, bietet der $120 \times 55 \times 18\,\text{mm}$ große Raum ein vollwertiges, trockenes und diebstahlgeschütztes Staufach für Fahrzeugdokumente, Kreditkarten, Notfall-Bargeld oder Mauttransponder.

---

### 4.4 Direkte Intercom-Integration & Raumgewinn (Entfall der Kassetten)

Durch den vollständigen Entfall der Kassetten-Führungsschienen, Doppelwände, Ausstoßfedern und Verriegelungsriegel vergrößert sich die lichte Innenkammer auf **$141{,}0 \times 61{,}0 \times 32{,}3\,\text{mm}$** (mit $93{,}5 \times 61{,}0\,\text{mm}$ lichter, planer Einbaufläche ab $X = 52{,}0\,\text{mm}$ hinter der $46{,}0 \times 61{,}0\,\text{mm}$ großen `PCBA 03` Elektronikbucht) – ein **Reingewinn an nutzbarem Innenvolumen von über 40 %** gegenüber dem früheren Kassettensystem!

In der folgenden 4-Varianten-Inspektionsansicht (mit ergonomisch angeschnittener Vorderwand) ist die enorme Geräumigkeit und die tiefliegende `PCBA 03` mit ihrem 4-adrigen Silikon-Flachbandkabel zur stirnseitigen 4-Pin Magnetkupplung (Port A) deutlich erkennbar:

![Monocoque Satelliten-Pod 4-Varianten Geräte-Einleger](../images/cad/pod_device_variants_quad.png)

*Abbildung 8.12: Die universellen modularen Geräte-Einleger des Monocoque-Satelliten-Pods im 4-Varianten-Vergleich mit freigelegtem Innenraum (v.l.n.r.): 1. Sena SPIDER X Slim im formschlüssigen EPDM-Bett, 2. Cardo Packtalk Edge auf OEM Air-Mount Magnethalterung, 3. OMM 2.4 GHz UCS Transceiver mit 5V RF-Booster, 4. Hermetische Mini-Dry-Box mit Notschlüssel- und Papiere-Fächern. Alle Varianten nutzen dieselbe Monocoque-Wanne, dieselbe PCBA 03 Trägerplatine, dieselbe schützende Dry-Flap und die bündige 4-Pin IP67 Magnet-Abrissschnittstelle – 100 % kassettenfrei mit maximalem Raumgewinn.*

1. **Sena SPIDER X Slim (Referenz-Setup):**
   * Das extrem flache OEM-Gerät wird formschlüssig in ein EPDM-Formsitzbett bzw. die mitgelieferte OEM-Halterung in die obere Kammer gesetzt.
   * Die werksseitige Sena-Kabelpeitsche (DC-Power, Audio-Out, Mic-In) wird direkt auf den vorkonfektionierten JST-Stecker von `PCBA 03` gesteckt.
   * **Kaltstart per Aktuator, Laufzeitbetrieb 100 % digital:** Genau wie beim Cardo wird das komplett ausgeschaltete Sena bei Zündung-AN/AUS (`KL15`) über den einmaligen 2,0-Sekunden-Impuls der modularen Aktuatorschiene (`012_universal_actuator_slide_bracket.scad`) aus dem Null-Watt-Zustand ein- bzw. ausgeschaltet. Sobald das Gerät gebootet ist, erfolgt die gesamte laufende Bedienung (Mesh Ein/Aus, Kanalwechsel, Lautstärke) **verschleißfrei digital** über BLE GATT / Audio-Bus bzw. die programmierbaren Under-Perch Lenkertaster.

![Sena SPIDER X Slim im Monocoque-Pod](../images/cad/pod_variant_sena_cad.png)

*Abbildung 8.14: Sena SPIDER X Slim im formschlüssigen EPDM-Bett des universellen Monocoque-Satelliten-Pods. Zu sehen sind das flache Gerätebett in der oberen Kammer, die direkte Kabelpeitsche zur PCBA 03 unter der flexiblen EPDM-Dry-Flap sowie die stirnseitige Port-Anordnung mit Port A (Bus-Abreißkupplung oben) und Port B (USB-C Ladebuchse unten).*

2. **Cardo Packtalk Edge / Pro:**
   * Die originale **Cardo Air-Mount Magnethalterung** wird mit 2x M3-Schrauben direkt im Gehäusebett fixiert.
   * Das Cardo-Gerät klickt mit seiner OEM-Magnethalterung ein. Die originale Cardo-Audiopeitsche führt an der Rückseite des Cradles heraus, verläuft geschützt unter dem Cradle hindurch und mündet unter dem EPDM-Zwischendeckel direkt in `PCBA 03` (Header `J_AUDIO_PWR`).
   * **Die Hardware-Realität geschlossener OEM-Headsets (Power-On / Power-Off):**
     * Während native OMB-Transceiver (OMM 2.4 GHz UCS) echtes **USB-Power-On** beherrschen (booten vollautomatisch, sobald 5V anliegen), besitzen kommerzielle Intercoms (Cardo Packtalk Edge/Neo, Sena SPIDER X/50S) **weder USB-Power-On noch Bluetooth-Wakeup im ausgeschalteten Zustand**:
       * Ist ein Headset ausgeschaltet, schläft sein interner Prozessor – ein Aufwecken über BLE ist technisch unmöglich.
       * Zum Einschalten bei Zündung-AN (KL15) müssen beim Cardo zwingend **Media-Taste + Intercom-Taste simultan für 2,0 s** gedrückt werden!
       * Zum Ausschalten beim Parken (um die interne Batterie nicht zu leeren) muss dieselbe Tastenkombination erneut gedrückt werden.
   * **Die mechatronische Lösung: Das modulare Doppel-Traversen-System („Slot-in Querstreben mit 3D-Z-Schlitten“ / `012_universal_actuator_slide_bracket.scad`):**
     * **Warum keine starre Portalbrücke mehr nötig ist:** Um maximale Flexibilität bei minimalem Bauraum zu erreichen, setzt das v10.0-Design auf **zwei voneinander völlig unabhängige, schlanke Querstreben**:
       1. **Keine störenden Schraubdome am Boden:** Der Wannenboden bleibt zu 100 % glatt, geschlossen und wasserdicht. Jedes Headset (egal ob Cardo Packtalk Edge im Air-Mount, Sena in der Klemmschale oder Funkgeräte) hat maximalen Freiraum.
       2. **Integrierte C-Führungsnuten in den Gehäusewänden:** Die beiden Gehäuselängswände besitzen auf $Z = 22{,}0\,\text{mm}$ integrierte C-Profile mit Hinterschnitt (Dach).
       3. **100 % Kraftableitung der Gegenkraft:** Wenn der Aktuator mit $3\dots 5\,\text{N}$ nach unten auf die Headset-Taste drückt, stützen sich die Enden der Querstreben im C-Profil der Außenwand formschlüssig nach oben ab – absolut verwindungssteif, spielfrei und ohne Durchbiegung.
       4. **Werkzeuglose Montage & Dichtigkeit (Gummistopfen von außen):** Die Querstreben werden einfach wie in eine Schubladenschiene von hinten in die beiden Wandnuten eingeschoben. Anschließend wird links und rechts an der rückseitigen Öffnung je ein kleiner EPDM-Gummistopfen eingedrückt: Er verschließt die Nutöffnung nach außen zu 100 % wasser- und staubdicht (IP68) und wirkt gleichzeitig als mechanischer Endanschlag.

![Modulares Doppel-Traversen-Aktuatorsystem über Cardo Packtalk Edge](../images/cad/universal_actuator_slide_bracket_cad.png)

*Abbildung 8.13: Modulares Doppel-Traversen-Aktuatorsystem (`012_universal_actuator_slide_bracket.scad`) im Intercom-Pod: 1. Zwei unabhängige Querstreben: Gleiten formschlüssig in den integrierten C-Nuten der Gehäusewände (X-Achse). 2. Quer-Justage (Y-Achse): Im zentralen Langloch ($Y = 16\dots 54\,\text{mm}$) wird der Aktuatorschlitten exakt über der Taste positioniert. 3. Höhenanpassung (Z-Achse): Der Aktuatorkäfig besitzt ein vertikales Langloch ($8\,\text{mm}$ Hub), um den Stößelabstand feinfühlig an jede Tastenhöhe (Cardo, Sena, Midland, Funk) anzupassen. 4. 100 % IKEA-Prinzip: Sämtliche Klemmungen nutzen handelsübliche DIN 934 M2.5 Edelstahlmuttern in formschlüssigen Taschen – kein Lötkolben, kein Einschmelzen, unendlich oft lösbar. 5. EPDM-Gummistopfen: Dichten die stirnseitigen Nutöffnungen nach außen ab und sichern die Traversen gegen Verrutschen.*

   * **Echte 3-Achsen-Freiheit (X, Y, Z) & 100 % IKEA-Prinzip-Gewinde:**
     * **In welches Gewinde greifen die Klemmschrauben?**
       Konsequent nach dem OpenMotorBridge-IKEA-Prinzip gibt es **keinerlei Schraubverbindungen direkt in Kunststoff und kein thermisches Einschmelzen von Gewindebuchsen**:
       - Jede Querstrebe und jeder Aktuatorschlitten verfügt über formschlüssig eingedruckte **DIN 934 Sechskant-Mutterntaschen** für Standard-V4A-Edelstahlmuttern M2.5.
       - Die Schrauben greifen **ausschließlich in echtes Metallgewinde** (Edelstahl M2.5 Schraube in Edelstahl DIN 934 Mutter).
       - Die Verbindung kann beliebig oft gelöst, nachjustiert und wieder mit $0{,}4\,\text{Nm}$ Drehmoment angezogen werden – **null Verschleiß, kein Ausreißen, absolut rüttelfest unter 10G Offroad-Bedingungen**.
     * **Wie wird das System in 2 Minuten auf jedes beliebige Gerät eingestellt?**
       1. **X-Achse (Längs):** Die beiden Querstreben von hinten in die Wandnuten einschieben und über den jeweiligen Tasten (z. B. Media-Taste bei $X \approx 76\,\text{mm}$, Intercom-Taste bei $X \approx 117\,\text{mm}$) platzieren. Endklemmschrauben anziehen.
       2. **Y-Achse (Quer):** Klemmschraube des Z-Schlittens leicht lösen und den Schlitten im Querschlitz seitlich über die Tastenkappe schieben.
       3. **Z-Achse (Höhe):** Den Aktuator im vertikalen Führungsschlitz absenken, bis der weiche Shore A50 TPU-Stößelfuß mit ca. $0{,}5\,\text{mm}$ Arbeitsabstand über der Taste steht.
       4. **Fixieren & Abdichten:** Die M2.5-Klemmschraube festziehen (arretiert Y- und Z-Achse gleichzeitig!). Zuletzt die beiden EPDM-Gummistopfen von außen in die Nutenden drücken – fertig!
       5. **Null Verrutschen:** Selbst bei extremen 10G Offroad-Erschütterungen oder Schlaglöchern kann das System weder wandern noch vibrieren. Die Reaktionskräfte der Mini-Hubmagnete federn nicht nach oben weg, sondern betätigen mit 100 % Hubkraft die Knöpfe.

![Cardo Packtalk Edge im Monocoque-Pod](../images/cad/pod_variant_cardo_cad.png)

*Abbildung 8.15: Cardo Packtalk Edge im originalen OEM Air-Mount Cradle auf dem Boden des Monocoque-Pods Typ B. Unter der amberfarbenen EPDM-Dry-Flap liegt die PCBA 03 Trägerplatine mit direkter Leitungsführung zu den stirnseitigen Steckverbindern. Über dem Cardo-Gerät bietet die Monocoque-Wanne maximalen lichten Raum für das modulare Doppel-Traversen-Aktuatorsystem.*

3. **OpenMotorMesh (OMM 2.4 GHz UCS Transceiver Bed):**
   * Das UCS-Modul ($78 \times 44 \times 14\,\text{mm}$) und der 5V RF-Power-Booster ($32 \times 24 \times 9\,\text{mm}$) ruhen in einem maßgefertigten, formschlüssigen EPDM-Equipmentbett ($90 \times 52\,\text{mm}$).
   * Das OMM-System beherrscht echtes **USB-Power-On**: Sobald die Zentralbox bei KL15 die 5V/12V-Bordbusspannung freigibt, bootet der Transceiver vollautomatisch ohne jegliche mechanische Tasterbetätigung.
   * Die Audio- und Signalverarbeitung erfolgt über den integrierten ES8388 Audio-Codec; Steuerdaten, Telemetrie und DFU-Updates laufen über ein kurzes 90° USB-C Flachbandkabel direkt an `PCBA 03` (USB CDC/DFU). Ein internes Koaxialkabel verbindet den SMA-Ausgang direkt mit der Rückwand-Antennendurchführung.

![OMM 2.4 GHz UCS Transceiver im Monocoque-Pod](../images/cad/pod_variant_omm_cad.png)

*Abbildung 8.16: OMM 2.4 GHz UCS Transceiver mit 5V RF-Power-Booster im maßgeschneiderten EPDM-Dämpfungsbett des Monocoque-Pods. Das System nutzt den dedizierten ES8388 Audio-Codec mit direkter Signalanbindung an PCBA 03 und unterstützt vollautomatisches USB-Power-On beim Einschalten der Bordspannung.*

4. **PMR446 Handfunkgeräte & Midland Intercoms:**
   * Kompakte PMR446-Funkgeräte oder Midland-Module (BTR1 / BT Mini) werden über vorkonfektionierte Spiralkabel-Adapterpeitschen an `PCBA 03` angebunden.
   * Die Hardware-PTT wird über den integrierten Open-Drain MOSFET auf `PCBA 03` gesteuert – getriggert durch den linken Lenker-Daumentaster.

5. **Hermetische Mini-Dry-Box & Staufach:**
   * Bleibt der obere Geräteraum frei von Intercom-Geräten, wird ein formstabiler Einlegeboden mit integrierten Fächern für Ersatzschlüssel, Fahrzeugpapiere und Notfallsicherungen eingesetzt.
   * Zusammen mit dem umlaufend abgedichteten Slide-In Deckel und der FOB-Magnetverriegelung entsteht ein diebstahlsicherer, 100 % wasserdichter Motorrad-Safe im Koffer.

![Hermetische Mini-Dry-Box im Monocoque-Pod](../images/cad/pod_variant_drybox_cad.png)

*Abbildung 8.17: Hermetische Mini-Dry-Box-Konfiguration des Monocoque-Satelliten-Pods. Der großzügige $141 \times 61\,\text{mm}$ Wannen-Innenraum ($93{,}5 \times 61\,\text{mm}$ freie Bodenfläche ab $X = 52\,\text{mm}$) bietet separate Fächer für Notschlüssel, Dokumente und Kfz-Sicherungen, geschützt vor Witterung und unbefugtem Zugriff.*

---

### 4.5 Das 4-Draht Automotive-Backbone (Power & USB 2.0)

Die Zuleitung von der Zentralbox zu beiden Seitenkoffer-Pods erfolgt über einen robusten, geschirmten **4-adrigen Automotive-Kabelbaum** ($4 \times 0{,}34\,\text{mm}^2$, FLRY-B):

| Ader | Kennzeichnung | Signal | Funktion & Schutz |
| :---: | :--- | :---: | :--- |
| **1** | **Rot (RD)** | **`VCC_BUS`** | Geschaltete DC-Speisung (12V Bordnetz, bis zu 60W USB-PD von Zentralbox) |
| **2** | **Weiß (WH)** | **`USB_D-`** | USB 2.0 High-Speed Datenleitung (invertiert), geschützt durch TVS-Diode |
| **3** | **Grün (GN)** | **`USB_D+`** | USB 2.0 High-Speed Datenleitung (nicht-invertiert), geschützt durch TVS-Diode |
| **4** | **Schwarz (BK)** | **`GND`** | Gemeinsame Power- und Signalmasse |

* **Koffer-Trennstelle (4-Pin Magnet-Abrissschnittstelle):**
  * An der Koffer-Trennkante sitzt eine formbündige, wasserdichte **4-Pin Magnet-Abrissschnittstelle (IP67)**.
  * Beim Abnehmen des Koffers trennt sich die Magnetverbindung völlig zerstörungsfrei und ohne Werkzeug.
  * Eine integrierte eFuse auf der Zentralbox (`PCBA 01`) schaltet die Speisung bei Kurzschluss (z. B. durch Schmutz oder Metallkontakt an der Trennstelle) in $< 1\,\mu\text{s}$ ab und reaktiviert sich nach Beseitigung der Störung automatisch.
* **Vorteile der 4-Draht-Architektur gegenüber UWB:**
  * **100 % Verbindungsstabilität:** Keine HF-Dämpfung durch nasses Gepäck, nasse Regenkombis oder Koffer-Aluminiumschalen.
  * **Echte USB-Ladeleistung im Koffer:** Bis zu 30W/60W Schnellladeleistung direkt im Gepäck.
  * **Zero-Disassembly Firmware-Updates:** Jedes Intercom und die Pod-MCU können direkt über WebUSB vom Smartphone oder Laptop aus geflasht werden.

---

## 5. Gehäuse Typ C: Universal Front-Knoten (v10.0 Monocoque Slot-In Cockpit- & Sensor-Hub)

Das Gehäuse des Front-Knotens wurde in Version 10.0 analog zur Zentralbox (`01_main_box`) und den Satelliten-Pods (`02_pod_base`) auf die **schraubenlose v10 Monocoque Slot-In / Slide-In Architektur** umgestellt. Es wurde speziell für die geschützte Montage an Lenker, Risern, Gabelbrücke oder Sturzbügeln entwickelt (**ZERO Verkleidungsdemontage!** Ein Ausbau oder Öffnen von aufwendigen Touring-Verkleidungen wie Harley Sharknose / Batwing ist keinesfalls erforderlich):

- **Außenabmessungen:** Schlanke **$98{,}0 \times 68{,}0 \times 22{,}0\,\text{mm}$** (L x B x H, passend für die $82 \times 50\,\text{mm}$ 4-Lagen PCBA 05).
- **Material:** HP Multi Jet Fusion (MJF) PA12, schwarz kugelgestrahlt und chemisch geglättet.
- **Schutzart:** IP67 (tauch- und strahlwasserdicht) mit integrierter Gore-Tex Druckausgleichsmembran (ePTFE Vent) gegen Kondenswasserbildung.
- **v10 Slide-In Kinematik (L-Slide Schiebedeckel):** Längsseitige C-Profil Führungsnuten in Nord- und Südflanke mit durchgehenden PA12-Niederhaltelippen fixieren den Deckel 100 % formschlüssig gegen Schwingungen. An der Ostwand zieht ein $15^\circ$ Keilanzug (Front Wedge-Lock) den Deckel nach unten/vorne an die Dichtung; an der West-Einschuböffnung verriegelt ein Slam-to-Shut Schnappriegel (Deadbolt) im massiven Unterschwellen-Portal völlig werkzeuglos.
- **Universal Dual-Band Antennensystem (ESP32-S31 2.4 GHz + ESP32-C5 5 GHz Wi-Fi 6):** Speziell gestaltete Kombi-Antennennester im Deckelhohlraum nehmen wahlweise **selbstklebende Flex-PCB Dipole** (z. B. Taoglas FXP73 / Molex) oder **interne Stummelantennen** ($\varnothing 6{,}5 \times 32\,\text{mm}$ über integrierte Schnapp-C-Clips) auf. Getrennte Koaxial-Zugentlastungskanäle führen direkt zur Onboard-U.FL-Buchse des `ESP32-S31-WROOM-1U` (`U1`, 2.4 GHz SoftAP) sowie zur Top-Side U.FL-Buchse `ANT1` (`U9` `ESP32-C5-WROOM-1U-N8R8T2`, 5 GHz Wi-Fi 6).
- **Laminarer GNSS- & Klima-Sensor-Puck:** Die modulare Sensorik (u-blox SAM-M10Q Multi-GNSS Patch-Modul mit $15 \times 15\,\text{mm}$ Groundplane, TI TMP117 Labor-Temperatursensor $\pm 0{,}1\,^\circ\text{C}$ Glatteis-Wächter und TI OPT3001 Umgebungslichtsensor) dockt über formschlüssige Rastlaschen direkt werkzeuglos auf dem Schiebedeckel an.

![Universal Front Node Closed CAD](../images/cad/front_node_closed_cad.png)

*Abbildung 8.18: Geschlossenes Front-Node v10 Monocoque Slot-In IP67-Gehäuse mit angedocktem Sensor-Puck.*

![Universal Front Node Exploded 3D](../images/cad/front_node_exploded_3d.png)

*Abbildung 8.19: 3D-Explosionsdarstellung des Front-Knotens: Monocoque-Unterwanne, PCBA 05 (82 x 50 mm), 2.4/5 GHz Dual-Antennenebene, L-Slide Schiebedeckel und Sensor-Puck (Nordflanke Y=68 mm: Fahrzeug & Zubehör; Südflanke Y=0 mm: Cockpit & Sensorik).*

![Universal Front Node Cutaway 3D](../images/cad/front_node_cutaway_3d.png)

*Abbildung 8.20: Transparente 3D-Schnittansicht des Front-Knotens mit Knowles MEMS Schallkanal, C-Profil Führungsschienen und interner Wi-Fi Antennenkammer.*

### 5.1 Das 4-in-1 Universal-Befestigungssystem des Front-Knotens

![Universal Front Node Bottom CAD 4-in-1](../images/cad/front_node_bottom_cad.png)

*Abbildung 8.21: Gehäuseunterseite des Front-Knotens mit AMPS-Bohrbild, $120^\circ$ V-Nut Rohrbett, EPDM-Spannnasen, Silentblock-Lochungen und 3M Dual-Lock Klettnuten.*

```
+----------------------------------------------------------------------------------------+
|                   DAS 4-IN-1 UNIVERSAL-BEFESTIGUNGSSYSTEM (BODENANSICHT)               |
+----------------------------------------------------------------------------------------+
| 1. AMPS-LOCHBILD (30 x 38 mm):                                                         |
|    * 4x formschlüssige DIN 934 M4 Nut-Pockets im AMPS-Raster (100 % lötkolbenfrei!)   |
|    * Kompatibel mit allen RAM-Mount Kugeladaptern, Garmin-Haltern & Cockpitstreben     |
+----------------------------------------------------------------------------------------+
| 2. ROHRBÜGEL-PRISMA (120° V-Nut):                                                      |
|    * Integrierte Hohlkehle passend für Rohrdurchmesser von Ø 22 mm bis Ø 32 mm         |
|    * 4x Einhängenasen für 2x wetterfeste EPDM-Spannringe (BMW GS / Sturzbügel)         |
|    * 100 % werkzeuglose Schnellmontage ohne Lackkratzer                                |
+----------------------------------------------------------------------------------------+
| 3. SILENTBLOCK-SCHWINGUNGSENTKOPPLUNG:                                                 |
|    * Eckbohrungen für M4 Silentblöcke (Shore 50A EPDM)                                 |
|    * Isoliert hochfrequente Vibrationen im Verkleidungsschnabel von Einzylinder- / V2  |
+----------------------------------------------------------------------------------------+
| 4. 3M DUAL-LOCK KLETTNUTEN:                                                            |
|    * 2x eingefräste 20 mm Nuten für selbstklebendes 3M Dual-Lock Pilzkopfband          |
|    * Perfekt für ebene Montageflächen an Gabelbrücke, Riser-Basis oder Konsolen        |
+----------------------------------------------------------------------------------------+
```

### 5.2 Schnittstellen- & Gehäuselayout des Front-Knotens (Die dornenfreie IP68 Multi-Port Architektur)

Die Schnittstellenarchitektur von PCBA 05 ($82 \times 50\,\text{mm}$, [`openmotorbridge_front_node.kicad_pcb`](../../hardware/kicad_front_node/openmotorbridge_front_node.kicad_pcb)) setzt in v10.0 auf eine hermetisch dichte **IP68 Monocoque-Unterwanne mit dezenten, bündig abschließenden TPU-Dichteinsätzen und formschlüssigen Blindstopfen**, die vollständig ohne hervorstehende Tüllenhörner („kein Igel-Look“) auskommt:

> [!NOTE]
> **Vorteile der v10 Monocoque Slot-In Architektur gegenüber 4-Eckverschraubungen:**
> 1. **100 % gleichmäßige Niederhaltekraft:** Anstelle punktueller Eckverschraubungen, die bei langen Flanken ($98\,\text{mm}$) zu Durchbiegung und Dichtungsermüdung führten, halten durchgehende C-Profil Führungsschienen mit $1{,}6\,\text{mm}$ PA12-Niederhaltelippen den Deckel über die gesamte Gehäuselänge spielfrei und vibrationsfest fest.
> 2. **Keilanzug & Slam-to-Shut Deadbolt:** Die Einschubkinematik nutzt einen $15^\circ$ Keilanzug am geschlossenen Ost-Ende, der die Frontdichtung beim Einschieben automatisch komprimiert. Zwei federnde Schnappriegel im West-Portal sichern den Deckel rüttelfest gegen Zurückrutschen.
> 3. **Universal-Antennenunterbringung:** Die beiden Dual-Band-Antennen (1× 2.4 GHz für `U1` Onboard-U.FL + 1× 5 GHz für `U9` ESP32-C5 über `ANT1` U.FL) sind geschützt im Deckelbett integriert – kompatibel sowohl mit flachen Flex-Dipolen als auch mit $\varnothing 6{,}5\,\text{mm}$ In-Gehäuse Stummelantennen.
> 4. **Wirtschaftlichkeit & Wartungsfreundlichkeit:** Zero Schraubenwerkzeug zum Öffnen der Box nötig; Service-Zugang zum Flashen über die unverlierbar abgedichtete USB-C Buchse `J7` von außen.
> 5. **Kein Igel-Look & keine Durchstoßmembranen:** Alle Kabeldurchführungen schließen plan mit der Außenwand ab ($0\,\text{mm}$ Überstand, dezenter $0{,}8\,\text{mm}$ Sicherungskragen innen). Unbelegte Ports sind mit formschlüssigen TPU-Blindstopfen absolut wasserdicht verschlossen. Bei Abnahme von Zubehör (z. B. Action-Cam) wird der Port wieder mit dem Blindstopfen verschlossen – kein baumelndes Restkabel, kein offenes Loch.

```
                          FRONT-KNOTEN v10 MONOCOQUE-LAYOUT (TOP-VIEW)
+-----------------------------------------------------------------------------------------------------------------------------+
+------------------------------------+-------------------------------------------------+--------------------------------------+
| LINKE FLANKE / WEST (X = 0 mm)     |              INNENRAUM (PCBA 05, 82 x 50 mm)    | RECHTE FLANKE / OST (X = 98 mm)      |
|                                    |                                                 |                                      |
| * Monocoque Einschubportal mit     | * ESP32-S31 Core MCU (480M USB HS, 2.4G aus)  | * J7: IP67 USB-C Service-Buchse mit  |
|   massiver 6.0 mm Unterschwelle    | * ESP32-C5-WROOM-1U 5 GHz Wi-Fi 6 (ANT1 U.FL)   |   formschlüssigem TPU-Schutzstopfen  |
| * 2x Deadbolt Schnappriegel-Taschen| * USB2514Bi Automotive 4-Port USB 2.0 Hub       |   (100 % hermetisch verschließbar)   |
| * Heckwand Tropfnasen-Überdeckung  | * SW3526 30W USB-PD Controller & Drossel        | * Keilanzug-Nut für Deckel-Vordersitz|
| * SW1 (Boot) & SW2 (Reset) Taster  | * MK1: Knowles SPH0645 I2S MEMS-Mikrofon        | * LED1: WS2812B RGB Statusanzeige    |
| * Schirmt interne Leistungsteile   | * TPS1H100 Smart High-Side Switch (Aux Light)   |   (Polycarbonat-Lichtleiter-Dom)     |
|   - D4: SMBJ36CA 36V TVS-Diode     | * U4: TPS2051B USB-Power-Gate (Dongle-Kaltstart)| * M4/M5 Silentblock-Flanschohr       |
|   - U3 / L1: TPS54302 5V/3A Buck   | * U7: TLV75533P 3.3V Ultra-Low-Noise LDO        |   (Mitte Y = 34.0 mm, Z = 0..5 mm)   |
| * M4/M5 Silentblock-Flanschohr     | * 4x M2.5 Standoffs (75.0 x 43.0 mm Bohrbild)   |                                      |
+------------------------------------+-------------------------------------------------+--------------------------------------+
| COCKPIT-WAND (SÜDFLANKE Y = 0 mm in Draufsicht / zum Fahrer):                                                               |
|  * Port 1 [ CKPT 1 ] (X = 33.50 mm): Oval-Port (11.0 x 5.5 mm) für J3 Pod R (4P) + J11 Disp R (4P) (Rechtes Cockpit)         |
|  * Port 2 [ SENSOR ] (X = 53.25 mm): Oval-Port (11.0 x 5.5 mm) für J6 Sensor-Puck (8P) (Sensor-Puck oben gerastet)            |
|  * Port 3 [ CKPT 2 ] (X = 73.00 mm): Oval-Port (11.0 x 5.5 mm) für J9 Disp L (4P) + J2 Pod L (4P) (Linkes Cockpit)          |
+-----------------------------------------------------------------------------------------------------------------------------+
| FAHRZEUG- & ZUBEHÖR-WAND (NORDFLANKE Y = 68 mm / nach vorne/unten):                                                         |
|  * Port 1 [ MAIN ]   (X = 34.30 mm): Oval-Port (11.0 x 5.5 mm) für J1 Backbone (4P) + J4 Ext Hub (8P)                        |
|  * Port 2 [ DONGLE ] (X = 54.00 mm): Oval-Port (11.0 x 5.5 mm) für J5 Dongle (4P, CarPlay/AA) - Bündiger Blindstopfen       |
|  * Port 3 [ AUX 12V ] (X = 63.35 mm): Mini-Port (6.5 x 4.5 mm) für J7 Aux Light (2P, 12V geschaltet Zusatzscheinwerfer)     |
|  * Port 4 [ NAV 12V ] (X = 71.48 mm): Mini-Port (6.5 x 4.5 mm) für J10 Navi-Power (2P, 12V Garmin / Chigee AIO-5)          |
|  * Port 5 [ CAM 5V ] (X = 79.60 mm): Mini-Port (6.5 x 4.5 mm) für J8 Action-Cam (2P, 5V GoPro / Insta360)                   |
+-----------------------------------------------------------------------------------------------------------------------------+
```

1. **Cockpit-Wand (zum Lenker / Fahrer, Südflanke Y = 0 mm, 3x identische Oval-Ausbrüche $11{,}0 \times 5{,}5\,\text{mm}$):**
   - **`CKPT 1` ($X = 33{,}50\,\text{mm}$):** Nimmt die Zuleitungen für Spiegel-Pod Rechts (`J3`) und Corner Display Rechts (`J11`) auf. Verwendet entweder den 2-Kabel-Dichteinsatz oder einen 1-Kabel-Einsatz.
   - **`SENSOR` ($X = 53{,}25\,\text{mm}$):** Führt das 8-polige JST-GH Flachbandkabel für `J6` nach oben direkt in den aufgerasteten Sensor-Puck.
   - **`CKPT 2` ($X = 73{,}00\,\text{mm}$):** Nimmt die Zuleitungen für Spiegel-Pod Links (`J2`) und Corner Display Links (`J9`) auf.
   - **Software-Defined Zuweisung:** Die Cockpit-Ports `CKPT 1` und `CKPT 2` sind in der Firmware symmetrisch tauschbar (1-Klick Swap in WebUI). Ein Überkreuzen von Kabeln am Riser ist ausgeschlossen.

2. **Fahrzeug- & Zubehör-Wand (nach vorne / unten, Nordflanke Y = 68 mm):**
   - **`MAIN` ($X = 34{,}30\,\text{mm}$, Oval-Port $11{,}0 \times 5{,}5\,\text{mm}$):** Nimmt das 4-adrige geschirmte Backbone-Kabel (`J1`) von der Zentralbox sowie das 8-polige Verbindungskabel zum Handschuhfach-Hub (`J4`) auf.
   - **`DONGLE` ($X = 54{,}00\,\text{mm}$, Oval-Port $11{,}0 \times 5{,}5\,\text{mm}$):** Führt den USB-Downstream 2 mit fernsteuerbarem Kaltstart-Reset (`TPS2051B`, `J5`). Bei Touring-Bikes (CarPlay-Dongle im Handschuhfach) mit planem TPU-Blindstopfen verschlossen. An RKS / GS bei Nachrüst-CarPlay-Display (Chigee/Carpuride) als 1-Kabel-Port belegt.
   - **`AUX 12V` ($X = 63{,}35\,\text{mm}$, Mini-Port $6{,}5 \times 4{,}5\,\text{mm}$):** Für Zusatzscheinwerfer oder Heizgriffe (`J7`).
   - **`NAV 12V` ($X = 71{,}48\,\text{mm}$, Mini-Port $6{,}5 \times 4{,}5\,\text{mm}$):** Für 12V Garmin Zūmo XT2 / Tread / Chigee AIO-5 Speisung (`J10`).
   - **`CAM 5V` ($X = 79{,}60\,\text{mm}$, Mini-Port $6{,}5 \times 4{,}5\,\text{mm}$):** Für entstörte 5V Action-Cam Speisung (`J8`).

3. **Poka-Yoke Gehäuseprägung & Dichteinsätze:**
   - Direkt über allen Ports ist das HP MJF PA12 Gehäuse $0{,}6\,\text{mm}$ tief mit Beschriftung geprägt (`CAM 5V`, `NAV 12V`, `AUX 12V`, `DONGLE`, `MAIN` an der Nordwand; `CKPT 1`, `SENSOR`, `CKPT 2` an der Südwand).
   - Jeder TPU-Blindstopfen und Kabelstopfen besitzt dieselbe Kennzeichnung formgeprägt auf der Stirnfläche. Verwechslung und Überspannungsschäden sind ausgeschlossen.
4. **Linke Schmalseite / Westflanke ($X = 0\,\text{mm}$):**
   - Horizontales Einschubportal für den Schiebedeckel mit integrierter $6{,}0\,\text{mm}$ hoher Bodenschwelle zum Schutz der Elektronik vor Schmutz- und Feuchtigkeitseintrag. Die Heckwand des Schiebedeckels überlappt die Schwelle mit einer umlaufenden Labyrinth-Tropfnase.
5. **Gehäuseunterseite ($Z = 0\,\text{mm}$):**
   - **MEMS-Akustikkanal:** Schallkanal ($\varnothing 2{,}5\,\text{mm}$) mit wasserdichter, ölabweisender Gore ePTFE-Schutzmembran ($\varnothing 6{,}0 \times 0{,}8\,\text{mm}$) für das Knowles SPH0645 $I^2S$ Mikrofon (`MK1`) zur dynamischen Geschwindigkeits-Lautstärkeanpassung (Speed-Volume-Control).

![Universal Front Node Vehicle Ports CAD](../images/cad/front_node_north_ports.png)

*Abbildung 8.22: Fahrzeug- & Zubehör-Portwand des Front-Knotens (Nordflanke Y = 68 mm / fahrzeugzugewandt) mit bündigen Ports für Port 1 [ MAIN ] (4P-Backbone & 8P-Handschuhfach-Hub), Port 2 [ DONGLE ] (CarPlay/AA) sowie den 3 Mini-Ports [ AUX 12V ], [ NAV 12V ] und [ CAM 5V ]. Verwechslungsfrei geprägt und mit formschlüssigen TPU-Blindstopfen abgedichtet.*

![Universal Front Node Cockpit Ports CAD](../images/cad/front_node_south_ports.png)

*Abbildung 8.23: Cockpit-Portwand des Front-Knotens (Südflanke Y = 0 mm / fahrerzugewandt) mit bündigen TPU-Dichtmanschetten für Port 1 [ CKPT 1 ] (Spiegel-Pod / Display Rechts), Port 2 [ SENSOR ] (Sensor-Puck) und Port 3 [ CKPT 2 ] (Spiegel-Pod / Display Links) sowie aufgerastetem Sensor-Puck.*

---

### 5.3 Die Evolution von den Satelliten-Blöcken zum integrierten Handschuhfach-Ladesystem

> [!NOTE]
> **Architekturstand v10.5+ (Harmonisierung):** Der vormalige 5-Port USB-Hub (`PCBA 05B` / `glovebox_power_injection_hub.scad`) und externe CarPlay/AA-Dongles sind im aktuellen Systemstand vollständig entfallen und **historisch archiviert**. An ihre Stelle tritt eine universelle, fertig ausgeregelte Schnellladeleitung von Port `J4` der Front Node (`PCBA 05`, SW3526 30W Dual-Mode: USB-PD 3.0 / 5V BC1.2), die wahlweise modular einen **magnetischen Qi-Schnellladepuck (15W induktiv / MagSafe / QuadLock)** speist oder direkt für kabelgebundenes Schnellladen bzw. 5V-Legacy-Zubehör genutzt wird.

In früheren Entwicklungsständen von OpenMotorBridge waren zwei externe Satellitenblöcke vorgesehen: ein separater „Cockpit-Satellit“ und ein „Fahrzeug-Satellit“, die über Schwalbenschwanz-Führungen (Dovetail) gekoppelt werden konnten. **In Version 10.0 ist dieses Konzept durch die integrierte Multi-Port-Architektur grundlegend vereinfacht und professionalisiert worden:**

```
                            DIE v10 HARDWARE-EVOLUTION (FRONT-BEREICH)
  +-------------------------------------+             +-------------------------------------+
  |   VORMALS: FAHRZEUG-SATELLIT        |             |   VORMALS: COCKPIT-SATELLIT         |
  |   (vehicle_breakout_block.scad)     |             |   (cockpit_breakout_block.scad)     |
  +-------------------------------------+             +-------------------------------------+
                     |                                                   |
                     v                                                   v
  [ IN FRONT-NODE INTEGRIERT (PCBA 05) ]              [ NEU: 5-PORT HANDSCHUHFACH-HUB (05B) ]
  * Alle Fahrzeug- & Sensoranschlüsse                 * Spezieller Media- & Power-Hub für
    sitzen bündig in der IP68 Wanne:                    Harley Media Compartment (Glovebox)
    - MAIN (4P Backbone + 6P Hub)                     * 30W USB-PD Phone Fast Charge (J3)
    - DONGLE (CarPlay/AA geschaltet)                  * 10W geschalteter Dongle-Port (J4)
    - AUX 12V (Zusatzscheinwerfer)                    * USB 2.0 Host Pass-Through (J2)
    - NAV 12V (Garmin / Chigee AIO-5)                 * USB 2.0 Media Pass-Through (J5)
    - CAM 5V (Action-Cam entstört)                    * Integrierte thermische Louvers
    - CKPT 1 & 2 (Spiegel-Pods / Disp)                * Kompakte Maße: 55 x 25 x 15 mm (Bauhülle 55 x 25 x 17 mm)
  * Externe Box ERSATZLOS ENTFALLEN!                  * Dovetail-Verbinder ENTFALLEN!
```

1. **Vollständiger Entfall des externen Fahrzeug-Satelliten:**
   - Durch die direkte Integration der bündigen IP68-Multi-Port-Dichtmanschetten in der Monocoque-Unterwanne des Front-Knotens (`PCBA 05`) werden alle Fahrzeug- und Sensorleitungen direkt steckbar am Hauptgehäuse abgewickelt.
   - Ein separater Fahrzeug-Satellitenblock mit offenen JST-Steckern im Spritzwasserbereich ist **vollständig entfallen**. Das spart wertvollen Bauraum hinter Verkleidungen, eliminiert unnötige Übergangswiderstände und senkt die Fehleranfälligkeit bei Starkregen.

2. **Aufgehen des Cockpit-Satelliten im 5-Port Handschuhfach-Hub (PCBA 05B / `glovebox_power_injection_hub.scad`):**
   - Der vormalige Cockpit-Verteiler ist als spezialisierter, kompakter **5-Port Handschuhfach Media & Power-Injection Hub (`PCBA 05B`)** ([`glovebox_power_injection_hub.scad`](../../hardware/cad/scad/04_front_node/glovebox_power_injection_hub.scad)) für das rechte Handschuhfach (Media Compartment) moderner Touring-Bagger (Road Glide, Street Glide, CVO, CVO ST 2024+) aufgegangen.
   - **Abmessungen:** Flache **$55{,}0 \times 25{,}0 \times 15{,}0\,\text{mm}$** (Bauhülle inkl. Montageflanschen $55{,}0 \times 25{,}0 \times 17{,}0\,\text{mm}$, Platine $50{,}0 \times 20{,}0\,\text{mm}$, HP MJF PA12 für die Dual-Edge USB-C Platine `PCBA 05B` mit **5× USB-C Buchsen**), werkzeuglos fixierbar über die integrierte 3M Dual-Lock Klettnut auf dem Fachboden.
   - **Funktionale Schnittstellen & Rollenverteilung:**
     - **Daten-Master:** **Skyline OS** an `J1` (`HOST`) ist der alleinige USB 2.0 Host.
     - **Power-Master:** Der Front-Node (`PCBA 05`) speist den Hub über `J2` (`FRONT`) mit Leistung aus seiner 60W Power-Engine.
     - **`J2` (`FRONT`, Nordkante, X = 13,68 mm):** Zuleitung vom Universal Front-Node (`PCBA 05`, Header `J4` zu USB-C) für Headset-Emulation und Versorgungsleistung.
     - **`J1` (`HOST`, Nordkante, X = 27,18 mm):** Verbindet sich mit dem werksseitigen Harley USB-C Medienkabel zur Head Unit (Skyline OS / Boom! Box GTS) inkl. digitaler Harley Headset-Emulation für Apple CarPlay.
     - **`J3` (`PHONE`, Südkante, X = 7,82 mm):** Thermisch optimierter 15W/30W USB-PD Schnellladeport (verhindert Akkuhitzestau im geschlossenen Fach).
     - **`J4` (`DONGLE`, Südkante, X = 19,82 mm):** 10W geschalteter VBUS (`TPS2051B`) für drahtlose CarPlay/Android Auto Adapter (Ottocast / CarlinKit) mit fernsteuerbarem Kaltstart-Reset über WebUI.
     - **`J5` (`MEDIA`, Südkante, X = 31,82 mm):** High-Speed USB 2.0 Schnittstelle für USB-Sticks mit Musikdateien (FLAC/MP3) oder offizielle Harley-Software-Updates.
   - **Passive Konvektionskühlung:** Schräg angeordnete Entlüftungslamellen im Gehäusedeckel leiten die Abwärme zuverlässig nach oben ab.

![Handschuhfach Media & Power-Injection Hub CAD](../images/cad/glovebox_power_injection_hub_cad.png)

*Abbildung 8.24: 5-Port Handschuhfach Media & Power-Injection Hub (`PCBA 05B`, `glovebox_power_injection_hub.scad`, $55 \times 25 \times 15\,\text{mm}$, Bauhülle $55 \times 25 \times 17\,\text{mm}$) für das rechte Medienfach von Touring-Baggern mit 5x USB-C (Nord: `FRONT`, `HOST`; Süd: `PHONE` 15W/30W PD, `DONGLE` 10W geschaltet, `MEDIA`) und passiven Konvektionsschlitzen.*

3. **Entfall der Schwalbenschwanz-Kupplung (Dovetail):**
   - Da kein Fahrzeug-Satellit mehr existiert und der Handschuhfach-Hub fest im Medienfach sitzt, entfällt der kombinierte Schwalbenschwanz-Schieber ersatzlos.
   - Bei unverkleideten Naked Cruisern (Road King Special) und Reiseenduros (BMW GS) dockt Zubehör (Lenker-Smartphone-Lader, Action-Cam, Navi, PTT-Schalter) direkt an den bündigen Ports des Front-Knotens an – vollkommen ohne Satellitengehäuse.

---

### 5.4 Fahrzeugspezifische Montage- & Integrationskonzepte

Die v10 Monocoque-Architektur des Front-Knotens in Verbindung mit dem Handschuhfach-Hub löst die spezifischen Herausforderungen der drei maßgeblichen Fahrzeug-Archetypen:

```
+-----------------------------------------------------------------------------------------------------+
|                              MONTAGEKONZEPTE NACH FAHRZEUG-ARCHETYP                                 |
+------------------------------------+--------------------------------+-------------------------------+
| BMW GS / GSA ADVENTURE             | HARLEY ROAD KING SPECIAL (RKS) | HARLEY ROAD GLIDE / TOURING   |
+------------------------------------+--------------------------------+-------------------------------+
| * Montageort: Am Verkleidungsgeweih| * Montageort: Tief an Riser-   | * Montageort: Am inneren      |
|   unter dem Schnabel hinter den    |   Basis / Gabelbrücke unter    |   Verkleidungsgeweih          |
|   Seitenverkleidungen (wie ezCAN)  |   Scheinwerfer & Windschild    |   (Ø 16-19 mm Rohr mit        |
| * Kabelführung: Zuleitungen für    | * "Front-to-Back Flip":        |   front_node_fairing_clamp)   |
|   Spiegel-Pods (CKPT 1/2) & Navi   |   - Flush-Ports treten NACH    | * Handschuhfach: 4-Port Hub   |
|   führen direkt vibrationsfest am  |     VORNE in Nacelle-Schatten  |   (PCBA 05B) für 30W Phone-   |
|   BMW Bremsleitungsstrang entlang  |   - Fahrer blickt auf cleane,  |   Laden, Dongle & Media-Stick |
| * Keine Satellitenboxen nötig:     |     geschlossene Gehäusewand   | * Zero Fairing Disassembly!   |
|   AUX 12V & NAV 12V docken bündig  |   - Integriertes Dock für      | * Kürzeste Wege zu Skyline,   |
|   direkt am Front-Node an          |     SAM-M10Q GNSS-Puck         |   Displays & Kaltluft-Sensor  |
| * Zero Kabelgewirr am Lenkkopf     | * Kein CAN nach vorne nötig    |                               |
+------------------------------------+--------------------------------+-------------------------------+
```

1. **BMW R 1200 / 1250 / 1300 GS & Adventure (Schnabel- & Geweihmontage):**
   - Das Front-Node-Gehäuse wird mit seiner universellen 4-in-1 Bodenaufnahme oder Silentblöcken geschützt im Hohlraum unter dem Schnabel hinter den Seitenverkleidungen am vorderen Verkleidungsgeweih montiert (in direkter Analogie zu professionellen Steuergeräten wie Hex ezCAN oder Denali CANsmart).
   - Vom Front-Node führen die Zuleitungen für Spiegel-Pods (`CKPT 1`/`CKPT 2`), Sensor-Puck und Smartphone-Lader direkt vibrationsgeschützt entlang der werkseitigen BMW Bremsleitungs- und Kabelbaumführung am Lenkkopf nach oben zum Lenker.
   - Am Lenker versorgt Port `CKPT 1` bzw. `CKPT 2` die Spiegel-Pods mit Totwinkel-Warn-LEDs und PTT-Taster. Es ist kein externer Fahrzeug-Satellit erforderlich – Zusatzscheinwerfer (`AUX 12V`) und Motorrad-Navi (`NAV 12V`) docken direkt bündig an den Ports der Front-Node Monocoque-Unterwanne an.
2. **Harley-Davidson Road King Special (RKS) & Naked Cruiser ("Front-to-Back Flip"):**
   - Bei puristischen Motorrädern ohne Verkleidung sitzt der Front-Knoten tief an der Lenker-Riser-Basis bzw. der oberen Gabelbrücke vor dem Lenker.
   - **Das "Front-to-Back Flip" Montageprinzip:** Das Gehäuse wird um $180^\circ$ gedreht montiert:
     - Die bündigen Multi-Port-Dichtmanschetten treten **nach vorne / unten** aus und verschwinden unsichtbar im toten optischen Schatten der massiven Scheinwerfer-Nacelle bzw. der Gabelabdeckung.
     - Die dem Fahrer zugewandte Gehäusewand ist eine vollkommen geschlossene, homogene Sichtfläche ohne sichtbare Stecker, Buchsen oder Schraubenköpfe.
     - Auf dieser Fahrerseite ist eine formschlüssige **Mikro-Halterung für den externen u-blox SAM-M10Q GNSS-Puck** integriert, der über ein kurzes, verdecktes Sensorkabel am Port `SENSOR` des Front-Knotens angebunden ist. Der Fahrer sieht eine elegante, technisch hochwertige Instrumenteneinheit anstelle von Kabelwirrwarr.
     - Da die Road King Special kein Cockpit-CAN-Display besitzt, wird kein CAN-Bus nach vorne geführt – die Zentralbox unter der Sitzbank übernimmt das CAN-Logging direkt am 6-poligen HD-Diagnosestecker.
   - **Die 3 flexiblen Cockpit-Betriebsmodi (Zero-Hardware-Change):**
     Durch die integrierte Multi-Port-Architektur stehen dem Fahrer an einem Naked Bike / RKS drei vollwertige, steckbare Betriebskonzepte zur Verfügung – ohne dass auch nur eine einzige Platine oder Gehäusekomponente getauscht werden muss:
     
     | Modus | Smartphone / Lenker-Lader | `[ DONGLE ]` Port | `[ NAV 12V ]` / `[ CAM 5V ]` |
     | :--- | :--- | :--- | :--- |
     | **Modus A: Purist / SP Connect** *(Default)* | Smartphone am Lenker (Navigation & Display) | *Frei / Blindstopfen* | Action-Cam (GoPro / Insta360) |
     | **Modus B: Classic Navi** | Smartphone in Tasche (geladen) | *Frei / Blindstopfen* | Garmin Zūmo XT / TomTom Rider |
     | **Modus C: Smart-Screen Upgrade** *(Optional)* | Smartphone in Tasche (geladen) | **Ottocast CP2AA Dongle** | Carpuride / Chigee Smart-Screen |

     * **Das clevere Prinzip von Modus C (Standalone Smart-Screen):**
       * Anstelle eines OEM-Radios (wie bei der Road Glide) wird ein handelsüblicher 5"- oder 7"-Motorrad-Touchscreen (Carpuride W502/W702, Chigee AIO-5) an den Front-Node angebunden. Der Screen fungiert als USB-Host-Anzeigeeinheit.
       * Über den internen Automotive-Hub (`USB2514B`) auf PCBA 05 kommuniziert dieser Screen direkt mit dem Wireless-Dongle am Port **`[ DONGLE ]`**. Selbst günstige Nachrüst-Displays, die ab Werk nur *kabelgebundenes* CarPlay/Android Auto beherrschen, werden dadurch sofort **vollwertig drahtlos (Wireless CarPlay & Wireless Android Auto)**!
       * **Zero-Power-Penalty:** Ein 5"- oder 7"-Screen zieht bei maximaler Sonnenlicht-Helligkeit ca. 5V @ 1,5–2,0A (7,5–10W). Da der Smart-Screen das separate Navigationsgerät ersetzt, entfällt der Strombedarf von `[ NAV 12V ]` komplett – das Strom-Budget wird 1:1 vom Screen genutzt.
       * **Helm-Audio & PTT:** Navigationsansagen und Musik werden weiterhin in voller Klangtreue direkt vom Smartphone via Bluetooth / OMM an das Helm-Headset (Cardo/Sena) gestreamt. Der PTT-Taster an den Spiegel-Pods triggert wie gewohnt Siri / Google Assistant.
3. **Harley-Davidson Road Glide / Street Glide (Touring Sharknose & Batwing Fairing):**
   - Der Front-Knoten wird mit der 2-teiligen Rohrschelle ([`front_node_fairing_tube_clamp.scad`](../../hardware/cad/scad/04_front_node/front_node_fairing_tube_clamp.scad)) direkt an die runden Stahlrohre (Ø 16–19 mm) des inneren Verkleidungsgeweihs geklemmt.
   - Das rechte Handschuhfach (Media Compartment) nimmt den **4-Port Handschuhfach-Hub** ([`glovebox_power_injection_hub.scad`](../../hardware/cad/scad/04_front_node/glovebox_power_injection_hub.scad)) auf. Die Zuleitung führt unsichtbar von unten durch die werksseitige Gummitülle direkt vom Port `MAIN` des Front-Knotens.
   - Kürzeste Wege zu Harley Skyline OS / Boom! Box GTS, Ottocast CP2AA Wireless Dongle und Kaltluft-Sensorik.
4. **Bagger & Touring Cockpit-Glance-Displays: Symmetrische Dual Speaker Corner-Pods ([`cockpit_speaker_corner_pod.scad`](../../hardware/cad/scad/04_front_node/cockpit_speaker_corner_pod.scad)):**
   - **Fahrpraxis & Ergonomie:** Bei modernen Touring-Baggern lädt das Fahrer-Smartphone wetter- und vibrationsgeschützt im rechten Handschuhfach (Media-Compartment) via USB-PD (schützt optische Bildstabilisatoren vor Vibrationen und Akkus vor Überhitzung in der Sonne). Für sicherheitskritische Blicke (Glanceable Telemetry) benötigt der Fahrer jedoch eine reflexionsarme, permanente Anzeige im primären Sichtfeld.
   - **Ausschluss ungeeigneter Montagepositionen:**
     - *Riser-Abdeckung:* Auf der Lenker-Riser-Platte der CVO ST befindet sich die exklusive, gefräste "CVO ST / Screamin' Eagle 121 High Output" Modellplakette – diese darf aus Werterhaltungs- und Ästhetikgründen keinesfalls überdeckt werden.
     - *Windschild-Unterkante:* Eine Montage über dem Display erfordert sichtbare Kabelquerungen über das riesige 12.3" Skyline OS Display.
     - *Handschuhfach-Deckel:* Liegen viel zu tief außerhalb des primären Sichtfelds (im Knie-/Tankbereich).
   - **Die Sieger-Position: Untere innere Ecken der Rockford Fosgate Stage II Lautsprechergitter:**
     - Zwei formschlüssige Display-Pods ([`cockpit_speaker_corner_pod.scad`](../../hardware/cad/scad/04_front_node/cockpit_speaker_corner_pod.scad)) clipsen direkt an die unteren inneren Kanten der beiden Lautsprechergitter, die das 12.3" Skyline OS Display symmetrisch flankieren.
     - **Vollständiger Markenerhalt:** Die oberen Rockford Fosgate Schriftzüge und das Harley-Davidson Bar & Shield Emblem bleiben zu 100 % sichtbar und unberührt.
     - **Unsichtbare Kabelführung (Zero Fairing Disassembly):** Die Zuleitung taucht an der inneren Unterkante direkt in die natürliche Schattenfuge des Lautsprecher-Gehäuses ein und läuft verdeckt nach unten in den Lenkkopf-/Gabelbrückenbereich zum Front-Node (`PCBA 05`). **0 cm sichtbares Kabel, 0 Schrauben an der Verkleidung lösen!**
     - **Elektronik- & Display-Architektur:** Zwei sonnenlichttaugliche Displays (z. B. 1.28" Round oder 1.69" IPS) werden lokal vom `ESP32-S31` des Front-Nodes (`PCBA 05`) per High-Speed SPI/QSPI angesteuert (links: 24/77 GHz Heckradar-Abstandsbalken & Totwinkel; rechts: Turn-by-Turn Pfeile, TPMS-Reifendrücke, Intercom-Sprechstatus und Smartphone-Ladezustand). Telemetriedaten fließen über den 4-Draht Automotive-Bus.

---

## 6. Fahrzeugspezifische Referenz-Montagekits (Zero-Drill / Bolt-On)

> 📋 **Ausgelagert in Anhang C:** Sämtliche fahrzeugspezifischen Referenz-Montagekits (Harley-Davidson Touring, BMW R1250/1300 GS/GSA, Naked/Sportbikes, Support-Van/Begleitfahrzeug) inkl. Detailzeichnungen und Bohr-/Klemmmaßen befinden sich in **[Anhang C – Fahrzeug-Montagekits & CAD-Katalog](appendix/C_vehicle_mounting_kits_cad.md#1-fahrzeugspezifische-referenz-montagekits-zero-drill--bolt-on)**.

---

## 7. Gehäuse Typ D: 2-in-1 LoRa Smart-Keyfob & Pager (`smart_keyfob_pager.scad`)

Der **OpenMotorBridge 2-in-1 Smart-Keyfob** ([`smart_keyfob_pager.scad`](../../hardware/cad/scad/05_accessories/smart_keyfob_pager.scad)) löst die gravierenden Schwächen herkömmlicher Motorrad-Schlüsseltransponder (schwache Knopfzellen, Kälteempfindlichkeit, fehlender Rückkanal und Notwendigkeit separater Entriegelungswerkzeuge). Er vereint einen ultrastarken N52-Neodym-Entriegelungsschlüssel und einen autarken 868-MHz-LoRa-Alarmpager in einem ergonomischen, taschentauglichen Gehäuse:

![OpenMotorBridge 2-in-1 Smart-Keyfob 3D CAD Assembly](../images/cad/smart_keyfob_pager_assembly.png)

*Abbildung 8.34: 3D-CAD-Gesamtansicht des 2-in-1 LoRa Smart-Keyfobs (`smart_keyfob_pager.scad`). Sichtbar sind das ergonomisch gerundete PA12-MJF Gehäuse ($58 \times 34 \times 13\,\text{mm}$), der umlaufende orangefarbene TPU-Kantenschutz, die 316L-Edelstahl-Schlüsselringöse sowie der seitlich eingelassene N52-Neodym-Auswerferschlüssel mit taktilem Ausrichtungssteg.*

![OpenMotorBridge 2-in-1 Smart-Keyfob Exploded 3D CAD Fitting](../images/cad/smart_keyfob_pager_exploded.png)

*Abbildung 8.35: 3D-CAD-Explosionsdarstellung des Smart-Keyfobs. Von unten nach oben: PA12-MJF Unterschale mit rückseitiger MagSafe-Zentrierringtasche, 180-200 mAh LiPo-Pouch-Zelle ($25 \times 18 \times 3{,}8\,\text{mm}$), PCBA 07 Trägerplatine ($38 \times 19\,\text{mm}$), Semtech SX1262 LoRa Transceiver, LRA-Haptikmotor, Mu-Metall-Flussleitblech ($0{,}5\,\text{mm}$), N52-Neodym-Schlüsselblock ($20 \times 10 \times 5\,\text{mm}$) und Oberschale mit Diffusor-Bohrung für die RGB-Statusanzeige.*

### 7.1 Mechanischer Aufbau, Taster-Ergonomie & IP67-Dichtungsarchitektur
* **Außenabmessungen:** $58{,}0 \times 34{,}0 \times 13{,}0\,\text{mm}$ (Länge x Breite x Dicke; Unterschale $6{,}5\,\text{mm}$, Oberschale $6{,}5\,\text{mm}$).
* **Materialien & Fertigung:** Hochfestes PA12 im HP Multi Jet Fusion (MJF) Verfahren, kugelgestrahlt, chemisch geglättet und hydrophob versiegelt.
* **Stoßabsorbierender TPU-Kantenschutz:** Umlaufender $0{,}8\,\text{mm}$ TPU-95A Schutzrahmen (Orange `#ff9f0a`) mit Freisparung für die seitliche Magnetkontaktfläche. Schützt Gehäuse und Elektronik zuverlässig bei Stürzen auf Asphalt aus bis zu $2\,\text{m}$ Höhe.
* **Integrierter N52 Neodym-Schlüsselblock ($20 \times 10 \times 5\,\text{mm}$):**
  * Auf der schmalen Längsseite formschlüssig eingepresst mit korrosionsfester Ni-Cu-Ni Dreifachbeschichtung (silbern-metallisch glänzend, in den CAD-Renderings deutlich sichtbar) und mit einem taktilen Nordpol-Ausrichtungssteg versehen.
  * Tritt der Keyfob an den magnetischen Entriegelungsbereich des Pod-Gehäuses heran, zieht das konzentrierte B-Feld ($B_r \approx 1{,}48\,\text{T}$) den innenliegenden Stahlriegel an und gibt den Slide-in Deckel frei.
* **0,5 mm Weicheisen- / Mu-Metall-Abschirmblech (Flux Shield):**
  * Direkt hinter dem N52-Magneten platziert. Schirmt die interne Elektronik (`SX1262` LoRa-Transceiver, `ESP32-C3FH4` BLE-SoC, 180 mAh LiPo-Pouch-Akku) hermetisch gegen magnetische Sättigung ab und lenkt den magnetischen Fluss zu 100 % nach außen auf die Gehäusewand.
* **Stummer Alarm-Pager mit LRA-Vibrationsmotor:**
  * Ein $\varnothing 10 \times 3{,}6\,\text{mm}$ Linear Resonant Actuator (LRA) warnt den Fahrer bei Erschütterung, unbefugtem Aufbocken oder Gehäusehebeln lautlos über haptische Vibrationsmuster in der Jackentasche.
* **MagSafe / Qi Induktiv-Ladeaufnahme:**
  * Auf der Rückseite ist ein magnetischer Ausrichtungsring ($\varnothing 28\,\text{mm}$ außen, $\varnothing 22\,\text{mm}$ innen) integriert. Der Keyfob rastet während der Fahrt auf dem MagSafe Cockpit-Dock (`009_magsafe_frame_dock.stl`) mit Standard-Qi-Ladeeinheit magnetisch ein und wird induktiv nachgeladen.

#### 7.1.1 Taster-Ergonomie & Fixierte Platinenposition (Unten-Rechts-Cluster)
Auf der Trägerplatine `PCBA 07` ([`openmotorbridge_smart_keyfob.kicad_pcb`](../../hardware/kicad_smart_keyfob/openmotorbridge_smart_keyfob.kicad_pcb)) sitzen zwei SMD-Kurzhubtaster der Bauform Alps SKRK ($3{,}9 \times 2{,}9 \times 1{,}5\,\text{mm}$):
* `SW1` (`BTN_ARM`): Platziert bei $X = 125{,}5\,\text{mm}, Y = 86{,}75\,\text{mm}$ (Gehäusekoordinate $X \approx 30{,}5\,\text{mm}, Y \approx 9{,}5\,\text{mm}$).
* `SW2` (`BTN_SOS`): Platziert bei $X = 134{,}0\,\text{mm}, Y = 86{,}75\,\text{mm}$ (Gehäusekoordinate $X \approx 39{,}0\,\text{mm}, Y \approx 9{,}5\,\text{mm}$).

Beide Schalter befinden sich zwingend in der **unteren rechten Ecke der Platine** (nur $2{,}25\,\text{mm}$ von der Platinenkante entfernt). Sie können auf dem PCB aus Platz- und Routing-Gründen (HF-Masseflächen für die 868-MHz- und BLE-Chipantennen im linken Platinenbereich, Flucht-Routing des `ESP32-C3FH4` und Akkupads) nicht verschoben werden. 

Das Gehäuse integriert hierfür ein formschlüssiges **2-Tasten-Bedienfeld auf der Gehäuseoberseite**:
1. **Taste 1 (`ARM / MUTE` – `SW1`):** Erhabene, ergonomisch geriffelte Tastenkappe mit Schloss-Symbolik zur blinden Bedienung mit Motorradhandschuhen (Scharf-/Unscharfschalten, Quittierung und Stummschaltung von Alarmen, Freigabe der Pod-Entriegelung).
2. **Taste 2 (`SOS / PAIR` – `SW2`):** Leicht vertiefte Schutzkappe mit fühlbarem Tastpunkt. Verhindert versehentliche Hosentaschen-Auslösungen (Firmware erfordert 3 Sekunden Dauerdruck für Notruf-Broadcast oder BLE-Pairing).
3. **Integrierte Betätigungsstößel (Plungers):** An der Unterseite der Tasten ragen zylindrische Stößel ($h = 3{,}7\,\text{mm}$) durch Passungsbohrungen der Oberschale direkt auf die Druckpunkte der Alps-SKRK-Schalter.

#### 7.1.2 Reale LED-Position & Akustikaustritt (D1 & LS1)
* **Status-RGB-LED (`D1` WS2812B-2020):** Sitzt auf der Platine bei $X = 135{,}9\,\text{mm}, Y = 82{,}3\,\text{mm}$ (Gehäusekoordinate $X \approx 40{,}9\,\text{mm}, Y \approx 15{,}5\,\text{mm}$) – also ebenfalls **unten rechts**, direkt neben `SW2`! Anstelle einer offenen Bohrung setzt die Oberschale hier einen eingepressten transparenten **PMMA-Lichtleiter (Lichtleitstab mit Bund)** ein, der das Licht der SMD-LED verlustfrei und spritzwasserdicht an die Gehäuseoberfläche leitet.
* **Piezo-Signalgeber (`LS1` CUI CPT-9019S):** Sitzt bei $X = 131{,}25\,\text{mm}, Y = 75{,}25\,\text{mm}$ (Gehäusekoordinate $X \approx 36{,}25\,\text{mm}, Y \approx 20{,}5\,\text{mm}$). Drei $0{,}8\,\text{mm}$ Mikrobohrungen in der Oberschale liegen exakt zentriert über dem Resonanzkörper.

#### 7.1.3 Schraubenlose PCB-Klemmung & Akku-Kammertrennung
Wie hält die Leiterplatte im Gehäuse, ohne dass Schrauben das dichte HF-Layout schwächen?
1. **Umlaufende Stütz-Schultern (PCB Resting Ledges):** An den Innenwänden der Unterschale läuft auf Höhe $Z = 5{,}0\,\text{mm}$ ein formschlüssiger Absatz um, auf dem der Platinenrand spielfrei aufliegt.
2. **Eck-Zentrierstege (Corner Alignment Stops):** Vier Führungsstege ($R = 0{,}55\,\text{mm}$, Höhe $1{,}0\,\text{mm}$) an den Außenecken der Stützschulter fassen die $R = 1{,}5\,\text{mm}$ Außenradien der Leiterplatte formschlüssig ein und arretieren sie in X- und Y-Richtung gegen jedes Verrutschen, ohne dass Löcher in der Platine nötig sind.
3. **Niederhalterippen in der Oberschale:** Monolithisch angeformte Klemmrippen an den Seitenwangen der Oberschale ($X = 6{,}0\dots 30{,}0\,\text{mm}$) drücken beim Fügen elastisch auf die bauteilfreien Längsränder der Leiterplatte und spannen diese klapperfrei und vibrationsfest ein.
4. **Schichtaufbau Unterseite (Gehäuseboden -> Qi-Spule -> Ferrit -> LiPo-Akku -> PCB):**
   - **Ebene 1 (Ganz unten, $Z = 1{,}0\dots 1{,}6\,\text{mm}$):** Auf dem Innenboden der Unterschale ist eine kreisrunde Senkung ($\varnothing 24{,}5\,\text{mm} \times 0{,}6\,\text{mm}$) eingeformt. Hier liegt die ultra-flache **Qi-Empfängerspule** ($\varnothing 24\,\text{mm} \times 0{,}3\,\text{mm}$ Flachspule) exakt deckungsgleich über dem äußeren MagSafe-Neodym-Zentrierring ($\varnothing 28\,\text{mm}$).
   - **Ebene 2 ($Z = 1{,}6\dots 1{,}9\,\text{mm}$):** Direkt auf der Oberseite der Qi-Spule liegt eine hochpermeable **Ferrit-Schirmfolie ($0{,}3\,\text{mm}$)**. Sie schirmt den magnetischen Wechselfluss (110–205 kHz) des Laders zu 100 % gegen den darüberliegenden Akku und das PCB ab, verhindert Wirbelstromverluste/Erwärmung und bündelt das Magnetfeld nach außen.
   - **Ebene 3 ($Z = 1{,}9\dots 5{,}0\,\text{mm}$):** Auf der geschirmten Ferritfolie ruht die rechteckige **LiPo-Pouch-Zelle** ($25 \times 18 \times 3{,}8\,\text{mm}$) in ihrer $26 \times 18\,\text{mm}$ Führungswanne.
   - **Ebene 4 ($Z = 5{,}0\dots 6{,}0\,\text{mm}$):** Auf der Stützschulter liegt die Leiterplatte `PCBA 07` ($38 \times 19 \times 1{,}0\,\text{mm}$). Die Spulen-Anschlussdrähte steigen links nach oben und werden über den ultrakompakten 2-poligen JST-SH SMD-Header `J3` ($1{,}0\,\text{mm}$ Raster) **100 % lötfrei** an den TI `BQ51050BRHLR` Receiver & Direktlader angesteckt.

#### 7.1.4 4-Pin USB-Serial-JTAG / UART-DFU Programmierstecker (`J2`): Prototypen-Flashen & Großserien-Option
Im 3D-CAD-Modell der Platine (`pcba07_smart_keyfob_3d.png`) ist der 4-polige Service-/Programmierheader `J2` platziert (`VCC_3V3`, `USB_D-`/`TX`, `USB_D+`/`RX`, `GND` — nativer ESP32-C3 USB-Serial-JTAG / UART0 Bootloader, **kein** SWD nötig).

* **Empfehlung für Prototypen-Bestellungen (z. B. 5 Testplatinen bei JLCPCB / Eurocircuits):**
  * **Voll bestücken lassen:** Für die Entwicklung und Kleinserien-Prototypen wird die standardisierte 4-polige $1{,}27\,\text{mm}$ SMD-Stiftleiste ([`PinHeader_1x04_P1.27mm_Vertical_SMD_Pin1Left`](../../hardware/kicad_smart_keyfob/openmotorbridge_smart_keyfob.kicad_pcb)) **ganz normal mitbestückt** (`dnp no` in KiCad).
  * **Passt dank Gehäuse-Freisparung vollständig ins Gehäuse:** In der Oberschale ([`smart_keyfob_pager.scad`](../../hardware/cad/scad/05_accessories/smart_keyfob_pager.scad)) ist an der Innendecke direkt über `J2` ($X = 11{,}2\dots 16{,}2\,\text{mm}, Y = 16{,}0\dots 23{,}0\,\text{mm}$) eine $1{,}2\,\text{mm}$ tiefe Freisparungstasche eingelassen. Dadurch stehen **$5{,}4\,\text{mm}$ lichte Gesamthöhe** über der Platine zur Verfügung. Eine Standard-1.27mm-Stiftleiste (Stiftlänge typ. $3{,}0\dots 4{,}0\,\text{mm}$) findet dort berührungsfrei Platz.
  * **Flashen auf der Werkbank:** Ein USB-UART-Adapter oder natives USB-Kabel (über `ESP32-C3` USB-Serial-JTAG) wird einfach über ein 4-poliges $1{,}27\,\text{mm}$-Adapterkabel direkt aufgesteckt und mit `idf.py flash` programmiert.

* **Alternative bei unbestückten Pads (z. B. für Großserie / DNP):**
  * Werden Platinen ohne Stiftleiste gefertigt (um Bauteilkosten zu sparen oder eine absolut plane Platinenoberfläche zu behalten), stehen auf der Platine vier vergoldete SMD-Pads ($1{,}5 \times 0{,}65\,\text{mm}$) im $1{,}27\,\text{mm}$-Raster zur Verfügung.
  * **Flashen via Pogo-Pin Klemme:** Die Pads werden mit einem handelsüblichen **1.27 mm 4-Pin Pogo-Pin Hand-Prüfadapter** für die wenigen Sekunden des Erst-Flashens von Hand kontaktiert.
  * **Flashen via fliegende Litzen:** Alternativ können für die Laborinbetriebnahme temporär vier dünne Kupferlackdrähte oder Litzen an die Pads gelötet und nach dem Flashen wieder abgelötet werden.

* **Drahtlose Updates nach dem ersten Flashen (BLE OTA DFU):**
  * Der Service-Header `J2` wird **nur ein einziges Mal** benötigt, um die Initial-Firmware (ESP-IDF Bootloader + Keyfob-App) auf den `ESP32-C3FH4` zu flashen.
  * Alle nachfolgenden Firmware-Updates erfolgen im Alltag zu 100 % drahtlos über **Bluetooth Low Energy OTA** via Smartphone-PWA. Das Gehäuse muss danach nie wieder geöffnet werden.

#### 7.1.5 Akku-Kabelführung & Quetschschutz (J_BAT 100 % Lötfreie Steckverbindung & Anti-Pinch Kabelbucht)
Ein kritischer Aspekt bei ultrakompakten Schlüsseltranspondern ist die Führung der Akkuleitungen:
* **Herausforderung:** Der LiPo-Akku (180–200 mAh, $25 \times 18 \times 3{,}8\,\text{mm}$) liegt in der Unterschale **unterhalb** der Platine ($Z = 1{,}2\dots 5{,}0\,\text{mm}$). Der 2-polige Akku-Steckanschluss `J_BAT` (JST-ACH $1{,}2\,\text{mm}$ SMD-Header, $1{,}4\,\text{mm}$ Bauhöhe, Pin 1: `VBAT+`, Pin 2: `GND-`) befindet sich jedoch auf der **Oberseite (`F.Cu`)** der Platine bei KiCad $X = 132{,}34\,\text{mm}, Y = 81{,}0\,\text{mm}$ (Gehäusekoordinaten $X \approx 37{,}34\,\text{mm}, Y \approx 15{,}0\,\text{mm}, Z = 6{,}0\,\text{mm}$). Da die Platine durchgehend geschlossen ist (keine Ausfräsung, um HF-Masse und Schirmung nicht zu schwächen), müssen die Leitungen um die Platinenkante herumgeführt werden.
* **Formschlüssige Anti-Pinch Kabelbucht (Cable Routing Trench):**
  In die Unterschale ist am rechten Platinenende ($X = 31{,}0\dots 44{,}5\,\text{mm}$, $Y = 11{,}5\dots 18{,}5\,\text{mm}$, Breite $7{,}0\,\text{mm}$) ein tiefergelegter Kanal ($Z = 3{,}2\dots 5{,}0\,\text{mm}$, Tiefe $1{,}8\,\text{mm}$ unter Platinenniveau) eingeformt.
* **Spannungsfreier Bogen um die Stirnkante ($X = 43{,}0\,\text{mm}$):**
  Die hochflexiblen AWG 28 / AWG 30 Silikonadern ($\varnothing 0{,}95\,\text{mm}$, Rot `VBAT+`, Schwarz `GND-`) treten am Akkukopf bei $X \approx 31{,}0\,\text{mm}$ aus, laufen unter der unbestückten Unterseite der Platine im Kanal nach rechts, steigen im $1{,}5\,\text{mm}$ breiten Freiraum vor der massiven Heck-Schottwand ($X = 43{,}0\dots 44{,}5\,\text{mm}$) auf $Z = 6{,}8\,\text{mm}$ an und biegen in einer sanften Schleife ohne Knickung zurück auf den Header `J_BAT` ($X = 37{,}34\,\text{mm}$), wo der vorkonfektionierte 2-Pin JST-ACH Stecker **100 % lötfrei angesteckt** wird.
* **Kabeldom & Null-Klemmkraft in der Oberschale:**
  Die Oberschale hält über diesem gesamten Kabelbereich ($X > 30{,}0\,\text{mm}$, $Y = 11{,}0\dots 19{,}0\,\text{mm}$) ihre volle Kavitätenhöhe ($Z = 6{,}0\dots 8{,}5\,\text{mm}$, lichte Höhe $> 2{,}5\,\text{mm}$ über PCB). Die Klemmrippen der Oberschale enden strikt bei $X = 30{,}0\,\text{mm}$. Beim Zusammenfügen und Verschweißen/Verschrauben des Gehäuses wirkt daher **keinerlei Quetsch- oder Klemmkraft** auf die Leitungen.
* **Vibrations-Scheuerschutz:**
  Die Kanten der Kabelbucht sind mit Radien $R \ge 1{,}2\,\text{mm}$ verrundet. Über die Stirnkante der FR4-Platine wird im Bereich des Kabeldurchtritts ein $0{,}05\,\text{mm}$ dünnes Polyimid-Isolierband (Kapton-Tape) geklebt, das ein Durchscheuern der Silikonisolierung bei extremen Motorrad-Vibrationen dauerhaft verhindert.

#### 7.1.6 Vollwandige Schottwand-Isolation der Schlüsselring-Öse
* **Keine Kollision mit der Elektronik:** Der Elektronik-Innenraum endet strikt bei $X = 44{,}5\,\text{mm}$. Die Trägerplatine schließt bei $X = 43{,}0\,\text{mm}$ ab.
* **Massive Heck-Schottwand:** Der Gehäuseabschnitt von $X = 44{,}5\,\text{mm}$ bis $X = 58{,}0\,\text{mm}$ ist ein **vollmassiver PA12-MJF Block**. Die Schlüsselring-Bohrung ($\varnothing 4{,}5\,\text{mm}$) bei $X = 52{,}5\,\text{mm}$ durchdringt ausschließlich diesen Vollmaterial-Bereich.
* **Eingepresste 316L Edelstahl-Hülse:** Eine massive Edelstahlbuchse ($\varnothing 8{,}5\,\text{mm}$ außen, $\varnothing 4{,}5\,\text{mm}$ innen, $13{,}0\,\text{mm}$ Länge) schützt das Kunststoffauge gegen Durchscheuern durch Metall-Schlüsselringe. Ein Durchtritt von Schlüsselringen oder Wasser in den Elektronikraum ist physikalisch zu 100 % ausgeschlossen.

#### 7.1.7 IP67-Wasserdichtigkeitsarchitektur
Motorrad-Schlüsseltransponder sind stundenlangen Starkregenfahrten in durchnässten Kombijacken, Gischt beim Motorradwaschen und Pfützenstürzen ausgesetzt. OpenMotorBridge setzt ein 5-Stufen-Dichtungskonzept nach **IP67** (Staubdicht + 30 Minuten Untertauchen bis 1 m Wassertiefe) um:
1. **Nut-und-Feder-Labyrinthdichtung:** Die Unterschale besitzt an der Gehäusetrennfuge ($Z = 6{,}5\,\text{mm}$) einen umlaufenden, $0{,}8\,\text{mm}$ breiten und $0{,}9\,\text{mm}$ hohen Dichtsteg (Feder), der formschlüssig in eine korrespondierende Nut der Oberschale mit EPDM-/Silikon-Dichtschnur oder Ultraschall-Schweißnaht (Energy Director) greift.
2. **Elastomere Silikon-/TPU-Tastmatte:** Das Tastenfeld wird durch eine durchgehende, $0{,}8\,\text{mm}$ dicke elastomere Silikonmembran mit umlaufender Dichtlippe gegen die Gehäusewanne abgedichtet.
3. **Transparenter PMMA-Lichtleiter mit Presspassung:** Die LED-Öffnung wird durch einen eingepressten Acrylglas-Zylinder mit Haltebund hermetisch verschlossen.
4. **Hydrophobe ePTFE-Akustikmembran (Gore-Tex IP67):** Hinter den Buzzer-Schalllöchern klebt innen eine mikroporöse ePTFE-Membran (Gore GAW112), die Schallwellen des Signalgebers ungehindert austreten lässt, flüssiges Wasser und Staubpartikel jedoch vollständig sperrt.
5. **Vollständig hermetische Schlüsselring-Öse:** Null Dichtungsrisiko am Schlüsselbund durch die monolithische PA12-Schottwand.

#### 7.1.8 Qi-Induktionsladen & Magnetische Wechselwirkungen (EMV, Wirbelströme & MagSafe-Physik)
Bei der Kombination von ultrastarken Permanentmagneten ($B_r \approx 1{,}48\,\text{T}$) mit hochfrequentem induktivem Laden ($110\dots 205\,\text{kHz}$) treten komplexe elektromagnetische und thermische Wechselwirkungen auf, die durch die Gehäuse- und Materialarchitektur gelöst sind:

1. **Koppelabstand zum Ladepad ($d \approx 2{,}0\dots 2{,}2\,\text{mm}$):**
   * Das Gesamgehäuse ist zwar $12{,}0\,\text{mm}$ dick, der Keyfob wird jedoch mit seiner **Rückseite (Unterseite)** flach auf das Ladepad / Cockpit-Dock aufgelegt (selbstzentrierend durch den MagSafe-Ring).
   * Die $1{,}0\,\text{mm}$ dünne PA12-MJF Bodenwand trennt die Sendespule des Docks von der internen Qi-Empfängerspule. Der gesamte magnetische Koppelabstand liegt bei lediglich ca. $2{,}0\,\text{mm}$. Gemäß Qi-Spezifikation (zulässig bis $5{,}0\,\text{mm}$) liegt das System im **optimalen Koppelbereich** ($k \approx 0{,}8$) mit hohem Wirkungsgrad ($> 75\,\%$) und geringer Erwärmung.

2. **Einfluss der Permanentmagnete auf das Qi-Wechselfeld (Vermeidung von Ferritsättigung):**
   * *Gefahr:* Wenn ein starkes statisches Gleichfeld ($B_{DC}$) das rückseitige Ferritschild der Qi-Spule durchdringt, gerät das Ferrit in die **magnetische Sättigung** ($B_{sat} \approx 0{,}3\dots 0{,}45\,\text{T}$). Dadurch bricht seine Permeabilität ein ($\mu_r \rightarrow 1$), die Spuleninduktivität fällt ab, die Schirmwirkung kollabiert und Wirbelströme erhitzen den LiPo-Akku.
   * *Lösung beim MagSafe-Ring (Qi2 MPP Prinzip):* Der MagSafe-Zentrierring ist kein Vollmagnet unter der Spule, sondern ein **radial außerhalb liegender Kreisring** ($\varnothing 28\,\text{mm}$ außen, $\varnothing 22\,\text{mm}$ innen). Er besteht aus multipolaren Ringsegmenten mit rückseitigem Weicheisen-Rückschlussring (Flux Keeper). Im Spulenzentrum, wo Spule und Ferrit liegen, ist das Gleichfeld nahezu ausgelöscht ($B_{DC} < 15\,\text{mT} \ll B_{sat}$).
   * *Lösung beim seitlichen N52-Auswerferschlüssel:* Der große Schlüsselblock ($20 \times 10 \times 5\,\text{mm}$) sitzt in $> 10\,\text{mm}$ Distanz an der Längswand und ist durch ein **$0{,}5\,\text{mm}$ Mu-Metall- / Weicheisenblech** abgeschirmt. Dessen statischer Fluss tritt ausschließlich nach außen aus und erreicht die Qi-Kavität nicht.

3. **Einfluss des Qi-Wechselfeldes auf die Permanentmagnete (Wirbelstrom- & Hitzeschutz):**
   * *Gefahr:* Sinter-NdFeB ist ein **elektrisch leitfähiges Metall** ($\rho \approx 1{,}5 \times 10^{-6}\,\Omega\cdot\text{m}$). Ein HF-Wechselfeld induziert Wirbelströme, die den Magneten induktiv erhitzen. Standard-Neodym verliert ab $80^\circ\text{C}$ irreversibel an Magnetkraft (thermische Entmagnetisierung).
   * *Lösung:* Das Wechselfeld der Sendespule wird durch deren eigenen Ferritkern streng nach oben in die $\varnothing 24\,\text{mm}$ Empfängerspule gebündelt und trifft nicht auf die Magnetringe. 
   * *Hochtemperatur-Güte N52SH:* Für den Auswerferschlüssel wird die Automobil-Güte **N52SH (Super High Temp)** eingesetzt. Sie ist bis **$150^\circ\text{C}$** temperaturfest, sodass selbst bei starker Sonneneinstrahlung auf dem Tank oder warmer Schnellladung kein Remanenzverlust auftritt.
   * *Dynamische Entmagnetisierung ausgeschlossen:* Die Koerzitivfeldstärke von N52SH liegt bei $H_{cJ} > 1600\,\text{kA/m}$ (über $2{,}0\,\text{Tesla}$ Gegenfeld erforderlich). Das Qi-Wechselfeld erreicht maximal $5\dots 15\,\text{mT}$ – es ist somit um den Faktor $> 100$ zu schwach, um die Elementarmagnete des Neodyms zu beeinflussen.

### 7.2 Architekturentscheidung: Warum N52-Permanentmagnet + LoRa + MagSafe statt UWB / aktiver Servos?

| Kriterium | Aktive Bluetooth / UWB Verriegelung | N52-Permanentmagnet + LoRa Pager (OpenMotorBridge) |
| :--- | :--- | :--- |
| **Notentriegelung bei leerer Batterie** | **Unmöglich** (Gehäusedeckel bleibt blockiert) | **100 % Zuverlässig** (Permanentmagnet funktioniert rein physikalisch ohne Strom) |
| **Ruhestromverbrauch am Schlüsselbund** | 15-45 mA (UWB-Transceiver leert Knopfzelle in Wochen) | **< 50 nA Standby** (Monatelange Standzeit, lädt induktiv am Cockpit-Dock) |
| **Mechanische Robustheit & Bauraum** | Miniatur-Servomotor blockiert bei Schmutz/Vibration | **Formschlüssiger N52-Neodymblock** (Unverwüstlich, keine beweglichen Teile im Key) |
| **Reichweite für Diebstahl-Pager** | 10-30 m (Bluetooth LE bricht hinter Wänden ab) | **Bis zu 4,5 km** (Semtech SX1262 LoRa 868 MHz durchdringt Hotelwände & Garagen) |
| **Falschalarm-Unterdrückung** | Oft Fehlalarme durch reine Erschütterungssensoren | **Zero-False-Alarm:** Entriegelung durch rechtmäßigen Besitzer via BLE-Präsenz erkannt |

---

## 8. Cockpit-Zubehör & Ergonomie-Bedienelemente (`05_accessories/`)

### 8.1 Symmetrische Dual Under-Perch Spiegel-Pods (`under_perch_mirror_pod.scad`)

Die **symmetrischen Dual Under-Perch Spiegel-Pods** ([`under_perch_mirror_pod.scad`](../../hardware/cad/scad/05_accessories/under_perch_mirror_pod.scad)) integrieren Taster und Radar-Warnanzeige in eine elegante, formschlüssige Baugruppe unter beiden Spiegelschrauben:

![Under-Perch Tactile Switch Bracket 3D CAD](../images/cad/under_perch_switch_bracket_cad.png)

*Abbildung 8.36: 3D-CAD-Ansicht des zu 100 % symmetrischen Under-Perch Spiegel-Pods (`under_perch_switch_bracket_cad.png`). Dargestellt sind der mittige Inline-M8/M10-Spiegelflansch mit Verdrehschutz zur Armatur, die im 45°-Winkel gelagerte Daumen-Schaltwippe (`button_dome`) an der unteren Vorderkante, der geschützte Unterflansch-Kabelkanal sowie das durchgehende, abgeknickte Total-Internal-Reflection-(TIR)-Optikprisma (`diffuser_lens`) mit rückseitiger StVZO-Blendblende für die dualen bernsteinfarbenen Totwinkel-Warn-LEDs (BSD).*

* **Symmetrische Ergonomie & Funktionsaufteilung (Links & Rechts):**
  * **Linker Under-Perch Pod (Kommunikation & Audio):**
    * **Taktile 45°-Daumen-Schaltwippe (PTT):** Latenzfreie Push-to-Talk-Funkübertragung für Sena, Cardo, Midland oder OMM Mesh; Dreifachklick aktiviert Siri / Google Assistant.
    * **Linke Totwinkel-Warnung (Duale BSD Amber LEDs + TIR-Prisma):** Das abgeknickte Transparent-Prisma sammelt das vertikal nach oben ($+Z$) abgestrahlte Licht der beiden 1206-LEDs über zwei Lichtleitersäulen und lenkt es über eine $48^\circ$-TIR-Spiegelfacette blendfrei im $38^\circ$-Winkel direkt in das linke Spiegelglas bzw. Sichtfeld des Fahrers.
  * **Rechter Under-Perch Pod (Action-Cam & Media-Bookmarks):**
    * **Taktile 45°-Daumen-Schaltwippe für Action-Cam:** Kurzdruck setzt sofort einen Highlight-Marker / Bookmark im laufenden Video (BLE-Kopplung mit Insta360 X3/X4, GoPro Hero 11/12/13 oder DJI Osmo Action 4/5); langer Druck startet oder stoppt die Aufnahme (bzw. 3s Halten für Notfall-SOS).
    * **Rechte Totwinkel-Warnung (Duale BSD Amber LEDs + TIR-Prisma):** Strahlt über das abgeknickte Optikprisma blendfrei in das rechte Spiegelglas, wenn sich ein Fahrzeug im toten Winkel rechts befindet (lebensrettend beim Wiedereinscheren nach Überholvorgängen).
  * **Bilateraler Sicherheitsgewinn:** Der Fahrer erhält eine intuitive, seitengetrennte Totwinkelwarnung direkt im Blickfeld des Spiegels, den er instinktiv ansteuert.

* **Mechanische, Optische & Elektronische Vorteile:**
  * **0 mm Lenkerrohr-Bedarf:** Verbraucht keinen Millimeter auf dem geraden Lenkerrohr. Die oberen Armaturenklemmen bleiben zu **100 % frei für Zusatzschalter (z. B. Klappenauspuff)**.
  * **100 % identische Universal-Platine (`PCBA 05C`, $18{,}25 \times 14{,}0\,\text{mm}$) UND 100 % identisches Universal-Gehäuse ($23{,}25 \times 20{,}0 \times 16{,}5\,\text{mm}$):** Durch die konsequent auf der Symmetrieachse ($Y=0\,\text{mm}$) ausgerichtete Konstruktion mit mittigem Inline-M8/M10-Spiegelflansch (`X = -21,025 mm`), stirnseitigem JST-SH Stecker (`J1` auf `F.Cu`), unterseitigem Omron B3SL-1002P Taster (`SW1` auf `B.Cu`), versenktem zentralem M2-Schraubdom (`H1` bei $X=+4{,}875\,\text{mm}$) und symmetrischen 1206-LEDs (`LED1`, `LED2` bei $X=+5{,}875\,\text{mm}, Y=\pm 4{,}2\,\text{mm}$) sind **sowohl die Platine als auch sämtliche 4 Gehäuseteile (`base`, `cover`, `button`, `lens`) für Links und Rechts zu 100 % identisch**.
  * **45°-Daumen-Schaltwippe mit 90°-Kraftumlenkung (`button_dome`):** Da der IP67-Mikrotaster (`SW1`) auf der Platinenunterseite (`B.Cu`) senkrecht nach unten ($-Z$) zeigt, übersetzt eine um eine rückwärtige Achse ($X=-6{,}2\,\text{mm}$) gelagerte Schwenkwippe mit $45^\circ$-Daumenpaddel und taktilen Griffrippen jeden horizontalen oder schrägen Daumendruck mit Handschuhen reibungsfrei in einen senkrechten Hub ($+Z$) exakt unter `SW1`.
  * **Abgeknicktes Transparent-Optikprisma (`diffuser_lens`):** Zwei vertikale Kollimator-Säulen greifen das Licht von `LED1` und `LED2` links und rechts am versenkten M2-Schraubenkopf (`H1`) vorbei ab und vereinen sich oberhalb der Schraube zu einem durchgehenden, abgeknickten PMMA/PC-Prisma mit Mikro-Fresnel-Austrittsfläche und rückseitiger StVZO-Abschirmblende. Der Deckel (`pod_cover`) sitzt vor dem Flansch-Rücken und lässt sich nach oben abnehmen, ohne den Spiegel abschrauben zu müssen.
  * **Universelle Befestigung:** Klemmung direkt unter dem Spiegelgewinde (M8 / M10 / M12 oder Harley-Torx-Schraube).
  * **Pkw-Integration (Reference Kit 5 - Chase Van):** Im Begleitfahrzeug entfällt die Lenkermontage. Ein optionaler Taster ruht in der Mittelkonsole/Schalthebel, während die Sprachsteuerung primär drahtlos über CarPlay oder Headset erfolgt.

#### 8.1.1 Software-Defined Multi-Action Tasterarchitektur & Aktionskatalog

Die Funktionen der beiden physischen Daumentaster sind **zu 100 % softwaredefiniert** und keineswegs starr an eine Funktion gekoppelt. Die werkseitige Aufteilung (Links = PTT/Intercom, Rechts = Action-Cam) stellt lediglich das optimierte **Werks-Default-Profil** dar.

Über das lokale **OMB PWA-Dashboard** kann jeder Taster (Links und Rechts völlig unabhängig) frei programmiert und mit multiplen Gesten belegt werden.

* **Hardware-Ebene (Zero-Hardcoding):**
  * Auf `PCBA 05C` arbeitet ein hochzuverlässiger, IP67-versiegelter taktiler Mikrotaster (`SW1`) mit spürbarem Druckpunkt ($300\,\text{g}$ Betätigungskraft, optimal taktiles Feedback auch mit dicken Leder-Winterhandschuhen).
  * Der Taster schaltet als aktives Low-Signal gegen Masse, geschützt durch ein 100 nF RC-Entprellglied und eine bidirektionale TVS-Diode gegen elektrostatische Entladungen (ESD).
  * Das Signal wird über den 4-poligen JST-GH Kabelbaum direkt an interruptfähige GPIOs des Front-Node MCU (`PCBA 05`) geleitet.

* **Firmware Gesten-Erkennungs-Engine (Front-Node & `ESP32-S31`):**
  Die Firmware tastet die Signale flankengesteuert mit einer zustandsbasierten Gesten-Engine ab:
  1. `SHORT_CLICK` (Kurzdruck $< 300\,\text{ms}$, Pause $> 250\,\text{ms}$): Schneller Impuls für Marker, Toggles oder Fotoauslösung.
  2. `DOUBLE_CLICK` (Zweifachklick innerhalb von $400\,\text{ms}$): Für sekundäre Funktionen oder Weiterschalten.
  3. `TRIPLE_CLICK` (Dreifachklick innerhalb von $500\,\text{ms}$): Gezielter Aufruf von Systemdiensten (z. B. Sprachassistent).
  4. `LONG_PRESS` (Langer Druck $> 800\,\text{ms}$ bis zum Loslassen): Bestätigungskritische Aktionen wie Aufnahmestart oder Moduswechsel.
  5. `HOLD_GATE` (Kontinuierlich aktiv solange gedrückt): Klassischer Gate-Zustand für Halbduplex-Sprechfunk (PTT aktiv bei Tastendruck, sofort stumm beim Loslassen).

* **Der OMB-Aktionskatalog (Frei zuweisbar via PWA):**

| Kategorie | Aktions-ID | Beschreibung | Typische Belegung |
| :--- | :--- | :--- | :--- |
| **Intercom & Voice** | `INTERCOM_PTT_GATE` | Push-to-Talk aktiv solange gedrückt (Sena / Cardo / OMM / PMR446) | Links: `HOLD_GATE` |
| | `INTERCOM_TOGGLE` | Einmal drücken = Funkkanal offen, nochmal drücken = geschlossen | Alternativ |
| | `VOICE_ASSISTANT` | Triggert Siri / Google Assistant via Bluetooth HFP am `FSC-BT802` (`U9`) | Links: `TRIPLE_CLICK` |
| | `MIC_MUTE_TOGGLE` | Helmmikrofon sofort stummschalten (Mute-Funktion) | Frei wählbar |
| | `MESH_CHANNEL_NEXT` | Schaltet die Mesh-Gruppenkanäle durch (Open Mesh 1 bis 9) | Links: `DOUBLE_CLICK` |
| **Action-Cam & Media** | `CAM_HIGHLIGHT_TAG` | Sendet BLE-Bookmark an Insta360, GoPro oder DJI (setzt Highlight-Tag im Video) | Rechts: `SHORT_CLICK` |
| | `CAM_RECORD_TOGGLE` | Startet oder stoppt die Videoaufnahme der Action-Cam via BLE | Rechts: `LONG_PRESS` |
| | `CAM_PHOTO_SNAP` | Schießt sofort ein Standbild / Foto in maximaler Sensorauflösung | Alternativ |
| | `MEDIA_PLAY_PAUSE` | Musikwiedergabe pausieren / fortsetzen | Frei wählbar |
| | `MEDIA_TRACK_NEXT` | Nächster Musiktitel im CarPlay / Android Auto Stream | Frei wählbar |
| **Navigation & Community**| `HAZARD_PIN_DROP` | **1-Klick Gefahrenstellen-Meldung:** Setzt sofort GPS-Marker und meldet via Companion-App Gefahren (Schlagloch, Ölspur, Blitzer, Panne) an Waze, Apple Maps oder OpenTrafficMap | Frei wählbar |
| | `NAV_ZOOM_IN` / `OUT` | Stufenweises Zoomen der Cockpit-Kartenansicht | Frei wählbar |
| | `NAV_MUTE_PROMPTS` | Stummschaltung von Navigationsansagen für 10 Minuten | Frei wählbar |
| **Sicherheit & Radar** | `RADAR_MUTE_30S` | Schaltet akustische Radar-Warntöne für 30s im dichten Stop-and-Go-Verkehr stumm | Frei wählbar |
| | `EMERGENCY_SOS_BROADCAST`| Sendet 868 MHz LoRa Notfall-Beacon mit GPS-Koordinaten an alle Gruppenmitglieder | Rechts: 3s `LONG_PRESS` |
| **Smart Vehicle / Home** | `GARAGE_DOOR_TRIGGER` | Sendet Webhook/BLE-Signal an Home Assistant oder Shelly zur Garagentoröffnung | Frei wählbar |
| | `AUX_LIGHTS_TOGGLE` | Schaltet Zusatzscheinwerfer über den geschalteten Front-Node Ausgang | Frei wählbar |
| | `HEATED_GRIPS_CYCLE` | Schaltet Heizgriff-Stufen durch (0% $\rightarrow$ 33% $\rightarrow$ 66% $\rightarrow$ 100%) | Frei wählbar |

* **Auslieferungs-Profil (Factory Default Profile):**
  * **Linker Taster:** `HOLD_GATE` $\rightarrow$ `INTERCOM_PTT_GATE`; `TRIPLE_CLICK` $\rightarrow$ `VOICE_ASSISTANT`; `DOUBLE_CLICK` $\rightarrow$ `MESH_CHANNEL_NEXT`.
  * **Rechter Taster:** `SHORT_CLICK` $\rightarrow$ `CAM_HIGHLIGHT_TAG`; `LONG_PRESS` $\rightarrow$ `CAM_RECORD_TOGGLE`; 3s Halten $\rightarrow$ `EMERGENCY_SOS_BROADCAST`.

### 8.2 Spiegel-Totwinkel-LED Gehäuse (`bsd_mirror_indicator_pod.scad`) [Optional / Historischer Sonderfall]

> [!NOTE]
> **In der v10.0 Standard-Architektur obsolet:** Das separate Schellen-Gehäuse `bsd_mirror_indicator_pod.scad` wird in der v10-Standardkonfiguration **vollständig durch den symmetrischen Under-Perch Spiegel-Pod ([Kapitel 8.1](08_enclosures_mechanics_cad.md#81-symmetrische-dual-under-perch-spiegel-pods-under_perch_mirror_podscad) / PCBA 05C) ersetzt**. Der Under-Perch Pod vereint die 38°-Totwinkel-Warn-LED (`LED1`) und den ergonomischen Handschuh-Taster (`SW1`) formschlüssig unter der Spiegelschraube (M8/M10) und wird direkt an den Front-Node (`J_POD_L` / `J_POD_R`) angebunden.
> Das Schellen-Gehäuse `bsd_mirror_indicator_pod.scad` verbleibt lediglich als optionale Sonderfall-Alternative für Motorräder, die bauartbedingt keine Perch-Montage erlauben (z. B. reine Lenkerenden- oder Rundarm-Spiegel).

Das **Spiegel-Totwinkel-LED Gehäuse** ([`bsd_mirror_indicator_pod.scad`](../../hardware/cad/scad/05_accessories/bsd_mirror_indicator_pod.scad)) integriert die Radarwarnung alternativ aerodynamisch und blendfrei über eine Klemmschelle am Spiegelarm:

![Blind Spot Detection Mirror Indicator Pod 3D CAD](../images/cad/bsd_mirror_indicator_pod_cad.png)

*Abbildung 8.37: 3D-CAD-Ansicht des aerodynamischen Spiegel-Totwinkel-Pods (`bsd_mirror_indicator_pod_cad.png`). Sichtbar sind die strömungsgünstige Tropfenform auf dem Ø 10 mm Spiegelarm, die 2-Punkt M3-Edelstahl-Klemmschelle, die 38° nach innen zum Fahrerhelm gerichtete Blendschutzhaube sowie die bernsteinfarbene Diffusorlinse.*

* **Optische & Gesetzliche Sicherheit (StVZO / ECE R50):**
  * **Gezielte Fahrer-Projektion:** Der um 38° nach innen geneigte Lichttunnel projiziert das gelb/rote Radar-Stroboskoplicht exakt in das periphere Sichtfeld des Fahrerhelms.
  * **100 % Blendfreiheit:** Ein 3,8 mm tiefer Visier-Überhang und die blickdichte Vorderwand schirmen das Licht vollständig nach vorne und zur Seite ab. Kein Blenden des Gegenverkehrs, kein Irritieren anderer Verkehrsteilnehmer - voll TÜV-konform.
  * **Universalklemmung:** Zweiteilige Halbschale für Ø 10 mm (Harley, BMW, KTM) und Ø 12 mm Spiegelarme mit verdeckter Kabelführung.

### 8.3 Radar 2.0 mmWave Flügel-Gehäuse & Garmin-Bajonett (`radar_mr20_housing.scad`)

Das **Radar 2.0 Flügel-Gehäuse** ([`radar_mr20_housing.scad`](../../hardware/cad/scad/05_accessories/radar_mr20_housing.scad)) integriert das 77-GHz-mmWave-Sensormodul Wheeltec MR20, die geroutete Trägerplatine PCBA 08 (mit 36-LED Warnflügeln und ESP32-C5 Dual-Band Sub-MCU), den Garmin Quarter-Turn Bajonettverschluss sowie die autarke 5.9 GHz ITS-G5 (V2X) Keramik-Patchantenne:

![Radar 2.0 Flügel-Gehäuse 3D CAD](../images/cad/radar_mr20_housing_cad.png)

*Abbildung 8.38: 3D-CAD-Frontansicht des Radar 2.0 Flügel-Gehäuses (`radar_mr20_housing_cad.png`). Sichtbar sind das symmetrische $121 \times 71 \times 34\,\text{mm}$ PA12-MJF Monocoque-Gehäuse, der plane PC-Radom-Fensterrahmen ($116 \times 66 \times 1{,}6\,\text{mm}$) mit 4x M2.5 Torx-Eckverschraubung, der zentrierte $61 \times 51\,\text{mm}$ Radarausschnitt für das MR20 77-GHz-Horn-Array, die beidseitigen LED-Warnflügel-Kammern sowie die linke Antennenkammer für die 5.9 GHz V2X-Keramik-Patchantenne.*

![Radar 2.0 Garmin-Bajonett & Diebstahlsicherung](../images/cad/radar_mr20_housing_bayonet_cad.png)

*Abbildung 8.38b: 3D-CAD-Rückansicht des Radar 2.0 Gehäuses (`radar_mr20_housing_bayonet_cad.png`). Dargestellt sind der monolithische Garmin Quarter-Turn Bajonett-Zapfen (kompatibel mit `radar_varia_gopro_lock_dock.scad` und allen Standard-Varia-Haltern), die federnde Rastklinken-Diebstahlsicherung, das symmetrische DIN 934 M4-Mutterntaschen-Lochbild ($40\,\text{mm}$ Stichmaß, 100 % lötkolbenfrei) sowie die zentrierte M8-IP67-Kabeldurchführung für den 2-poligen JST-JWPF 12V-Bordnetzanschluss am Gehäuseboden.*

* **Konstruktionsmerkmale & HF-Architektur:**
  * **Symmetrisches Flügel-Rechteck ($121{,}0 \times 71{,}0 \times 34{,}0\,\text{mm}$):** Optimale aerodynamische Schaufelform, die sich harmonisch an Kennzeichenträger und Heckfender anschmiegt.
  * **Integrierte 5.9 GHz V2X Keramik-Patchantennen-Kammerturm:** Auf der linken Gehäuseflanke ist eine Rastkammer für $20 \times 20\,\text{mm}$ oder $25 \times 25\,\text{mm}$ Keramik-Patchantennen monolithisch eingeformt. Dies garantiert maximale Antennenreichweite ohne Gehäusedämpfung und ohne interne PCB-Antennen-Verluste.
  * **Großzügiger Adapter- & Verkabelungsraum ($112 \times 62 \times 17\,\text{mm}$):** Nimmt den originalen MR20-Zwischenadapter und Kabelbaum-Schlaufen knickfrei im Gehäuseinneren auf.
  * **Optisches PC-Radom & IP67-Dichtung:** Glattes, unstrukturiertes Polycarbonat ($116 \times 66 \times 1{,}6\,\text{mm}$) mit umlaufender EPDM-Schnurnut garantiert 0 dB RF-Dämpfung bei 77 GHz und Schlagfestigkeit nach IK08.
  * **Integrierter Spritzwasser-Schutzspoiler (Roost-Deflector am Gehäuseboden):** Unmittelbar vor der M8-Kabelverschraubung schützt eine monolithische PA12-Schutzschürze mit scharfer Abtropfkante das Gewinde und die Dichtung gegen direkt von der Reifenkarkasse aufgewirbeltes Schmutzwasser, Rollsplitt und Hochdruck-Gischt.

![Radar 2.0 Schwerlast-Neigegelenk CAD](../images/cad/radar_swivel_tilt_cradle_cad.png)

*Abbildung 8.38c: 3D-CAD-Ansicht des Schwerlast-Neigegelenks (`radar_swivel_tilt_cradle_cad.png`). Sichtbar sind die massive $58 \times 40 \times 8{,}5\,\text{mm}$ PA12-Adapterplatte mit 2x M4-Schraubensenkungen ($40\,\text{mm}$ Stichmaß), die zentrierte $\varnothing 34\,\text{mm}$ Garmin-Freimachung, die bionische 36-Zahn Hirth-Zunge auf Schwerpunkt-Höhe ($Z = 0$) sowie die integrierte Kabelbinder-Zugentlastung.*

![Radar 2.0 Schwingungsdämpfer-Pad CAD](../images/cad/radar_vibration_damping_pad_cad.png)

*Abbildung 8.38d: 3D-CAD-Ansicht des elastischen Schwingungsdämpfer-Pads (`radar_vibration_damping_pad_cad.png`, $58 \times 40 \times 2{,}0\,\text{mm}$, Shore 60A/70A EPDM bzw. TPU 85A). Das Pad wird formschlüssig zwischen der PA12-Adapterplatte und der Gehäuserückwand eingelegt und entkoppelt hochfrequente Motorvibrationen ($50\dots 250\,\text{Hz}$) vom 77-GHz-Sensor.*

![Radar 2.0 Gesamtaufbau Neigegelenk & Dämpfung](../images/cad/radar_tilt_mount_assembly_cad.png)

*Abbildung 8.38e: 3D-CAD-Gesamtbaugruppe (`radar_tilt_mount_assembly_cad.png`): Vollständiges Zwei-Ebenen-System aus Kennzeichenträger (`radar_license_plate_bracket.scad`), formschlüssiger 36-Zahn Hirth-Arretierung (wind- und schlaglochsteif), schwarzem EPDM-Schwingungsdämpfer-Pad und verschraubtem Radar 2.0 Gehäuse.*

* **Die 3 Montagekonzepte im Vergleich (Mechanik, Justage & Dauerfestigkeit):**
  1. **Option A: Schwerlast-Neigegelenk (`radar_swivel_tilt_cradle.scad`) mit EPDM-Schwingungsdämpfer-Pad (`radar_vibration_damping_pad.scad`) & Actioncam-Hirth-Gelenk – ⭐ OMB-Standard (100 % lötkolbenfrei & schlaglochfest!):**
     * **Das physikalische Schwingungs-Dilemma am 77-GHz-Radar:** Einerseits erzeugt der Fahrtwind bei Autobahngeschwindigkeit ($130+\,\text{km/h}$) und harte Fahrbahnstöße erhebliche Biegemomente. Wäre der Sensor in weichen Gummilagern (wie die Zentralbox) aufgehängt, würde er dynamisch nicken und der $90\,\text{m}$-Fernbereichskegel unkontrolliert in den Asphalt oder in den Himmel wandern. Andererseits übertragen Einzylinder-, Boxer- und insbesondere Harley V2-Motoren hochfrequente Vibrationen ($50\dots 250\,\text{Hz}$) auf den Heckträger. Bei einer Radarwellenlänge von nur $\lambda \approx 3{,}9\,\text{mm}$ führen Mikrovibrationen im Zehntelmillimeterbereich zu massivem Doppler-Phasenrauschen und Geisterzielen im FFT-Geschwindigkeitsspektrum.
     * **Das OMB Zwei-Ebenen-Prinzip (Winkelsteifigkeit + Vibrationsentkopplung):**
       1. **Ebene 1: Absolute Formschluss-Winkelsteifigkeit (Hirth-Gelenk):** Auf der Rückseite der Adapterplatte greift eine $6{,}0\,\text{mm}$ breite Actioncam/GoPro-Zunge mit beidseitiger 36-Zahn Hirth-Rosette ($10^\circ$-Rastung) direkt in die Gabel des Kennzeichenträgers ([`radar_license_plate_bracket.scad`](../../hardware/cad/scad/02_pod_base/radar_license_plate_bracket.scad)). Eine durchgehende DIN 912 M5-Klemmschraube mit DIN 934 M5 Mutter fixiert den Nickwinkel unlösbar und formschlüssig – $0^\circ$ Nachgeben unter Winddruck oder $25\,g$-Stößen!
       2. **Ebene 2: Elastomer-Vibrationsentkopplung (EPDM/TPU-Pad):** Zwischen der massiven PA12-Adapterplatte und der Rückwand des Radargehäuses liegt das **$58 \times 40 \times 2{,}0\,\text{mm}$ Schwingungsdämpfer-Pad** ([`radar_vibration_damping_pad.scad`](../../hardware/cad/scad/02_pod_base/radar_vibration_damping_pad.scad), Shore 60A/70A EPDM Zellkautschuk oder TPU 85A). Zwei **DIN 912 M4 $\times$ 14 mm Schrauben** mit EPDM-Dämpfungsscheiben spannen das Gehäuse elastisch gegen die Adapterplatte (1,0–1,2 Nm Drehmoment). Die EPDM-Lage schluckt die hochfrequenten Motoroberwellen, isoliert die Lötstellen des Wheeltec MR20 Sensorkopfs und stellt ein glattes, ungestörtes Doppler-FFT-Signal sicher.
     * **Formschluss-Arretierung im Schwerpunkt ($Z = 0$):** Der Massenschwerpunkt des ca. $180\,\text{g}$ Gesamtsystems liegt exakt auf der Drehachse. Schwingbrüche an Einzellug-Füßchen oder das Ausrasten von Kunststoff-Bajonetten bei extremen Fahrbahnstößen sind physikalisch ausgeschlossen.
     * **Kein Einschmelzen, kein Lötkolben, kein Kunststoff-Gewindeschneiden:** Sämtliche Gewinde nutzen formschlüssig eingedruckte DIN 934 Sechskantmutter-Taschen (M2, M4, M5). Gehäuse können beliebig oft demontiert und wieder zusammengebaut werden, ohne dass Gewinde verschleißen.
  2. **Option B: Garmin Quarter-Turn Bajonettverschluss (Schnellwechsel / Leichtbau):**
     * Ermöglicht das werkzeuglose Aufsetzen und Verriegeln durch $90^\circ$-Drehung in Standard-Garmin-Varia-Cradles oder das OMB-Diebstahlschutz-Dock ([`radar_varia_gopro_lock_dock.scad`](../../hardware/cad/scad/02_pod_base/radar_varia_gopro_lock_dock.scad)).
     * **Stabilitäts- und Vibrationsbewertung:** Das originale Garmin-Bajonett wurde für leichte Fahrrad-Radare (Garmin Varia RTL515, ca. $71\,\text{g}$) konstruiert. Das vollwertige Radar 2.0 System (PA12-Monocoque + MR20 77-GHz-Horn + PCBA 08 mit 36 LEDs + V2X-Patch) wiegt ca. **$180\,\text{g}$**. Auf dem Motorrad (Einzylinder-Vibrationen, Schotterpisten, Schlaglöcher) stößt ein reines Kunststoff-Bajonett an seine Ermüdungsgrenze. Option B ist ideal für Schnellwechsel an Fahrrädern oder CNC-Alu-Haltern; für die permanente Motorrad-Festmontage ist Option A klar überlegen.
  3. **Option C: Untere Clevis-Zunge (Optional):**
     * Nur für leichte Einzelsensoren ohne LED-Flügel vorgesehen, da der Hebelarm von $35\,\text{mm}$ unter dem Schwerpunkt bei $180\,\text{g}$ hohe Biegemomente erzeugt.

* **Dichtigkeit & Spritzwasserschutz von unten (Fender- & Reifenspritzbereich):**
  * **Das Problem:** Bei der Montage unter dem Heckfender oder Kennzeichen befindet sich die Gehäuseunterseite im direkten Abwurfbereich der Reifengischt. Das rotierende Hinterrad schleudert bei Regen Wasser und Straßenschmutz mit hoher Geschwindigkeit wie ein Hochdruckreiniger gegen das Heck.
  * **Die 4-Stufen-Schutzarchitektur:**
    1. **Monolithischer Roost-Deflector:** Die an der Unterseite angeformte Schutzschürze fängt die Vorwärtsgischt des Reifens mechanisch ab.
    2. **IP68/IP69K EPDM-O-Ring-Kammer:** Die M8-Kabelverschraubung drückt ihren O-Ring in eine formschlüssige Kammer ($\varnothing 11{,}5 \times 2{,}2\,\text{mm}$) am Gehäuseboden. Der O-Ring kann unter Dauervibration nicht seitlich ausweichen.
    3. **JST-JWPF 2-Pin Innenstecker:** Das 2-adrige FLRY-B Kabel führt zu einem vollständig silikongedichteten JST-JWPF Stecker im trockenen Gehäuseinnenraum (doppelte Dichtungsbarriere).
    4. **Abtropfschlaufe (Drip-Loop) im Träger:** Das Kabel wird verdeckt im Rückseitenkanal des Kennzeichenträgers geführt und tritt in einem Bogen von unten in die Verschraubung ein. Durch die Schwerkraft tropft abfließendes Wasser an der tiefsten Stelle des Bogens auf die Fahrbahn ab, anstatt zur Dichtung zu kriechen.

### 8.4 Harley Touring: 5-Port Handschuhfach USB-C Media- & Power-Hub (`glovebox_power_injection_hub.scad`) & Cockpit-Peripherie

Der **5-Port Handschuhfach USB-C Media- & Power-Injection Hub** ([`glovebox_power_injection_hub.scad`](../../hardware/cad/scad/04_front_node/glovebox_power_injection_hub.scad), bestückt mit der `PCBA 05B` $50 \times 20\,\text{mm}$) löst die Stromversorgungs- und Infotainment-Herausforderungen im rechten Handschuhfach (Media-Compartment) der Harley-Davidson Touring Bagger (Street Glide, Road Glide, CVO, CVO ST) **zu 100 % bohrungsfrei und werterhaltend**:

#### 8.4.1 Systemarchitektur & Clean Power-Injection (`PCBA 05B`, `J1..J5`)

```text
 +-------------------------------------------------------------------------+
 | HARLEY TOURING RECHTES HANDSCHUHFACH (CVO / ST / RG / SG)               |
 |                                                                         |
 |  +-------------------------------------------------------------------+  |
 |  | 5-PORT HANDSCHUHFACH USB-C HUB (glovebox_power_injection_hub.scad)|  |
 |  | * J1 (USB-C Upstream In): Zuleitung vom Front-Node PCBA 05        |  |
 |  | * J2 (USB-C Headunit Out): Direktanbindung Headunit (Boom! GTS)   |  |
 |  | * J3 (USB-C Geschaltet 10W): Wireless CarPlay / AA Dongle im Fach |  |
 |  | * J4 (USB-C 15W Fast-Charge): Smartphone-Ladung im Fach           |  |
 |  | * J5 (USB-C Media/Service): USB-Stick / Diagnose im Fach          |  |
 |  +-----------------------------------+-------------------------------+  |
 |                                      ^                                  |
 |                                      | Werkseitige Unterseiten-Tülle    |
 =======================================|===================================
   Handschuhfach-Boden (100% Zero-Drill! Dichtung bleibt hermetisch dicht)
                                        |
       Zuleitung von Front-Node PCBA 05 (Power & USB 2.0 für Headset-Emulation)
       [Action-Cam & Navi werden DIREKT am Front-Node angeschlossen - kein Umweg!]
```

1. **Mechanischer Aufbau & Zero-Drill Montage:**
   * **Passgenaue Bodenaufnahme:** Das kompakte Dual-Edge-Gehäuse ([`glovebox_power_injection_hub.stl`](../../hardware/cad/stl/04_front_node/glovebox_power_injection_hub.stl)) liegt vibrationsgedämpft am Boden des rechten Handschuhfachs.
   * **OEM-Tüllen-Durchstich:** Die Zuleitung (`J1`) erfolgt ausschließlich von *unten* durch die ab Werk vorhandene Harley-Gummitülle. Die umlaufende Fach-Türdichtung bleibt unberührt, sodass das Handschuhfach absolut regendicht verschließt.
2. **Infotainment Clean-Power Injection & Harley Headset-Emulation via USB:**
   * **Harley Headset-Emulation via USB (`J2`):** Über das integrierte High-Speed Datenpaar (`FE1.1s` USB 2.0 Hub-IC `U1` auf `PCBA 05B`) meldet sich OpenMotorBridge an der Headunit (Skyline OS / Boom! Box GTS) als vollwertiges MFi / USB Audio Class Headset an. Apple CarPlay wird sofort freigeschaltet; Sprachbefehle und Intercom-Mikrofone werden digital ohne analoges Brummen direkt in die Headunit eingespeist.
   * **Keine Headunit-Bootloops (`J3`):** Handelsübliche Wireless CarPlay / Android Auto Dongles (Ottocast U2-Air, Carlinkit 5.0, AAWireless) überfordern die schwach dimensionierte 500 mA OEM-USB-Buchse der Headunit (Skyline OS / Boom! Box GTS), was zu plötzlichen Reboots führt. Der OMB Hub trennt die Stromversorgung hardwareseitig ab und speist den Dongle aus einer dedizierten, gefilterten 5V-Schiene, während die USB-Datenleitungen (`D+`, `D-`) verlustfrei durchgeschleift werden.
   * **Smartphone-Ladung & Medien (`J4`, `J5`):** Zwei weitere USB-C Ports versorgen das im Fach verstaute Smartphone (15W über Polyfuse `F1`) und einen USB-Medienstick.
3. **Direktes Action-Cam Kabel am Front-Node (Power-Only / BC 1.2 DCP):**
   * Statt ineffizienter und hitzeintensiver induktiver Qi-Übertragung durch die 2,8 mm dicke ABS-Verkleidungswand wird eine **direkte, wettergeschützte 10W USB-C Zuleitung (Power-Only / BC 1.2 DCP)** aus der 60W Power-Engine des Front-Knotens an die Actioncam (Insta360 X3/X4, GoPro Hero, DJI Osmo Action) geführt.
   * **Kein Kabelumweg durch das Handschuhfach:** Das Action-Cam Kabel muss weder ins Handschuhfach hinein noch aus der Bodentülle herausgeführt werden, sondern verläuft direkt am Cockpitträger / Riser zur Kamerahalterung.
   * **Schutz vor PC-Modus:** Die Datenleitungen `D+` und `D-` sind im Kamerastecker kurzgeschlossen ($R < 200\,\Omega$) und besitzen keinerlei Verbindung zum Host-Hub. Die Kamera erkennt ein reines Bordnetz-Ladegerät, startet bei Zündung-AN sofort die Schleifenaufnahme und blockiert niemals in einem "PC verbunden / Webcam / MTP"-Dialog!
   * Smartphone-Qi-Ladung erfolgt bei Bedarf am Lenker über industrieerprobte COTS-Halterungen (SP Connect / QuadLock Wireless Charging Head).
4. **Modulares Schnapp-Sensor-Puck ("Körbchen", `sensor_puck_environmental.scad`, `PCBA 05D`):**
   * Die hochsensible Umgebungssensorik auf der 4-Lagen `PCBA 05D` ($34 \times 34\,\text{mm}$: u-blox SAM-M10Q GNSS `U1`, thermisch isolierter TI TMP117 Temperatursensor `U2`, TI OPT3001 Umgebungslichtsensor `U3` und Bosch BMP390 Barometer `U4`, angebunden über den 8-poligen JST-GH Stecker `J1`) ist in einer **zweiteiligen modularen Schnapp-Kapsel** ([`sensor_puck_environmental.stl`](../../hardware/cad/stl/04_front_node/sensor_puck_environmental.stl) bzw. [`sensor_puck_bottom.stl`](../../hardware/cad/stl/05_accessories/sensor_puck_bottom.stl) & [`sensor_puck_top.stl`](../../hardware/cad/stl/05_accessories/sensor_puck_top.stl)) untergebracht, während das Knowles I2S MEMS Mikrofon (`MK1`) direkt vor dem Akustik-Vent im Boden des Front-Knotens (`PCBA 05`) sitzt.
   * Auf dem Motorrad rastet das Körbchen über zwei untere Schnapplaschen direkt auf dem L-Schiebedeckel des Front-Knotens ein.
   * Im Begleitfahrzeug (Car-Kit) oder bei Sonderbauten kann das Körbchen mit einem Griff ausgeklinkt und über ein 1,5 m langes 8-Pin JST-GH Verbindungskabel an optimal exponierter Stelle (z. B. an der Frontscheibenbasis via [`car_dashboard_wedge_dock.scad`](../../hardware/cad/scad/05_accessories/car_dashboard_wedge_dock.scad)) platziert werden.

---

## 9. CAD-Dateistruktur & OpenSCAD-Modulbaukasten (v10.0 STL-Bibliothek)

> 📋 **Ausgelagert in Anhang C:** Die vollständige OpenSCAD-Modul- und STL-Dateiliste befindet sich in **[Anhang C – CAD-Dateistruktur & STL-Katalog](appendix/C_vehicle_mounting_kits_cad.md#2-cad-dateistruktur--openscad-modulbaukasten-v100-stl-bibliothek)**.

---

## 10. Fertigungsspezifikation & 3D-Druck Parameter (HP MJF vs. FDM)

### 10.1 Industrieller 3D-Druck (HP MJF PA12)
* **Verfahren:** HP Multi Jet Fusion (MJF), schwarz eingefärbt, kugelgestrahlt und chemisch dampfgeglättet.
* **Toleranzen:** $\pm 0{,}15\,\text{mm}$ (DIN ISO 2768-m).
* **Eigenschaften:** Isotrope Zugfestigkeit $48\,\text{MPa}$, temperaturbeständig bis $+95\,^\circ\text{C}$, $100\,\%$ porenfrei.

### 10.2 Heimischer FDM-Druck (Bambu Lab / Prusa / Voron)
* **Materialien:** ASA oder PETG (niemals Standard-PLA!).
* **Wandlinien:** 4 bis 5 Perimeter ($1{,}6\dots 2{,}0\,\text{mm}$ massiv).
* **Infill:** $25\dots 40\,\%$ Gyroid.
* **Flow:** $102\dots 104\,\%$ zur Mikroporenabdichtung.
