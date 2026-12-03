# 04 - LoRa 868/869 MHz Schwarm-Backbone, Link-State-Bridging & Zero-Touch Gruppen-Lifecycle

Dieses Dokument spezifiziert das fahrzeugübergreifende Weitbereichs- und Schwarm-Backbone der OpenMotorBridge v10.0 Standardized Node Architecture: das **ETSI-/BAKOM-konforme 4-Kanal LoRa 868/869 MHz Funknetzwerk** (SSOT: [`data/lora_rf_plan.json`](../../data/lora_rf_plan.json)), das **Per-Device AES-128-GCM / HKDF / BLE-ECDH Schlüsselmodell**, das **einheitliche `0xAB`-Paketformat**, den **Zero-Touch Gruppen-Lifecycle**, den **schleifenfreien Link-State Audio Bridging Graph** sowie die taktische **LoRa Voice Fallback Engine** bei Kolonnensplits.

> [!NOTE]
> * Das optionale **OpenMotorMesh 2.4 GHz HD-Audio Kassetten-Modul** (UCS-kompatibles OEM-Modul mit eigenem Mesh 3.0 / ESP-NOW) wird ausführlich im eigenständigen Dokument [04b - OMM 2.4 GHz Intercom & OEM-Kassette](04b_omm_intercom_module.md) beschrieben.
> * Die Sensorfusion der Koppelnavigation (**Automotive Dead Reckoning - ADR**), u-blox SAM-M10Q Multi-GNSS, IMU-Neigungsmessung und Actioncam-Zeitsynchronisation werden im Dokument [06 - Telemetrie, Sensorfusion, Blackbox & WebDAV](06_telemetry_blackbox_webdav.md) behandelt.

---

## 1. 4-Kanal LoRa 868/869 MHz Frequenz-, Krypto- & Spektrums-Architektur

Zur strikten Trennung von offenem Gruppen-Rendezvous, verschlüsseltem Schwarmdatenaustausch, Smart-Home-/Keyfob-Sicherheit (inkl. Waveshare-USB-Dongle-Kompatibilität) und legalem High-Power Voice-Fallback arbeitet das Semtech SX1262 LoRa-Subsystem auf der Zentralbox (`PCBA 01`, 32 MHz TCXO @ 1,8 V) auf **vier logisch und frequenzmäßig komplett getrennten Kanälen** im europäischen 868/869-MHz-SRD-Band (CEPT ERC Rec 70-03 Annex 1 / ETSI EN 300 220 / BAKOM):

```
+---------------------------------------------------------------------------------------------+
|                   4-KANAL LORA 868/869 MHz SPEKTRUMS-ARCHITEKTUR (SSOT v2)                  |
+---------------------------------------------------------------------------------------------+
|                                                                                             |
|  KANAL 1: 868.200 MHz (SF7 / BW 125 kHz / CR 4/5 / +14 dBm / 1% DC / OFFEN)                |
|  * STRIKT NUR Gruppen-Ankündigung (ohne GPS/Telemetrie/Voice!)                              |
|  * Ephemerer X25519 ECDH-Schlüsselaustausch zur Zuweisung privater Gruppenkanäle            |
|  * Einzige bewusste Klartext-Ausnahme: Offener Sturz-/Sirenen-Notruf (eCall 0xFF)           |
|                                                                                             |
|  KANAL 2: 868.450 MHz (SF8 / BW 250 kHz / CR 4/5 / +14 dBm / 1% DC / AES-128-GCM)           |
|  * Ephemerer Gruppen-Session-Key (K_group aus CH1-ECDH)                                     |
|  * Taktische Kolonnen-Telemetrie, Relativ-Radar (0x20) & Lifecycle-Steuerung (0x22)         |
|  * Link-State Bridging Status ("First-Receiver-Wins" Arbitrierung 0x21)                     |
|                                                                                             |
|  KANAL 3: 868.000 MHz (SF9 / BW 125 kHz / CR 4/7 / +14 dBm / 1% DC / AES-128-GCM)           |
|  * Glatte Integer-MHz (Waveshare USB-TO-LoRa-HF AT+TXCH=18 kompatibel; 145 dB Link-Budget)  |
|  * Per-Device HKDF-Keys (Dev->Home) & paarweiser BLE-ECDH-Key (Bike<->Keyfob PCBA 07)       |
|  * Periodische Bewegungs-/Park-Meldungen (>= 30 s bewegt / 15-60 min geparkt),              |
|    Keyfob Arm/Disarm-Taster (0x31), Diebstahl-Alarm (0x32), Winter-/Low-Batt-Health (0x33)  |
|                                                                                             |
|  KANAL 4: 869.525 MHz (SF7 / BW 250 kHz / CR 4/5 / +22 dBm / 10% DC / AES-128-GCM)          |
|  * Subband h1.6 / g3 (869.400-869.650 MHz): EU/CH-legal bis +27 dBm (500 mW) & 10% DC!      |
|  * Ephemerer Gruppen-Session-Key (K_group)                                                  |
|  * Diskrete Codec2 PTT-Sprachbursts (0x40, 2x<=243 B SX1262-Fragmente) & Split-Rescue (0x41)|
+---------------------------------------------------------------------------------------------+
```

### 1.1 HF-Parameter & ETSI-/BAKOM-Konformität

Alle vier Kanäle nutzen die hardwareseitige **16-Bit-LoRa-CRC des SX1262 (`CrcOn = 0x01`)**, Explicit Header, `SyncWord = 0x1424` (Private Network) und **keine** redundante Software-CRC im Payload.

| Kanal | Frequenz & belegtes Band | Subband (ERC 70-03) | TX Max / DC | SF / BW / CR | Preamble | Schutz | Typ. Airtime |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **CH 1 (Discovery)** | **`868.200 MHz`**<br>`868.138–868.263` | `h1.4` (`868.0–868.6`) | `+14 dBm` / `1 %` | `SF7 / 125 kHz / CR 4/5` | 8 | **Offen** *(nur Announce, ECDH, eCall)* | `67–118 ms` |
| **CH 2 (Group Data)** | **`868.450 MHz`**<br>`868.325–868.575` | `h1.4` (`868.0–868.6`) | `+14 dBm` / `1 %` | `SF8 / 250 kHz / CR 4/5` | 8 | **AES-128-GCM** *(K_group)* | `37–45 ms` |
| **CH 3 (Home & Fob)** | **`868.000 MHz`**<br>`867.938–868.063` | `h1.3/h1.4` (`AT+TXCH=18`) | `+14 dBm` / `1 %` | `SF9 / 125 kHz / CR 4/7` | 12 | **AES-128-GCM** *(HKDF / BLE-ECDH)* | `243–300 ms` |
| **CH 4 (Voice & Split)** | **`869.525 MHz`**<br>`869.400–869.650` | **`h1.6 / g3`** (`869.40–869.65`) | **`+22 dBm` / `10 %`** | `SF7 / 250 kHz / CR 4/5` | 8 | **AES-128-GCM** *(K_group)* | `31 ms` *(Split)*<br>`185 ms/Frag` *(Voice)* |

