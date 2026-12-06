# 06 - Telemetrie, Sensorfusion (ADR), Blackbox & WebDAV-Sync

Dieses Dokument spezifiziert das Telemetrie-, Navigations- und Speichersystem der OpenMotorBridge v10.0 Standardized Node Architecture: die hochpräzise Koppelnavigation (**Automotive Dead Reckoning - ADR**) mit 15-State Error-State Kalman-Filter (ES-EKF), den fahrzeugübergreifenden **Schwarm-Telemetrie-Austausch über LoRa Kanal 2 (`868.450 MHz`)**, die 4-Bit High-Speed SDIO-Schnittstelle, den DSGVO- und BGH-konformen Ringspeicher mit kryptographischer HMAC-SHA256-Prüfsiegel-Kette, den automatischen WebDAV-Upload sowie die framegenaue **1-PPS Actioncam-Synchronisation**.

## 1. Speicheranbindung & High-Speed SDIO (4-Bit @ 40 MHz)

* **Schnittstelle:** Nativer 4-Bit SDIO-Bus @ 40 MHz an `J2` (Push-Push MicroSD-Slot) auf `PCBA 01`, direkt angebunden an den `ESP32-S31-WROOM-1U`: **`GPIO 55` (`SD_CLK`), `GPIO 59` (`SD_CMD`), `GPIO 58` (`SD_DAT0`), `GPIO 50` (`SD_DAT1`), `GPIO 51` (`SD_DAT2`), `GPIO 52` (`SD_DAT3`)** (Rev 10.1 SSOT, synchronisiert mit [`07_pcba_hardware_architecture.md`](07_pcba_hardware_architecture.md) und [`sdio_ring_buffer.h`](../../firmware/main_controller/src/sdio_ring_buffer.h)).
* **Durchsatz:** Kontinuierliche Schreibrate $> 12\,\text{MB/s}$ (unterbrechungsfreies 10 Hz GPX-, IMU-, Schräglagen- und Audio-Telemetrie-Logging über `esp_vfs_fat_sdmmc_mount()`).
* **Dateisystem:** FAT32 mit dynamischer Sektor-Pufferung (Clustergröße 32 kB) und Echtzeit-Kapazitätsabfrage über `esp_vfs_fat_info()`.
* **Ausfallsicherheit:** Der integrierte `BQ24075` USV-Puffer garantiert selbst bei plötzlichem Bordnetzabriss das saubere Schließen (`fsync` + `sdio_track_finalize()`) der FAT-Dateitabellen ohne Datenkorruption.

---

## 2. Sensor-Fusion & Automotive Dead Reckoning (ADR Engine)

Das Telemetrie-Subsystem führt Daten des Multi-GNSS-Empfängers (**u-blox SAM-M10Q** mit integrierter $15 \times 15\,\text{mm}$ Patch-Antenne am Front-Knoten via `J12` Qwiic), der 6-Achsen-IMU (**Bosch BMI270**) auf der Zentralbox und optionaler Raddrehzahlen (über fahrzeugseitigen CAN-Bus oder ABS-Sensorpulse) in einem **15-State Error-State Extended Kalman Filter (ES-EKF)** zusammen:

```
[ u-blox SAM-M10Q GNSS (10 Hz) ] --(I2C / 4-Draht USB)--+
[ CAN-Bus Raddrehzahl / Speed ] ----(10-20 Hz)-------+-> [ 15-State Extended Kalman Filter ] --> [ MicroSD: tour.gpx ]
[ Bosch BMI270 Gyro / Accel (I2C) ] -(50-100 Hz)-----+        (Dead Reckoning Engine)            (Mit Schräglage & G-Force)
```

### 2.1 Lückenlose Tunnel-Navigation (Inertial Navigation)
Bricht der GNSS-Empfang in Tunneln, Unterführungen, dichten Waldgebieten oder engen Schluchten ab:
* Die Raddrehzahl liefert die präzise Wegstrecke ($\Delta s = v \cdot \Delta t$).
* Das Gyroskop der BMI270 IMU integriert Kurven, Richtungs- und Höhenänderungen kontinuierlich weiter.
* Der Track läuft im Tunnel ohne Einfrieren, Sprünge oder Zick-Zack-Muster nahtlos auf der Fahrbahnlinie weiter.

### 2.2 Kompensation von Multipath-Sprüngen (Felswand-Filterung bei Alpenpässen)
GNSS-Messausreißer (z. B. $40\,\text{m}$-Positionssprünge durch Signalreflexionen an steilen Felswänden in Pässen) werden vom Kalman-Filter automatisch verworfen: Die IMU meldet dem EKF, dass physikalisch keine entsprechende Querbeschleunigung stattgefunden hat, wodurch der Track auf der realen Fahrbahnlinie gehalten wird.

### 2.3 A-GPS Kaltstart-Beschleunigung & Tiefgaragen-Resilienz (COMM_67)

Nach mehrtägiger Standzeit oder beim Start in einer Tiefgarage/einem Carport benötigt ein autarker GNSS-Empfänger ohne Hilfsdaten typischerweise $28\dots 60+\,\text{Sekunden}$, um die Broadcast-Ephemeriden mit nur $50\,\text{Bit/s}$ aus den schwachen Satellitensignalen zu dekodieren (Time-To-First-Fix / TTFF).

OpenMotorBridge löst diesen Kaltstart-Flaschenhals über den intelligenten **ESP32-C5 5 GHz Wi-Fi 6 Uplink Manager** auf dem Front-Knoten (`PCBA 05`), kombiniert mit regionaler Filterung und robuster Tiefgaragen-Zustandslogik:

#### 2.3.1 Start-Szenarien & Tiefgaragen-Funkloch (Nicht-blockierendes Exponential-Backoff)
* **Kein Busy-Wait / Kein blockierendes `while(true)`:** Startet das Motorrad in einer echten Tiefgarage ohne Heim-WLAN und ohne Mobilfunknetz, fällt der E22 Uplink Manager in den Zustand `E22_STATE_OFFLINE_PROBING`.
* **Exponentielles Scan-Intervall ($2\,\text{s} \to 4\,\text{s} \to 8\,\text{s} \to 16\,\text{s} \to \max 30\,\text{s}$):** Die Netzwerksuche blockiert zu keinem Zeitpunkt den FreeRTOS-Supervisor, die Cockpit-OLEDs, das SW3526 Schnellladen oder die Lenker-PTT.
* **Mobilfunk-Verifikationsstufe (`E22_STATE_CHECKING_CELLULAR_INTERNET`):** Verbindet sich das System mit dem Smartphone-Hotspot, während sich das Smartphone noch im Funkloch der Tiefgarage befindet (WLAN aktiv, aber 0 Balken LTE/5G), wird der Uplink **nicht** voreilig als online deklariert. Ein nicht-blockierender Connectivity-Check prüft mit Backoff ($2\,\text{s} \to 4\,\text{s} \to 8\,\text{s} \to \max 20\,\text{s}$), bis beim Verlassen der Tiefgarage echte Mobilfunkdaten anliegen.
* **AssistNow Autonomous (`CFG-ANA-USE_ANA = 1`):** Für den Fall eines vollständigen Offline-Starts (weder Heim-WLAN noch Smartphone-Hotspot verfügbar) konfiguriert der Front-Knoten den u-blox SAM-M10Q per UBX-CFG-VALSET automatisch für die interne Bahnextrapolation (*AssistNow Autonomous*). Das Modul berechnet Satellitenbahnen aus zuvor empfangenen Daten für bis zu 6 Tage autark voraus – ein 3D-Fix erfolgt nach Ausfahrt ins Freie in $< 10\,\text{s}$ völlig ohne Cloud-Zugriff!

#### 2.3.2 Realer Start-Ablauf, Dynamische Hotspot-Ankündigung (COMM_69) & Hotspot-Latch
* **Dynamische Hotspot-Ankündigung via Bluetooth (COMM_69 / USB-Paket `0x1D`):**
  1. Beim Einschalten der Zündung (`KL15 ON`) koppelt sich das Smartphone automatisch per Bluetooth mit dem Front-Knoten (`U2` FSC-BT802) bzw. der Zentralbox (`U9` FSC-BT802).
  2. Die Android Companion-App (`bar.f0o.omb`) bzw. eine hinterlegte Smartphone-Routine (z. B. Samsung Modi & Routinen / Automate / Tasker) startet den mobilen WLAN-Hotspot.
  3. **Keine Namensraterei / Kein SSID-Guessing (`*iPhone*`, `*Pixel*`):** Über den bestehenden Bluetooth-Kanal (BLE GATT Characteristic bzw. FSC-BT802 SPP Bridge) sendet das Smartphone das Paket `USB_PKT_PHONE_HOTSPOT_ANNOUNCE` (`0x1D` / `UsbPhoneHotspotAnnouncePkt` mit SSID, WPA-Passphrase, `hotspot_active` und `has_cellular_data`).
  4. Der Front-Node übernimmt die Zugangsdaten unmittelbar zur Laufzeit, ohne dass der Fahrer Hotspot-Namen manuell im System hinterlegen oder nach festen SSID-Mustern suchen muss.
* **Das Problem: Smartphone Hotspot-Idle-Timeout (2 bis 5 Minuten):**
  * Android und iOS schalten den mobilen Hotspot nach $2\dots 5\,\text{Minuten}$ automatisch ab, wenn **kein** Client damit verbunden ist ("Hotspot automatisch deaktivieren, wenn keine Geräte verbunden sind").
  * Würde das Motorrad während der gesamten stationären Vorbereitungsphase (Helm aufsetzen, Jacke schließen, Handschuhe anziehen, Smartphone im Handschuhfach verstauen) ausschließlich im Heim-WLAN verbleiben und erst bei Fahrtbeginn (`speed >= 15 km/h`) umschalten, wäre der Smartphone-Hotspot wegen Inaktivität längst wieder abgeschaltet!
* **Die Lösung: Frühzeitiger Hotspot-Latch (Client-Keep-Alive):**
  1. Sobald die Zündung angeht, nutzt der Front-Knoten das Heim-WLAN für die ersten $\sim 1\dots 3\,\text{Sekunden}$, um blitzschnell das kleine A-GPS Ephemeriden-Paket ($< 8\,\text{kB}$) abzurufen.
  2. Unmittelbar nach Fertigstellung des A-GPS Downloads (bzw. spätestens nach $4\,\text{s}$ Dwell-Time) schaltet der Frontnode proaktiv auf den Smartphone-Hotspot (`m_phone_ssid`) um.
  3. **Wirkung:** Das Smartphone registriert den Frontnode als aktiven WLAN-Client ("1 Gerät verbunden"). Dadurch wird der OS-seitige Abschalt-Timer des Hotspots **sofort gestoppt und dauerhaft deaktiviert**.
  4. Der Fahrer kann sich nun beliebig lange (z. B. 5 bis 10 Minuten im Standgas / Neutral) vorbereiten, ohne dass der Hotspot ausgeht.
* **Unterbrechungsfreier Abfahrts-Handover:**
  * Sobald der Fahrer losfährt (**Gang eingelegt / kein Neutral** UND **Geschwindigkeit $\ge 15\,\text{km/h}$ für $> 3\,\text{Sekunden}$**, ODER Heim-WLAN RSSI $< -85\,\text{dBm}$), ist das System bereits fest mit dem Smartphone-Hotspot verankert.
  * Im aktiven Fahrmodus (`m_ride_in_progress = true`) wird das Suchen nach stationären Heimnetzen deaktiviert, um Signal-Bouncing an Ampeln oder bei Vorbeifahrt an Häusern auszuschließen.

* **Dormant-Sleep / Suspension bei Smartphone-Abwesenheit & Roaming-Blockade (`E22_STATE_OFFLINE_SUSPENDED`):**
  * **Szenario 1: Smartphone vergessen / Akku leer / Handy ausgeschaltet:**
    * Die Präsenzerkennung läuft primär über Bluetooth: Ist das Smartphone nicht per Bluetooth gekoppelt (`m_phone_bt_connected == false`), weiß OMB sofort, dass das Phone nicht in Reichweite ist.
    * Es macht auf einer 4-stündigen Ausfahrt **keinen Sinn**, alle 30 Sekunden das 2.4/5/6-GHz-Band abzusuchen und Akku zu verbrauchen.
    * Nach 3 erfolglosen Boot-Scans schaltet der Front-Knoten die Wi-Fi-Suche in den Ruhezustand (`E22_STATE_OFFLINE_SUSPENDED`).
    * **Aufwach-Bedingungen:** Der Manager wacht sofort auf, sobald das Smartphone per Bluetooth koppelt, oder wenn das Fahrzeug für $> 15\,\text{Sekunden}$ im Leerlauf/Neutral pausiert (z. B. Rast an einer Tankstelle, falls der Fahrer das Handy dort einschaltet).
  * **Szenario 2: Auslandstour ohne Daten-Roaming / anhaltendes Funkloch:**
    * Der Hotspot ist zwar verbunden, aber das Smartphone besitzt keine mobile Internetverbindung (z. B. Auslandstour in der Schweiz/Balkan ohne Roaming-Paket).
    * Nach 6 erfolglosen Internet-Checks ($\sim 2\,\text{Minuten}$) drosselt der Connectivity-Check auf ein **15-Minuten-Intervall**.
    * **Wirkung:** Die Wi-Fi-Verbindung zum Smartphone bleibt stabil aufrechterhalten (verhindert das Abschalten des Hotspots am Phone), aber es werden keine sinnlosen DNS-/HTTP-Pings im 30-Sekunden-Takt abgefeuert.
    * Sobald das Fahrzeug an einer Raststätte anhält ($> 15\,\text{s}$ Neutral & $0\,\text{km/h}$), wird sofort ein frischer Check ausgelöst, falls der Fahrer Roaming aktiviert hat.

