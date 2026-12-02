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

*Abbildung 8.2: Maßstabsgetreue 3D-CAD-Explosionsdarstellung der Zentralbox entlang der vertikalen Z-Achse. Sichtbar sind: Monocoque-Wanne mit integrierten Domen und Stirnwandports, bestückte PCBA 01 v10 (ESP32-S31 mit On-Board Johanson Keramikantenne ANT3, Triple-QCC3086 Bluetooth Audio Transceiver für Fahrer, Sozius und Smartphone, USB2517I 7-Port Hub, SX1262 LoRa mit ANT1 U.FL Port, U12 Quad Power Switch), einschiebbarer Zwischenboden mit LiPo-Akkubett und Taoglas Dual-Flexantennen sowie der L-Schiebedeckel mit Gore-Membran und integrierter Heckwand.*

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
| [ LM5164 Buck ]     [ BQ24075 UPS ]     [ ESP32-S3 ]   | <-- Bauelemente (SMD)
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
   * **ESP32-S3:** $T_j = 90{,}2\,^\circ\text{C}$ (Zulässig bis $+105\,^\circ\text{C}$ $\rightarrow$ $+14{,}8\,^\circ\text{C}$ Reserve).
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
2. **Wi-Fi 6 / BLE 5.4 Antenne für ESP32-S31 (Taoglas FXP73):**
   * Ebenfalls formschlüssig auf dem Zwischenboden (`010_slide_tray.scad`) gelagert ($47{,}0 \times 7{,}5 \times 0{,}8\,\text{mm}$). Sie versorgt das ESP32-S31-WROOM-1U Modul (`U2`) verlustfrei mit 2.4-GHz-HF für das Web-Interface und OTA-Firmware-Updates.
3. **LoRa 868 MHz Sekundäroption (SMA-Bulkhead in der festen Wannenschwelle mit 0,4 mm Knockout-Membran für Carbon-Bikes & Rallye):**
   * In der festen hinteren Wannenschwelle (`000_monocoque_tub.scad`, $Z = 0\dots 15{,}0\,\text{mm}$) befindet sich an $X = 85{,}0\,\text{mm}$ ein vorbereiteter SMA-Antennenanschluss ($\varnothing\,6{,}5\,\text{mm}$ Durchbruch mit $\varnothing\,9{,}5 \times 1{,}2\,\text{mm}$ O-Ring-Senkung).
   * **Ab Werk 100 % hermetisch dicht (IP68/IP69K):** Eine integrierte $0{,}4\,\text{mm}$ dünne PA12-Knockout-Membran versiegelt das Gehäuse standardmäßig vollständig.
   * **Werkzeugloses Durchstoßen bei Bedarf:** Wird für Carbon-Heckverkleidungen oder Rallye-Einsätze eine externe Whip-Antenne benötigt, lässt sich die $0{,}4\,\text{mm}$ Membran mit einem kleinen Dorn/Schraubendreher sauber herausdrücken und eine IP67 SMA-Einbaubuchse mit O-Ring montieren. Da die Buchse in der festen Schwelle sitzt, bleibt die Antenne beim Abziehen des L-Deckels unberührt am Gehäuse.
4. **100 % geschlossener Monocoque-Wannenboden (Entfall der historischen UWB-Antennentasche):**
   * Der Boden der Monocoque-Wanne (`000_monocoque_tub.scad`) ist in v10.0 als durchgehend homogene, $2{,}5\,\text{mm}$ starke PA12-Wandung ohne Aussparungen für das entfallene UWB-System ausgeführt. Sämtliche fahrzeuginterne Daten- und Audioverbindungen laufen über den geschirmten 4-Ader Automotive-Bus.