> [!IMPORTANT]
> * **Guard-Bands ohne Überlappung:** Zwischen CH 3 (`868.000`) und CH 1 (`868.200`) liegen **`75,0 kHz`**, zwischen CH 1 (`868.200`) und CH 2 (`868.450`) **`62,5 kHz`**, und zur oberen Bandkante `868.600 MHz` **`25,0 kHz`**.
> * **Subband `h1.6` (`869.400–869.650 MHz`):** Gemäß CEPT ERC Rec 70-03 Annex 1 darf das gesamte `250 kHz`-Fenster als ein einzelner Wideband-Kanal (`BW 250 kHz`) mit bis zu **`+27 dBm` (500 mW ERP)** und **`10 %` Duty Cycle (`360 s/h`)** betrieben werden. Damit sind `+22 dBm` des SX1262 auf Kanal 4 zu 100 % EU-/CH-legal und vollständig vom `1 %`-Duty-Cycle-Budget von `h1.4` entkoppelt.
> * **Kanal 3 Duty Cycle & Waveshare-Kompatibilität:** Bei `28 Bytes` Wire-Größe beträgt die Airtime bei `SF9 / BW 125 kHz / CR 4/7` exakt **`300,0 ms`**. Das `1 %`-Limit (`36 s/h`) erlaubt damit bis zu **120 Pakete/Stunde** (`≥ 30 s` Intervall in Bewegung, `15–60 min` geparkt, plus sofortige Events für Low-Battery Dying Gasp und Bewegungs-/Diebstahl-Alarm).

### 1.2 Per-Device Schlüsselmodell (HKDF + BLE-ECDH) & TX/RX-Key-Routing

Ein gemeinsamer Haushalts-Key über alle Geräte ist unzulässig, da ein verlorener oder ausgelesener Keyfob (`PCBA 07`) bzw. Wishmesh-Tag sonst sämtliche Fahrzeuge und Tags kompromittieren würde. Gleichzeitig vermeidet OMB jegliches manuelle Hex-Key-Kopieren:

1. **Smart-Home-Container (`HOME_MASTER_KEY` + HKDF-SHA256):**
   * Im Waveshare-/Home-Assistant-Container liegt genau **ein** einmalig auto-generierter `HOME_MASTER_KEY` (256-Bit), der den Container **niemals** verlässt.
   * Jedes Gerät (Bike, Fob, Wishmesh-Tag) erhält beim Einmal-Anlernen eine zufällige 16-Bit-`key_id` und **nur** seinen abgeleiteten 128-Bit-Einzelkey `K_dev_home = HKDF-SHA256(HOME_MASTER_KEY, info="omb-ch3-home", salt=key_id_le)[0..15]`.
   * Der Container pflegt **keine** Einzel-Key-Liste, sondern leitet `K_dev_home` beim Empfang in `O(1)` aus `key_id` ab und prüft lediglich eine kleine `revoked_key_ids`-Sperrliste. Ein verlorener Keyfob wird mit einem Klick widerrufen; andere Geräte bleiben zu 100 % isoliert.
2. **Direktlink Bike ↔ Keyfob (`K_omb_fob` via BLE-ECDH — 100 % Smart-Home-unabhängig):**
   * Beim einmaligen BLE-Pairing handeln `PCBA 01` und `PCBA 07` per X25519 ECDH automatisch einen eigenen paarweisen 128-Bit-Key `K_omb_fob` (+ zufällige `key_id`) aus (bis zu 4 Fobs pro Bike, einzeln widerrufbar — funktioniert komplett ohne Smart Home).
3. **Backend-agnostisches 18-Byte BLE-GATT Provisioning (`OmbHomeKeyProvision_t`):**
   * OMB (`PCBA 01`), Smart-Keyfob (`PCBA 07`) und Wishmesh-Tags stellen im aktiven Pairing-/Config-Modus exakt **eine** standardisierte 18-Byte-BLE-GATT-Charakteristik (`key_id[2]` + `aes128_key[16]`) bereit:
     * **Smartphone Proxy-Peering (Custom Smart-Home-App):** Handy am Motorrad (WLAN/Mobilfunk zum Raspi + BLE zu OMB) holt `(key_id, K_dev_home)` vom Raspi und schreibt die 18 Bytes direkt per BLE-GATT ins Bike — 1 Klick, kein Motorrad im Wohnzimmer.
     * **QR / OMB PWA / WebUSB:** Jedes andere Smart-Home-Backend (Home Assistant, CLI, Node-RED) liefert dieselben 18 Bytes über QR-Code oder Web-API an exakt dieselbe Schnittstelle.
     * **Wishmesh-Tags:** Aktivieren BLE nur kurz beim Erststart/Tastendruck fürs Provisioning (per Raspi-BLE oder Handy-App), speichern `(key_id, K_tag_home)` im Flash und schalten BLE anschließend dauerhaft aus (0 µA BLE-Strom).
4. **Richtungs-Bit `dir` (Schutz vor Reflection-Attacken & Nonce-Kollision):**
   * Das `dir`-Bit in `chan_flags` (Bit 5) ist Teil von **AAD** *und* der **12-Byte AES-GCM-IV** (`key_id[2] || chan_flags[1] || 0x00 || epoch_or_0[4] || frame_cnt[4]`). `frame_cnt` wird per NVS-Checkpoint persistiert (kein GCM-Nonce-Reuse nach Reboot).

| Sender | Aktion / Pakettyp | Logisches Ziel | Key-Slot & `key_id` | `dir`-Bit | Empfänger-Prüfung (RX) |
| :--- | :--- | :--- | :--- | :---: | :--- |
| **Fob (`PCBA 07`)** | Taster 1/2: `ARM`, `DISARM`, `ALARM_ACK`, `FIND_BIKE` (`0x31`) | `TARGET_BIKE` | `K_omb_fob` (`KID_OMB_FOB`) | `0` | `PCBA 01` prüft `paired_fobs[key_id]`, `dir==0`, `frame_cnt > last` |
| **Fob (`PCBA 07`)** | Status / Low-Batt Dying Gasp / SOS (`0x30`) | `TARGET_HOME` | `K_fob_home` (`KID_FOB_HOME`) | `0` | Container prüft `!revoked`, `dir==0`, `HKDF(MASTER, key_id)` |
| **Bike (`PCBA 01`)** | Periodischer Beacon (`0x30`), Winter-Health (`0x33`) | `TARGET_HOME` | `K_omb_home` (`KID_OMB_HOME`) | `0` | Container prüft `!revoked`, `dir==0`, `HKDF(MASTER, key_id)` |
| **Bike (`PCBA 01`)** | `ARM/DISARM`-Quittung (`0x31`) | `TARGET_FOB[i]` | `K_omb_fob[i]` (`KID_OMB_FOB[i]`) | `1` | `PCBA 07` prüft `key_id==KID_OMB_FOB`, `dir==1`, `frame_cnt > last` |
| **Bike (`PCBA 01`)** | Diebstahl-/Bewegungs-Alarm (`0x32`) | `TARGET_FOB[i]` **+** `TARGET_HOME` | 1× `K_omb_fob[i]` (`dir=1`) + 1× `K_omb_home` (`dir=0`) | `1` / `0` | Fob vibriert direkt **und** Home Assistant alarmiert parallel |
| **Bike (`PCBA 01`)** | Konvoi-Radar / FRW (`0x20–0x22`) & Voice / Split (`0x40–0x41`) | `TARGET_GROUP` | `K_group` (`KID_GROUP`) | `0` | Konvoi-Bikes prüfen aktive `group_id` & `K_group` |
| **Wishmesh Tag** | Periodischer Status / Low-Batt (`0x30`) | `TARGET_HOME` | `K_tag_home` (`KID_TAG_HOME`) | `0` | Container prüft `!revoked`, `dir==0`, `HKDF(MASTER, key_id)` |