#### 2.3.3 Regionale NVS-Filterung & Paced I2C-Injektion
1. **Regionaler NVS-Filter:** Aus den im Flash/NVS hinterlegten letzten gültigen Koordinaten (`lat`, `lon`) erzeugt der A-GPS Client die gezielte Abfrage-URL:
   `GetOnlineData.ashx?token=...;gnss=gps,glo,gal,bds;datatype=eph,alm,aux,pos;lat=%.4f;lon=%.4f;pacc=50000`
   Dadurch reduziert sich das Ephemeriden-Paket von $> 50\,\text{kB}$ auf **$< 8\,\text{kB}$** (nur über dem Horizont sichtbare Satelliten).
2. **Paced I2C-Injektion (128-Byte Slices mit 8 ms Pause):** Um den I2C-Eingangspuffer des u-blox SAM-M10Q am Qwiic-Port `J12` (`0x42`) bei gleichzeitig laufender 10-Hz-PVT-Navigation nicht zu überfluten, werden die empfangenen UBX-MGA-Frames in Blöcken à 128 Bytes mit einer Pacing-Verzögerung von $8\,\text{ms}$ gestreamt.
3. **Leistungsdaten:**
   * **TTFF Kaltstart:** Sinkt von $\sim 30\,\text{s}$ auf **$< 1\dots 1{,}5\,\text{s}$** (Instant-3D-Fix bei Fahrtantritt).
   * **Erfassungsempfindlichkeit:** Verbessert sich um bis zu **$+15\,\text{dB}$** (Erfassung bis $-158\,\text{dBm}$).
   * **Frische-Cache:** Gültigkeit für 4 Stunden; redundante Downloads bei kurzen Tankstopps werden unterdrückt.

---

## 3. MotoGP-Style Telemetrie & GPX 2.0 XML-Spezifikation

Jeder Wegpunkt im GPX-Datensatz wird mit $10\,\text{Hz}$ um hochpräzise Fahrdynamik-Metadaten erweitert:
* **Kurvenschräglage links/rechts (°):** $\text{Lean\_Angle} = \arctan\left(\frac{v \cdot \dot{\psi}}{g}\right)$ (separat erfasst für Links- und Rechtskurven).
* **Längs- und Querbeschleunigung (Brems- und Beschleunigungs-G-Kräfte):** Aus kalibrierten IMU-Werten ($+g$ Beschleunigung, $-g$ Bremsverzögerung).
* **Umgebungstemperatur (°C):** Hochpräzise Außentemperaturmessung über die 2-Stufen-Architektur.
* **Motordrehzahl (U/min):** Bei CAN-Bus Anbindung ausgelesene Motordrehzahl mit $10\,\text{Hz}$.
* **Bordnetz- und Batteriespannung:** Zur Diagnose von Lichtmaschine und Regler.
* **1-PPS Hardware-Zeitsynchronisation:** Mit $< 15\,\text{ns}$ Jitter für framegenaue Actioncam-Videomarker.
* **CAN-Gangstufe (`<omb:gear>`):** Eingelegter Gang (0 = Neutral, 1..6) aus CAN-Telemetrie zur Auswertung von Schaltvorgängen.
* **Funkverbindungs-QoS (`<omb:comm_tier>`):** Aktive Funkebene (`hd` = 2.4 GHz Opus HD-Voice, `lora` = 868 MHz Codec2 Fallback).

```xml
<trkpt lat="47.3769" lon="8.5417">
  <ele>408.2</ele>
  <time>2026-08-23T09:15:00.100Z</time>
  <extensions>
    <omb:telemetry>
      <omb:lean_angle>44.2</omb:lean_angle>
      <omb:speed_kmh>84.6</omb:speed_kmh>
      <omb:accel_g_lon>-0.72</omb:accel_g_lon>
      <omb:accel_g_lat>0.98</omb:accel_g_lat>
      <omb:temp>21.4</omb:temp>
      <omb:rpm>4850</omb:rpm>
      <omb:gear>4</omb:gear>
      <omb:comm_tier>hd</omb:comm_tier>
      <omb:battery_v>12.6</omb:battery_v>
      <omb:satellites>18</omb:satellites>
      <omb:hdop>0.8</omb:hdop>
    </omb:telemetry>
  </extensions>
</trkpt>
```

### 3.1 2-Stufen-Architektur für Außentemperatur-Sensorik

Um Leitungen durch den Lenkkopf zum kabellosen Frontnode strikt zu vermeiden und Fehlmessungen durch Motorwärme auszuschließen, nutzt OpenMotorBridge ein 2-Stufen-Konzept:

```
+-----------------------------------------------------------------------------+
|             2-STUFEN ARCHITEKTUR FÜR UMGEBUNGSTEMPERATUR                    |
+-----------------------------------------------------------------------------+
| STUFE 1: CAN-Bus Broadcast (BMW R1250/R1300 GS, Harley Pan America / HD-LAN) |
| * Nutzt OEM-Ansaugluft-/Außentemperatursensor des Motorrads (CAN-ID 0x2D0)   |
| * 0 zusätzliche Kabel, 0 Bauteilekosten, 100 % werkskalibriert               |
+-----------------------------------------------------------------------------+
| STUFE 2: Front-Node Kaltluft-Sensorik (Universal / CVO ST / Non-CAN)        |
| * Präzisionssensorik (TI TMP117 ±0.1°C & OPT3001 Lichtsensor an J12 Qwiic)  |
| * Montage: Im Fahrtwind-Kaltluftkanal der Verkleidung / Cockpitmaske         |
| * Thermische Entkopplung: 100 % frei von Zylinder-, Kühler- & Motorabwärme   |
| * 4-Draht Automotive-Bus durch Kabelkanal (Zero Tank-Heben!): USB (< 0.2 ms)|
+-----------------------------------------------------------------------------+
```

