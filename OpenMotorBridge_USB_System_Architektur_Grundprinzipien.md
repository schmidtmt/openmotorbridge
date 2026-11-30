# OpenMotorBridge: USB-Systemarchitektur & Grundprinzipien
**Dokumenten-ID:** OMB-ARCH-USB-2026-V1  
**Status:** Verbindliche Systemvorgabe (Architectural Ground Truth)  
**Datum:** 19. November 2026  
**Gültig für:** PCBA 01 (Main Box), PCBA 03 (Pod Cartridge), PCBA 05 (Front-Node), PCBA 08 (Radar), PCBA 09/10 (OMM)

---

## 1. Präambel & Verbindlichkeit

Dieses Dokument definiert die unverrückbare **Grundarchitektur der USB-Topologie, Master/Client-Rollen und Signalpfade** für das Gesamtsystem OpenMotorBridge.

> [!IMPORTANT]
> **Verbindlichkeitsklausel:**  
> Jede zukünftige Schaltungs-, Firmware- oder Layoutänderung **muss zwingend** gegen diese Grundprinzipien gegengecheckt werden.  
> Jede Änderung, die gegen eines dieser Grundprinzipien verstößt, **ist unzulässig** bzw. muss vor jeder Umsetzung im Detail diskutiert und angepasst werden, bis sie wieder vollständig mit diesen Prinzipien konform ist.

---

## 2. Grundprinzip 1: Der alleinige USB-Master (Zentralbox PCBA 01)

### 2.1 Single-Host-Architektur
* Der **`ESP32-S31` auf der Zentralbox (`PCBA 01`)** ist der **einzige und alleinige USB-Master (Host)** auf dem internen Fahrzeug-Backbone-Netzwerk.
* **Kein Satellit** (weder Front-Node, noch Pods, noch Radar) darf auf diesem Bus jemals als USB-Host agieren.
* Alle Satelliten sind reine **USB-Clients (Devices)**.

### 2.2 Physische Topologie & Hub-Isolation
Die Zentralbox hostet den Bus über ihren On-Board Industrial-Hub `U8` (`Microchip USB2517I`). Über den zentralen 16-poligen Molex Micro-Lock Plus Peripheriestecker `J6` werden 4 strikt getrennte, geschützte Downstream-Stränge sternförmig im Fahrzeug verteilt:

```
                          ┌───────────────────────────┐
                          │   Zentralbox (PCBA 01)    │
                          │   ESP32-S31 [USB-MASTER]  │
                          │            │              │
                          │   USB-Hub (USB2517I)      │
                          └──────┬───┬───┬───┬────────┘
                                 │   │   │   │
        ┌────────────────────────┘   │   │   └────────────────────────┐
        │ BUS1                       │   │                       BUS4 │
        ▼                            │   │                            ▼
┌──────────────┐                     │   │                     ┌──────────────┐
│  Front-Node  │                     │   │                     │  Rear Radar  │
│  (PCBA 05)   │                     │   │                     │  (PCBA 08)   │
│ [USB-Client] │                     │   │                     │ [USB-Client] │
└──────────────┘                     │   │                     └──────────────┘
                                     │   │
                        ┌────────────┘   └────────────┐
                        │ BUS2                   BUS3 │
                        ▼                             ▼
                 ┌──────────────┐              ┌──────────────┐
                 │ Pod 1 Links  │              │ Pod 2 Rechts │
                 │  (PCBA 03)   │              │  (PCBA 03)   │
                 │ [USB-Client] │              │ [USB-Client] │
                 └──────────────┘              └──────────────┘
```

* **Strang 1 (`BUS1`):** Front-Node (`PCBA 05`) $\rightarrow$ USB Client (Sensoren, Taster, Status, Display-Brücke).
* **Strang 2 (`BUS2`):** Pod 1 Links (`PCBA 03`) $\rightarrow$ USB Client (Bay 1 Audio & PTT).
* **Strang 3 (`BUS3`):** Pod 2 Rechts (`PCBA 03`) $\rightarrow$ USB Client (Bay 2 Audio & PTT).
* **Strang 4 (`BUS4`):** Heck-Radar (`PCBA 08`) $\rightarrow$ USB Client (Radar-Target-Streams & Blind-Spot-Daten).

---

## 3. Grundprinzip 2: Front-Node Multi-Host / Dual-Client & Mode-Switch