---

## 2. Hierarchischer Zero-Touch Gruppen-Lifecycle: Micro-Cluster, Macro-Merge & Gestaffelte Dispersion

Ein fundamentaler Schwachpunkt bisheriger Motorrad-Funksysteme ist das manuelle Koppeln am Start: Fahrer müssen Knöpfe drücken, Apps synchronisieren oder QR-Codes scannen. OpenMotorBridge führt einen **vollkommen berührungslosen (Zero-Touch), hierarchischen Gruppen-Lifecycle** ein, der reale Ausfahrts-Szenarien vom heimatlichen Start über die Großgruppe bis zum gemeinsamen Heimweg lückenlos abbildet:

```
+-----------------------------------------------------------------------------------------+
|                  HIERARCHISCHER ZERO-TOUCH GRUPPEN-LIFECYCLE                            |
+-----------------------------------------------------------------------------------------+
|                                                                                         |
|  [ 1. HEIM-SETUP / VERTEILTER START ]   Feste Buddies / Familie starten im Nahbereich   |
|                                         -> Sofortiges autarkes MICRO-CLUSTER (FOB-Kanal)|
|                                         (Ungestoerte Fahrt zum grossen Treffpunkt)      |
|             |                                                                           |
|             v                                                                           |
|  [ 2. MACRO-MERGE AM TREFFPUNKT ]       Versammlung mehrerer Micro-Cluster & Solofahrer |
|                                         Stillstand (v = 0 km/h, Radius < 40 m)          |
|                                         Gestaffelter Wiederanfahr-Puffer (60-120 s)     |
|             |                           -> Uebergeordneter MACRO-CLUSTER AES-128-GCM Key|
|             v                           (Micro-Cluster bleibt als Sub-Layer intakt!)    |
|                                                                                         |
|  [ 3. TOUR / MULTI-ROUTE CHECK ]        Heading-Lernphase: Automatische Aufteilung bei  |
|                                         unterschiedlichen Zielen (Cruiser vs. Heizer)   |
|             |                                                                           |
|       +-----+-------------------------+                                                 |
|       v                               v                                                 |
|  [ 4. KAFFEEPAUSE (GROUP_PAUSED) ]   [ 5. IN-FLIGHT FLYBY / DOUBT-TIMER ]               |
|  * Stillstand & Motor AUS            * Rollender Beitritt unterwegs (< 50 m Vektor)     |
|  * 30-60 min Deep-Sleep NVRAM        * Zweifel-Frist bei verpasstem Abzweig (15-30 s)   |
|  * Nahtlose Rekonstitution < 50 ms                                                      |
|             |                                                                           |
|             v                                                                           |
|  [ 6. END-OF-TRIP DISPERSION ]       Abschluss-Parkplatz: PRE_DISPERSE bei Stillstand   |
|                                      Auseinanderfahren beendet Macro-Session schweigend |
|             |                                                                           |
|             v                                                                           |
|  [ 7. HEIMWEG IM MICRO-CLUSTER ]     Unterliegende Micro-Gruppe (Familie / Buddies)     |
|                                      bleibt automatisch aktiv fuer den Heimweg!         |
+-----------------------------------------------------------------------------------------+
```

### 2.1 Stufe 1: Verteilter Start & Autarkes Micro-Cluster (Heim-Setup / Buddy-Gruppe)
In der Praxis starten eng verbundene Fahrer (z. B. Familie, Partner auf zwei Bikes oder enge Freunde aus demselben Ort) nicht erst am Großgruppen-Treffpunkt, sondern bereits zu Hause:
* **Zeitlich-räumliches Gleitfenster (Home-Start-Toleranz):** Starten zwei oder mehr OMB-Bikes im heimatlichen Nahbereich ($d < 500\,\text{m}$) innerhalb eines 15-Minuten-Zeitfensters (oder sind über denselben Smart-Keyfob-FOB-Kanal gekoppelt), schließen sie sich **sofort und vollautomatisch zu einem autarken Micro-Cluster** zusammen.
* **Ungestörte Anfahrt:** Auf der 20- bis 45-minütigen Fahrt zum eigentlichen Haupttreffpunkt läuft die Sprachkommunikation und das Routing über diesen privaten Micro-Kanal - vollkommen ohne manuelle Konfiguration.

### 2.2 Stufe 2: Macro-Merge am Sammel-Treffpunkt (Stillstands-Erkennung & Wiederanfahr-Puffer)
Am offiziellen Treffpunkt (z. B. Autobahnraststätte, Tankstelle oder Passfuß) treffen verschiedene Micro-Cluster sowie Solofahrer ein:
1. **Stillstands-Cluster ($v = 0\,\text{km/h}$ & Radius $< 40\,\text{m}$):** Alle eintreffenden Nodes erkennen die Sammelphase und schalten in den Zustand `PRE_MERGE_DISCOVERY`. Auf Kanal 1 tauschen sie diskrete Discovery-Beacons aus.
2. **Gestaffelter Wiederanfahr-Puffer (Konvoi-Toleranz):**
   * Beim Losfahren einer 10- bis 20-köpfigen Gruppe rollen die Motorräder nie exakt zeitgleich an, sondern ziehen sich an Ampeln, Tankstellenausfahrten und Kreuzungen über 60 bis 120 Sekunden auseinander.
   * Der Algorithmus wertet die Beschleunigung und das Heading mit einem dynamischen Toleranzpuffer aus.
3. **Generierung des übergeordneten Macro-Cluster AES-128-GCM Keys (`K_group`):**
   * Sobald die Kolonne in dieselbe Ausfahrtsachse eingeschwenkt ist ($\Delta\text{Heading} < 30^\circ$, $v > 25\,\text{km/h}$ über $90\,\text{s}$), generiert der temporäre Leader (geringste MAC / höchster Capability-Score) einen gemeinsamen **128-Bit AES-GCM Großgruppen-Session-Key (`K_group`)** und verteilt diesen über X25519 ECDH (`0x11` / `0x12`) verschlüsselt an alle Teilnehmer.