### 3.2 Barometrische Höhenkalibrierung (Kalman-Fusion)

Neben GNSS-Höhenmessungen erfasst der Bosch BMP390 / BMP581 Luftdrucksensor auf der Zentralbox (PCBA 01) barometrische Höhendifferenzen auf $\pm 10\,\text{cm}$ genau. Ein kontinuierlicher Abgleich im 15-State Extended Kalman Filter gegen die u-blox SAM-M10Q 3D-Fix-Koordinaten bei stabiler Fahrt kalibriert den QNH-Referenzdruck vollautomatisch - ganz ohne manuelle Höhen-Nullung durch den Fahrer.

### 3.3 Schaltvorgang-Zähler (Shift Counter) & Funk-QoS-Tracking

1. **Shift Counter State-Machine:**
   * Aus den CAN-Tags `<omb:gear>` ermittelt der Bridge-Parser Gangwechsel mit Unterscheidung in Hoch- (`shifts_up`) und Runterschalten (`shifts_down`).
   * Zur Vermeidung von Doppelzählungen bei schnellen Schaltfolgen filtert ein Hysterese-Entpreller temporäre Neutral-Zwischenschritte (`1 -> N -> 2` zählt als 1 Hochschaltvorgang).
   * Die Kennzahl `shifts_per_km` liefert einen objektiven Indikator für kurvenreiches Schalten vs. entspanntes Gleiten im höchsten Gang.

2. **Funk-QoS & LoRa-Fallback-Protokollierung:**
   * Das Intercom-Subsystem loggt jede Umschaltung von 2.4 GHz Opus HD-Voice auf 868 MHz Codec2 LoRa (`<omb:comm_tier>lora</omb:comm_tier>`).
   * Erfasst werden Verfügbarkeit in Prozent (`comm_hd_pct`), Anzahl der Rückfall-Ereignisse (`comm_lora_fallback_count`) sowie die Gesamtdauer im LoRa-Modus (`comm_lora_fallback_duration_s`).

### 3.4 Direkte Kopplung an Betriebsmodi (Zero-Overkill Scorecards)

Statt unübersichtlicher Einstellungsmenüs koppelt OpenMotorBridge die Telemetrie-Auswertung direkt an die drei existierenden Modi aus `🎛️ Audio-Routing & Betriebsmodi`:

```
+-----------------------------------------------------------------------------+
|                 TELEMETRIE-SCORECARDS NACH BETRIEBSMODUS                    |
+-----------------------------------------------------------------------------+
| MODUS 1: Single Rider Mode 🏍️ (Sportlich & Fahrdynamik)                     |
| * Schräglagen L/R, Kurvendichte (Kurven/km), Zeitanteil in Schräglage (%)    |
| * Shift Counter (Gesamt, Up/Down, Shifts/km), G-Forces, Notbremsungen, RPM  |
+-----------------------------------------------------------------------------+
| MODUS 0: Standard Mesh Bridge 👥 (Gruppe & Intercom-Verfügbarkeit)          |
| * Funk-Verfügbarkeit (% HD-Voice), LoRa-Fallbacks, Cluster-Zustellung        |
| * Kolonnen-Tempo (Ø km/h), Gesamtkurven, Bordnetz-Stabilität                 |
+-----------------------------------------------------------------------------+
| MODUS 2: Cruise Mode 🛣️ (Cruising & Tour-Komfort)                           |
| * Netto-/Pausenzeiten, Höhenprofil & Höhenmeter, Außentemperatur-Spanne     |
| * Bremsruhe (Sanfte Bremsungen), Reisetempo, Schaltkomfort-Index            |
+-----------------------------------------------------------------------------+
```

In der WebApp PWA ermöglicht der Tour Inspector über drei Pills (`[ 🏍️ Sportlich ]`, `[ 👥 Gruppe / Funk ]`, `[ 🛣️ Cruising ]`) jederzeit den sofortigen Wechsel der Scorecard-Perspektive.

### 3.5 GPS-Koexistenz & HF-Entstörung bei LoRa-Sendeimpulsen (bis +22 dBm auf CH4)

Bei maximaler LoRa-Sendeleistung — insbesondere bei `+22 dBm` (`160 mW`) auf **Kanal 4 (`869.525 MHz`, ETSI `h1.6`)** sowie `+14 dBm` auf den Kanälen 1–3 (`868.0–868.6 MHz`, ETSI `h1.4`) — besteht bei unbedachter Antennenplatzierung das Risiko einer Übersteuerung (De-Sensing) hochempfindlicher GNSS-Eingangsverstärker (1575,42 MHz). OpenMotorBridge löst dies durch eine kompromisslose HF-Architektur:
1. **Räumliche Maximal-Trennung ($> 1{,}2\,\text{m}$ Distanz):** Der Semtech SX1262 LoRa-Transceiver sitzt auf der Zentralbox (PCBA 01) unter der Sitzbank (mit Taoglas FXP895 Antenne in der Deckeltasche), während der SAM-M10Q GNSS-Empfänger ganz vorne in der Cockpitverkleidung arbeitet. Der Freiraumverlust zwischen beiden Funkstellen beträgt $> 45\,\text{dB}$.
2. **Integrierte Bandpassfilterung:** Das SAM-M10Q Modul besitzt ein integriertes SAW-Vorfilter vor dem internen rauscharmen Verstärker (LNA) mit $> 50\,\text{dB}$ Dämpfung im 868/869-MHz-Band.
3. **Inertiale EKF-Stützung:** Bei transienten LoRa-Sende-Bursts überbrückt das 15-State Kalman-Filter eventuelle kurzzeitige SNR-Einbrüche nahtlos über die IMU-Koppelnavigation (Dead Reckoning).

### 3.6 Fahrzeugübergreifender Telemetrie-Austausch über LoRa Kanal 2 (`868.450 MHz`, Schwarm-Radar)

