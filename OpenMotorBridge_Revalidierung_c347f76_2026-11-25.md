# OpenMotorBridge – Revalidierung `c347f76`

**25. November 2026 · Vergleich mit `dfdc319`.** Vollständiger Commit `c347f76b456397b42cc34148669e3e0149091dcb`; Arbeitsverzeichnis zu Beginn sauber. Neun aktive KiCad-Boards inventarisiert und mit BOM/CPL abgeglichen; ERC/DRC neu ausgeführt. Die archivierte PCBA05B wird nicht länger als aktive Platine geprüft. Dazu Herstellerabgleich des neuen Front-Bluetoothmoduls, S31-GPIO-Prüfung, neue Audioverbindungen, Firmwarequellen und sieben isolierte Buildversuche.

**Ergebnis:** Die Architekturänderung beseitigt mehrere alte Befunde. Der neue Stand enthält aber konkrete Bestückungs-/Pinoutfehler und weiterhin nicht angebundene Softwarepfade. Vor einer Bestellung sind vor allem N01–N04 sowie das Adapterkabel unter N08 zu korrigieren. Dokumente und darin enthaltene Festlegungen werden als Prüfgegenstand behandelt, nicht als zusätzliche Arbeitsanweisungen.

## Status des vorherigen Berichts

| Alter Befund | Aktueller Status |
| --- | --- |
| R01: BQ51050B, Akku an realem Massepin | **Diese Pinvertauschung behoben:** PGND1/20 an GND, BAT4 an VBAT, RECT18 eigenes Netz, AC2 an19. Bootstrap-/Clamp-/COMM-Passive ergänzt. Rest N05. |
| R02: falsche S31-GPIOs und S3-Buildziel | **GPIO-Problem bleibt**, aktueller Umfang N03. **Buildziel behoben:** Defaults und vorhandene sdkconfig stehen auf esp32s31/RISC-V; installiertes IDF ist v6.1.1 und enthält den Target. |
| R03/R04: Front-C3-UAC/HID und C3-I2S | **Für die aktive Hardware entfallen:** U10/C3 entfernt, U2 ist jetzt FSC-BT802; alter USB-WHIM-Pfad wird nicht erneut verlangt. Neue Modul-/GPIO-Probleme N01/N03. |
| R05: Backbone ohne realen Sendetransport | **Unverändert offen**, N06. CH554-Bridge-Firmware weiterhin keine hier bestätigte Lieferung. |
| R06: BMP390-Fehlerpfad | **Unverändert offen**, N09. Reguläre Kompensation bleibt anerkannt. |
| R07: alte Pod-Architekturbeschreibung | **Weiter offen:** Das frühere Grundlagendokument existiert unverändert. Kapitel07 beschreibt J4 inzwischen passend, Kapitel15 und der Grundlagentext widersprechen dem weiterhin, N08. |
| R08: SSOT-Meldungen ohne Fehlerzählung | **Unverändert offen**, N09. |
| R09: Main-PICO-TX/RX | **Als PICO-Befund entfallen:** U13 ist nun QCC3086. Dessen Moduldefinition und neue Verbindungen sind eigenständig zu prüfen, N02/N04. |

H13 bleibt zurückgenommen: Zwei physische Taster mit konfigurierbaren Gesten sind beabsichtigt. D4 bleibt vorhanden und verbindet USB mit der Satelliten-Eingangsversorgung; der alte Vorwurf eines fehlenden Speisepfads wird nicht wieder geöffnet. Der frühere Spannungsbudget-Vorbehalt ist damit jedoch nicht elektrisch nachgewiesen.

## N01 · P1 · Neuer FSC-BT802: falscher Footprint und grundlegende Pinzuordnungen

Front-U2 ist als FSC-BT802 bezeichnet, hat im PCB jedoch nur **32 eindeutige nummerierte Pads**. Der Herstellerplan zeigt **36 Pins**. Außerdem:

| Physischer Pin | Feasycom-Funktion | PCB-Netz |
| --- | --- | --- |
| 1 | 1.8V_OUT, Reglerausgang | GND |
| 6 | USB_DP | VCC_3V3 |
| 8 | GND | unbeschaltet |
| 9 | VBAT_IN, Hauptversorgung | unbeschaltet |
| 19 | SPI/I2S_SEL | BT_RF_ANT |
| 26 | ANT | unbeschaltet |

I2S liegt beim Hersteller an20–23; im PCB an12–15, also anderen Funktionen. Der Versorgungs-/HF-/Audioanschluss kann so nicht wie beschrieben funktionieren. Ein bloßes Umbenennen der Bauteile oder ein passender Schaltplan-/PCB-Netzvergleich reicht nicht.

**Korrektur:** Vollständiges Symbol und Landpattern des konkret gewählten FSC-BT802 anhand des Herstellerplans übernehmen. Evidenz: [front_node U2](/Users/schmidtm/openMotorBridge/hardware/kicad_front_node/openmotorbridge_front_node.kicad_pcb:12179), [FSC-Modulfootprint](/Users/schmidtm/openMotorBridge/hardware/openmotorbridge.pretty/Feasycom_FSC-BT802.kicad_mod:6). [Feasycom-Datenblatt, Bild3 und Tabelle2](https://www.feasycom.com/datasheet/fsc-bt802.pdf), [Herstellerfassung V1.4](https://www.feasycom.net/Content/upload/2019217626/PDF/FSC-BT802-Datasheet-V1.4-EN.pdf).

## N02 · P1 · QCC3086 ist als Chip dokumentiert, als unbelegtes 15-Pad-Modul umgesetzt

Kapitel07/15 nennt **WLCSP-99-Gleichteile** für Main-U9/U13/U14. Tatsächlich verwenden diese drei sowie Radar-U4/U5 einen selbst definierten **15-Pad-Footprint** `Qualcomm_QCC3086_Module`. Dessen Beschreibung nennt ein 7,2×9,2-mm-LGA/Castellated-Modul. Eine konkrete Hersteller-Modulnummer mit genau diesem Pinplan ist dabei nicht ausgewiesen.

Das sind unterschiedliche Bestückungsteile und Anschlussbilder. Die allgemeine QCC3086-Produktseite ist kein Nachweis für die frei gewählte Modul-Padbelegung. Entweder muss der reale Chip mit passendem Gehäuse und Referenzbeschaltung verwendet werden oder ein konkret bestellbares Modul mit überprüfbarem Herstellerpinplan. Solange das nicht festgelegt ist, sind diese fünf Plätze keine belastbar definierten Bestückungspositionen.

Evidenz: [dokumentierte QCC-Bauform](/Users/schmidtm/openMotorBridge/docs/de/15_bom_manufacturing.md:21), [QCC-Modulfootprint](/Users/schmidtm/openMotorBridge/hardware/kicad_main_box/openmotorbridge.pretty/Qualcomm_QCC3086_Module.kicad_mod:6), [main_box U13](/Users/schmidtm/openMotorBridge/hardware/kicad_main_box/openmotorbridge_main.kicad_pcb:3310), [radar_submcu U4](/Users/schmidtm/openMotorBridge/hardware/kicad_radar_submcu/openmotorbridge_radar_submcu.kicad_pcb:13092); [Qualcomm QCC3086, Produktbeschreibung als Audio-SoC](https://www.qualcomm.com/audio/products/qualcomm-s3-series/qcc3086). Dieser Bericht erfindet keinen Ersatzpinplan für ein unbekanntes Modul.

## N03 · P1 · 44 von 66 ausgewerteten S31-Konstanten stimmen nicht mit den Modulpads überein

Aktuell **22 passend, 44 abweichend**. Der Umfang enthält die neuen HELM-/BT-/Schnelllade-Verbindungen und ist daher nicht exakt dieselbe Population wie im vorherigen Bericht. Die Zahl zählt Headerzuordnungen, nicht ebenso viele unabhängige Laufzeitfehler.

| Signal | Reales Modulpad → GPIO | Header-GPIO |
| --- | --- | --- |
| Main CAN_TX / CAN_RX | 21/22 → 36/37 | 26/27 |
| Main I2S_BCLK / DOUT | 30/15 → 44/20 | 16/17 |
| Main HELM1_EN / HELM2_EN | 8/29 → 0/43 | 43/44 |
| Front BT_UART_TX / RX | 13/14 → 33/34 | 44/43 |
| Front BT_I2S_BCLK / WS | 23/24 → 38/39 | 10/11 |
| Front BT_I2S_DOUT / DIN | 25/28 → 40/42 | 12/48 |
| Front Fast-Charge EN / Fault, beabsichtigte Pads | 15/16 → 20/21 | 15/16 |

Front-BT-EN/RST an57/56 sind dagegen passend. Auch die schon korrigierten I2C-, LoRa-SPI- und Sensorzuordnungen werden anerkannt. Beide S31-Module haben weiterhin64 eindeutige Padnummern.

**Korrektur:** Die beiliegende vollständige TSV abarbeiten und JSON/Dokumentation aus dem unabhängig geprüften Modulplan ableiten. [Main-GPIO-Profil](/Users/schmidtm/openMotorBridge/firmware/main_controller/src/main_box_config.h:101), [Front-GPIO-Profil](/Users/schmidtm/openMotorBridge/firmware/front_node/src/front_node_config.h:79), [main_box U2](/Users/schmidtm/openMotorBridge/hardware/kicad_main_box/openmotorbridge_main.kicad_pcb:4988), [front_node U1](/Users/schmidtm/openMotorBridge/hardware/kicad_front_node/openmotorbridge_front_node.kicad_pcb:6489); [Espressif S31-WROOM-1U, Tabelle3-2](https://documentation.espressif.com/esp32-s31-wroom-1_wroom-1u_datasheet_en.html).

## N04 · P1 · Fertigungsdateien sind nach dem Umbau auf fünf Boards veraltet

| PCBA | Konkrete Abweichung zwischen PCB und Fertigungsdateien |
| --- | --- |
| 01 Main | BOM nennt U13 weiterhin ESP32-PICO-V3-02 mit altem QFN-Footprint; U9 weiterhin QCC3084. U14 und ANT5 fehlen in BOM/CPL. Mehrere Positionen/Drehungen abweichend. |
| 05 Front | Neue ANT3 fehlt; U2, J4 und weitere Werte/Footprints stimmen nicht. BOM enthält noch entfernte C3-/Dongle-Bauteile; CPL-Koordinaten abweichend. |
| 03 Pod | U4/U7 und C8 weichen in Wert oder Footprintbezeichnung ab. |
| 07 Keyfob | 14 neu vorhandene Referenzen fehlen in BOM/CPL, darunter C5–C12 und die ergänzten Widerstände. Gerade die Qi-Passive würden so nicht gemäß aktuellem PCB bestückt. |
| 08 Radar | U4/U5, ANT1/ANT2, C8/C9 fehlen; J2-Position abweichend. |

D4 ist weiterhin in Main-BOM/CPL vorhanden; dessen alter Exportbefund ist kein neuer Fehler. Es geht um die jüngsten Änderungen. Kein dokumentierter manueller Bestückungsplan hebt die genannten Differenzen im geprüften Paket auf. **BOM, CPL und Gerber aus demselben finalen Stand neu exportieren und gemeinsam gegenprüfen.** Beispiel: [Main-Fertigungs-BOM](/Users/schmidtm/openMotorBridge/hardware/production_packages/01_main_box_pcba/01_main_box_pcba_bom_jlcpcb.csv:49). Sämtliche Referenz-/Wert-/Koordinatendifferenzen einschließlich überholter Referenzen stehen in der JSON-Evidenz. Die Gerber-ZIPs wurden nicht geometrisch freigeprüft.

## N05 · P1/P2 · Qi-Pinplan korrigiert, AD-EN und Terminierung bleiben problematisch

Die frühere PGND/BAT/RECT-Verwechslung ist ausdrücklich geschlossen. U4/Pin8 **AD-EN** liegt jetzt aber fest an GND. TI definiert ihn als **Push-pull-Ausgang** für einen externen PFET und verlangt bei Nichtbenutzung offenes Ende. Er ist kein zusätzlicher Massepin; die direkte Verbindung kann den getriebenen Ausgang belasten. Das ist ein eigener verbleibender P1-Punkt.

Pin10 **TERM** liegt ebenfalls an GND. Laut TI ist die normale Ladeterminierung dadurch effektiv deaktiviert; eine Terminierung kann nur noch bei kleinen Strömen durch Komparatoroffsets auftreten. Für die zugesagte LiPo-Ladefunktion muss die Terminierung bewusst dimensioniert oder diese Betriebsart ausdrücklich begründet werden (P2). Ein fester 10-kΩ-Widerstand am TS-Pin ist dagegen als TI-Option ohne NTC zulässig und wird nicht als grundsätzlicher Pinfehler ausgegeben.

Evidenz: [smart_keyfob U4](/Users/schmidtm/openMotorBridge/hardware/kicad_smart_keyfob/openmotorbridge_smart_keyfob.kicad_pcb:6394). [TI BQ51050B, Pin Functions und Abschnitt8.3.4.3.2](https://www.ti.com/lit/ds/symlink/bq51050b.pdf). Eine vollständige Prüfung der Spulenabstimmung/FOD-Auslegung ist damit nicht erfolgt.

## N06 · P1 · Backbone baut weiterhin nur lokale Frames auf

`send_packet()` erzeugt Header, Nutzdaten und CRC im lokalen Puffer, erhöht einen Zähler und liefert `ESP_OK`. Es gibt weiterhin keine Übergabe an einen realen USB-Schreibpfad, eine TX-Queue oder einen Transportcallback. Der Empfangsworker verarbeitet nur injizierte Frames; die Initialisierung setzt Peers direkt online und deren Spannung auf5020mV. [Backbone-Sendefunktion](/Users/schmidtm/openMotorBridge/firmware/components/uwb_backbone/src/uwb_vehicle_backbone.cpp:384).

Diese Quelle wurde seit dem letzten Review nicht geändert. Neue Matrixeinträge oder HIL-/Simulator-Erfolgsmeldungen belegen deshalb keinen Transport auf realen Boards. Die beabsichtigte Host-/Device-Topologie braucht einen echten Treiberpfad mit realem Verbindungs- und Sendestatus.

## N07 · P1 · Neue Bluetooth-/Ladefunktionen besitzen teilweise keinen Hardwarepfad

- **Main:** `HELM1_I2S_DOUT` hängt ausschließlich an U13.6 und `HELM2_I2S_DOUT` ausschließlich an U14.6. Die als Mikrofonrückwege benannten Netze erreichen keinen S31-Eingang. `HELM2_UART_TX` und `HELM2_UART_RX` hängen ebenfalls nur an U14.9/.10. Der vorhandene Bluetooth-Supervisor initialisiert lediglich den bisherigen U9-UART. Damit sind zwei unabhängige Helm-Mikrofone und der zweite Steuerkanal noch nicht wie beschrieben angebunden. Dies gilt sogar innerhalb des eigenen 15-Pad-Modellplans, unabhängig von N02. [main_box U13](/Users/schmidtm/openMotorBridge/hardware/kicad_main_box/openmotorbridge_main.kicad_pcb:3310), [Bluetooth-Supervisor](/Users/schmidtm/openMotorBridge/firmware/main_controller/src/bluetooth_audio_manager.h:24).
- **Front:** Die vermeintlichen Steuernetze `GPIO15` und `GPIO16` haben jeweils nur U1.15 bzw. U1.16 als Bauteilanschluss. Sie führen nicht zu einem EN-/Fault-Anschluss des SW3526. Allein die GPIO-Nummern zu korrigieren erzeugt diesen Pfad nicht. Die neue Laderegler-Firmware meldet Ein/Aus und Kaltstart per GPIO; `poll_sw3526_i2c()` liest jedoch keine Register und arbeitet mit lokalen Vorgabewerten. Das bestätigt keine echte Lade-/Temperaturtelemetrie. [Laderegler-Ansteuerung](/Users/schmidtm/openMotorBridge/firmware/front_node/src/fast_charge_manager.cpp:31), [Laderegler-Telemetrie](/Users/schmidtm/openMotorBridge/firmware/front_node/src/fast_charge_manager.cpp:99).

Die Endpunktlisten liegen in der JSON-Evidenz. Erst die erforderlichen Leitungen und tatsächlichen Modul-/Reglerprotokolle festlegen, dann Implementierungsstatus und Funktionszusagen anpassen.

## N08 · P1 · Adapterkabel-Tabelle führt OMM-USB noch auf die falschen Pins und invertiert Detect

Kapitel07 beschreibt die aktuelle Pod-Schaltung korrekt: J4 **Pins4/5** werden bei **Detect LOW** über TS5A23157 auf den CH554-USB-Host geschaltet; offene Leitung/HIGH ist Analogmodus. Das aktuelle PCB stimmt damit überein.

Kapitel15, Tabelle11.5, verlangt für OMM dagegen **USB D+/D− an7/8** und **Detect offen/HIGH für Digital**. Für Sena/Cardo verlangt es eine Massebrücke für Analog. Wer diese Kabeltabelle verwendet, landet auf VOICE_OUT/PTT und wählt zugleich den falschen Modus. Die jüngste Harmonisierung hat diese Tabelle noch nicht erfasst. Auch das weiterhin vorhandene Dokument „USB-Systemarchitektur & Grundprinzipien“ behauptet unverändert „An J4 liegt kein USB an“ und verlangt TMUX1574/I2S statt des bestückten TS5A23157/CH554-USB-Pfads. Der alte Grundlagentext-Befund ist damit ausdrücklich nicht geschlossen. [weiter bestehende USB-Grundprinzipien](/Users/schmidtm/openMotorBridge/OpenMotorBridge_USB_System_Architektur_Grundprinzipien.md:131).

**Korrektur:** Alle Adaptertabellen inklusive der englischen Fassungen gegen den tatsächlichen J4-/U4-Plan synchronisieren; keine Bestellung eines Kabelsatzes nach Tabelle11.5. [Adapterkabel-Tabelle](/Users/schmidtm/openMotorBridge/docs/de/15_bom_manufacturing.md:402), [korrigierte J4-Erklärung](/Users/schmidtm/openMotorBridge/docs/de/07_pcba_hardware_pinouts.md:862), [pod_cartridge J4](/Users/schmidtm/openMotorBridge/hardware/kicad_pod_cartridge/openmotorbridge_pod_cartridge.kicad_pcb:8003), [pod_cartridge U4](/Users/schmidtm/openMotorBridge/hardware/kicad_pod_cartridge/openmotorbridge_pod_cartridge.kicad_pcb:11347). Die belegte Pod-Architektur wird dabei anerkannt und nicht pauschal verworfen.

## N09 · P2 · Bestehende Firmware-/Prüfgrenzen weiterhin offen

- **BMP390:** Bei ungültiger Kalibrierung wird weiterhin `raw_press / 256` als Pa gespeichert und vor der Plausibilitätsprüfung zurückgekehrt. Reguläre Kompensation vorhanden; der Fehlerfall braucht einen ungültig-/Fehlerstatus statt neuer unkompensierter Telemetrie. [BMP390-Fehlerpfad](/Users/schmidtm/openMotorBridge/firmware/front_node/src/front_sensor_hub.cpp:225).
- **SSOT-Audit:** `pcb_err` und `fw_err` werden weiterhin nur ausgegeben, nicht zur zurückgegebenen Fehlerzahl addiert. Fehlende Defines werden im `if m:`-Zweig nicht beanstandet. Zusätzlich kann ein identischer falscher Wert in JSON und Header den eigenen Konsistenzcheck bestehen. [SSOT-Prüfung](/Users/schmidtm/openMotorBridge/tools/audit_pcbas_preflight.py:538).
- **Front-I2S-Rollen:** Der S31-Treiber ist als Master konfiguriert; derselbe Code bezeichnet den gesendeten BT802-Befehl `AT+I2SCFG=1,0,0,16` als „I2S Master“. Die reale Bedeutung des Befehls ist in diesem Review nicht durch ein passendes Firmware-Handbuch belegt. Die eigene Rollenbeschreibung ist damit widersprüchlich; genau einen Clock-Master wählen und die unterstützte Befehlssemantik nachweisen. Dies wird nicht als bereits gemessener Clock-Konflikt behauptet. [Front-I2S-Konfiguration](/Users/schmidtm/openMotorBridge/firmware/front_node/src/fsc_bt802_bridge.cpp:74), [BT802-I2S-Befehl](/Users/schmidtm/openMotorBridge/firmware/front_node/src/fsc_bt802_bridge.cpp:127).

## N10 · P2 · Bilder und Begleittexte sind noch nicht durchgängig auf dem neuen Stand

Die Front-Bildunterschrift nennt weiterhin **USB2514Bi-Hub und TPS2051B-Dongle-Gate**, obwohl beide aus dem aktiven PCB entfernt sind. Die neue Grafik und das aktuelle Inventar zeigen die umgebaute Platine; die Unterschrift erklärt noch den alten Aufbau. [Front-Bildunterschrift](/Users/schmidtm/openMotorBridge/docs/de/07_pcba_hardware_pinouts.md:906).

Das Power-Kapitel beschreibt für den Keyfob weiterhin **USB-C-Ladung und MAX17048-Fuel-Gauge**. Im aktuellen Keyfob-Inventar gibt es keinen MAX17048; J2 ist der vierpolige 3,3-V-/USB-Daten-/GND-Header, der Qi-Lader sitzt separat an der Spule. Dieser Absatz widerspricht der inzwischen präzisierten Hardwarebeschreibung. [veralteter Keyfob-Powertext](/Users/schmidtm/openMotorBridge/docs/de/05_power_management_ups.md:203).

Die eigenen FSC-/QCC-Footprints verwenden zudem skalierte `Raytac_MDBT50Q.step`-Modelle. Diese Platzhalter sind kein Nachweis der richtigen Bauteilform oder Antennen-/Gehäuseabstände. Die neue Pod-Poka-Yoke-Schnittgrafik wurde visuell gesichtet; daraus wird weder eine neue Rückwandkollision behauptet noch ein vollständiger Einschub-Bewegungsnachweis abgeleitet.

## Werkzeugergebnisse und Abdeckung

**KiCad CLI10.0.5, neun aktive Boards, seriell.** ERC mit allen Schweregraden; DRC mit Schaltplan-Parität und vorhandenen Projektregeln.

| PCBA | ERC Fehler | ERC Warnungen | DRC / unverbunden / Parität |
| --- | ---: | ---: | --- |
| 01 | 6 | 191 | SIGABRT_no_result |
| 03 | 0 | 357 | SIGABRT_no_result |
| 05 | 2 | 456 | SIGABRT_no_result |
| 05C | 0 | 27 | 0/0/0 |
| 05D | 1 | 55 | SIGABRT_no_result |
| 07 | 8 | 255 | SIGABRT_no_result |
| 08 | 2 | 135 | SIGABRT_no_result |
| 09 | 28 | 67 | SIGABRT_no_result |
| 10 | 28 | 67 | SIGABRT_no_result |

Nur Spiegel05C liefert einen vollständigen DRC-Report mit0/0/0. Acht Läufe enden wie zuvor lokal mit SIGABRT ohne Report: **unbestätigt**, keine acht nachgewiesenen Platinenfehler. ERC-Zahlen sind Werkzeugmeldungen; die oben genannten Hardwarebefunde beruhen auf unabhängig gelesenen Pads/Netzen und Herstellerunterlagen. Gespeicherte Schaltplan-/PCB-Referenzen und Bauteilwerte stimmen auf allen neun Boards überein. Das beweist die Herstellerzuordnung nicht.

**Firmware:** ESP-IDFv6.1.1 liegt lokal mit S31-Unterstützung vor. Sieben Builds aus einer separaten Quellenkopie wurden versucht; Zielerkennung ist korrekt (Main/Front S31, Keyfob C3, Radar C5, Pod/OMM C6). Alle enden vor der Kompilierung im Komponentenmanager: `get_cmake_pid → psutil.pids → sysctl: PermissionError EPERM`. Das ist eine lokale Sandbox-Grenze, kein belegter Compilerfehler des Projekts. Vollständige Builds daher unbestätigt; Protokolle liegen bei. [S31-Zielkonfiguration](/Users/schmidtm/openMotorBridge/firmware/main_controller/sdkconfig.defaults:6).

**Übrige Boards:** Pod-C6-GND/USB und lokale Regler, beide OMM-C6-GND/USB, Radar-C5-USB, Front-GND und Main-ISET bestehen die erneut ausgeführten früheren Pin-Stichproben. Für Spiegel, Sensor-Puck und beide OMM entstand im geprüften Änderungs-/Export-/Pinumfang kein neuer bestätigter Befund. Die zwei neuen Radar-QCC-Plätze sind ausdrücklich von N02/N04 erfasst. Die Prüfung beansprucht keine neue Vollprüfung jedes unveränderten ICs.

**USB-Werkstattbetrieb:** Die Vorgabe bleibt Start aller eingebauten Boards ohne zusätzliche Front-/Hub-Verbraucher. D4 führt nach wie vor von USBC_VBUS nach KL30_IN. Ob nach Diode, Schalter und Leitungen die lokalen TPS54302-Schienen zuverlässig starten, ist weiterhin nicht gemessen; die frühere Frage nach Spannungsreserve bleibt getrennt vom korrigierten Speisepfad bestehen. Es wird keine Versorgung voller externer Schnellladelasten vorausgesetzt.

**Grenzen:** Keine physische Inbetriebnahme, vollständige Systememulation, Gerber-/RF-/EMV-/Thermikfreigabe oder komplette Gehäuse-Bewegungsprüfung. Projektdateien wurden nicht verändert. Dieser Bericht ergänzt den bisherigen Stand; ersetzte Bauteile werden nicht nach ihren entfernten Pinplänen weiter beanstandet.

Begleitdateien: [S31-GPIO-Arbeitsliste](/Users/schmidtm/Documents/Codex/2026-11-14/ka/outputs/OpenMotorBridge_S31_GPIO_Abgleich_c347f76.tsv), [Prüfevidenz](/Users/schmidtm/Documents/Codex/2026-11-14/ka/outputs/OpenMotorBridge_Pruefevidenz_c347f76.json), [Platineninventar](/Users/schmidtm/Documents/Codex/2026-11-14/ka/outputs/OpenMotorBridge_Platineninventar_c347f76.json), [KiCad-Rohreports](/Users/schmidtm/Documents/Codex/2026-11-14/ka/outputs/OpenMotorBridge_KiCad_Prueflauf_c347f76.zip), [Buildprotokolle](/Users/schmidtm/Documents/Codex/2026-11-14/ka/outputs/OpenMotorBridge_Buildversuche_c347f76.zip).