4. **Zwei-Ebenen-Routing (Dual-Layer Topology):**
   * **Macro-Layer (Großgruppe):** Standard für Kolonnenfunk, Gruppenwarnungen, Radar-Gefahrenmeldungen und DLE-Mesh-Routing.
   * **Micro-Layer (Buddy-Subgruppe):** Bleibt im Hintergrund als persistent hinterlegter Direktkanal aktiv (z. B. umschaltbar per Doppel-PTT).

### 2.3 Stufe 3: Multi-Route-Start & Richtungsspezifische Sub-Groups
Treffen sich am selben beliebten Startpunkt mehrere Gruppen mit unterschiedlichen Zielen (z. B. entspannte Cruiser vs. sportliche Pässe-Fahrer):
* In den ersten 3 Fahrminuten überwacht die Firmware die Fahrtrichtungsvektoren (**Heading-Lernphase**).
* Biegt ein Teil der Motorräder nach Norden und der andere nach Süden ab, teilt sich das System **vollautomatisch und schleifenfrei in zwei autonome Sub-Gruppen** mit jeweils eigenen Session-Keys auf. Es wird kein Fehlalarm generiert.

### 2.4 Stufe 4: Tankstellen- & Kaffeepausen-Schutz (Context-Aware `GROUP_PAUSED` & 60-Minuten NVS/RTC-Persistenz)
Bei Raststopps während der Tour darf die Gruppe weder zerfallen noch die Starterbatterie belasten:
* **Stillstands-Erkennung:** Fallen alle Nodes auf $0\,\text{km/h}$ in einem Radius $< 30\,\text{m}$ zusammen, wechselt das System in den Modus `GROUP_PAUSED`.
* **Immunität gegen Bewegungs-Fehlalarme:** Bewegt sich ein Fahrer kurz zur Luftdrucksäule oder zum Parkstreifen, ignoriert der Split-Algorithmus diese Bewegung vollständig.
* **15-Minuten aktiver Nachlauf & 60-Minuten NVS/RTC-Persistenz:** Nach 15 Minuten (`900 s`) Motorstillstand wechselt die Zentralbox in den Deep Sleep mit SX1262 CH3 Sentry (`< 1,2 mA` gesamt / `< 150 µA` MCU). Der vollständige Gruppenstatus (`K_group` AES-128-GCM Session-Key, Node-Table, Rollen) bleibt für 60 Minuten im RTC-RAM und NVS gesichert.
* Beim Wiedereinschalten innerhalb von 60 Minuten ist das Gesamtsystem in $< 50\,\text{ms}$ ohne erneuten Handshake sofort wieder sprechbereit.

### 2.5 Stufe 5: In-Flight Join & Proximity-Flyby (Unterwegs-Treffpunkt)
Trifft ein Fahrer erst während der Tour auf den Konvoi (Aufgabeln an einer Raststätte oder Flyby auf der Bundesstraße):
* **Proximity-Flyby Kriterien:**
  1. Annäherung auf Distanz $d < 50\,\text{m}$.
  2. Synchronisierte Geschwindigkeit: $\Delta v < 15\,\text{km/h}$.
  3. Kursgleiche Fahrt: $\Delta\text{Heading} < 20^\circ$ über ein Beobachtungsfenster von mindestens **$30\,\text{Sekunden}$**.
* **One-Click Bestätigung (Anti-TTS):** Nach Erfüllung signalisieren ein diskreter lokaler Zweiklang-Gong im eigenen Helm, ein Keyfob-Haptik-Impuls sowie ein HUD/PWA-Banner den neuen Teilnehmer in Reichweite. Ein einfacher Druck auf die Lenker-PTT bestätigt den Beitritt; der `K_group` Session-Key wird per ECDH in $< 200\,\text{ms}$ übertragen.

### 2.6 Stufe 6: Gestaffeltes Auschecken (End-of-Trip Dispersion) & Re-Aktivierung des Micro-Clusters
Das offizielle Ende einer Ausfahrt verlangt ein sauberes und lautloses Auflösen der Großgruppe, ohne die Teilnehmer für den Heimweg abzuschneiden:
1. **End-of-Trip Stillstand (`PRE_DISPERSE`):**
   * Am finalen Sammelpunkt (z. B. Parkplatz am Tour-Ende) schalten alle Fahrer die Motoren ab ($v = 0\,\text{km/h}$, IMU-Ruhe, KL15 AUS). Nach 5 Minuten Stillstand wechselt die State Machine in den Zustand `PRE_DISPERSE`.
2. **Lautloses Macro-Disperse:**
   * Verabschieden sich die Teilnehmer und fahren in unterschiedliche Himmelsrichtungen auseinander, erkennt das System die winkelmäßige Auffächerung.
   * Die **Macro-Session schließt sich vollkommen schweigend**; es werden keine Abreiß- oder Notfallalarme ausgelöst.
3. **Automatischer Erhalt des Micro-Clusters (Der Heimweg-Vorteil):**
   * Während die Großgruppe beendet ist, **bleibt das ursprüngliche Micro-Cluster (die Familie / Buddies aus Stufe 1) zu 100 % aktiv und wird automatisch wieder als primärer Kommunikationskanal geschaltet!**
   * Die Buddies können auf dem gesamten Rückweg nach Hause ungestört miteinander sprechen, bis jeder das heimatliche Ziel erreicht hat - ohne dass jemals ein Knopf gedrückt werden musste.

### 2.7 Stufe 7: Der "Doubt-Timer" bei verpasstem Abzweig vs. Geplante Routen-Trennung
* Weicht ein Fahrer unerwartet vom Kurs der Kolonne ab (z. B. Autobahnausfahrt verpasst):
* **Start des Doubt-Timers ($15\dots 30\,\text{Sekunden}$):** Das System stuft den Fahrer temporär in den Zustand `DOUBT_SPLIT` ein.
* **Szenario A (Verpasster Abzweig):** Hält der Fahrer nach wenigen Sekunden an oder sucht die Anschlussstelle, bleibt der Split-Status scharf und signalisiert diskret per lokalem Zweiklang-Gong, Keyfob-Haptik und HUD/PWA-Banner (*„Möglicher Kursverlust / Split“*, Anti-TTS) vor Eskalation auf CH4 (`0x41`).
* **Szenario B (Geplante Trennung):** Fährt der Fahrer mit hoher Reisegeschwindigkeit zügig auf der neuen Route weiter, deklariert das System nach Ablauf des Timers das reguläre Verlassen (`GRACEFUL_LEAVE`).

### 2.8 Assistenz-Grundsatz: Diskrete Signalisierung (Human-in-the-Loop) statt Audio-Paternalismus
Im Einklang mit dem architektonischen Leitmotiv (*"Den Lead unterstützen, nicht ersetzen"*, siehe [Kapitel 01](01_system_architecture.md)) verzichtet OpenMotorBridge auf bevormundende Eingriffe in die Gruppenkommunikation:

1. **Heterogene Gruppen & Taktische Anker-Platzierung:**
   * In gemischten Ausfahrten nutzen oft nur 2 bis 3 Motorräder eine OpenMotorBridge (z. B. Lead-Anchor an der Spitze, Mid-Bridge in der Mitte, Sweep-Anchor am Schluss), während die übrigen 10 Teilnehmer reine Fremd-Headsets (Sena oder Cardo) ohne LoRa oder Telemetrie fahren.
   * Oft ist nicht einmal garantiert, dass der vorderste OMB-Fahrer der eigentliche Tourguide ist (der Guide kann z. B. ein reiner Sena-Fahrer an Position 1 sein).
2. **Strikter Verzicht auf ungefragte Roboter-Durchsagen:**
   * Das System unterlässt jegliche automatische Einspeisung synthetisierter TTS-Sprachansagen in das fremde Gruppenmesh. Eine unvermittelt einsetzende Computerstimme (*"Achtung Guide: Konvoi abgerissen!"*) stört die Konzentration, wirkt im fremden Funkkanal peinlich und widerspricht dem Respekt vor menschlicher Führung.
3. **Diskrete, private Signalisierung:**
   * Detektiert der stochastische Riss-Score einen Abriss oder liegt ein technisches Problem vor, erfolgt die Benachrichtigung **ausschließlich an die OMB-Fahrer**:
     * **Haptisch:** Spezifisches Vibrationsmuster am Smart-Keyfob (`PCBA 07`) in der Jackentasche.
     * **Akustisch (Local Only):** Dezenter Zweiklang-Gong ausschließlich im eigenen Helm - niemals im Gruppen-Mesh.
     * **Optisch:** Cockpit-HUD in der PWA oder kurzes Doppelblinken der Spiegel-Warn-LEDs.
4. **Menschliche Souveränität & eigene Stimme:**
   * Der OMB-Fahrer spürt/sieht das Signal, prüft kurz Rückspiegel oder Cockpit und entscheidet selbst:
     * *"Betrifft das mich selbst?"* (Bin ich zu weit zurückgefallen?) -> Eigene Fahrweise anpassen.
     * *"Fehlt jemand hinter mir?"* -> Bei Bedarf drückt der Fahrer kurz PTT und informiert den Guide mit seiner eigenen, natürlichen Stimme über Intercom (*"Du, Klaus, nimm mal kurz raus, hinten an der Ampel sind zwei hängengeblieben"*).
   * Die Technik dient als diskreter, feinfühliger Co-Pilot, der die menschliche Urteilskraft stärkt, anstatt sie zu ersetzen.

---

## 3. Schleifenfreier Link-State Audio Bridging Graph

Sind in einer Gruppe unterschiedliche Headset-Ökosysteme vertreten (z. B. Fahrer A mit Sena Mesh 3.0, Fahrer B mit Cardo DMC, Fahrer C mit beiden Systemen im Bike), darf **keine unkontrollierte Echo-Schleife (Feedback Loop)** entstehen:

```
                  SCHLEIFENFREIER AUDIO-ÜBERGANGSGRAF
                  
  [ FAHRER 1 (SENA) ] <-- Sena Mesh --> [ OMB NODE A (Sena + Cardo) ]
                                                   |
                                                   | Übersetzung: Sena -> Cardo
                                                   v
  [ FAHRER 2 (CARDO) ] <-- Cardo DMC --> [ OMB NODE B (Sena + Cardo) ]
            |                                      |
            +----------- BLOCKIERT! ---------------+
            (Node B erkennt via LoRa: Node A übersetzt bereits!
             Keine Rückübersetzung Cardo -> Sena -> Null Echo!)
```

### 3.1 Entkopplung vom klassischen DLE & Precomputed Routing Matrizen
* In der v10.0 Architektur ist das **OMM Universal Tri-Band Modul (`PCBA 09/10`)** (2.4 GHz HD-Mesh, BT-Bridge & 446 MHz PMR/DMR) ein optionales Kassetten-Modul für Bucht 1 oder Bucht 2 (`PCBA 03`). Die Brücken-Entscheidung darf daher **nicht von einem zentralen OMM-Leader abhängen**.
* Jeder Knoten ermittelt autonom seine angebundenen Kassetten-Klassen (Sena Mesh, Cardo DMC, OMM 2.4G HD-Mesh, Midland PMR446/DMR) und berechnet daraus seinen **Capability-Score**:
  $$\text{Score}_{\text{Bridge}} = S_{\text{HW\_Kombi}} + S_{\text{RSSI}} + S_{\text{PWR}} + S_{\text{HYST}}$$
* Im Speicher jedes ESP32-S31 liegt eine **offline vorberechnete Link-State Matrix**, die für jede denkbare Gruppenkonstellation vorab festlegt, welche Knoten als primäre und sekundäre Brücken fungieren.
* **Trennung von Fahrer/Sozius & Gateways:** Fahrer- und Sozius-Helme sind zu $100\,\%$ drahtlos via Bluetooth 5.1 (`Feasycom FSC-BT802`, `U13`/`U14`) direkt an der Zentralbox angebunden. Im **Private Cabin Whisper Modus** (Sozius-PTT) ist die Sprache des Sozius strikt lokal gebunden (nur Fahrer-Headset) und wird unter keinen Umständen über die Brücken oder das LoRa-Netzwerk repliziert.

### 3.2 First-Receiver-Wins (FRW) Arbitrierung via LoRa
Trifft ein Sprachpaket an zwei Bikes gleichzeitig ein, die beide zwischen Sena und Cardo bzw. OMM und PMR/DMR übersetzen könnten:
1. **Erster Empfänger gewinnt:** Der Knoten, dessen Audio-Pipeline die Sprache zuerst detektiert, sendet in **$< 8\,\text{ms}$** ein kurzes Arbitrierungs-Paket auf LoRa Kanal 2:
   `LORA_PKT_BRIDGING_ACTIVE { Source: SENA, Target: CARDO, Node: 0x4A, Seq: 1042 }`
2. **Unterdrückung bei Nachbarknoten:** Alle anderen Dual-Kassetten-Bikes empfangen diesen LoRa-Hinweis und sperren ihre eigene Audio-Weiterleitung zwischen den Zielnetzen für die Dauer der Sprachaktivität ($+ 400\,\text{ms}$ Hangover-Zeit).
3. **Ergebnis:** Es übersetzt zu jedem Zeitpunkt exakt ein einziger Knoten. Doppeleinspeisungen, Phasenverzögerungen und Busüberlastungen im 5-Slot Audio-Backbone sind ausgeschlossen.

### 3.3 Do-Not-Translate (DNT) Header-Flag & Anti-Loop Schutz
* Wird ein Audiosignal von einem Netzwerk ins andere übersetzt (z. B. Sena -> Cardo), injiziert der übersetzende Knoten ein digitales Kontroll-Flag (`FLAG_DO_NOT_TRANSLATE`).
* Empfängt ein anderes OMB-Bike im Cardo-Netzwerk dieses Sprachpaket, erkennt die DSP-Pipeline anhand des DNT-Flags sofort, dass dieses Audiosignal ursprünglich aus dem Sena-Netzwerk stammt.
* **Strikte Sperre:** Eine Rückübersetzung in Richtung Sena wird hardware- und softwareseitig **hart blockiert**. Akustische Rückkopplungsschleifen (Feedback Loops) sind physikalisch unmöglich.