Zur Erhöhung der Fahrsicherheit in der Gruppe tauschen alle gekoppelten Motorräder ihre fahrdynamischen Daten zyklisch über das AES-128-GCM-verschlüsselte **LoRa-Kanal-2-Netzwerk (`868.450 MHz` / `SF8` / `BW 250 kHz`, max. `+14 dBm`, `PKT_GROUP_TELEMETRY 0x20`)** aus:

```
+----------------------------------------------------------------------------------------+
|                   FAHRZEUGÜBERGREIFENDER SCHWARM-TELEMETRIE-AUSTAUSCH                  |
+----------------------------------------------------------------------------------------+
|                                                                                        |
| [ BIKE A (Führung) ] --> LoRa CH2 0x20 (32 B Wire) -----> [ BIKE B (Nachfolgend) ]     |
| * GPS-Pos (WGS84 1e7)    (Airtime ~24 ms @ 868.450 MHz)   * Relativ-Vektor berechnen   |
| * Speed: 84 km/h         (AES-128-GCM + 4 B Auth-Tag)     * Distanz: 240 m voraus      |
| * Heading: 142°                                           * Peilung: 12° rechts        |
| * Lean-Angle: 38°                                         * Anzeige im Live-Radar & HUD|
| * Gefahren-Flag: ABS / Vollbremsung (> -0.7g) ----------> * Akustische Warnung im Helm |
+----------------------------------------------------------------------------------------+
```

1. **Kompaktes CH2 Schwarm-Telemetriepaket (`0x20`):**
   * Jeder Knoten broadcastet alle 2 bis 5 Sekunden (bei Kurvenfahrt und Bremsmanövern dynamisch auf $2\,\text{Hz}$ beschleunigt) ein ultrakompaktes Paket (18 B Nutzlast / 32 B Wire inkl. `0xAB`-Header und AES-128-GCM Tag) mit Breitengrad, Längengrad, Höhe, Geschwindigkeit, Kurs, Schräglage und System-Flags.
2. **Relativ-Positionsberechnung im lokalen `ESP32-S31`:**
   * Aus den empfangenen GPS-Koordinaten berechnet der Kalman-Filter die relativen Vektoren (Entfernung $d$ in Metern und relativer Peilwinkel $\theta$ in Grad) zu allen Gruppenmitgliedern.
   * Auf dem PWA-Dashboard und im Apple CarPlay / Android Auto Display erscheint ein intuitives **taktisches Gruppenradar**, das die Position jedes Fahrers in Echtzeit visualisiert.
3. **Proaktive Gefahren- & Kollisionswarnung:**
   * Registriert die IMU eines vorausfahrenden Bikes eine Notbremsung ($a_{\text{lon}} < -0{,}7\,\text{g}$) oder ein Auslösen des ABS-Reglers, wird sofort das Notfall-Flag im Telemetriepaket gesetzt.
   * Nachfolgende Motorräder erhalten **in $< 35\,\text{ms}$** eine optische Warnung auf dem Cockpit-Display sowie einen akustischen Doppelton im Helm - lange bevor das Bremslicht hinter einer unübersichtlichen Kurve optisch sichtbar wird!

---

## 4. Track-Lifecycle & Intelligente Segmentierung

* **Auto-Start:** Startet eine neue Tour-Datei (`YYYY-MM-DD_HH-MM-SS.gpx`), sobald die Zündung (KL15) aktiv ist und sich das Motorrad länger als 10 Sekunden mit $> 5\,\text{km/h}$ bewegt.
* **Segment-Split (`<trkseg>`):** Bei Ampel- oder kurzen Tankstopps unter 15 Minuten wird die Datei nicht geschlossen, sondern ein neues Track-Segment geöffnet, um Routen-Artefakte im Stand zu eliminieren.
* **Auto-Finalisierung:** Nach 15 Minuten Dauerstillstand oder 60 Sekunden nach Zündung AUS wird die GPX-XML-Struktur sauber mit `</gpx>` abgeschlossen und für den WebDAV-Upload markiert.

---

## 5. Ringspeicher & BGH-Konformität (BGH VI ZR 233/17 & DSGVO)

Um den strengen Vorgaben des Bundesgerichtshofs (BGH-Urteil VI ZR 233/17) und der DSGVO bezüglich anlassloser Überwachung im Straßenverkehr zu entsprechen:

```
+-------------------------------------------------------------+
|          BGH-KONFORME ROLLIERENDE SPEICHER-ARCHITEKTUR      |
+-------------------------------------------------------------+
| * Kontinuierliches Ringspeicher-Verzeichnis: /tracks/       |
| * Auto-Purge Schwellwert: Freier Speicher < 200 MB          |
| * Älteste ungeschützte Segmente werden in 50MB-Blöcken      |
|   automatisch überschrieben                                 |
| * Manueller Highlight-Schutz via Lenkertaster (*.fav.gpx)   |
| * Unfall-Sensor-Trigger: Schock > 4G sperrt letzte 15 Min. |
+-------------------------------------------------------------+
```

1. **Rollierender Ringspeicher (`sdio_purge_old_tracks_if_needed()`):** Normale Fahrdaten in `/sdcard/tracks/` werden über `esp_vfs_fat_info()` überwacht; sinkt der freie Speicher unter `200 MB`, iteriert der Ringbuffer-Manager per POSIX `opendir()`/`readdir()`/`stat()` über alle ungeschützten `.gpx`-Dateien und löscht (`unlink()`) deterministisch die ältesten Segmente nach `st_mtime`, bis wieder mindestens `250 MB` frei sind.
2. **Crash-Freeze & Favoriten-Schutz (`sdio_track_lock_incident()` / `sdio_track_lock_favorite()`):** Erkennt die Bosch BMI270 IMU einen extremen Stoßimpuls ($> 4{,}0\,\text{G}$) oder signalisiert das Heck-Radar eine akute Kollisionsgefahr (`urgent_alert_active`), wird das Segment per `sdio_track_lock_incident()` geschützt. Betätigt der Fahrer den Kamera-/Bookmark-Lenkertaster (`USB_BTN_CAM_HIGHLIGHT`), wird `sdio_track_lock_favorite()` ausgelöst. Beim Schließen der Datei (`sdio_track_finalize()`) werden diese Segmente atomar in `*.crash.gpx` bzw. `*.fav.gpx` umbenannt — diese Dateien sind vom Auto-Purge dauerhaft ausgenommen.
3. **Kryptographische Integrität (`<omb:hw_hmac_sha256>` via SHA-256 Chain & Hardware-eFuse Key):** Jeder geschriebene Trackpoint fließt in [`sdio_ring_buffer.cpp`](../../firmware/main_controller/src/sdio_ring_buffer.cpp) fortlaufend in eine `mbedtls_sha256`-Hashkette ein. Beim Schließen der Datei (`sdio_track_finalize()`) versiegelt der Controller die Kette mittels `mbedtls_md_hmac` über einen hardware-gebundenen Geräteschlüssel (abgeleitet aus Factory-eFuse-MAC und Chip-ID) und bettet `chain_prev_sha256`, `segment_sha256` sowie `hw_hmac_sha256` direkt vor `</gpx>` ein. Dies bietet ein automatisiertes, hardwaregebundenes Prüfsiegel zur Sektorintegritäts- und Korruptionserkennung (SHA-256 Hashkette + gerätegebundener HMAC-Schlüssel zur Erkennung von Bit-Flips, Beschädigung oder unbemerktem Sektor-Austausch; keine asymmetrische PKI / kein digitaler Signaturnachweis Dritter).