### 3.1 Das Multi-Host-Dilemma am Lenker
Am Front-Node treffen zwei physikalisch und logisch getrennte USB-Host-Systeme aufeinander:
1. **Fahrzeug-Backbone:** Zentralbox (`ESP32-S31` ist Host).
2. **Infotainment-System:** Das Motorrad-Infotainment (**Harley-Davidson Boom! Box GTS / SkylineOS**) oder ein nachgerüstetes System (**Nachrüst-Android-Auto / CarPlay-Box / Display**) ist der Host.

Ein USB-Client kann niemals gleichzeitig an zwei asynchronen USB-Hosts hängen (unterschiedliche VBUS-Domänen, asynchrone SOF-Token, getrennte Bus-Zustände).

### 3.2 Die Dual-Client-Architektur des Front-Nodes
Der Front-Node stellt **zwei getrennte USB-Client-Pfade** bereit:
* **Client 1 (Backbone-Client):** Kommuniziert mit der Zentralbox (Sensoren, Lenkertaster, Blinker/Licht-Trigger, Telemetrie, PTT).
* **Client 2 (Infotainment-Client):** Kommuniziert mit der Headunit als Eingabe-/Steuerungs-Peripherie.

### 3.3 Mode-Switch statt 3. USB-Client (SkylineOS vs. Nachrüst-AA)
* **Funktionale Exklusivität:** Ein Motorrad betreibt zu jedem Zeitpunkt genau **ein** aktives Haupt-Infotainment:
  * **OEM-Betrieb:** Die Werks-Headunit (**SkylineOS**) ist der Master.
  * **Aftermarket-Betrieb:** Die Nachrüst-Box / das externe AA-Display am Pigtail `J6` ist der Master.
* **Hardware-Realisierung via High-Speed USB-Mux:**
  Ein 2:1 High-Speed USB-Multiplexer (z.B. TI `TS3USB221` oder OnSemi `FSUSB42`) schaltet die Datenleitungen (`D+` / `D-`) des Infotainment-Clients 2 um:

```
[ Zentralbox (Host) ]
        │ (Backbone USB J1)
        ▼
┌─────────────────────────────────────────────────────────────────┐
│ FRONT-NODE (PCBA 05)                                            │
│                                                                 │
│  [ Client 1: Backbone-Interface ]                               │
│                                                                 │
│  [ Client 2: Infotainment-Interface ]                           │
│           │                                                     │
│     (D+ / D-)                                                   │
│           ▼                                                     │
│    ┌──────────────┐                                             │
│    │ 2:1 USB-Mux  │─── Pos A: OEM ────────► [ SkylineOS / GTS ] │
│    │ (TS3USB221)  │                                             │
│    │              │─── Pos B: Aftermarket ─► [ Nachrüst-AA J6 ] │
│    └──────▲───────┘                                             │
│           │                                                     │
│     [ Mode-Steuerung & CP2AA_PWR_EN ]                           │
└─────────────────────────────────────────────────────────────────┘
```

* **Vorteile der Mux-Architektur:**
  1. **Kein 3. Client nötig:** Die Front-Node Firmware bedient für Infotainment-Events genau einen logischen Stack.
  2. **Galvanische & logische Entkopplung:** Keine Querverbindungen zwischen SkylineOS und Nachrüst-Dongle; kein Back-Powering.
  3. **Energie-Management:** In Position A bleibt `CP2AA_PWR_EN` inaktiv (Nachrüst-Dongle komplett stromlos). In Position B wird er selektiv bestromt.

---

## 4. Grundprinzip 3: Pod-Cartridges (PCBA 03) – Single Device ID & Hybrid-Audio

### 4.1 Genau eine USB-Identität pro Pod
* **Verbot von USB-Hubs & COTS-Audiochips im Pod:**
  Auf der Wechseleinschub-Platine `PCBA 03` darf sich **kein USB-Hub** und kein COTS-USB-Audiochip befinden.
* **Deterministische Bay-Erkennung:**
  Jeder Pod meldet sich an der Zentralbox als **genau ein USB-Composite-Device** mit einer festen, unverwechselbaren Hardware-ID an (z.B. über Bay-Strap-Pin: Linker Einschub = Bay 1, Rechter Einschub = Bay 2).
* **Vermeidung von Host-Rennen:**
  Die Zentralbox weist den Audio-Stream deterministisch dem jeweiligen Helm (Fahrer / Sozius) zu. Dynamische ALSA-Soundkarten-Vertauschungen beim Heißstecken sind physikalisch ausgeschlossen.