### 3.4 Strikte LoRa-Audio-Einweg-Regel (LoRa Voice One-Way Rule)
Das 868-MHz-Band bietet nur begrenzte Bandbreite und unterliegt gesetzlichen Duty-Cycle-Beschränkungen. Daher gilt eine unverletzliche Systemregel:
* **Über LoRa Voice Fallback wird AUSSCHLIESSLICH das Mikrofonsignal des lokalen Fahrers übertragen!**
* Funkverkehr, der aus einem lokalen 2.4-GHz-Mesh (Sena oder Cardo) empfangen wird, darf **unter keinen Umständen** in das LoRa-Netzwerk re-injiziert werden.
* Dies verhindert, dass ein einzelner entfernter Fahrer das gesamte LoRa-Band mit unkontrolliertem Gruppenlärm belegt.

---

## 4. Taktische LoRa Fallback Engine & PTT Voice Bursts (Kanal 4: 869.525 MHz)

Reißt der 2.4-GHz-Intercom-Kontakt in Gebirgspässen für länger als die $20\dots 30\,\text{s}$ des Doubt-Timers ab, schaltet das System auf **Kanal 4 (`869.525 MHz`, `SF7 / BW 250 kHz / CR 4/5`, `+22 dBm`, `10 %` DC, AES-128-GCM `K_group`)**:

```
+-----------------------------------------------------------------------------------------+
|                   LORA TACTICAL VOICE FALLBACK ENGINE (CH 4: 869.525 MHz)               |
+-----------------------------------------------------------------------------------------+
|                                                                                         |
|  [ GRUPPE ZERRISSEN ] --> Doubt-Timer abgelaufen (20..30 s)                             |
|                                  |                                                      |
|                                  v                                                      |
|  [ STUFE 1: SPLIT BEACON ]   PKT_SPLIT_RESCUE_BEACON (0x41, 30 B Wire, Airtime ~31 ms)  |
|                                  |                                                      |
|                                  v                                                      |
|  [ STUFE 2: DISKRETE WARNUNG ] Lokaler Zweiklang-Gong im eigenen Helm + Keyfob-Haptik     |
|                                + Cockpit-HUD/PWA Banner (Strikte Anti-TTS-Richtlinie!)    |
|                                  |                                                      |
|                                  v                                                      |
|  [ STUFE 3: CODEC2 PTT ]     PKT_VOICE_BURST (0x40): 3 s Sprache (450 B) in             |
|                              2x<=225 B SX1262-Fragmenten (~185 ms/Frag = ~370 ms total) |
|                              Überträgt STRIKT nur lokales Mikrofon                      |
+-----------------------------------------------------------------------------------------+
```

1. **Stufe 1 - Taktisches Split-Rescue-Paket (`0x41` auf Kanal 4, `869.525 MHz`, `+22 dBm`):**
   * Sendet verschlüsselt (`K_group`) präzise GPS-Koordinaten (SAM-M10Q), Geschwindigkeit, Kurs, Bordspannung, Abrissgrund und Abrissdauer. Wire-Größe `30 Bytes`, Airtime nur $\approx 31\,\text{ms}$ (im `10 %`-Subband `h1.6` völlig entspannt).
2. **Stufe 2 - Diskrete, private Signalisierung (Strikte Anti-TTS Human-in-the-Loop Policy):**
   * Im Einklang mit Abschnitt 2.8 verzichten die Zentralboxen vollständig auf synthetisierte Roboter-Durchsagen (kein TTS im fremden Gruppen-Mesh und kein automatischer Funk-Broadcast).
   * Stattdessen erhalten OMB-Fahrer ein diskretes dreistufiges Signal: **lokaler Zweiklang-Gong ausschließlich im eigenen Helm**, spezifisches **Haptik-Muster am Smart-Keyfob (`PCBA 07`)** sowie ein **Cockpit-HUD / PWA Warnbanner** mit Distanz, Richtung und Fahrzeugstatus (*z. B. „Michael · 1,8 km zurück · Fahrzeug steht“*). Der Fahrer entscheidet souverän selbst und informiert die Gruppe bei Bedarf mit eigener Stimme per PTT.
3. **Stufe 3 - Diskrete PTT-Sprachbursts via Codec2 (1200 bps) / Opus (6 kbps) (`0x40` auf Kanal 4):**
   * Benötigt der isolierte Fahrer Hilfe, hält er die Lenker-PTT gedrückt (kein kontinuierlicher Sprach-Stream!).
   * Der ESP32-S31 komprimiert 3 Sekunden Sprache in `450 Bytes` Codec2 und zerlegt diese sauber in **2 SX1262-FIFO-konforme Fragmente** à max. `225 Bytes` Audio (`243 Bytes` Wire-Größe `< 255 B` SX1262-FIFO-Limit).
   * Die Übertragung dauert ca. `185 ms` pro Fragment (`~370 ms` gesamt) bei legalen `+22 dBm` und `10 %` Duty Cycle (`360 s/h` → > 950 Sprachbursts pro Stunde) mit $1\dots 15\,\text{km}$ Reichweite durch Bergmassive hindurch.

---

## 5. Einheitliches binäres LoRa-v2-Paketformat (`magic = 0xAB`, alle 4 Kanäle)

Sämtliche Pakete auf **allen vier Kanälen** teilen exakt denselben byteweise gepackten (`__attribute__((packed))`, Little-Endian) **8-Byte-Basis-Header**. Es wird **keine** redundante Software-CRC im Payload mitgeführt:
* **PHY-Layer (alle 4 Kanäle):** Semtech SX1262 Hardware-16-Bit-LoRa-CRC (`CrcOn = 0x01`).
* **Krypto-Layer (CH 2, CH 3, CH 4):** 4-Byte AES-128-GCM Auth-Tag über Header (AAD) + Ciphertext.

```cpp
// Einheitlicher 8-Byte-Header auf allen 4 LoRa-Kanälen
struct __attribute__((packed)) OmbLoraHeader_t {
    uint8_t  magic_ver;     // 0xAB = OMB LoRa v2
    uint8_t  chan_flags;    // Bit 7..6: channel_id (0=CH1, 1=CH2, 2=CH3, 3=CH4)
                            // Bit 5:    dir (0=Dev->Home / Fob->Bike / Tx, 1=Bike->Fob / Reply)
                            // Bit 4:    encrypted (1=AES-128-GCM + 4B Tag; 0=nur auf CH1 erlaubt!)
                            // Bit 3..0: reserved (0)
    uint16_t key_id;        // CH3: Per-Device / Bike-Fob Key-ID | CH2/4: group_id | CH1: 0/Ziel
    uint32_t frame_cnt;     // Monotoner 32-Bit Nonce (Anti-Replay + Teil der 12-B GCM-IV)
};

// Direkt folgender Innenrahmen (bei encrypted==1 komplett AES-128-GCM verschlüsselt + 4B auth_tag):
// [ uint8_t pkt_type | uint8_t src_id | payload[M] ] (+ uint8_t auth_tag[4] wenn encrypted==1)
```