---

## 6. Map-Matching & Universeller GPX-Export (Web-App Pipeline)

```
[ MicroSD: tour_raw.gpx ] --(BLE / WebDAV)--> [ Web Dashboard / Smartphone ]
                                                      |
                                                      v
                                       [ Map-Matching Engine (OSRM / Valhalla) ]
                                                      |
                         +----------------------------+----------------------------+
                         v                                                         v
           [ Bereinigte Navi-Route (.gpx) ]                           [ Reiner Visual-Track (.gpx) ]
           (20-50 gesetzte Shaping Points für                          (1:1 geglättete Linie für
            Garmin, Kurviger, Calimoto, TomTom)                        Google Maps, Komoot, Relive)
```

1. **Automatisches Road-Snapping:**
   * Die Web-App nutzt Routing-Engines (OSRM oder Valhalla), um die Rohkoordinaten mathematisch auf das reale Straßennetz von OpenStreetMap zu snappen. Wendemanöver auf Parkplätzen und minimale GPS-Drifts werden automatisch bereinigt.
2. **Export für Motorrad-Navis (Shaping Points):**
   * Die App erzeugt eine echte, routingfähige `.gpx`-Datei mit strategisch platzierten Wegepunkten (Shaping Points).
   * Diese kann direkt an Mitfahrer geteilt und in **Garmin Tread/Zūmo, BMW ConnectedRide, Kurviger, Calimoto oder TomTom** importiert werden, ohne dass das jeweilige Navi die Route eigenmächtig umberechnet.

---

## 7. Automatischer Post-Ride WebDAV / Nextcloud Upload & Telematics Control Unit (TCU)

```
MOTORRAD ROLLT IN DIE GARAGE / PARKPOSITION (ZÜNDUNG AUS / KL15 = LOW)
+---------------------------------------------------------------------------------------------------+
| 1. Zentralbox (PCBA 01) finalisiert GPX-Track auf MicroSD (sdio_track_finalize())                |
| 2. Zentralbox triggert Front-Node (PCBA 05) via 4-Draht USB-Backbone (USB_PKT_WIFI_UPLOAD_TRIGGER)|
| 3. Front-Node (ESP32-C5 5 GHz Wi-Fi 6) führt Uplink-Prüfkaskade durch:                           |
|    a) Phone-Hotspot (2.4 / 5 GHz Wi-Fi 6) erreichbar & Internet vorhanden?                          |
|    b) Fallback: Bekanntes Heim-/Garagen-WLAN erreichbar?                                          |
|    c) Weder noch (Tiefgarage / Funkloch) -> Status CLOUD_UPLINK_OFFLINE (0x00) an Zentralbox     |
| 4. Zentralbox wertet USB_PKT_CLOUD_UPLINK_STATUS aus:                                             |
|    - Bei OFFLINE: Kein Push, alle Tracks bleiben unmarkiert auf MicroSD; sofortiger Sleep.        |
|    - Bei READY: Sequenzieller Track-by-Track Push über USB-Backbone (96-Byte Chunks)              |
| 5. Front-Node (WebdavCloudUploader) lädt Track via WebDAV PUT (TLS 1.3) auf Nextcloud             |
| 6. Handshake pro Track: Front-Node meldet USB_PKT_GPX_TRACK_RESULT (0x1C):                        |
|    - Nur bei OK (HTTP 201/204) erzeugt Zentralbox <track>.gpx.uploaded auf MicroSD!             |
|    - Erst nach OK schickt Zentralbox den nächsten Track. Bei Fehler: Abbruch ohne Datenverlust.   |
| 7. Walk-Away Schutz: Entfernt sich der Fahrer mit dem Smartphone, wechselt Front-Node auf          |
|    Garagen-WLAN (Retry) oder sendet Stop-Sync (OFFLINE) -> Zentralbox bricht sauber ab.          |
+---------------------------------------------------------------------------------------------------+
```

* **Architekturprinzip: Front Node als alleiniger Web-/HTTP-Client (TCU):**
  Um den `ESP32-S31` der Zentralbox (`PCBA 01`) und dessen echtzeitkritische I2S/TDM-Audio-DSP-Pipeline (48 kHz / 24-Bit über 3x Feasycom FSC-BT802) vollständig vor Netzwerk- und TLS-Jitter zu schützen und redundante IP-Stacks zu vermeiden, führt die Zentralbox **keinerlei WLAN-STA- oder HTTP-Clients** aus. Die gesamte IP-Kommunikation nach außen wird vom Front-Node (`PCBA 05`) über den dedizierten 5 GHz Wi-Fi 6 Co-Prozessor (`U9 ESP32-C5-WROOM-1U-N8R8T2`, 1T1R über `ANT1`) via 4-Bit SDIO (`ESP-Hosted`) abgewickelt:
  - **Zentralbox:** Verwaltet das FAT32-Dateisystem auf der MicroSD (`/sdcard/tracks/`) über [`gpx_sync_manager.cpp`](../../firmware/main_controller/src/gpx_sync_manager.cpp) und koordiniert den sequenziellen Transfer über den kabelgebundenen 4-Draht USB-Backbone.
  - **Front Node:** Fungiert über [`webdav_cloud_uploader.cpp`](../../firmware/front_node/src/webdav_cloud_uploader.cpp) und [`e22_wifi_uplink_manager.cpp`](../../firmware/front_node/src/e22_wifi_uplink_manager.cpp) als Telematics Control Unit (TCU), empfängt die Chunks und streamt sie per HTTPS `PUT` (TLS 1.3 / Basic Auth) auf den Zielserver.