### 4.2 Dedizierte Nahfeld-Bluetooth-Anbindung auf der Cartridge-Unterseite (FSC-BT802 + PE4312 DSA)
* Auf der Unterseite (`B.Cu`) von `PCBA 03` befindet sich das **Feasycom FSC-BT802** Bluetooth-Modul (`U8`) mit dem **pSemi PE4312** 6-Bit Digital Step Attenuator (`U9`) und der Johanson 2450AT18x100 Chipantenne (`ANT1`).
* **Vermeidung von HF-Übersteuerung (Near-Field Overdrive Avoidance):** Da die eingesteckte Sena/Cardo-Kassette nur ca. 10–25 mm von der Antenne entfernt liegt, dämpft der `PE4312` DSA das Signal über SPI-Steuerung um bis zu **31,5 dB** ab. Dies verhindert HF-Intermodulationsverzerrungen und Signalübersteuerung des OEM-Headsets im geschlossenen Gehäuse zuverlässig.
* **CTKD-Link-Key Übertragung:** Nach dem automatisierten 5s-Phone-Pairing liest der Cartridge-MCU `ESP32-C6` den erzeugten Classic Link Key über die HCI/UART-Schnittstelle von `U8` aus und sendet ihn über den USB-Backbone (`COMM_44_POD_BONDING_KEY`, Opcode `0x33`) an den `ESP32-S31` der Zentralbox.
* **Kabelgebundene PTT- & Steuersignale:** Alle PTT-, Steuer- und Einschalt-Signale (`Q1..Q4`) werden weiterhin **kabelgebunden digital** von der Zentralbox über den USB-Backbone an den Pod übertragen.

### 4.3 Hybrid-Audio & PTT-Umschaltung an Stecker J4 via Signal-Switch (TS5A23157) & CH554E USB-Host
Der 8-polige Intercom-Schnittstellenstecker `J4` (`AUDIO_PWR_8P`) verbindet den Pod mit dem jeweiligen Intercom-Adapter (Sena, Cardo, Midland oder OMM). Die Umschaltung zwischen analogem Headset und digitalem Mesh erfolgt über einen kompakten 2-Kanal SPDT Analog/USB-Switch (`TI TS5A23157`, MSOP-10) anhand des Steuersignals `OMM_DETECT` (Pin 6):

| Pin J4 | Basis-Signal | Bank 0: OEM-Adapter (`OMM_DETECT = HIGH / Offen`, Analog) | Bank 1: OpenMotorMesh (`OMM_DETECT = LOW / 0V`, Digital USB) |
| :---: | :---: | :--- | :--- |
| **1** | `GND` | Power- & Signalmasse | Power- & Signalmasse |
| **2** | `VCC_5V_PROT` | Polyfuse-geschützte 5V Speisung für Intercom-Ladeelektronik | 5V Stromversorgung & USV-Ladung für OMM-Modul |
| **3** | `GND` | Massebezug | Massebezug |
| **4** | `POD_IO_DP_L` | `AUDIO_IN_L` (Analog Audio Line-In L zum ES8388 Codec) | `OMM_USB_DP` (USB 2.0 Full-Speed D+ zum CH554E USB-Host) |
| **5** | `POD_IO_DM_R` | `AUDIO_IN_R` (Analog Audio Line-In R zum ES8388 Codec) | `OMM_USB_DM` (USB 2.0 Full-Speed D- zum CH554E USB-Host) |
| **6** | `OMM_DETECT` | **Offen / HIGH** (Pull-Up `R9` auf 3.3V $\rightarrow$ `U4` auf NO/Analog) | **GND-Brücke im Stecker / LOW** ($\rightarrow$ `U4` auf NC/Digital) |
| **7** | `VOICE_OUT` | `VOICE_OUT` (Analoges Mikrofonsignal vom ES8388 DAC zum Helm) | N/C |
| **8** | `PTT_BTN` | `PTT_BTN` (Hardware-PTT nach GND getastet) | N/C (PTT digital im USB-Stream) |

* **OEM-Mode (Sena / Cardo / Midland):**
  * Zentralbox streamt Audiodaten im OMB-Frameformat (`USB_PKT_AUDIO_STREAM_DOWN`, 0x24) über den Backbone an den Pod-ESP32-C6 $\rightarrow$ I2S an Codec `ES8388` $\rightarrow$ analoge Ausgabe über Pins 4/5 an Helm.
  * Helmmikrofon kommt über Pin 7 in den Pod-Codec `ES8388` $\rightarrow$ Digitalisierung via I2S $\rightarrow$ ESP32-C6 packt Samples in OMB-Frames (`USB_PKT_AUDIO_STREAM_UP`, 0x25) $\rightarrow$ USB an Zentralbox.
  * PTT-Taste am Lenker $\rightarrow$ Signal an Front-Node $\rightarrow$ Zentralbox schickt digitales PTT-Event an Pod $\rightarrow$ Pod-MCU steuert Pin 8 per Open-Drain gegen Masse.