> [!IMPORTANT]
> Pakete mit `encrypted == 0` auf Kanal 2, 3 oder 4 werden vom Parser ausnahmslos verworfen. Auf Kanal 2, 3 und 4 liegen sogar `pkt_type` und `src_id` **innerhalb** des AES-128-GCM-Ciphertextes.

### 5.1 Kanal 1 — Open Discovery, ECDH & Notruf (`868.200 MHz`, `encrypted = 0`)

#### `0x10` — Gruppen-Ankündigung (`PKT_GROUP_ANNOUNCE`, 18 B Payload / 28 B Wire, ~67 ms)
Bewusst **ohne GPS, Namen oder Fahrzeugtelemetrie** — dient ausschließlich zum Auffinden und Zuordnen privater Gruppenkanäle:
```cpp
struct __attribute__((packed)) OmbGroupAnnouncePayload_t {
    uint16_t group_id;          // Ephemere 16-Bit Gruppen-ID (= key_id auf CH2/CH4)
    uint8_t  lifecycle_state;   // 0=PRE_MERGE, 1=ACTIVE_CONVOY, 2=PAUSED, 3=MICRO_CLUSTER
    uint8_t  member_count;      // Aktuelle Teilnehmerzahl (1..32)
    uint8_t  data_chan_idx;     // Privater Datenkanal-Slot (0 = Default CH2 868.450 MHz)
    uint8_t  voice_chan_idx;    // Privater Voice-Slot (0 = Default CH4 869.525 MHz)
    uint8_t  heading_div2;      // Grobe Fahrtrichtung (0..179 -> 0..358°)
    uint8_t  speed_bucket;      // 0=Stand, 1=Stadt, 2=Land, 3=Autobahn
    uint8_t  leader_cap_flags;  // Bitmaske: Sena/Cardo/OMM/PMR-Brückenfähigkeiten
    uint8_t  join_policy;       // 0=OPEN_FLYBY, 1=LEADER_CONFIRM (PTT), 2=INVITE_ONLY
    uint64_t group_nonce_hash;  // 8-Byte Session-Bindung gegen Cross-Group-Spoofing
};
```

#### `0x11` — Ephemerer X25519 ECDH-Handshake (`PKT_ECDH_HANDSHAKE`, 36–56 B Payload / 46–66 B Wire, ~90–118 ms)
```cpp
struct __attribute__((packed)) OmbEcdhHandshakePayload_t {
    uint8_t  step;              // 0=JOIN_REQ (Joiner->Leader), 1=JOIN_ACK (Leader->Joiner)
    uint8_t  target_src_id;     // Ziel-Node-ID (0xFF bei JOIN_REQ)
    uint16_t group_id;          // Ziel-group_id aus PKT_GROUP_ANNOUNCE
    uint8_t  ephem_pubkey[32];  // Ephemerer X25519 Public Key des Absenders
    uint8_t  wrapped_key[16];   // nur step=1: AES-GCM(ECDH_shared, K_group)
    uint8_t  wrap_tag[4];       // nur step=1: 4-Byte GCM Auth-Tag über wrapped_key
};
```

#### `0xFF` — Offene Notfall- & Sirenen-Ausnahme (`PKT_EMERGENCY_ECALL`, 19 B Payload / 29 B Wire, ~67 ms)
Wird im echten Crash-/Sirenen-Notfall bewusst unverschlüsselt auf CH 1 (sowie verschlüsselt an Gruppe CH 4 & Home CH 3) abgesetzt:
```cpp
struct __attribute__((packed)) OmbEmergencyEcallPayload_t {
    uint8_t  alert_subtype;     // 0x01=Sirene/Martinshorn, 0x02=Crash/eCall, 0x03=SOS
    uint64_t sender_uid;        // 64-Bit Hardware-UID
    int32_t  lat_1e7;           // Unfallort WGS84 * 1e7
    int32_t  lon_1e7;
    uint16_t valid_duration_ms; // Alarm-Gültigkeitsdauer (z. B. 10000 ms)
};
```

### 5.2 Kanal 2 — Private Konvoi-Daten & FRW (`868.450 MHz`, `encrypted = 1`, `K_group`)

#### `0x20` — Taktisches Relativ-Radar & Telemetrie (`PKT_GROUP_RADAR`, 15 B Payload / 29 B Wire, ~45 ms)
```cpp
struct __attribute__((packed)) OmbGroupRadarPayload_t {
    int32_t  lat_1e7;           // WGS84 * 1e7
    int32_t  lon_1e7;           // WGS84 * 1e7
    int16_t  altitude_m;        // Höhe über Normalnull (-500 .. +8000 m)
    uint8_t  speed_kmh;         // 0 .. 255 km/h
    uint8_t  heading_div2;      // Fahrtrichtung / 2 (0..179 -> 0..358°)
    int8_t   lean_angle_deg;    // Schräglage (-60 .. +60°)
    uint8_t  status_flags;      // Bit 0: GNSS-Lock, Bit 1: KL15, Bit 2: Split-Warn, Bit 3..7: State
    uint8_t  batt_soc_pct;      // 0..100 %
};
```

#### `0x21` — First-Receiver-Wins Audio-Arbitrierung (`PKT_FRW_BRIDGE_LOCK`, 6 B Payload / 20 B Wire, ~37 ms)
```cpp
struct __attribute__((packed)) OmbFrwBridgeLockPayload_t {
    uint8_t  source_net;        // 0=SENA, 1=CARDO, 2=OMM_24G, 3=PMR_DMR
    uint8_t  target_net;        // Zielnetz der Audio-Übersetzung
    uint8_t  bridge_state;      // 0=RELEASE, 1=ACQUIRE, 2=HOLD
    uint8_t  dnt_flags;         // Bit 0: FLAG_DO_NOT_TRANSLATE aktiv
    uint16_t lock_seq;          // Sequenznummer der Sprachphase
};
```

#### `0x22` — Gruppen-Lifecycle-Steuerung (`PKT_GROUP_CONTROL`, 6 B Payload / 20 B Wire, ~37 ms)
```cpp
struct __attribute__((packed)) OmbGroupControlPayload_t {
    uint8_t  ctrl_cmd;          // 1=PAUSED, 2=RESUME, 3=PRE_DISPERSE, 4=SPLIT_ALERT, 5=KEY_ROTATE
    uint8_t  target_node;       // 0xFF = alle, sonst betroffene Node-ID
    uint16_t param_u16;         // Sub-Group-ID oder Timeout in s
    uint16_t distance_m;        // Abrissdistanz in m bei SPLIT_ALERT
};
```

### 5.3 Kanal 3 — Private Smart Home, Smart-Keyfob & Sentry (`868.000 MHz`, `encrypted = 1`)