* **Deterministischer USB-Backbone Handshake (Track-by-Track):**
  1. `USB_PKT_WIFI_UPLOAD_TRIGGER` (Opcode `0x17`): Zentralbox triggert den Front-Node nach Zündung AUS.
  2. `USB_PKT_CLOUD_UPLINK_STATUS` (Opcode `0x18`): Front-Node meldet den Uplink-Status (`CLOUD_UPLINK_OFFLINE = 0x00`, `CLOUD_UPLINK_READY_PHONE = 0x01`, `CLOUD_UPLINK_READY_GARAGE = 0x02`), RSSI in dBm und die aktive SSID.
  3. `USB_PKT_GPX_TRANSFER_START` (Opcode `0x19`): Zentralbox initiiert Track-Transfer mit File-ID, Dateigröße und Dateiname.
  4. `USB_PKT_GPX_DATA_CHUNK` (Opcode `0x1A`): Zentralbox streamt Nutzdaten in 96-Byte-Blöcken (`USB_GPX_CHUNK_SIZE`), passend in das 128-Byte Frame-Limit des USB-Backbones.
  5. `USB_PKT_GPX_TRANSFER_END` (Opcode `0x1B`): Zentralbox schließt Track mit Gesamtlänge und IEEE 802.3 CRC-32 ab.
  6. `USB_PKT_GPX_TRACK_RESULT` (Opcode `0x1C`): Front-Node quittiert den Track mit `GPX_RESULT_OK` (HTTP 200, 201, 204) oder Fehlercode (`GPX_RESULT_ERR_OFFLINE`, `GPX_RESULT_ERR_SERVER`, `GPX_RESULT_ERR_CRC`).
  7. **Markierungs-Sicherheit:** Die Zentralbox erzeugt die Datei `<dateiname>.gpx.uploaded` **ausschließlich** nach Erhalt von `GPX_RESULT_OK`. Bei Funklöchern, Abbrüchen oder Serverfehlern bleiben nicht übertragene Dateien unmarkiert und werden bei der nächsten Fahrt automatisch erneut synchronisiert.

* **Walk-Away Szenario (Fahrer entfernt sich mit dem Smartphone):**
  Parkt der Fahrer das Motorrad und entfernt sich mit dem Smartphone in der Tasche, reißt der Phone-Hotspot ab:
  - Der Front-Node erkennt den Verbindungsabbruch und prüft über `try_fallback_to_home_wifi()` sofort, ob ein bekanntes Heim-/Garagen-WLAN erreichbar ist.
  - **Erfolg:** Front-Node verbindet sich mit dem Garagen-WLAN, meldet `CLOUD_UPLINK_READY_GARAGE` und wiederholt den fehlgeschlagenen Track-Upload unmittelbar (Retry aus dem Front-Node RAM-Puffer). Die Synchronisation läuft nahtlos weiter.
  - **Kein WLAN in Reichweite (z. B. Raststätte / Treffpunkt):** Front-Node sendet `USB_PKT_CLOUD_UPLINK_STATUS (OFFLINE)` als **Stop-Sync-Befehl** an die Zentralbox. Die Zentralbox bricht die Übertragung ohne Wartezeit ab, lässt alle verbleibenden Tracks unmarkiert auf der MicroSD und leitet den geordneten Power-Down in den Deep Sleep ein.

### 7.1 Cloud-Speicher-Architektur: Nextcloud vs. Schlanker Google-Drive WebDAV-Proxy (`omb.f0o.bar`)

Während Power-User mit eigener Nextcloud oder Synology-NAS direkt deren native WebDAV-URL ansprechen, können Fahrer ohne eigenen Server den schlanken **OpenMotorBridge Google-Drive WebDAV-Proxy** einsetzen:

1. **Vorteile der Cloud-Service-Architektur:**
   * **100 % plattformunabhängig:** Vollkommen identische Funktion für iPhone- (iOS ohne teure App-Store-Entwicklerlizenz) und Android-Fahrer.
   * **Autark & Smartphone-frei:** Das Motorrad lädt bei Ankunft im Heim-WLAN (oder unterwegs über den Mobilfunk-Proxy) völlig selbstständig hoch - das Smartphone kann ausgeschaltet in der Tasche bleiben.
2. **Warum kein klobiges Rclone?**
   * Rclone ist mit über 100 MB Binary und unzähligen Cloud-Subsystemen für diesen Zweck überdimensioniert.
   * Der WebDAV-Bedarf der Zentralbox beschränkt sich auf den Standard-HTTP-Befehl `PUT /tracks/<dateiname>.gpx` (Dateigröße typisch 200 KB bis 3 MB) mit HTTP Basic Auth.
3. **Architektur des Microservice (`omb-gdrive-bridge` auf `omb.f0o.bar`):**
   * Ein leichtgewichtiger Python/FastAPI-Container (< 30 MB RAM) empfängt den WebDAV-`PUT`-Stream.
   * Über das einmalig hinterlegte Google OAuth2-Refresh-Token (Google Drive API v3) wird die GPX-Datei direkt in den Zielordner `omb/tracks/` auf Google Drive abgelegt.
   * Nach erfolgreichem Upload antwortet der Server mit `201 Created`.
   * **Smart-Home-Hook & Rich Tour-Statistiken:** Sendet unmittelbar nach Upload vollautomatisierte Telemetrie-Events via MQTT (`omb/tracks/uploaded` als JSON sowie `omb/tracks/summary` als formatierte Textnachricht) und/oder Webhook:
     * **Uhrzeiten & Nettofahrzeit:** Start- und Endzeitpunkt sowie reine Netto-Fahrzeit (automatischer Stillstandsfilter $< 3\,\text{km/h}$) und Pausendauer.
     * **Höhenprofil & Höhenmeter:** Min./Max. Höhe über NN sowie kumulierte Höhenmeter aufwärts ($\sum \Delta h_{\text{auf}}$) und abwärts ($\sum \Delta h_{\text{ab}}$).
     * **Umgebungstemperatur:** Minimal-, Maximal- und Durchschnittstemperatur der Tour ($T_{\min}, T_{\max}, T_{\text{avg}}$).
     * **Geschwindigkeiten:** Höchstgeschwindigkeit ($v_{\max}$) und echte Netto-Durchschnittsgeschwindigkeit ($\bar{v}_{\text{netto}}$).
     * **Fahrdynamik (G-Kräfte):** Maximale Beschleunigung ($+g$) und maximale Bremsverzögerung ($-g$).
     * **Schräglagen-Auswertung:** Maximale Schräglage getrennt nach Links- und Rechtskurven.
     * **Kurvenzähler:** Intelligente Hysterese-Erkennung für Links-, Rechts- und Gesamtkurvenanzahl.
     * **Motordrehzahl (CAN):** Maximale und durchschnittliche Drehzahl (U/min).
     * **Bordnetz-Gesundheit:** Minimale und durchschnittliche Batteriespannung während der Fahrt.