* **Native OpenMotorMesh Mode (OMM):**
  * Bei gestecktem OMM-Modul (`PCBA 09` / `10`) schließt die Brücke im Adapterkabel Pin 6 (`OMM_DETECT`) gegen Masse (LOW).
  * `U4` (`TS5A23157`) schaltet die Pins 4/5 direkt auf den dedizierten USB 2.0 Full-Speed Host-Controller `U7` (`WCH CH554E`).
  * Der CH554E USB-Host enumeriert das OMM-Modul als USB Audio Class (UAC) / CDC-Gerät und tauscht PCM/Opus-Audiodaten über einen 3.0 Mbps UART-Link direkt mit dem ESP32-C6 aus.
  * Keine unnötige D/A $\rightarrow$ A/D Wandlung; minimale Latenz und maximale Sprachqualität im Mesh.
  * Der On-Board Codec `ES8388` wird in diesem Modus per I2C schlafen gelegt (Power-Down, Ausgänge Hi-Z).

### 4.4 Backbone-Audio im OpenMotorBridge-Frameformat (Kein UAC / Kein USB-Switch)
* Der Pod agiert an der Zentralbox **nicht als Standard-USB-Audiogerät (UAC)**.
* Der gesamte Audio-Austausch (Microphone Upstream, Master-Mix Downstream) erfolgt in unserem **proprietären OpenMotorBridge-Frameformat** (`UsbAudioStreamUpPkt` / `USB_PKT_AUDIO_STREAM_UP` bzw. `USB_PKT_AUDIO_STREAM_DOWN`) über den regulären USB-Backbone-Endpoint des ESP32-C6.
* Dadurch meldet sich jeder Pod immer als **genau ein konsistentes USB-Device** an. Enumeration-Races und ALSA-Index-Vertauschungen sind ausgeschlossen.

### 4.5 Ladeanschluss J2 bleibt reiner Ladeport
* Der externe USB-C Port `J2` am Pod bleibt ein **reiner 30W USB-PD Ladeausgang** (`SW3516` Buck-Boost).
* Es werden **keine USB-Datenleitungen** auf `J2` geroutet, um Bus-Kurzschlüsse mit dem internen Backbone zu verhindern.

---

## 5. Grundprinzip 4: Post-Ride Telemetrie- & GPX-Synchronisation (COMM_11 & COMM_68) mit Walk-Away Schutz

### 5.1 Front Node als alleiniger WebDAV-/HTTP-Client (TCU)
* **Zentralbox-Schutz:** Der `ESP32-S31` der Zentralbox (`PCBA 01`) führt **keinerlei Wi-Fi STA- oder HTTP/TLS-Clients** aus, um den echtzeitkritischen I2S/TDM Audio-DSP-Betrieb (48 kHz / 24-Bit über 3x Qualcomm QCC3086) vor Netzwerk-Interrupts und mbedTLS-Latenzen zu schützen.
* **Front Node Telematics Control Unit:** Sämtliche Internet-Uploads und Downloads (Nextcloud WebDAV PUT via `COMM_68`, u-blox AssistNow A-GPS via `COMM_67`) werden über den Front Node (`PCBA 05`) und dessen Wi-Fi 6E Co-Prozessor (`ESP32-E22`, 5/6 GHz) abgewickelt.

### 5.2 Deterministisches USB-Backbone GPX-Transfer-Protokoll (0x17 .. 0x1C)
Die Übertragung aufgezeichneter Touren von der MicroSD der Zentralbox an den Front Node erfolgt strikt sequenziell (Track-by-Track) über folgende Opcodes:

| Opcode | Paket-Typ | Richtung | Nutzlast / Funktion |
| :---: | :--- | :---: | :--- |
| **`0x17`** | `USB_PKT_WIFI_UPLOAD_TRIGGER` | Zentralbox $\rightarrow$ Front Node | Zündung AUS Signal; fordert Front Node zur Uplink-Prüfung auf |
| **`0x18`** | `USB_PKT_CLOUD_UPLINK_STATUS` | Front Node $\rightarrow$ Zentralbox | Status (`0 = OFFLINE`, `1 = READY_PHONE`, `2 = READY_GARAGE`), RSSI, SSID |
| **`0x19`** | `USB_PKT_GPX_TRANSFER_START` | Zentralbox $\rightarrow$ Front Node | Initialisierung des Transfers (File-ID, Dateigröße, Dateiname) |
| **`0x1A`** | `USB_PKT_GPX_DATA_CHUNK` | Zentralbox $\rightarrow$ Front Node | 96-Byte Datenblock (`USB_GPX_CHUNK_SIZE` $\le 128\,\text{Byte}$ Frame-Ceiling) |
| **`0x1B`** | `USB_PKT_GPX_TRANSFER_END` | Zentralbox $\rightarrow$ Front Node | Abschluss des Transfers mit IEEE 802.3 CRC-32 Prüfsumme |
| **`0x1C`** | `USB_PKT_GPX_TRACK_RESULT` | Front Node $\rightarrow$ Zentralbox | Bestätigung (`0 = OK/HTTP 201`, `1 = ERR_OFFLINE`, `2 = ERR_SERVER`) |

### 5.3 Walk-Away Schutz & Markierungs-Sicherheit
1. **Markierung nur bei Quittung:** Die Zentralbox legt die Markierungsdatei `<track>.gpx.uploaded` **ausschließlich nach Erhalt von `GPX_RESULT_OK` (HTTP 201/204)** an. Scheitert ein Transfer, verbleibt der Track unmarkiert auf der MicroSD.
2. **Fahrer entfernt sich mit Smartphone (Walk-Away):**
   * Reißt der Phone-Hotspot während des Transfers oder zwischen zwei Tracks ab, versucht der Front Node sofort ein bekanntes Heim-/Garagen-WLAN (`m_home_ssid`).
   * Ist Garagen-WLAN vorhanden: Nahtlose Umschaltung auf `CLOUD_UPLINK_READY_GARAGE` und Retry des aktuellen Tracks aus dem Front-Node RAM-Puffer.
   * Kein WLAN in Reichweite (Unterwegs / Raststätte): Front Node meldet sofort `CLOUD_UPLINK_OFFLINE` (Stop-Sync) an die Zentralbox.
   * Die Zentralbox bricht den Sync-Loop unverzüglich ab, schützt alle noch nicht synchronisierten Daten und schaltet geordnet in den Deep Sleep ab.

---

## 6. Checkliste für zukünftige Schaltungs- und Softwareänderungen

Vor der Freigabe jeder Hardware- oder Firmware-Änderung ist diese Checkliste verbindlich abzuarbeiten:

| Prüfpunkt | Kriterium | Bestanden? |
| :--- | :--- | :---: |
| **CP-01** | Ist der Zentralbox `ESP32-S31` weiterhin der einzige USB-Host auf dem internen Backbone? | [ ] |
| **CP-02** | Werden alle Satelliten (Front-Node, Pod L, Pod R, Radar) als reine USB-Clients am Hub `U8` betrieben? | [ ] |
| **CP-03** | Sind Front-Node Backbone-Client und Infotainment-Client galvanisch/elektrisch voneinander getrennt? | [ ] |
| **CP-04** | Schaltet der Front-Node Infotainment-Pfad via Hardware-Mux zwischen SkylineOS und Nachrüst-AA um? | [ ] |
| **CP-05** | Meldet sich der Pod mit genau einer eindeutigen USB-ID an (kein interner Hub, kein COTS-Soundchip)? | [ ] |
| **CP-06** | Schaltet der Pod-Bus-Switch `TS5A23157` Pins 4/5 anhand von `OMM_DETECT` (LOW = Digital OMM USB-Host CH554E, HIGH = Analog ES8388) sauber um? | [ ] |
| **CP-07** | Nutzt der Pod für die drahtlose Kassetten-Kopplung den bedämpften FSC-BT802/PE4312-Pfad und bleibt Ladeport J2 frei von Datenleitungen? | [ ] |
| **CP-08** | Führt die Zentralbox weder Wi-Fi STA noch HTTP-Clients aus und delegiert WebDAV/A-GPS an den Front Node? | [ ] |
| **CP-09** | Werden GPX-Tracks über 0x17..0x1C übertragen und .uploaded Marker erst nach explizitem OK gesetzt? | [ ] |

---
**Genehmigt und festgehalten im Projekt OpenMotorBridge.**  
*Jede Abweichung erfordert ein Re-Engineering und eine Re-Validierung anhand dieses Dokuments.*