5. **Bluetooth 5.4 / LE Audio (3× Qualcomm QCC3086):**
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
     * Dies garantiert 100 % bilaterale Symmetrie (linke und rechte Koffer-Pods ergonomisch identisch) und fängt sämtliche mechanische Steck- und Zugkräfte direkt im PA12-Gehäuse ab – die Platine bleibt völlig zug- und schwingungsfrei.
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
   * Die Platine [PCBA 03](07_pcba_hardware_pinouts.md#5-pcba-03-satelliten-pod-interface-board-openmotorbridge_pod_interface) ($42{,}0 \times 48{,}0\,\text{mm}$) ist auf 4x M2.5 Schwingungsdämpfern direkt am Gehäuseboden verschraubt ($36{,}0 \times 42{,}0\,\text{mm}$ Lochabstand).
   * **Front-Begrenzung in X ($42{,}0\,\text{mm}$):** Nutzt ausschließlich den durch den Wegfall der früheren Kassettenfront gewonnenen Bauraum nach vorne. Der gesamte hintere Gehäuseraum ($88\,\text{mm}$ Restlänge) bleibt uneingeschränkt für OEM-Cradles (Cardo Air-Mount, Sena SPIDER-Schale, OMM) und die universelle Doppel-Schiebeschlitten-Aktuatorschiene (`012_universal_actuator_slide_bracket.scad`) reserviert.
   * **Breite in Y ($48{,}0\,\text{mm}$):** Schöpft die lichte Wannenbreite ($63\,\text{mm}$) optimal aus, verdoppelt die Platinenfläche und ermöglicht massives 4-Lagen-Routing mit großzügigen Masseflächen zur Wärmeabfuhr des 30W Step-Down Wandlers.
   * **Kurze Gehäusestirnwand (Fahrzeugschnittstellen):**
     * Beide Buchsen sind horizontal exakt mittig auf der kurzen Stirnseite platziert ($Y = 35{,}0\,\text{mm}$) und vertikal übereinander angeordnet:
     * **Port A (oben, $Z = 26{,}5\,\text{mm}$):** Chassis-montierte Bus-Buchse (4-Draht Automotive Backbone `VCC_BUS`, `GND`, `USB_D+`, `USB_D-`), angebunden über ein internes 4-adriges Silikon-Flachbandkabel an den Header `J_BUS` (4-Pin JST-GH).
     * **Port B (unten, $Z = 11{,}5\,\text{mm}$):** Chassis-montierte USB-C Ladebuchse (30W USB-PD), angebunden über ein 4-adriges flexibles Silikonkabel an den Platinen-Header `J_USB_OUT` (4-Pin JST-GH). Gewährleistet 100 % bilaterale Symmetrie für linken und rechten Koffer-Pod und schützt die Leiterplatte vollständig vor Zug- und Hebelkräften.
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

*Abbildung 8.13: Modulares Doppel-Traversen-Aktuatorsystem (`012_universal_actuator_slide_bracket.scad`) im Koffer-Pod: 1. Zwei unabhängige Querstreben: Gleiten formschlüssig in den integrierten C-Nuten der Gehäusewände (X-Achse). 2. Quer-Justage (Y-Achse): Im zentralen Langloch ($Y = 16\dots 54\,\text{mm}$) wird der Aktuatorschlitten exakt über der Taste positioniert. 3. Höhenanpassung (Z-Achse): Der Aktuatorkäfig besitzt ein vertikales Langloch ($8\,\text{mm}$ Hub), um den Stößelabstand feinfühlig an jede Tastenhöhe (Cardo, Sena, Midland, Funk) anzupassen. 4. 100 % IKEA-Prinzip: Sämtliche Klemmungen nutzen handelsübliche DIN 934 M2.5 Edelstahlmuttern in formschlüssigen Taschen – kein Lötkolben, kein Einschmelzen, unendlich oft lösbar. 5. EPDM-Gummistopfen: Dichten die stirnseitigen Nutöffnungen nach außen ab und sichern die Traversen gegen Verrutschen.*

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
     - **Elektronik- & Display-Architektur:** Zwei sonnenlichttaugliche Displays (z. B. 1.28" Round oder 1.69" IPS) werden lokal vom ESP32-S3 des Front-Nodes (`PCBA 05`) per High-Speed SPI/QSPI angesteuert (links: 24/77 GHz Heckradar-Abstandsbalken & Totwinkel; rechts: Turn-by-Turn Pfeile, TPMS-Reifendrücke, Intercom-Sprechstatus und Smartphone-Ladezustand). Telemetriedaten fließen über den 4-Draht Automotive-Bus.

---

## 6. Fahrzeugspezifische Referenz-Montagekits (Zero-Drill / Bolt-On)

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
|    * Zentralbox mittig auf Batteriebrücke (ESP32-S31 AI-Host, 3x QCC3086 Audio,|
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
* **Radar-Montage:** Erfolgt mittig unter dem Kennzeichen über den vibrationsfesten Kennzeichenträger ([`radar_license_plate_bracket.scad`](../../hardware/cad/scad/02_pod_base/radar_license_plate_bracket.scad)), gespeist über Strang 3 mit Abtropfschlaufe. Vollständige Freigängigkeit zu den Showa Inverted-Remote-Reservoirs garantiert.

#### B. Koffer-Integration: 100 % Zero-Drill Durchführung (OEM Ø 19 mm) & Magnet-Abreißkupplung
* **100 % Zero-Drill Durchgang:** Weder Kofferboden noch Kofferwände werden angebohrt. Nach Entnahme der werkseitigen OEM-Vollgummitülle bietet die vordere Kofferbohrung einen freien Durchgang von **$\varnothing 19{,}0\,\text{mm}$**.
* **Werkzeuglose Stecker-Durchführung:** Der fertig vorkonfektionierte Stecker des Kabelbaums (USB-C / JST-GH) gleitet berührungsfrei durch das freie $\varnothing 19\,\text{mm}$ Loch. Kein Auspinnen, kein Drahtabschneiden, kein Löten!
* **Geteilte TPU-Dichtung & U-Tunnel-Distanzscheibe:** Die zweischalige EPDM/TPU-Dichtung ([`010_saddlebag_hole_grommet_split.scad`](../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad)) schließt das Loch wasserdicht (IP67) um Kabel und M8-Stahlhülse ab. Unter der OEM-$\varnothing 25\,\text{mm}$-Unterlegscheibe sitzt die seitlich geschlitzte 4 mm PA12-CF/Alu Distanzscheibe (C-Clip): Sie leitet 100 % der Anzugskraft metallisch auf die Hülse, während das Kabel druckfrei durch den Tunnel austritt und der OEM-Spannhebel 360° frei rotieren kann.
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
|      2x Koffer-Pods (30W PD) mit Universal-Aktorik ("One Size Fits All").   |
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
|    * KOFFER-CRUISER: Heritage Classic / Sport Glide nutzen Koffer-Pods.     |
|    * HECK-RADAR: Optionaler Under-Fender Radar-Mount mit Spritzwasserschirm |
|      (radar_center_underfender_mount.scad) für gecleante Custom/Bobber-Hecks|
+-----------------------------------------------------------------------------+
```

#### 6.2.1 Cockpit-Halterungen: Smartphone, Navi & Action-Cam Stromversorgung (60W Front Engine)

Für alle Harley-Davidson Cockpit-Konzepte stehen robuste, vibrationsentkoppelte Lösungen zur Verfügung:

1. **Smartphone- & Navihalterung (COTS SP Connect / QuadLock & Garmin Zūmo):**
   * **Montage:** Über universelle 1-Zoll / 1,25-Zoll Lenkerklemme oder AMPS-4-Loch-Flansch an den Risern oder der inneren Verkleidungsstrebe.
   * **Speisung:** Direkt angebunden an den 60W USB-PD Zweig des Front-Knotens (`PCBA 05`). Liefert bis zu **27W USB-PD Fast Charging** für das Smartphone am Lenker sowie **15W Dauerleistung (Power-Only)** für dedizierte Motorrad-Navis (Garmin Zūmo XT2 / Tread / Chigee AIO-5 / Carpuride). Da keine USB-Host Datenleitungen anliegen, bootet das Navi sofort in den Routenbetrieb ohne PC-Verbindungsdialog.
   * **Handschuhfach-Laden (Faired Bagger):** Alternativ lädt das Smartphone wetter- und vibrationsgeschützt im rechten Handschuhfach über den **4-Port Handschuhfach Hub** ([`glovebox_power_injection_hub.scad`](../../hardware/cad/scad/04_front_node/glovebox_power_injection_hub.scad)) mit thermisch begrenzten **30W USB-PD**.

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
   * **Im Auto / Support-Van:** Unclip mit einem Handgriff; wird über ein 1,5m Verlängerungskabel an den Dashboard-/Windschutzscheiben-Adapter ([`car_dashboard_wedge_dock.scad`](../../hardware/cad/scad/05_accessories/car_dashboard_wedge_dock.scad)) angedockt.

5. **Universal Doppel-Schiebeschlitten Mechatronik-Aktorik ("One Size Fits All" / `012_universal_actuator_slide_bracket.scad`):**
   * Universeller Montageeinsatz im Boden der Koffer-Pods (Pod 1 & Pod 2).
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
|    * ESP32-S31 AI-Host, 3x QCC3086 Audio, SX1262 LoRa 868 MHz & USB-PD Engine|
|    * 12V Speisung direkt von Batterie & OBD-2 Diagnosestecker unter Sitzbank|
+-----------------------------------------------------------------------------+
| 4. VORDERER HECKRAHMEN / SEITENBEREICH (Koffer-Pods 1 & 2):                 |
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
  * **Montage:** An den Innenseiten der massiven $\varnothing 18\,\text{mm}$ Edelstahl-Kofferträger im geschützten Rahmendreieck über das hochbelastbare **GSA Cage Dock** ([`adventure_gsa_cage_dock.scad`](../../hardware/cad/scad/02_pod_base/adventure_gsa_cage_dock.scad)).
  * **Design-Philosophie (Expedition Armor + Stealth Niche):**
    Kombiniert die unzerstörbare Optik professioneller Rallye- & Expeditions-Ausrüstung mit einer vollständigen Nischen-Integration: Der Pod wandert tief in den ca. $45\,\text{mm}$ breiten, sonst ungenutzten Totraum zwischen Alukoffer-Wand und Heckrahmen/Radkasten.
  * **4x Spanngurt-Freisparungen für Pod-Außenlaschen:**
    Das Pod-Grundgehäuse (`pod_base_housing.scad`) besitzt 4x außenliegende Spanngurt-Ösen ($X = 25{,}0\,\text{mm}$ und $X = 125{,}0\,\text{mm}$, Kragweite $3{,}0\,\text{mm}$). Im $176{,}0\,\text{mm}$ langen GSA Cage Dock (`CADDY_TOTAL_L`) sind 4x korrespondierende Freisparungstaschen ($14{,}0 \times 4{,}0 \times 8{,}5\,\text{mm}$) bei $X = 37{,}0\,\text{mm}$ und $X = 137{,}0\,\text{mm}$ in die Seitenwangen eingeformt. Das Gehäuse gleitet saugend und ohne Klemmen formschlüssig bis auf den Dockboden.
  * **Erweiterter Querkabelkanal & 4-Draht Automotive-Bus-Zugentlastung:**
    Der stirnseitige Kabelkanal ist exakt auf die vertikal bei **$Y = 35{,}0\,\text{mm}$** zentrierte v10.0 Port-Geometrie (**Port A** Bus-Schnittstelle oben bei $Z = 26{,}5\,\text{mm}$, **Port B** 30W USB-C Ladedose unten bei $Z = 11{,}5\,\text{mm}$) abgestimmt. Eine integrierte Mini-Kabelbinderbrücke ($2{,}5 \times 1{,}2\,\text{mm}$) im geschützten Rohrsattelschatten fängt das geschirmte **4-adrige Automotive-Backbone-Kabel** (`+12V_BUS`, `GND`, `USB_D+`, `USB_D-`) vibrationsfest ab und führt es scheuerfrei im Rohrschatten zur Zentralbox.

![OpenMotorBridge GSA Cage Dock Detailansicht](../images/cad/gsa_cage_dock_cad.png)

*Abbildung 8.29-A: CAD-Detailansicht des Heavy-Duty GSA Cage Docks (`adventure_gsa_cage_dock.scad`). Zu sehen sind der tief eingelassene Sena SPIDER X Slim Pod 1 im schützenden PA12-CF-Panzerkäfig, die 4x Spanngurt-Freisparungstaschen in den Seitenwangen, die breite 95 mm Doppel-Rohrsattelbasis für Ø 18 mm Edelstahlrohre mit 4x M5 V4A-Verschraubung und DIN 985 Stoppmuttertaschen, die 45°-Schotter-Abweiserkeile gegen Steinschlag vom Hinterrad sowie die verdeckte 4-Draht Bus-Kabelrinne mit Kabelbinderbrücke im Rohrschatten.*

* **Variante B: Standard-BMW GS und nackte Reiseenduros (ohne Rohr-Kofferträger)**
  * **Montage:** Über ein zweiteiliges, aerodynamisch skulpturiertes **Transition Dock** ([`adventure_transition_dock.scad`](../../hardware/cad/scad/02_pod_base/adventure_transition_dock.scad)) in Kombination mit einer verdeckten **Unter-Sitzbank-Sattelbrücke** ([`adventure_underseat_cross_rail.scad`](../../hardware/cad/scad/02_pod_base/adventure_underseat_cross_rail.scad)).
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

![OpenMotorBridge GS Transition Dock & Unter-Sitzbank-Sattelbrücke](../images/cad/adventure_transition_dock_cad.png)

*Abbildung 8.29-B: CAD-Detailansicht des GS Transition Docks mit Unter-Sitzbank-Sattelbrücke. Erkennbar sind die aerodynamische Bügelfalten-Halbschale (`adventure_transition_dock_base.stl`), der aufgesetzte Styling-Deckel (`adventure_transition_dock_lid.stl`), die Freisparungen für die Pod-Spanngurtlaschen, die M4-Sattelbrückenanbindung und die geschützte 4-Draht Bus-Kabelüberleitung zur Unter-Sitzbank-Sattelbrücke.*

---

#### 6.4.2 Standalone Heck-Radar - Der minimale "Adventure Rack Radar Mount" (`adventure_rack_radar_mount.scad`)

Da der Heck-Pod 3 und dessen große Balkonwanne vollständig entfallen sind, benötigt die Reiseenduro am Heck lediglich einen **minimalen, hochfesten und schottergeschützten Radarträger**:

![Adventure Rack Radar Mount CAD](../images/cad/adventure_rack_radar_mount_cad.png)

*Abbildung 8.29-B: 3D-CAD-Modell des Adventure Rack Radar Mounts (`adventure_rack_radar_mount.scad`). Sichtbar sind der $\varnothing 18{,}2\,\text{mm}$ Rohrsattel für Standard-Gepäckbrückenrohre, die von unten zugänglichen M5-Verschraubungen, der integrierte $45^\circ$-Offroad-Steinschlag- und Schmutzfänger-Spoiler, die $7{,}0\,\text{mm}$ Clevis-Gabel mit radialer 36-Zahn Hirth-Formschlussverzahnung ($10^\circ$-Rastung) sowie die DIN 934 M5 Sechskantmutter-Tasche.*

![Adventure Rack Radar Mount Assembly CAD](../images/cad/adventure_rack_radar_assembly_cad.png)

*Abbildung 8.29-C: Vollständige 3D-Baugruppe der Adventure-Gepäckbrücken-Radarmontage. Zu sehen sind das $\varnothing 18\,\text{mm}$ Edelstahlrohr der Gepäckbrücke, die obere Klemmschellen-Kappe (`adventure_rack_radar_clamp_cap.stl`), der Unterzugsträger mit Schotterschutz-Keil, die 2x M4 verschraubte Schwerlast-Neigungswiege (`radar_swivel_tilt_cradle.scad`) sowie das hermetisch abgedichtete Radar 2.0 Gehäuse (`radar_mr20_housing.scad`).*

1. **Direkte Gepäckbrücken-Unterzugsmontage ($\varnothing 18{,}0\,\text{mm}$ Rohre):**
   * Der schlanke Halter ([`adventure_rack_radar_mount.scad`](../../hardware/cad/scad/02_pod_base/adventure_rack_radar_mount.scad)) klemmt direkt an die hinteren Querrohre ($\varnothing 18\,\text{mm}$) der originalen BMW GS/GSA-Gepäckbrücke sowie Zubehörträgern von Touratech, Wunderlich, Hepco&Becker oder Givi.
   * Zweiteilige Klemmschellen-Architektur: Untere Trägerbasis + obere Klemmschellen-Kappe ([`adventure_rack_radar_clamp_cap.stl`](../../hardware/cad/stl/02_pod_base/adventure_rack_radar_clamp_cap.stl)).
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
   * Die $7{,}0\,\text{mm}$ Clevis-Gabel nimmt die zentrale Actioncam-Zunge der universellen Neigungswiege ([`radar_swivel_tilt_cradle.scad`](../../hardware/cad/scad/02_pod_base/radar_swivel_tilt_cradle.scad)) spielfrei auf.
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

Das universelle Kofferdeckel-Dock ([`saddlebag_lid_dock.scad`](../../hardware/cad/scad/02_pod_base/saddlebag_lid_dock.scad)) wurde speziell für die geschützte, vibrationsfeste und 100 % zerstörungsfreie Innenmontage der Satelliten-Pods 1 (Sena Mesh) und 2 (Cardo DMC) in Motorrad-Seitenkoffern entwickelt (Referenz: Harley-Davidson One-Touch Hartschalenkoffer 2014-2024+):

![Universal Saddlebag Lid Dock CAD](../images/cad/saddlebag_lid_dock_cad.png)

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
> * **HF-Physik:** Aluminiumbleche schirmen 2,4-GHz-Funkwellen (Sena Mesh, Cardo DMC, OMM 2.4 GHz, Bluetooth) und 6,5-GHz-UWB mit $> 60\dots 80\,\text{dB}$ Dämpfung fast vollständig ab. Ein Pod im geschlossenen Alukoffer leidet unter einem **vollständigen Funk-Blackout**!
> * **Gepäck-Abtrennung bei Reiseenduros:** Alukoffer (BMW GS Adventure, Touratech Zega, Givi Trekker Outback) werden im Camp, Hotel oder vor anspruchsvollen Offroad-Etappen regelmäßig komplett vom Fahrzeug abgenommen. Wären Pod 1 und 2 am oder im Koffer montiert, verliert das Motorrad beim Abstellen des Gepäcks seine gesamte Kommunikations- und Intercom-Infrastruktur!
> * **Die verbindliche Lösung für Reiseenduros:** Bei Aluminium-Koffersystemen werden Pod 1 und 2 **stets fahrzeugfest am Motorrad montiert**:
>   1. **Variante A (Edelstahl-Rohrkofferträger):** Heavy-Duty GSA Cage Dock ([`adventure_gsa_cage_dock.scad`](../../hardware/cad/scad/02_pod_base/adventure_gsa_cage_dock.scad)) im geschützten $45\,\text{mm}$ Totraum zwischen Kofferinnenwand und Heckrahmen. Der Pod strahlt ungehindert nach oben und vorn ab und verbleibt bei Kofferabnahme sicher am Bike!
>   2. **Variante B (Nackte Heckrahmen):** Aerodynamisches Transition Dock ([`adventure_transition_dock.scad`](../../hardware/cad/scad/02_pod_base/adventure_transition_dock.scad)) in der Sitzbank-Bügelfalte entlang des Heckrahmenrohrs.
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

![OpenMotorBridge Koffer-Verkabelung & MagSafe-Abreiß-Schnittstelle](../images/cad/saddlebag_magsafe_wiring_cad.png)

*Abbildung 8.30b: CAD-Systemarchitektur der Koffer-Verkabelung mit selbstzentrierender MagSafe-Abreißkupplung (IP67). Dargestellt sind die zündungsgesteuerte 5V-Versorgung über die Zentralbox (KL15/USV-Pufferung), das rahmenfeste MagSafe-Dock (`009_magsafe_frame_dock.scad`) mit PCBA 06 TVS-Schutz, die zerstörungsfreie magnetische Abreißtrennung (~10-15 N) bei Kofferabnahme durch Werkstattmechaniker, die 100 % bohrfreie Durchführung an der Koffer-Vorderwand (oberhalb des Schwingenlagers) über die OEM Ø 19,0 mm Bohrung mit geteilter TPU-Dichtung (`010_saddlebag_hole_grommet_split.scad`) und U-geschlitzter Tunnel-Distanzscheibe (Kofferboden und Kofferwände bleiben 100 % intakt und ungebohrt), die lastfreie Flachkabelführung parallel zum Deckel-Fangband sowie die Stufe-2-Zugentlastung am Kofferdeckel-Dock mit 0 Newton Zugkraft am USB-C Port B.*

1. **Intelligente Stromversorgung & USV-Pufferung über die Zentralbox (Klemme 15 / BQ24075 USV):**
   * Die Koffer-Pods werden **nicht direkt unreguliert** aus dem Bordnetz gespeist, sondern zentral und konditioniert von der **Zentralbox** unter der Sitzbank versorgt.
   * **Zündungsgesteuerter Wake-Up & USV-Pufferung:** Die Zentralbox erfasst das Zündungsplus (Klemme 15, z. B. am Harley P&A-Zubehörstecker). Bei Zündung EIN regelt der LM5164-Q1 Step-Down auf saubere $5{,}0\,\text{V}$ herunter und der integrierte **LiPo-USV-Pufferakku (BQ24075)** fängt selbst härteste Startspannungseinbrüche (Cold Crank bis $6{,}5\,\text{V}$) unterbrechungsfrei in $< 10\,\mu\text{s}$ ab - die Zentralbox, Koffer-Pods und Funkmodule rebooten niemals beim Anlassen des Motors.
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
5. **100 % Zero-Drill Durchführung & 2-Stufen-Zugentlastung ([`010_saddlebag_hole_grommet_split.scad`](../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad)):**
   * **Montageort (100 % Bohrungsfrei):** Der Kabelausgang nutzt die originale vordere Befestigungsbohrung an der Koffer-Vorderwand (oberhalb des Schwingenlagers, zum Fahrzeugrahmen gewandt). Weder Kofferboden noch Kofferwände werden gebohrt (Werterhalt & Rissvermeidung!).
   * **Vorteile gegenüber Kofferboden:**
     - **100 % Spritzwasser- & Dreckschutz:** Am Kofferboden sammelt sich Regenwasser und Straßengischt vom Hinterrad. Die vordere OEM-Verschraubung liegt im absoluten Wind- und Gischt-Schatten des Rahmens.
     - **Kein Scheuern oder Quetschen bei Bodenkontakt:** Auf den unteren Gummi-Auflagern lastet das gesamte dynamische Koffergewicht. Die obere Befestigung trägt kein Fahrbahngewicht.
   * **Stufe 1 (OEM Ø 19,0 mm Bohrung, Geteilte TPU-Dichtung & U-Tunnel-Distanzscheibe):**
     - *Stecker-Durchgang:* Nach Entnahme der werkseitigen OEM-Vollgummitülle bietet die Kofferbohrung **$\varnothing 19{,}0\,\text{mm}$ lichten Durchgang**. Das vorkonfektionierte Kabel samt Stecker (USB-C / JST-GH) gleitet berührungsfrei durch die freie Bohrung (kein Auspinnen, kein Drahtabschneiden, kein Löten).
     - *Geteilte TPU-Dichtung:* Die zweischalige EPDM/TPU-Dichtung ([`010_saddlebag_hole_grommet_split.scad`](../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad)) dichtet die $\varnothing 19\,\text{mm}$ Wandbohrung mit umlaufenden Doppellippen zuverlässig ab (IP67). Durch den Achsversatz des Kabelkanals ($Y = 6{,}0\,\text{mm}$) bleibt ein massiver Dichtsteg zur M8-Stahlhülsen-Verschraubung ($Y = -2{,}0\,\text{mm}$) erhalten.
     - *U-Tunnel-Distanzscheibe:* Unter der $\varnothing 25\,\text{mm}$ OEM-Stahlunterlegscheibe wird eine C-förmig geschlitzte 4 mm PA12-CF/Alu Distanzscheibe seitlich über das Kabel geschoben. Sie leitet den axialen Spanndruck des OEM-Bolzens zu 100 % metallisch auf die Hülse ab, während das Kabel quetschfrei im 4 mm Tunnel verläuft und der OEM-Spannhebel 360° frei rotieren kann.
     - *Integrierter Klemmturm:* Sichert das Kabel formschlüssig gegen Axialzug ($10\dots 15\,\text{N}$ Magnet-Abreißkraft).
   * **Stufe 2 (Kofferdeckel & 4-Draht Bus-Schnauze):** Im Schnauz des Kofferdeckel-Docks ([`saddlebag_lid_dock.scad`](../../hardware/cad/scad/02_pod_base/saddlebag_lid_dock.scad)) sind dedizierte $\varnothing 4{,}4\,\text{mm}$ Klemmkanäle und Kabelbinder-Rillen integriert, die das 4-adrige Automotive-Buskabel vibrationsfest und zugentlastet vor Port A ($Y = 35{,}0\,\text{mm}, Z = 26{,}5\,\text{mm}$) fixieren.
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
Für Motorräder (z. B. Harley-Davidson Touring, CVO ST oder Bagger), bei denen eine **dauerhaft feste, formschöne und starre Rahmenmontage** am $\varnothing 25{,}4\dots 28{,}6\,\text{mm}$ ($1"\dots 1{,}125"$) Rahmenrohr unter der Sitzbank gewünscht ist, steht das neu konstruierte **COTS 2-Pin Magnet-Rahmendock** ([`cots_magnetic_frame_dock.scad`](../../hardware/cad/scad/02_pod_base/parts/cots_magnetic_frame_dock.scad)) zur Verfügung:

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
Die historische Konstruktion [`009_magsafe_frame_dock.scad`](../../hardware/cad/scad/02_pod_base/parts/009_magsafe_frame_dock.scad) verbleibt ausschließlich als Legacy-Referenz für Bestandsaufbauten, die noch die proprietäre Platine `PCBA 06` mit M8-Schraubstecker und zentraler M2.5 Schraube verwenden. Bei Neuaufbauten ist für Festmontagen zwingend [`cots_magnetic_frame_dock.scad`](../../hardware/cad/scad/02_pod_base/parts/cots_magnetic_frame_dock.scad) einzusetzen!

---

### 6.6 Entkoppeltes Kennzeichen-Radar-Bracket & Dual-Radar-Optionen

Auf Cruisern und Baggern wird das Heckradar diskret und mittig unter dem Kennzeichen an der Kennzeichen-Radarhalterung ([`radar_license_plate_bracket.scad`](../../hardware/cad/scad/02_pod_base/radar_license_plate_bracket.scad)) montiert:

![Radar License Plate Bracket CAD](../images/cad/radar_license_plate_bracket_cad.png)

*Abbildung 8.32: 3D-CAD-Modell des entkoppelten Kennzeichen-Radarhalters mit M6-Klemmung, M5-Schwenkscharnier, bionischer 36-Zahn Hirth-Verzahnung und verdecktem rückseitigem M8/M5-Kabelkanal.*

* **Rechtliche Vorschrift (§ 10 Abs. 6 FZV / ECE R138):**
  Das Kennzeichen muss von oben in einem vertikalen Winkel von **mindestens $+30^\circ$ vollständig und ohne Verdeckung** einsehbar sein.
* **Vermeidung des Dachüberstand-Problems:**
  Durch die Platzierung des Radars **unter** dem Kennzeichen muss die obere Pod-Konsole nicht weit nach hinten auskragen. Der $+30^\circ$-Sichtbereich auf die Zulassungs- und TÜV-Plaketten bleibt zu $100\,\%$ frei.
* **Schwingungs- und Vibrationsfestigkeit (Formschluss-Hirth-Gelenk):**
  Das Radar sitzt direkt an der massiven Grundplatte ohne langen Hebelarm. Die Gabelwangen besitzen eine integrierte formschlüssige 36-Zahn Hirth-Rosette ([`011_gopro_hirth_lock.scad`](../../hardware/cad/scad/02_pod_base/parts/011_gopro_hirth_lock.scad)).

#### Option 1: Legacy Garmin Varia mmWave-Radar (24 GHz)
* Verwendet das diebstahlhemmende Garmin Varia Dock ([`radar_varia_gopro_lock_dock.scad`](../../hardware/cad/scad/02_pod_base/radar_varia_gopro_lock_dock.scad)) mit Bajonettverschluss und verdeckter M3-Sicherheitsmadenschraube.

#### Option 2: Radar 2.0 - 77 GHz mmWave (Wheeltec MR20) & 36-LED Warnflügel (`radar_mr20_housing.scad`)
Für maximale Reichweite ($90\,\text{m}$), weite $\pm 60^\circ$ ($120^\circ$) Winkelerfassung, autarke optische Warnung und 5.9 GHz ITS-G5 (V2X) Car-to-X Vernetzung steht das dedizierte Radar 2.0 Flügel-Gehäuse zur Verfügung:
1. **Formschlüssiges PA12-MJF Flügel-Gehäuse:**
   * Außenmaße: $121{,}0 \times 71{,}0 \times 34{,}0\,\text{mm}$ (Breite x Höhe x Tiefe).
   * Rückseitige Aufnahme: Symmetrisches $40\,\text{mm}$ DIN 934 M4-Mutterntaschen-Lochbild (100 % lötkolbenfrei) für das **Schwerlast-Neigegelenk** ([`radar_swivel_tilt_cradle.scad`](../../hardware/cad/scad/02_pod_base/radar_swivel_tilt_cradle.scad)), monolithischer Garmin Quarter-Turn Bajonett-Zapfen (kompatibel mit `radar_varia_gopro_lock_dock.scad` und Standard-Varia-Haltern) sowie untere Hirth-Gelenklasche.
2. **Glattes dielektrisches Polycarbonat-Radom-Sichtfenster:**
   * Vor dem Horn-Array des MR20, den beiden 18-LED Neopixel-Warnflügeln und der 5.9 GHz V2X-Patchantenne sitzt ein transparentes, planes $116 \times 66 \times 1{,}6\,\text{mm}$ PC-Sichtfenster mit 4x M2.5 Torx-Eckverschraubung.
   * Absolut ruß-, graphit- und metallfrei zur Gewährleistung von 100 % HF-Transparenz bei 77 GHz und 5.9 GHz.
3. **Interner Splitter- & Kabelbaum-Hohlraum:**
   * Der originale Kabelstrang des MR20 und das Signal-/Strom-Adaptermodul finden **vollständig im inneren Gehäusehohlraum ($108 \times 58 \times 20\,\text{mm}$)** hinter der PCBA 08 Platz.
   * Keine unschönen externen Kabelpeitschen oder DC-Hohlstecker außerhalb des Gehäuses!
4. **Schwerlast-Neigegelenk & Actioncam-Hirth-System (`radar_swivel_tilt_cradle.scad`):**
   * **Warum eine komplett starre Montage in der Praxis unmöglich ist:** Gesetzliche Kennzeichenwinkel variieren fahrzeugspezifisch zwischen $20^\circ$ und $> 45^\circ$, und das Fahrwerkniveau verändert sich durch Fahrergewicht, Gepäckbeladung und Soziusbetrieb. Ein 77-GHz-Radarsensor benötigt zur Erzielung seiner vollen $90\,\text{m}$-Erfassungsreichweite eine präzise waagerechte Ausrichtung der Hauptabstrahlachse ($\pm 2^\circ$). Eine starre Halterung ohne Nickwinkel-Justage würde bei vielen Motorrädern direkt in den Asphalt oder nutzlos in den Himmel strahlen.
   * **Die OMB-Lösung (Verschraubte Gehäusebasis + Actioncam-Gelenk):** Das $180\,\text{g}$ schwere Radar 2.0 Gehäuse wird von der Rückseite her über zwei **M4-Stahlschrauben** ($40\,\text{mm}$ Stichmaß) unlösbar mit der Adapterplatte [`radar_swivel_tilt_cradle.scad`](../../hardware/cad/scad/02_pod_base/radar_swivel_tilt_cradle.scad) verschraubt. Zwei zylindrische Passungs-Bosse nehmen 100 % der Scherkräfte auf.
   * **Formschluss-Arretierung im Schwerpunkt:** Direkt auf Höhe des Massenschwerpunkts ($Z = 0$) ragt eine $6{,}0\,\text{mm}$ Actioncam/GoPro-Zunge mit beidseitiger 36-Zahn Hirth-Verzahnung nach hinten in die $7{,}0\,\text{mm}$ Gabel des Kennzeichenträgers. Eine einzige durchgehende M5-Klemmschraube (DIN 912 mit DIN 934 M5 Mutter) verriegelt den Nickwinkel unlösbar in $10^\circ$-Schritten.
   * **Sicherheits-Vorteil:** Durch die Adapterplatte baut das System zwar ca. $18\,\text{mm}$ tiefer nach hinten auf, doch im harten Fahrbetrieb (Bodenwellen, Bahnübergänge, Schlaglöcher mit $> 25\,g$) ist ein Abreißen, Ausrasten oder Schwingbruch absolut physikalisch ausgeschlossen!
5. **Wasser- & Gischt-Dichtigkeit von unten (Schutz gegen Reifenspritzwasser):**
   * **Monolithische Spritzwasser-Schutzhaube (Roost-Deflector):** Da die Unterseite bei Montage unter dem Fender oder Kennzeichen im direkten Wurfbereich des vom Hinterrad aufgewirbelten Wassers liegt, besitzt das Gehäuse vor der M8-Kabelverschraubung eine angeformte Schutzschürze mit scharfer Abtropfkante. Hochgeschwindigkeits-Gischt und Steinschlag prallen an der Wandung ab und erreichen die Dichtmanschette gar nicht erst.
   * **IP68/IP69K EPDM-O-Ring-Kammer:** Die M8-Bohrung besitzt eine zylindrische $\varnothing 11{,}5 \times 2{,}2\,\text{mm}$ Dichtkammer, die den EPDM-Dichtring der Kabelverschraubung allseitig umschließt und Verdrängung unter Vibration verhindert.
   * **JST-JWPF 2-Pin Steckverbinder:** Im Gehäuseinneren ist das 2-adrige FLRY-B Kabel über einen wasserdichten JST-JWPF Stecker redundanz-gesichert.
   * **Abtropfschlaufe (Drip-Loop):** Das Zuleitungskabel verläuft geschützt im rückseitigen Kanal der Trägerwirbelsäule und wird in einem nach unten hängenden Bogen von unten in die Verschraubung geführt. Oberflächenwasser tropft durch die Schwerkraft vor dem Eintritt ab.

![Radar 2.0 Gesamt-Baugruppe am Kennzeichenträger](../images/cad/radar_tilt_mount_assembly_cad.png)

*Abbildung 8.32b: 3D-CAD-Ansicht der fertigen Radar 2.0 Gesamt-Baugruppe (`radar_tilt_mount_assembly_cad.png`). Das Radar 2.0 Flügel-Gehäuse ist über die Schwerlast-Cradle und das Hirth-Neigegelenk mittig unter dem Kennzeichenträger aufgehängt. Die Hauptabstrahlachse und die optischen 36-LED-Warnflügel sind optimal auf den nachfolgenden Verkehr ausgerichtet, während das Kennzeichen nach oben $100\,\%$ frei bleibt.*

![Radar 2.0 Schwerlast-Neigegelenk Rückansicht](../images/cad/radar_tilt_mount_assembly_rear_cad.png)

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

Hierfür wurde der **Stealth Center Under-Fender Mount** ([`02_pod_base/radar_center_underfender_mount.scad`](../../hardware/cad/scad/02_pod_base/radar_center_underfender_mount.scad)) entwickelt:

![Stealth Center Under-Fender Mount CAD](../images/cad/radar_center_underfender_mount_cad.png)

*Abbildung 8.33: 3D-CAD-Modell des Stealth Center Under-Fender Mounts (`radar_center_underfender_mount.scad`). Sichtbar sind die gewölbte Basisflansch-Sattelplatte ($R = 210\,\text{mm}$) für Schraub- oder 3M-VHB-Klebemontage, der tiefergesetzte Tragarm ($Z_{\text{drop}} = 46\,\text{mm}$), der nach vorne gerichtete $42\,\text{mm}$ breite Schmutzfänger-Spoiler gegen direktes Hinterrad-Spritzwasser, die Clevis-Gabel mit radialer 36-Zahn Hirth-Formschluss-Rastung ($10^\circ$-Ausrichtung) und der verdeckte M8-Kabelschacht zur Kotflügel-Innenseite.*

![Stealth Center Under-Fender Mount Assembly CAD](../images/cad/radar_underfender_assembly_cad.png)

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
   * Die $7{,}0\,\text{mm}$ Clevis-Gabel nimmt die zentrale Actioncam-Zunge der universellen Neigungswiege ([`radar_swivel_tilt_cradle.scad`](../../hardware/cad/scad/02_pod_base/radar_swivel_tilt_cradle.scad)) auf.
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
1. Dem **Universal Sonnenblenden-Clip für Pod 1 & 2 (2x)** ([`car_sun_visor_pod_clip.scad`](../../hardware/cad/scad/05_accessories/car_sun_visor_pod_clip.scad) / [`car_sun_visor_pod_clip.stl`](../../hardware/cad/stl/05_accessories/car_sun_visor_pod_clip.stl)) zur reflexionsfreien Abstrahlung durch die Frontscheibe.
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

![Universal Sonnenblenden-Clip für Pods 1 & 2 Dual-Ansicht](../images/cad/car_sun_visor_pod3_clip_cad.png)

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
| * Zentralbox (ESP32-S31 AI-Host, 3x QCC3086 Audio, SX1262 LoRa Notfunk, LiPo-USV)       |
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
   - Ein ultraflaches, $80\,\text{cm}$ langes $90^\circ$-Winkelkabel ([`cable_obd2_flat_jwpf_3p`](../../data/bom_parts.json)) baut an der OBD2-Buchse nur ca. $10\,\text{mm}$ auf und führt die Leitungen (Pin 6 CAN_H, Pin 14 CAN_L, Pin 4/5 GND) direkt hinter die Schweller-/Teppichverkleidung zur Zentralbox an der Fahrersitzbasis.
   - **Vorteil:** Kein teurer Zusatz-Dongle nötig, absolut null Funkstrecke, und keine Kollisionsgefahr mit der Kupplung beim Schalten.
2. **Drahtloser BLE-Dongle (Plug & Play / Mietwagen):**
   - Für Fahrzeuge, bei denen die OBD2-Buchse frei liegt (z. B. Handschuhfach, Mittelkonsole) oder kein Kabel gelegt werden soll. Die Zentralbox fungiert als BLE-Master und koppelt sich autark mit einem *vGate iCar Pro BLE 4.0* oder *OBDLink CX*. (Tipp bei beengtem Pedalraum: Falls ein vorhandener langer BT-Dongle stört, kann ein ultraflaches 10-cm-Flachband-Verlängerungskabel genutzt werden, um den Dongle hinter die Fußraumverkleidung zu legen).
3. **Live-Broadcasting im OMM-Mesh:**
   - Die erfasste Pkw-Telemetrie wird automatisch in die 25-Byte OMM-Radar-Pings eingespeist. Alle Motorradfahrer sehen Tankstand und Position des Begleitwagens live auf ihren Displays.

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
  * Direkt hinter dem N52-Magneten platziert. Schirmt die interne Elektronik (SX1262 LoRa-Transceiver, Nordic BLE-SoC, 180 mAh LiPo-Pouch-Akku) hermetisch gegen magnetische Sättigung ab und lenkt den magnetischen Fluss zu 100 % nach außen auf die Gehäusewand.
* **Stummer Alarm-Pager mit LRA-Vibrationsmotor:**
  * Ein $\varnothing 10 \times 3{,}6\,\text{mm}$ Linear Resonant Actuator (LRA) warnt den Fahrer bei Erschütterung, unbefugtem Aufbocken oder Gehäusehebeln lautlos über haptische Vibrationsmuster in der Jackentasche.
* **MagSafe / Qi Induktiv-Ladeaufnahme:**
  * Auf der Rückseite ist ein magnetischer Ausrichtungsring ($\varnothing 28\,\text{mm}$ außen, $\varnothing 22\,\text{mm}$ innen) integriert. Der Keyfob rastet während der Fahrt auf dem MagSafe Cockpit-Dock (`009_magsafe_frame_dock.stl`) mit Standard-Qi-Ladeeinheit magnetisch ein und wird induktiv nachgeladen.

#### 7.1.1 Taster-Ergonomie & Fixierte Platinenposition (Unten-Rechts-Cluster)
Auf der Trägerplatine `PCBA 07` ([`openmotorbridge_smart_keyfob.kicad_pcb`](../../hardware/kicad_smart_keyfob/openmotorbridge_smart_keyfob.kicad_pcb)) sitzen zwei SMD-Kurzhubtaster der Bauform Alps SKRK ($3{,}9 \times 2{,}9 \times 1{,}5\,\text{mm}$):
* `SW1` (`BTN_ARM`): Platziert bei $X = 125{,}5\,\text{mm}, Y = 86{,}75\,\text{mm}$ (Gehäusekoordinate $X \approx 30{,}5\,\text{mm}, Y \approx 9{,}5\,\text{mm}$).
* `SW2` (`BTN_SOS`): Platziert bei $X = 134{,}0\,\text{mm}, Y = 86{,}75\,\text{mm}$ (Gehäusekoordinate $X \approx 39{,}0\,\text{mm}, Y \approx 9{,}5\,\text{mm}$).

Beide Schalter befinden sich zwingend in der **unteren rechten Ecke der Platine** (nur $2{,}25\,\text{mm}$ von der Platinenkante entfernt). Sie können auf dem PCB aus Platz- und Routing-Gründen (HF-Masseflächen für die 868-MHz- und BLE-Chipantennen im linken Platinenbereich, Flucht-Routing des Nordic nRF52840 und Akkupads) nicht verschoben werden. 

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
   - **Ebene 4 ($Z = 5{,}0\dots 6{,}0\,\text{mm}$):** Auf der Stützschulter liegt die Leiterplatte `PCBA 07` ($38 \times 19 \times 1{,}0\,\text{mm}$). Die Spulen-Anschlussdrähte steigen links nach oben und werden über den ultrakompakten 2-poligen JST-ACH SMD-Header `J_QI` ($1{,}2\,\text{mm}$ Raster, nur $1{,}4\,\text{mm}$ Bauhöhe) **100 % lötfrei** an den TI BQ51003 Receiver angesteckt.

#### 7.1.4 4-Pin SWD-Programmierstecker (`J_SWD`): Prototypen-Flashen & Großserien-Option
Im 3D-CAD-Modell der Platine (`pcba07_smart_keyfob_3d.png`) ist der 4-polige Pfostenstecker `J_SWD` ($X = 108{,}75\,\text{mm}, Y = 85{,}4\,\text{mm}$) platziert (Pin 1: `VCC_3V3`, Pin 2: `SWDIO`, Pin 3: `SWDCLK`, Pin 4: `GND`).

* **Empfehlung für Prototypen-Bestellungen (z. B. 5 Testplatinen bei JLCPCB / Eurocircuits):**
  * **Voll bestücken lassen:** Für die Entwicklung und Kleinserien-Prototypen wird die standardisierte 4-polige $1{,}27\,\text{mm}$ SMD-Stiftleiste ([`PinHeader_1x04_P1.27mm_Vertical_SMD_Pin1Left`](../../hardware/kicad_smart_keyfob/openmotorbridge_smart_keyfob.kicad_pcb)) **ganz normal mitbestückt** (`dnp no` in KiCad).
  * **Passt dank Gehäuse-Freisparung vollständig ins Gehäuse:** In der Oberschale ([`smart_keyfob_pager.scad`](../../hardware/cad/scad/05_accessories/smart_keyfob_pager.scad)) ist an der Innendecke direkt über `J_SWD` ($X = 11{,}2\dots 16{,}2\,\text{mm}, Y = 16{,}0\dots 23{,}0\,\text{mm}$) eine $1{,}2\,\text{mm}$ tiefe Freisparungstasche eingelassen. Dadurch stehen **$5{,}4\,\text{mm}$ lichte Gesamthöhe** über der Platine zur Verfügung. Eine Standard-1.27mm-Stiftleiste (Stiftlänge typ. $3{,}0\dots 4{,}0\,\text{mm}$) findet dort berührungsfrei Platz.
  * **Flashen auf der Werkbank:** Ein handelsüblicher SWD-Programmer (J-Link, ST-Link V2/V3, CMSIS-DAP oder ESP-Prog) wird einfach über ein 4-poliges $1{,}27\,\text{mm}$-Adapterkabel (oder Buchsenleiste) direkt aufgesteckt.

* **Alternative bei unbestückten Pads (z. B. für Großserie / DNP):**
  * Werden Platinen ohne Stiftleiste gefertigt (um Bauteilkosten zu sparen oder eine absolut plane Platinenoberfläche zu behalten), stehen auf der Platine vier vergoldete SMD-Pads ($1{,}5 \times 0{,}65\,\text{mm}$) im $1{,}27\,\text{mm}$-Raster zur Verfügung.
  * **Flashen via Pogo-Pin Klemme:** Die Pads werden mit einem handelsüblichen **1.27 mm 4-Pin Pogo-Pin Hand-Prüfadapter** (Federkontakt-Klemme mit 4 Nadelspitzen für ca. 5–8 € auf Amazon/AliExpress) für die 5 Sekunden des Bootloader-Flashens von Hand kontaktiert.
  * **Flashen via fliegende Litzen:** Alternativ können für die Laborinbetriebnahme temporär vier dünne Kupferlackdrähte oder Litzen an die Pads gelötet und nach dem Flashen wieder abgelötet werden.

* **Drahtlose Updates nach dem ersten Flashen (BLE OTA DFU):**
  * Der SWD-Port wird **nur ein einziges Mal** benötigt, um den Bootloader (Nordic Open DFU / Adafruit nRF52) und die Initial-Firmware auf den nRF52840 zu flashen.
  * Alle nachfolgenden Firmware-Updates erfolgen im Alltag zu 100 % drahtlos über **Bluetooth Low Energy OTA DFU** via Smartphone-PWA oder über den gesicherten LoRa-Kanal. Das Gehäuse muss danach nie wieder geöffnet werden.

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

* **Firmware Gesten-Erkennungs-Engine (Front-Node & ESP32-S3):**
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
| | `VOICE_ASSISTANT` | Triggert Siri / Google Assistant via Bluetooth HFP am QCC3086 (U9) | Links: `TRIPLE_CLICK` |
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

Die CAD-Dateistruktur von OpenMotorBridge (`hardware/cad/scad/` und `hardware/cad/stl/`) ist in der **v10.0 Monocoque- & Standardisierten Knoten-Architektur** streng modular aufgebaut und wird vollständig automatisiert über [`hardware/scripts/build_cad_from_openscad.py`](../../hardware/scripts/build_cad_from_openscad.py) (`python3 tools/render_all_cad.py`) kompiliert:

* **`00_common/` & `00_common/dummies/`**: Zentraler parametrischer Maßkern (`parameters.scad`, `screw_bosses.scad`) sowie maßhaltige 3D-Prüfdummies aller Platinen (`PCBA 01`, `PCBA 03`, `PCBA 05`, `PCBA 09`, `PCBA 10`), des 2.200 mAh LiPo-Akkus, der M8-Steckverbinder und der OEM-Intercoms (Cardo Packtalk Edge, Sena Spider X Slim).
* **Hauptverzeichnisse (`01_main_box/`, `02_pod_base/`, `03_pod_cartridges/`, `04_front_node/`, `05_accessories/`)**: Enthalten die **direkt 3D-druckbaren Produktions-STLs** (100 % single-manifold, wasserdicht, lötkolbenfreie DIN 934 Sechskant-Mutterntaschen bzw. schraubenlose v10.0 Dual-Rail Monocoque-Einschübe).
* **Unterverzeichnisse (`parts/` im SCAD-Baum bzw. `components/` im STL-Baum)**: Enthalten sämtliche isolierten CSG-Einzelkomponenten, Vorstufen-Basiskörper, Dichtungswerkzeuge, Schwalbenschwanz-/Hirth-Verriegelungen und exportierten 3D-Prüfdummies für Kollisionsprüfungen, Explosionszeichnungen und kundenspezifische Fahrzeugadaptionen.

### 9.1 Druckfertige Produktions-STLs (Hauptverzeichnisse)

| Baugruppe | Funktion / Bauteil | Druckfertige STL-Datei (`hardware/cad/stl/`) | Parametrischer OpenSCAD Code (`hardware/cad/scad/`) |
| :--- | :--- | :--- | :--- |
| **Zentralbox (`PCBA 01`)** | Monolithische Dual-Rail Monocoque-Wanne (Typ A, $110 \times 74 \times 38\,\text{mm}$) mit 4x M4 Silentblock-Ohren | [`01_main_box/000_monocoque_tub.stl`](../../hardware/cad/stl/01_main_box/000_monocoque_tub.stl) (`main_box_lower_case.stl`) | [`01_main_box/00_lower_deck.scad`](../../hardware/cad/scad/01_main_box/00_lower_deck.scad) (`parts/000_monocoque_tub.scad`) |
| **Zentralbox (`PCBA 01`)** | Werkzeugloser Einschub-Zwischenboden (Rail 1: 2.200 mAh LiPo-Bett & FXP895/FXP73 Antennen) | [`01_main_box/010_slide_tray.stl`](../../hardware/cad/stl/01_main_box/010_slide_tray.stl) (`main_box_mid_tray.stl`) | [`01_main_box/01_upper_deck.scad`](../../hardware/cad/scad/01_main_box/01_upper_deck.scad) (`parts/010_slide_tray.scad`) |
| **Zentralbox (`PCBA 01`)** | L-Schiebedeckel mit Keilanzug, Gore-Vent & Slam-to-Shut Heckwand (Rail 2) | [`01_main_box/020_slide_lid.stl`](../../hardware/cad/stl/01_main_box/020_slide_lid.stl) (`main_box_lid.stl`) | [`01_main_box/02_colsure.scad`](../../hardware/cad/scad/01_main_box/02_colsure.scad) (`parts/020_slide_lid.scad`) |
| **Zentralbox (`PCBA 01`)** | Optionale Akku-Haltebrücke & Koax-Kabelführung | [`01_main_box/main_box_battery_bridge.stl`](../../hardware/cad/stl/01_main_box/main_box_battery_bridge.stl) | [`01_main_box/parts/013_battery_antenna_bridge.scad`](../../hardware/cad/scad/01_main_box/parts/013_battery_antenna_bridge.scad) |
| **Satelliten-Pod (`PCBA 03`)** | Monolithische Monocoque-Wanne (Typ B, $150 \times 70 \times 38\,\text{mm}$) mit C-Führungsnuten | [`02_pod_base/002_pod_housing_base.stl`](../../hardware/cad/stl/02_pod_base/002_pod_housing_base.stl) (`015_pod_monocoque_tub.stl`) | [`02_pod_base/parts/015_pod_monocoque_tub.scad`](../../hardware/cad/scad/02_pod_base/parts/015_pod_monocoque_tub.scad) |
| **Satelliten-Pod (`PCBA 03`)** | Eingelegter TPU/EPDM Zwischendeckel / Dry-Flap Spritzschutz ($48 \times 56\,\text{mm}$ auf Absatz $Z = 14{,}5\,\text{mm}$) | [`02_pod_base/014_pod_dry_flap.stl`](../../hardware/cad/stl/02_pod_base/014_pod_dry_flap.stl) (`pod_dry_flap.stl`) | [`02_pod_base/parts/014_pod_dry_flap.scad`](../../hardware/cad/scad/02_pod_base/parts/014_pod_dry_flap.scad) |
| **Satelliten-Pod (`PCBA 03`)** | L-Schiebedeckel mit integriertem FOB-Magnetriegel & Slam-to-Shut Heckwand (Rail 2) | [`02_pod_base/021_pod_slide_lid.stl`](../../hardware/cad/stl/02_pod_base/021_pod_slide_lid.stl) (`013_pod_slide_lid.stl`) | [`02_pod_base/parts/013_pod_slide_lid.scad`](../../hardware/cad/scad/02_pod_base/parts/013_pod_slide_lid.scad) |
| **Satelliten-Pod (`PCBA 03`)** | Universelle 2-fach Aktuator-Schlittenschiene (15–85 mm stufenlos für `JF-0530B`) | [`02_pod_base/012_universal_actuator_slide_bracket.stl`](../../hardware/cad/stl/02_pod_base/012_universal_actuator_slide_bracket.stl) | [`02_pod_base/parts/012_universal_actuator_slide_bracket.scad`](../../hardware/cad/scad/02_pod_base/parts/012_universal_actuator_slide_bracket.scad) |
| **Satelliten-Pod (`PCBA 03`)** | Geteilte Zero-Drill TPU-Kofferdichtung (Ø 19 mm OEM-Bohrung) | [`02_pod_base/010_saddlebag_hole_grommet_split.stl`](../../hardware/cad/stl/02_pod_base/010_saddlebag_hole_grommet_split.stl) | [`02_pod_base/parts/010_saddlebag_hole_grommet_split.scad`](../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad) |
| **Adventure Radar** | Gepäckbrücken-Radarträger Basis & Klemmschelle (Ø 18 mm Rohr) | [`02_pod_base/adventure_rack_radar_mount.stl`](../../hardware/cad/stl/02_pod_base/adventure_rack_radar_mount.stl) / [`adventure_rack_radar_clamp_cap.stl`](../../hardware/cad/stl/02_pod_base/adventure_rack_radar_clamp_cap.stl) | [`02_pod_base/adventure_rack_radar_mount.scad`](../../hardware/cad/scad/02_pod_base/adventure_rack_radar_mount.scad) |
| **Adventure Heck** | Gepäckbrücken-Heckträger Basis & Aerodynamik-Haube | [`02_pod_base/adventure_rack_tail_mount_base.stl`](../../hardware/cad/stl/02_pod_base/adventure_rack_tail_mount_base.stl) / [`adventure_rack_tail_cowl.stl`](../../hardware/cad/stl/02_pod_base/adventure_rack_tail_cowl.stl) | [`02_pod_base/adventure_rack_tail_mount.scad`](../../hardware/cad/scad/02_pod_base/adventure_rack_tail_mount.scad) |
| **Adventure Pods 1/2** | GS Transition Dock Basis-Wanne & Karosserie-Deckel (Bügelfalte) | [`02_pod_base/adventure_transition_dock_base.stl`](../../hardware/cad/stl/02_pod_base/adventure_transition_dock_base.stl) / [`adventure_transition_dock_lid.stl`](../../hardware/cad/stl/02_pod_base/adventure_transition_dock_lid.stl) | [`02_pod_base/adventure_transition_dock.scad`](../../hardware/cad/scad/02_pod_base/adventure_transition_dock.scad) |
| **Adventure-Kit** | Unter-Sitzbank-Sattelbrücke (Traverse links-rechts) | [`02_pod_base/adventure_underseat_cross_rail.stl`](../../hardware/cad/stl/02_pod_base/adventure_underseat_cross_rail.stl) | [`02_pod_base/adventure_underseat_cross_rail.scad`](../../hardware/cad/scad/02_pod_base/adventure_underseat_cross_rail.scad) |
| **Adventure Pods 1/2** | GSA Heavy-Duty Cage Dock Korpus & Klemmschelle (Ø 18 mm Rohr) | [`02_pod_base/adventure_gsa_cage_dock_body.stl`](../../hardware/cad/stl/02_pod_base/adventure_gsa_cage_dock_body.stl) / [`adventure_gsa_clamp_cap.stl`](../../hardware/cad/stl/02_pod_base/adventure_gsa_clamp_cap.stl) | [`02_pod_base/adventure_gsa_cage_dock.scad`](../../hardware/cad/scad/02_pod_base/adventure_gsa_cage_dock.scad) |
| **Adventure Pods 1/2** | GSA Rohrträger-Klemmschelle Basis & Kappe (Minimal-Option) | [`02_pod_base/adventure_pannier_rack_clamp_base.stl`](../../hardware/cad/stl/02_pod_base/adventure_pannier_rack_clamp_base.stl) / [`adventure_pannier_rack_clamp_cap.stl`](../../hardware/cad/stl/02_pod_base/adventure_pannier_rack_clamp_cap.stl) | [`02_pod_base/adventure_pannier_rack_clamp.scad`](../../hardware/cad/scad/02_pod_base/adventure_pannier_rack_clamp.scad) |
| **Rahmendock** | COTS 2-Pin Magnet-Rahmendock Basis & Rohrschelle (platinenlos) | [`02_pod_base/cots_magnetic_frame_dock.stl`](../../hardware/cad/stl/02_pod_base/cots_magnetic_frame_dock.stl) | [`02_pod_base/parts/cots_magnetic_frame_dock.scad`](../../hardware/cad/scad/02_pod_base/parts/cots_magnetic_frame_dock.scad) |
| **Koffer-/Heck-Docks** | Harley One-Touch Kofferdeckel-Dock, Touring Fender-Konsole & CVO ST Docks | [`02_pod_base/saddlebag_lid_dock.stl`](../../hardware/cad/stl/02_pod_base/saddlebag_lid_dock.stl), [`pod3_touring_fender_console.stl`](../../hardware/cad/stl/02_pod_base/pod3_touring_fender_console.stl), [`cvo_st_undercowl_skeleton_dock.stl`](../../hardware/cad/stl/02_pod_base/cvo_st_undercowl_skeleton_dock.stl), [`cvo_st_telemetry_fin.stl`](../../hardware/cad/stl/02_pod_base/cvo_st_telemetry_fin.stl) | `02_pod_base/*.scad` |
| **Radarhalter, Gelenk & Dämpfung** | Kennzeichen-Radarhalterung, Under-Fender Mount, Schwerlast-Neigegelenk, Schwingungsdämpfer-Pad & Varia Lock Dock | [`02_pod_base/radar_license_plate_bracket.stl`](../../hardware/cad/stl/02_pod_base/radar_license_plate_bracket.stl), [`radar_center_underfender_mount.stl`](../../hardware/cad/stl/02_pod_base/radar_center_underfender_mount.stl), [`radar_swivel_tilt_cradle.stl`](../../hardware/cad/stl/02_pod_base/radar_swivel_tilt_cradle.stl), [`radar_vibration_damping_pad.stl`](../../hardware/cad/stl/02_pod_base/radar_vibration_damping_pad.stl), [`radar_varia_gopro_lock_dock.stl`](../../hardware/cad/stl/02_pod_base/radar_varia_gopro_lock_dock.stl) | `02_pod_base/radar_*.scad` |
| **Pod-Kassetten (`PCBA 03`)** | Kassetten-Trägerschlitten, Universelle Aktuator-Schienen, Magnetriegel & Inlays (Sena, Cardo, OMM UCS, Blind) | [`03_pod_cartridges/cartridge_base_sled.stl`](../../hardware/cad/stl/03_pod_cartridges/cartridge_base_sled.stl), [`cartridge_universal_actuator_rails.stl`](../../hardware/cad/stl/03_pod_cartridges/cartridge_universal_actuator_rails.stl), [`cartridge_magnetic_lock_latch.stl`](../../hardware/cad/stl/03_pod_cartridges/cartridge_magnetic_lock_latch.stl), [`cartridge_insert_sena.stl`](../../hardware/cad/stl/03_pod_cartridges/cartridge_insert_sena.stl), [`cartridge_insert_cardo.stl`](../../hardware/cad/stl/03_pod_cartridges/cartridge_insert_cardo.stl), [`cartridge_insert_omm_ucs.stl`](../../hardware/cad/stl/03_pod_cartridges/cartridge_insert_omm_ucs.stl), [`cartridge_insert_blindkassette.stl`](../../hardware/cad/stl/03_pod_cartridges/cartridge_insert_blindkassette.stl), [`cartridge_antenna_bracket_omm.stl`](../../hardware/cad/stl/03_pod_cartridges/cartridge_antenna_bracket_omm.stl) | `03_pod_cartridges/*.scad` & `parts/*.scad` |
| **OMM UCS Modul (`PCBA 09/10`)** | 3-teiliges ECE 22.06 Universal Tri-Band OMM UCS Gehäuse ($68 \times 36 \times 16{,}0\,\text{mm}$ für 1000 mAh LiPo: Oberschale $5{,}5\,\text{mm}$, Unterschale $10{,}5\,\text{mm}$, Silikon-Tastmatte) | [`03_pod_cartridges/omm_ucs_top_shell.stl`](../../hardware/cad/stl/03_pod_cartridges/omm_ucs_top_shell.stl), [`omm_ucs_bottom_shell.stl`](../../hardware/cad/stl/03_pod_cartridges/omm_ucs_bottom_shell.stl), [`omm_ucs_silicone_keypad.stl`](../../hardware/cad/stl/03_pod_cartridges/omm_ucs_silicone_keypad.stl) | `03_pod_cartridges/parts/omm_ucs_*.scad` |
| **Front-Knoten (`PCBA 05`)** | Monolithische Monocoque-Wanne (Typ C, $98 \times 68 \times 22\,\text{mm}$) mit 4-in-1 Boden & Akustik-Vent | [`04_front_node/001_front_node_monocoque_tub.stl`](../../hardware/cad/stl/04_front_node/001_front_node_monocoque_tub.stl) (`front_node_lower_tub.stl`) | [`04_front_node/00_front_node_tub.scad`](../../hardware/cad/scad/04_front_node/00_front_node_tub.scad) |
| **Front-Knoten (`PCBA 05`)** | L-Schiebedeckel mit Keilanzug, Slam-to-Shut Riegeln, 2.4/5 GHz Antennen-Clips & Puck-Rastung | [`04_front_node/020_front_node_slide_lid.stl`](../../hardware/cad/stl/04_front_node/020_front_node_slide_lid.stl) (`front_node_upper_lid.stl`) | [`04_front_node/01_front_node_lid.scad`](../../hardware/cad/scad/04_front_node/01_front_node_lid.scad) |
| **Front-Knoten (`PCBA 05`)** | EPDM/TPU Dichtkamm-Paar & TPU USB-C Staubschutzstopfen | [`04_front_node/front_node_cable_glands_tpu.stl`](../../hardware/cad/stl/04_front_node/front_node_cable_glands_tpu.stl), [`front_node_usbc_cap_tpu.stl`](../../hardware/cad/stl/04_front_node/front_node_usbc_cap_tpu.stl) | [`04_front_node/02_front_node_cable_glands.scad`](../../hardware/cad/scad/04_front_node/02_front_node_cable_glands.scad), [`03_front_node_usbc_plug.scad`](../../hardware/cad/scad/04_front_node/03_front_node_usbc_plug.scad) |
| **Front-Knoten (`PCBA 05`)** | Verkleidungs-Rohrschelle (Ø 12–22 mm, AMPS: Druckplatte, Basis & Kappe) | [`04_front_node/front_node_fairing_tube_clamp.stl`](../../hardware/cad/stl/04_front_node/front_node_fairing_tube_clamp.stl) (`_base.stl` / `_cap.stl`) | [`04_front_node/front_node_fairing_tube_clamp.scad`](../../hardware/cad/scad/04_front_node/front_node_fairing_tube_clamp.scad) |
| **Handschuhfach-Hub (`PCBA 05B`)** | *(Historisch archiviert / Ersetzt durch 30W Qi-Puck)* 5-Port USB-C Media- & Power-Hub ($82 \times 54 \times 15\,\text{mm}$) | [`04_front_node/glovebox_power_injection_hub.stl`](../../hardware/cad/stl/04_front_node/glovebox_power_injection_hub.stl) | [`04_front_node/glovebox_power_injection_hub.scad`](../../hardware/cad/scad/04_front_node/glovebox_power_injection_hub.scad) |
| **Sensor-Puck (`PCBA 05D`)** | Modulares Snap-On Sensor-Puck Gehäuse ($38 \times 38 \times 15\,\text{mm}$ Basis passgenau für $34 \times 34\,\text{mm}$ PCBA 05D: Assembly, Unterteil & Lichtkappe) | [`04_front_node/sensor_puck_environmental.stl`](../../hardware/cad/stl/04_front_node/sensor_puck_environmental.stl), [`05_accessories/sensor_puck_bottom.stl`](../../hardware/cad/stl/05_accessories/sensor_puck_bottom.stl), [`05_accessories/sensor_puck_top.stl`](../../hardware/cad/stl/05_accessories/sensor_puck_top.stl) | [`04_front_node/parts/sensor_puck_environmental.scad`](../../hardware/cad/scad/04_front_node/parts/sensor_puck_environmental.scad) |
| **Smart-Keyfob (`PCBA 07`)** | 4-teiliges 2-in-1 LoRa Smart-Keyfob Gehäuse (Typ D: Unterschale, Oberschale, TPU-Rim, Silikon-Tastmatte) | [`05_accessories/smart_keyfob_lower_shell.stl`](../../hardware/cad/stl/05_accessories/smart_keyfob_lower_shell.stl), [`smart_keyfob_upper_shell.stl`](../../hardware/cad/stl/05_accessories/smart_keyfob_upper_shell.stl), [`smart_keyfob_tpu_rim.stl`](../../hardware/cad/stl/05_accessories/smart_keyfob_tpu_rim.stl), [`smart_keyfob_silicone_keypad.stl`](../../hardware/cad/stl/05_accessories/smart_keyfob_silicone_keypad.stl) | [`05_accessories/smart_keyfob_pager.scad`](../../hardware/cad/scad/05_accessories/smart_keyfob_pager.scad) |
| **Spiegel-Pod (`PCBA 05C`)** | 100 % symmetrisches 4-teiliges Under-Perch Spiegel-Pod Gehäuse (Basis, Deckel, 45°-Schaltwippe, abgeknicktes TIR-Prisma) | [`05_accessories/under_perch_mirror_pod.stl`](../../hardware/cad/stl/05_accessories/under_perch_mirror_pod.stl), [`under_perch_mirror_pod_base.stl`](../../hardware/cad/stl/05_accessories/under_perch_mirror_pod_base.stl), [`under_perch_mirror_pod_cover.stl`](../../hardware/cad/stl/05_accessories/under_perch_mirror_pod_cover.stl), [`under_perch_mirror_pod_button.stl`](../../hardware/cad/stl/05_accessories/under_perch_mirror_pod_button.stl), [`under_perch_mirror_pod_lens.stl`](../../hardware/cad/stl/05_accessories/under_perch_mirror_pod_lens.stl) | [`05_accessories/under_perch_mirror_pod.scad`](../../hardware/cad/scad/05_accessories/under_perch_mirror_pod.scad) |
| **Heck-Radar 2.0 (`PCBA 08`)** | 77-GHz MR20 Flügel-Monocoque-Wanne (inkl. V2X-Kammer, Garmin-Bajonett, M4-Taschen) & PC-Radomfenster | [`05_accessories/radar_mr20_housing.stl`](../../hardware/cad/stl/05_accessories/radar_mr20_housing.stl), [`05_accessories/radar_mr20_radome.stl`](../../hardware/cad/stl/05_accessories/radar_mr20_radome.stl) | [`05_accessories/radar_mr20_housing.scad`](../../hardware/cad/scad/05_accessories/radar_mr20_housing.scad) |
| **Begleitfahrzeug (Car-Kit)** | Universal Sonnenblenden-Clip für Pod 1/2 & Armaturenbrett-Keildock für Sensor-Puck (`PCBA 05D`) | [`05_accessories/car_sun_visor_pod3_clip.stl`](../../hardware/cad/stl/05_accessories/car_sun_visor_pod3_clip.stl), [`05_accessories/car_dashboard_wedge_dock.stl`](../../hardware/cad/stl/05_accessories/car_dashboard_wedge_dock.stl) | [`05_accessories/car_sun_visor_pod3_clip.scad`](../../hardware/cad/scad/05_accessories/car_sun_visor_pod3_clip.scad), [`car_dashboard_wedge_dock.scad`](../../hardware/cad/scad/05_accessories/car_dashboard_wedge_dock.scad) |

---

### 9.2 Baukasten-Komponenten, CSG-Submodule & 3D-Prüfdummies (`components/` & `00_common/`)

In den `components/`-Unterverzeichnissen (kompiliert aus `parts/` und `00_common/dummies/`) liegen sämtliche modularen CSG-Grundkörper, Verriegelungsmechanismen, Dichtungsprofile und maßhaltigen 3D-Platinen-/Geräte-Dummies der v10.0 Architektur:

#### 9.2.1 Globale Parametrik & 3D-Elektronik-/Headset-Dummies (`00_common/`)

| Modul / Dummy | OpenSCAD Quelle (`hardware/cad/scad/00_common/`) | Exportierte STL (`hardware/cad/stl/`) | Beschreibung & v10.0 Spezifikation |
| :--- | :--- | :--- | :--- |
| **Globale System-Parameter** | [`00_common/parameters.scad`](../../hardware/cad/scad/00_common/parameters.scad) | *(Header-Include)* | Zentrale Wandstärken, Spaltmaße ($\pm 0{,}15\,\text{mm}$ MJF), Dual-Rail Schienenhöhen und Gehäuse-Außenmaße für alle Knoten |
| **Schraubdome & Mutterntaschen** | [`00_common/screw_bosses.scad`](../../hardware/cad/scad/00_common/screw_bosses.scad) | *(Header-Include)* | Lötkolbenfreie DIN 934 Sechskant-Mutterntaschen (M2, M2.5, M3, M4, M5), Standoffs und M4-Silentblock-Montageohren |
| **Dummy `PCBA 01` (Main Box)** | [`00_common/dummies/dummy_main_pcb.scad`](../../hardware/cad/scad/00_common/dummies/dummy_main_pcb.scad) | [`01_main_box/components/dummy_main_pcb.stl`](../../hardware/cad/stl/01_main_box/components/dummy_main_pcb.stl) | 3D-Prüfdummy der 4-Lagen `PCBA 01` ($85 \times 55\,\text{mm}$, $77 \times 47\,\text{mm}$ Lochbild) inkl. `ESP32-S3`, `DW3110` UWB, `SX1262` LoRa, `ES8388`, DTM-6, 16-Pin Peripherie & MicroSD-Slot |
| **Dummy Flat-LiPo Akku** | [`00_common/dummies/dummy_lipo_battery.scad`](../../hardware/cad/scad/00_common/dummies/dummy_lipo_battery.scad) | [`01_main_box/components/dummy_lipo_battery.stl`](../../hardware/cad/stl/01_main_box/components/dummy_lipo_battery.stl) | 3D-Prüfdummy des 2.200 mAh 1S1P LiPo-Notstromakkus ($67 \times 38 \times 5{,}0\,\text{mm}$) mit NTC-Zuleitung und Molex Micro-Fit Stecker |
| **Dummy `PCBA 03` (Smart Cartridge)** | [`00_common/dummies/dummy_adapter_pcb.scad`](../../hardware/cad/scad/00_common/dummies/dummy_adapter_pcb.scad) | [`03_pod_cartridges/components/dummy_adapter_pcb.stl`](../../hardware/cad/stl/03_pod_cartridges/components/dummy_adapter_pcb.stl) | 3D-Prüfdummy der einseitig bestückten `PCBA 03` ($42 \times 48\,\text{mm}$, $36 \times 42\,\text{mm}$ Lochbild) inkl. `ESP32-C6`, `SW3516` 30W USB-PD Buck, `ES8388` Codec, `TS5A3159` & 4x MOSFET-Endstufen |
| **Dummy OEM-Intercoms & Booster** | [`00_common/dummies/dummy_intercom_units.scad`](../../hardware/cad/scad/00_common/dummies/dummy_intercom_units.scad) | *(Baugruppen-Include)* | Photorealistische 3D-Referenzmodelle für **Cardo Packtalk Edge** ($84 \times 46\,\text{mm}$ mit Air-Mount & Drehrad), **Sena Spider X Slim** (mit Quick-Clamp) und 5V HF-Booster |
| **Dummy `PCBA 09` (OMM UCS 2.4 GHz)** | [`00_common/dummies/dummy_omm_ucs_pcb.scad`](../../hardware/cad/scad/00_common/dummies/dummy_omm_ucs_pcb.scad) | [`03_pod_cartridges/components/dummy_omm_ucs_pcb.stl`](../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm_ucs_pcb.stl) | 3D-Prüfdummy der `PCBA 09` (`ESP32-C6`, `ESP32-PICO-V3-02`, `ES8388`, USB-C `J1`, `BAT1` auf `B.Cu` direkt unter `J1`, `J_HELMET` rechts & 1000 mAh LiPo `Typ 603040`) |
| **Dummy `PCBA 10` (OMM Universal Tri-Band)** | [`00_common/dummies/dummy_omm446_ucs_pcb.scad`](../../hardware/cad/scad/00_common/dummies/dummy_omm446_ucs_pcb.scad) | [`03_pod_cartridges/components/dummy_omm446_ucs_pcb.stl`](../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm446_ucs_pcb.stl) | 3D-Prüfdummy der Universal-Platine `PCBA 10` (Tri-Band 2.4 GHz OMM + BT-Mesh/Bridge + `NiceRF DMR818S` PMR446/DMR, `BAT1` unter `J1` & 1000 mAh LiPo) |
| **Dummy OMM Transceiver-Platine** | [`00_common/dummies/dummy_omm_transceiver_pcb.scad`](../../hardware/cad/scad/00_common/dummies/dummy_omm_transceiver_pcb.scad) | [`03_pod_cartridges/components/dummy_omm_transceiver_pcb.stl`](../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm_transceiver_pcb.stl) | 3D-Prüfdummy für stationären Kassetten-Transceiver-Ausbau mit Koax-Pigtails |
| **Dummy M8 Bordnetzstecker** | [`00_common/dummies/dummy_m8_connector.scad`](../../hardware/cad/scad/00_common/dummies/dummy_m8_connector.scad) | [`02_pod_base/components/dummy_m8_connector.stl`](../../hardware/cad/stl/02_pod_base/components/dummy_m8_connector.stl) | 3D-Prüfdummy der wasserdichten M8 / JST-JWPF Bordnetz-Flanschverschraubung |

#### 9.2.2 Zentralbox-Komponenten (`01_main_box/components/`)

* [`000_monocoque_tub.stl`](../../hardware/cad/stl/01_main_box/components/000_monocoque_tub.stl) ([`parts/000_monocoque_tub.scad`](../../hardware/cad/scad/01_main_box/parts/000_monocoque_tub.scad)): Isolierter v10.0 Dual-Rail Monocoque-Wannenkörper ($110 \times 74 \times 38\,\text{mm}$) mit Rail 1 ($Z = 18{,}0\,\text{mm}$), Rail 2 C-Nuten ($Z = 33{,}0\,\text{mm}$) und Keilanzug-Tasche.
* [`010_slide_tray.stl`](../../hardware/cad/stl/01_main_box/components/010_slide_tray.stl) ([`parts/010_slide_tray.scad`](../../hardware/cad/scad/01_main_box/parts/010_slide_tray.scad)): Isolierter v10.0 Einschub-Zwischenboden ($104{,}4 \times 68{,}0\,\text{mm}$) mit LiPo-Wanne, Taoglas Antennen-Nestern und Konvektionsschlitzen.
* [`020_slide_lid.stl`](../../hardware/cad/stl/01_main_box/components/020_slide_lid.stl) ([`parts/020_slide_lid.scad`](../../hardware/cad/scad/01_main_box/parts/020_slide_lid.scad)): Isolierter v10.0 L-Schiebedeckel mit Keilanzug-Nase, Gore ePTFE-Membransitz, Tropfnase und Slam-to-Shut Riegeln.
* [`01_lower_tub_empty.stl`](../../hardware/cad/stl/01_main_box/components/01_lower_tub_empty.stl) ([`parts/000_lower_base.scad`](../../hardware/cad/scad/01_main_box/parts/000_lower_base.scad)) & [`02_corner_screws_enclosure.stl`](../../hardware/cad/stl/01_main_box/components/02_corner_screws_enclosure.stl) ([`parts/001_lower_screws_enclosure.scad`](../../hardware/cad/scad/01_main_box/parts/001_lower_screws_enclosure.scad)): Unbeschnittener Basis-Wannenrohling & Eckpfeiler für CSG-Differenzstufen.
* [`03_pcb_standoffs.stl`](../../hardware/cad/stl/01_main_box/components/03_pcb_standoffs.stl) ([`parts/002_pcb_standoffs.scad`](../../hardware/cad/scad/01_main_box/parts/002_pcb_standoffs.scad)): 4x M2.5/M3 Platinen-Abstandshalter ($77{,}0 \times 47{,}0\,\text{mm}$ Stichmaß für `PCBA 01`).
* [`04_mounting_ears.stl`](../../hardware/cad/stl/01_main_box/components/04_mounting_ears.stl) ([`parts/004_mounting_ears.scad`](../../hardware/cad/scad/01_main_box/parts/004_mounting_ears.scad)): 4x Äußere M4 Silentblock-Flanschohren ($128 \times 46\dots 56\,\text{mm}$ Stichmaß).
* [`05_sealing_groove.stl`](../../hardware/cad/stl/01_main_box/components/05_sealing_groove.stl) ([`parts/005_sealing_groove.scad`](../../hardware/cad/scad/01_main_box/parts/005_sealing_groove.scad)), [`06_mid_tray_frame.stl`](../../hardware/cad/stl/01_main_box/components/06_mid_tray_frame.stl) ([`parts/010_mid_tray_frame.scad`](../../hardware/cad/scad/01_main_box/parts/010_mid_tray_frame.scad)), [`07_mid_partition_floor.stl`](../../hardware/cad/stl/01_main_box/components/07_mid_partition_floor.stl) ([`parts/011_mid_partition_floor.scad`](../../hardware/cad/scad/01_main_box/parts/011_mid_partition_floor.scad)), [`08_lid_plate.stl`](../../hardware/cad/stl/01_main_box/components/08_lid_plate.stl) ([`parts/020_lid_plate.scad`](../../hardware/cad/scad/01_main_box/parts/020_lid_plate.scad)) & [`09_battery_antenna_bridge.stl`](../../hardware/cad/stl/01_main_box/components/09_battery_antenna_bridge.stl) ([`parts/013_battery_antenna_bridge.scad`](../../hardware/cad/scad/01_main_box/parts/013_battery_antenna_bridge.scad)): Modulare CSG-Teilgeometrien (inkl. [`parts/012_front_cutouts.scad`](../../hardware/cad/scad/01_main_box/parts/012_front_cutouts.scad) Frontwand-Stanzwerkzeug).

#### 9.2.3 Satelliten-Pod & Halterungs-Komponenten (`02_pod_base/components/`)

* [`002_pod_housing_base.stl`](../../hardware/cad/stl/02_pod_base/components/002_pod_housing_base.stl) ([`parts/015_pod_monocoque_tub.scad`](../../hardware/cad/scad/02_pod_base/parts/015_pod_monocoque_tub.scad)), [`011_pod_slide_tray.stl`](../../hardware/cad/stl/02_pod_base/components/011_pod_slide_tray.stl) ([`parts/014_pod_dry_flap.scad`](../../hardware/cad/scad/02_pod_base/parts/014_pod_dry_flap.scad)) & [`021_pod_slide_lid.stl`](../../hardware/cad/stl/02_pod_base/components/021_pod_slide_lid.stl) ([`parts/013_pod_slide_lid.scad`](../../hardware/cad/scad/02_pod_base/parts/013_pod_slide_lid.scad)): Isolierte v10.0 Monocoque-Komponenten des Satelliten-Pods (Typ B).
* [`012_universal_actuator_slide_bracket.stl`](../../hardware/cad/stl/02_pod_base/components/012_universal_actuator_slide_bracket.stl) ([`parts/012_universal_actuator_slide_bracket.scad`](../../hardware/cad/scad/02_pod_base/parts/012_universal_actuator_slide_bracket.scad)): Stufenlos verstellbare 2-fach Aktuator-Schlittenschiene (15–85 mm) mit EPDM-Endstopfen.
* [`016_fob_magnetic_lock_mechanism.stl`](../../hardware/cad/stl/02_pod_base/components/016_fob_magnetic_lock_mechanism.stl) ([`parts/016_fob_magnetic_lock_mechanism.scad`](../../hardware/cad/scad/02_pod_base/parts/016_fob_magnetic_lock_mechanism.scad)): Bistabiler magnetischer Diebstahlschutz-Verriegelungsmechanismus (Schnittmodell zur Prüfung der Polorientierung mit dem Smart-Keyfob).
* [`008_pod_base_usbc_cap_tpu.stl`](../../hardware/cad/stl/02_pod_base/components/008_pod_base_usbc_cap_tpu.stl) ([`parts/008_pod_base_usbc_cap_tpu.scad`](../../hardware/cad/scad/02_pod_base/parts/008_pod_base_usbc_cap_tpu.scad)): Wasserdichter TPU-Staubschutzstopfen mit Fangleine für den rückwärtigen USB-C Port B.
* [`010_saddlebag_hole_grommet_split.stl`](../../hardware/cad/stl/02_pod_base/components/010_saddlebag_hole_grommet_split.stl) ([`parts/010_saddlebag_hole_grommet_split.scad`](../../hardware/cad/scad/02_pod_base/parts/010_saddlebag_hole_grommet_split.scad)): Zweiteilige Zero-Drill TPU-Kofferdurchführung für $\varnothing 19\,\text{mm}$ OEM-Durchbrüche.
* [`011_gopro_hirth_lock.stl`](../../hardware/cad/stl/02_pod_base/components/011_gopro_hirth_lock.stl) ([`parts/011_gopro_hirth_lock.scad`](../../hardware/cad/scad/02_pod_base/parts/011_gopro_hirth_lock.scad)): Radiale 36-Zahn Actioncam/Hirth-Stirnverzahnung ($10^\circ$-Rastung) für [`radar_swivel_tilt_cradle.scad`](../../hardware/cad/scad/02_pod_base/radar_swivel_tilt_cradle.scad).
* [`cots_magnetic_frame_dock_body.stl`](../../hardware/cad/stl/02_pod_base/components/cots_magnetic_frame_dock_body.stl) & [`cots_magnetic_frame_clamp.stl`](../../hardware/cad/stl/02_pod_base/components/cots_magnetic_frame_clamp.stl) ([`parts/cots_magnetic_frame_dock.scad`](../../hardware/cad/scad/02_pod_base/parts/cots_magnetic_frame_dock.scad)): Einzelteile des platinenlosen 2-Pin COTS Magnet-Rahmendocks (sowie [`009_magsafe_frame_dock.stl`](../../hardware/cad/stl/02_pod_base/components/009_magsafe_frame_dock.stl), `_lid.stl`, `_clamp.stl` aus [`parts/009_magsafe_frame_dock.scad`](../../hardware/cad/scad/02_pod_base/parts/009_magsafe_frame_dock.scad)).
* [`01_pod_tunnel_base.stl`](../../hardware/cad/stl/02_pod_base/components/01_pod_tunnel_base.stl), [`02_pod_rear_m8_gland.stl`](../../hardware/cad/stl/02_pod_base/components/02_pod_rear_m8_gland.stl), [`03_pod_bulkhead_partition.stl`](../../hardware/cad/stl/02_pod_base/components/03_pod_bulkhead_partition.stl), [`04_pod_guide_grooves.stl`](../../hardware/cad/stl/02_pod_base/components/04_pod_guide_grooves.stl), [`05_pod_strap_hooks.stl`](../../hardware/cad/stl/02_pod_base/components/05_pod_strap_hooks.stl), [`06_fender_curved_saddle.stl`](../../hardware/cad/stl/02_pod_base/components/06_fender_curved_saddle.stl) & [`07_pod_slide_dock_core.stl`](../../hardware/cad/stl/02_pod_base/components/07_pod_slide_dock_core.stl): Modulare CSG-Teilgeometrien des Pod-Gehäuses und der Fender-Adaption.

#### 9.2.4 Pod-Kassetten & OMM-Komponenten (`03_pod_cartridges/components/` & `parts/`)

* [`cartridge_insert_omm_ucs.stl`](../../hardware/cad/stl/03_pod_cartridges/components/cartridge_insert_omm_ucs.stl) ([`parts/06_insert_omm_ucs.scad`](../../hardware/cad/scad/03_pod_cartridges/parts/06_insert_omm_ucs.scad)): Formschlüssiges Kassetten-Inlay zur Aufnahme des OMM UCS / OMM-446 Moduls im Satelliten-Pod.
* [`dummy_adapter_pcb.stl`](../../hardware/cad/stl/03_pod_cartridges/components/dummy_adapter_pcb.stl), [`dummy_omm_ucs_pcb.stl`](../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm_ucs_pcb.stl), [`dummy_omm446_ucs_pcb.stl`](../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm446_ucs_pcb.stl) & [`dummy_omm_transceiver_pcb.stl`](../../hardware/cad/stl/03_pod_cartridges/components/dummy_omm_transceiver_pcb.stl): Exportierte 3D-Platinendummies für `PCBA 03`, `PCBA 09` und `PCBA 10`.

#### 9.2.5 Front-Knoten & Cockpit-Komponenten (`04_front_node/components/` & `parts/`)

* [`001_front_node_monocoque_tub.stl`](../../hardware/cad/stl/04_front_node/components/001_front_node_monocoque_tub.stl) / [`01_front_node_base_tub.stl`](../../hardware/cad/stl/04_front_node/components/01_front_node_base_tub.stl) ([`parts/000_front_node_base_tub.scad`](../../hardware/cad/scad/04_front_node/parts/000_front_node_base_tub.scad)): Unbeschnittener v10.0 Monocoque-Wannenrohling ($98 \times 68 \times 22\,\text{mm}$) mit längsseitigen C-Führungsnuten ($Z = 16{,}5\,\text{mm}$), vorderer Keilanzug-Tasche und Heckportal.
* [`02_pcb_standoffs.stl`](../../hardware/cad/stl/04_front_node/components/02_pcb_standoffs.stl) ([`parts/001_pcb_standoffs.scad`](../../hardware/cad/scad/04_front_node/parts/001_pcb_standoffs.scad)): 4x Interne M2.5 Platinen-Abstandshalter ($75{,}0 \times 43{,}0\,\text{mm}$ Stichmaß für `PCBA 05`).
* [`03_mounting_ears.stl`](../../hardware/cad/stl/04_front_node/components/03_mounting_ears.stl) ([`parts/004_mounting_system.scad`](../../hardware/cad/scad/04_front_node/parts/004_mounting_system.scad)): 4-in-1 Universal-Montagesystem (2x M4/M5 Silentblock-Flanschohren, AMPS 4-Loch-Senkungen $38 \times 30\,\text{mm}$, gekreuzte Kabelbinder-Tunnel und 3M Dual-Lock-Vertiefung).
* [`04_cable_combs.stl`](../../hardware/cad/stl/04_front_node/components/04_cable_combs.stl) ([`parts/005_cable_combs.scad`](../../hardware/cad/scad/04_front_node/parts/005_cable_combs.scad)): Mehrkanal-Kabeldurchführungs-Kämme und Poka-Yoke Beschriftungswerkzeuge (zusammen mit [`parts/002_acoustic_vent.scad`](../../hardware/cad/scad/04_front_node/parts/002_acoustic_vent.scad) Knowles MEMS Schallkanal & [`parts/003_sealing_system.scad`](../../hardware/cad/scad/04_front_node/parts/003_sealing_system.scad) Dichtungssystem).
* [`dummy_front_node_pcb.stl`](../../hardware/cad/stl/04_front_node/components/dummy_front_node_pcb.stl) ([`parts/006_dummy_front_node_pcb.scad`](../../hardware/cad/scad/04_front_node/parts/006_dummy_front_node_pcb.scad)): Maßhaltiger 3D-Prüfdummy der 4-Lagen `PCBA 05` ($82 \times 50\,\text{mm}$) inkl. `ESP32-S31-WROOM-1U`, `ESP32-C5-WROOM-1U` (`ANT1` U.FL), `FSC-BT802` (`ANT3`), `SW3526` und sämtlicher Randsteckverbinder.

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