4. **Self-Hosted & Zero-Trust Datenschutz (Kein Fremdzugriff auf fremde Drives):**
   * **Volle Datensouveränität:** OpenMotorBridge betreibt keinen zentralen Sammeldienst für Nutzerdaten. Der Microservice `omb-gdrive-bridge` wird als schlüsselfertiges Open-Source-Image (`Dockerfile` / `podman-compose.yml`) bereitgestellt.
   * **Eigene Google-Credentials:** Jeder Nutzer richtet seinen Dienst bei sich selbst ein (z. B. auf dem eigenen Server `omb.f0o.bar`, Synology Docker, Raspberry Pi oder Unraid) und hinterlegt dort seine eigenen Google-Cloud-API-Credentials.
   * **Null Haftung & Null DSGVO-Schnittstellen:** Niemand muss dem OpenMotorBridge-Projekt Zugriff auf sein privates Google Drive gewähren. Bewegungsprofile, Schräglagendaten und Fahrstrecken verbleiben zu 100 % in der Hand des jeweiligen Fahrers.
   * **Quellcode & Setup-Anleitung:** Vollständiger Code, Dockerfile und das interaktive Token-Setup-Tool liegen einsatzbereit im Repository unter [`apps/gdrive_webdav_bridge/`](../../apps/gdrive_webdav_bridge/README.md).

---

## 8. Minimaler USB Mass Storage Class (MSC) Modus

Wird die Zentralbox über den nativen USB-C-Port an einen PC, Mac oder ein Tablet angeschlossen, während die Fahrzeugzündung (KL15) ausgeschaltet ist, startet der `ESP32-S31` im **Minimalen USB MSC Modus**:

```
+-------------------------------------------------------------+
|             MINIMALER USB MASS STORAGE CLASS MODUS          |
+-------------------------------------------------------------+
| * VBUS-Erkennung (5V am nativen USB-C Port)                 |
| * Smart Switch (U12) & BT-Transceiver bleiben STROMISOLIERT |
| * Funkmodule (LoRa, Mesh, Bluetooth) bleiben DEAKTIVIERT    |
| * Stromaufnahme aus USB-Port: < 80 mA (Keine Belastung Akku)|
| * MicroSD-Karte wird als USB-Flash-Laufwerk bereitgestellt  |
+-------------------------------------------------------------+
```

* **Kein Werkzeug / Kein Kartenauswurf:** Der Rechner bindet die Box direkt als USB-Laufwerk `OPENMOTOR` ein.
* **Direktzugriff:** Touren aus `/tracks/` können direkt in Google Earth, BaseCamp, GPXSee oder Kurviger geöffnet werden.

---

## 9. Actioncam-Steuerung & 1-PPS Framegenaue Zeitsynchronisation

OpenMotorBridge steuert gekoppelte Actioncams drahtlos über den Front-Knoten (`PCBA 05`) per Bluetooth Low Energy (BLE) und bettet hochpräzise Sensordaten direkt in die Videoaufnahmen ein:

```
+----------------------------------------------------------------------------------------+
|               FRAMEGENAUE ACTIONCAM-STEUERUNG & SENSORDATEN-EINBETTUNG                 |
+----------------------------------------------------------------------------------------+
|                                                                                        |
| [ u-blox SAM-M10Q GNSS ] -- 1-PPS Hardware-Puls (< 15 ns) --> [ ESP32-S31 FRONT-NODE ] |
|                                                                        |               |
|                                            +---------------------------+-------------+ |
|                                            v                                         v |
|                                [ BLE REMOTE GATT STEUERUNG ]            [ GPX/GPMF ]   |
|                                * GoPro Open GoPro BLE API (0xFEA6)      * Lean-Angle   |
|                                * Insta360 Smart Remote Emulation        * Speed & G    |
|                                * DJI Osmo Action Remote Protokoll       * Video-Sync   |
+----------------------------------------------------------------------------------------+
```

1. **1-PPS Hardware-Zeitstempel:**
   * Das GNSS-Modul liefert an `PIN_GNSS_PPS` einen 1-Hz-Hardware-Impuls mit $< 15\,\text{ns}$ Jitter.
   * Sämtliche Video-Footage, Beschleunigungsvektoren und Kurvenschräglagen bleiben auch über mehrstündige Touren hinweg **framegenau auf das Einzelbild synchron**.
2. **Unterstützte Kamera-Protokolle:**
   * **GoPro (Hero 9 / 10 / 11 / 12 / 13):** Offizielle Open GoPro BLE API (GATT Service `0xFEA6`).
   * **Insta360 (X3 / X4 / Ace Pro):** Native Emulation der offiziellen Insta360 GPS Smart Remote; Sensordaten werden direkt in den INSV-Videocontainer eingebettet.
   * **DJI (Osmo Action 3 / 4 / 5 Pro):** DJI BLE Remote Protokoll.
3. **Lenkertaster-Gesten (Steuerung im IDLE-Zustand):**
   * **Kurzer Klick ($< 300\,\text{ms}$):** Aufnahme Start / Stopp (weckt die Kamera per BLE aus dem Tiefschlaf; Bestätigungs-Doppelton im Helm).
   * **Doppelklick ($2\times < 250\,\text{ms}$):** Video-Highlight-Marker (HiLight-Tag im MP4/INSV-Videocontainer und GPX-Wegpunkt setzen).
   * **Automatischer Apex-Marker:** Erreicht die Schräglage in einer Kurve mehr als $45^\circ$, setzt der `ESP32-S31` vollautomatisch einen Highlight-Tag in den Metadaten.
   * *(Hinweis: Bei eingehendem Telefonat wird der Lenkertaster gemäß [03 - Audio-DSP & Telefonie](03_audio_dsp_acoustics.md) modal für die Rufannahme isoliert).*