#### `0x30` — Periodischer Tracker-Beacon (`PKT_TRACKER_BEACON`, 14 B Payload / 28 B Wire, ~300 ms → `TARGET_HOME`)
```cpp
struct __attribute__((packed)) OmbTrackerBeaconPayload_t {
    int32_t  lat_1e5;           // WGS84 * 1e5 (~1,1 m Auflösung, 0 wenn kein Fix)
    int32_t  lon_1e5;
    uint8_t  speed_kmh;         // 0 .. 255 km/h
    uint16_t batt_mv;           // Akkuspannung in mV
    uint8_t  device_class;      // 0=WISHMESH_TAG, 1=OMB_BIKE, 2=SMART_KEYFOB
    uint8_t  state_flags;       // Bit 0: GNSS-Valid, Bit 1: Moving, Bit 2: Parked/Armed,
                                // Bit 3: Low-Batt Dying Gasp, Bit 4: KL15/Charging
    uint8_t  temp_c_offset40;   // Umgebungstemperatur + 40 (-40..+215 °C)
};
```

#### `0x31` — Smart-Keyfob Kommando & Quittung (`PKT_KEYFOB_CMD`, 6 B Payload / 20 B Wire, ~243 ms → `K_omb_fob`)
```cpp
struct __attribute__((packed)) OmbKeyfobCmdPayload_t {
    uint8_t  cmd;               // 0x01=ARM, 0x02=DISARM, 0x03=ALARM_ACK, 0x04=FIND_BIKE,
                                // 0x05=STATUS_REQ, 0x80=ACK_REPLY (dir=1 Bike->Fob)
    uint8_t  armed_state;       // 0=DISARMED, 1=ARMED, 2=ALARM_ACTIVE
    uint16_t ref_frame_cnt_lo;  // Untere 16 Bit des quittierten Kommandos
    uint8_t  bike_soc_pct;      // Bike-USV-SoC (0..100 %)
    uint8_t  fob_soc_pct;       // Keyfob-SoC (0..100 %)
};
```

#### `0x32` — Bike-Sentry Diebstahl-/Bewegungs-Alarm (`PKT_BIKE_ALARM`, 14 B Payload / 28 B Wire, ~300 ms → `TARGET_FOB` + `TARGET_HOME`)
```cpp
struct __attribute__((packed)) OmbBikeAlarmPayload_t {
    uint8_t  alarm_source;      // 0x01=BCM, 0x02=IMU_MOVE/SHOCK, 0x03=CASSETTE_THEFT, 0x04=BATT_CUT
    uint8_t  severity;          // 1=WARN, 2=CRITICAL_THEFT
    int32_t  lat_1e5;           // Letzter bekannter Parkstandort
    int32_t  lon_1e5;
    uint16_t v_kl30_mv;         // Starterbatterie mV
    uint8_t  ups_soc_pct;       // Interne USV (0..100 %)
    uint8_t  flags;             // Bit 0: Buddy-Relay, Bit 1: Sirene aktiv
};
```

#### `0x33` — Standby- & Winterlager Battery-Health (`PKT_BATTERY_HEALTH`, 10 B Payload / 24 B Wire, ~271 ms → `TARGET_HOME`)
```cpp
struct __attribute__((packed)) OmbBatteryHealthPayload_t {
    uint16_t v_kl30_mv;         // Starterbatterie Spannung in mV
    uint16_t v_ups_mv;          // Zentralbox USV LiPo Spannung in mV
    uint8_t  soc_ups_pct;       // Zentralbox USV SoC (0..100 %)
    uint8_t  soc_fob_pct;       // Letzter bekannter Keyfob SoC (0xFF = unbekannt)
    int8_t   temp_celsius;      // Umgebungstemperatur (-40 .. +85 °C)
    uint8_t  alert_flags;       // Bit 0: KL30 Warn, Bit 1: KL30 Krit, Bit 2: USV Warn,
                                // Bit 3: Fob Warn, Bit 4: Winter-Hibernate
    uint16_t sleep_interval_min;// Nächster geplanter RTC-Wakeup in Minuten
};
```

### 5.4 Kanal 4 — Private Voice Fallback & Split Rescue (`869.525 MHz`, `+22 dBm`, `encrypted = 1`, `K_group`)

#### `0x40` — Diskreter Codec2 PTT-Sprachburst (`PKT_VOICE_BURST`, 4 B Subheader + 1..225 B Audio → max. 243 B Wire, ~185 ms/Frag)
```cpp
struct __attribute__((packed)) OmbVoiceBurstHeader_t {
    uint8_t  codec_id;          // 0x01=Codec2_1200bps, 0x02=Codec2_700C, 0x03=Opus_6kbps
    uint8_t  talk_burst_id;     // Laufende ID dieser PTT-Durchsage
    uint8_t  frag_idx;          // 0-basierter Fragment-Index (0 .. frag_total-1)
    uint8_t  frag_total;        // Gesamtanzahl Fragmente (z. B. 2 für 3 s Codec2)
    // Direkt folgend: codec_data[1..225] (Länge aus SX1262 RxBufferStatus)
};
```

#### `0x41` — Langstrecken-Split-Rescue-Beacon (`PKT_SPLIT_RESCUE_BEACON`, 16 B Payload / 30 B Wire, ~31 ms)
```cpp
struct __attribute__((packed)) OmbSplitRescuePayload_t {
    int32_t  lat_1e7;           // Präzise GPS-Position des abgehängten Fahrers
    int32_t  lon_1e7;
    uint8_t  speed_kmh;         // 0 = Fahrzeug steht (für HUD/PWA-Statusanzeige)
    uint8_t  heading_div2;      // Fahrtrichtung / 2
    uint16_t v_kl30_mv;         // Bordspannung (Panne erkennbar)
    uint8_t  split_reason;      // 0=DOUBT_EXPIRED, 1=MANUAL_PTT, 2=STALLED, 3=CRASH_FOLLOWUP
    uint8_t  batt_soc_pct;      // 0..100 %
    uint16_t split_age_s;       // Sekunden seit 2.4-GHz-Abriss
};
```

---

## 6. Schnittstellen- & Querverweise

1. **OMM 2.4 GHz HD-Audio Kassetten-Modul:**  
   Die Spezifikation der 2.4-GHz-Wechselkassette für Bucht 1 oder Bucht 2, das TDMA-Superframe-Modell sowie PWA Multicast- und Verschlüsselungskanäle sind dokumentiert in [04b - OMM 2.4 GHz Intercom & OEM-Kassette](04b_omm_intercom_module.md).
2. **Koppelnavigation (ADR), IMU-Sensorfusion & Telemetrie-Blackbox:**  
   Der 15-State Error-State Kalman-Filter (ES-EKF) zur Koppelung von u-blox SAM-M10Q GNSS mit Fahrzeug-Raddrehzahl, Kurvenschräglage und Actioncam-Zeitsynchronisation ist dokumentiert in [06 - Telemetrie, Sensorfusion, Blackbox & WebDAV](06_telemetry_blackbox_webdav.md).
