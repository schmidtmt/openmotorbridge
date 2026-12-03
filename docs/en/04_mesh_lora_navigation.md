# 04 - LoRa 868/869 MHz Swarm Backbone, Link-State Bridging & Zero-Touch Group Lifecycle

This document specifies the inter-vehicle long-range and swarm backbone of the OpenMotorBridge v10.0 Standardized Node Architecture: the **ETSI/BAKOM-compliant 4-channel LoRa 868/869 MHz radio network** (SSOT: [`data/lora_rf_plan.json`](../../data/lora_rf_plan.json)), the **per-device AES-128-GCM / HKDF / BLE-ECDH key model**, the **unified `0xAB` packet format**, the **Zero-Touch Group Lifecycle**, the **loop-free Link-State Audio Bridging Graph**, and the tactical **LoRa Voice Fallback Engine** for convoy splits.

> [!NOTE]
> * The optional **OpenMotorMesh 2.4 GHz HD-Audio Cartridge Module** (UCS-compatible OEM module with dedicated Mesh / ESP-NOW) is detailed in [04b - OMM 2.4 GHz Intercom & OEM Cartridge](04b_omm_intercom_module.md).
> * Sensor fusion for **Automotive Dead Reckoning (ADR)**, u-blox SAM-M10Q Multi-GNSS, IMU lean-angle estimation, and 1-PPS action-camera synchronization are covered in [06 - Telemetry, Sensor Fusion, Blackbox & WebDAV](06_telemetry_blackbox_webdav.md).

---

## 1. 4-Channel LoRa 868/869 MHz Frequency, Crypto & Spectrum Architecture

To strictly separate open group rendezvous, encrypted swarm telemetry, smart-home / keyfob security (including Waveshare USB dongle compatibility), and legal high-power voice fallback, the Semtech `SX1262` LoRa subsystem on the Central Box (`PCBA 01`, 32 MHz TCXO @ 1.8 V) operates across **four logically and spectrally separated channels** within the European 868/869 MHz SRD band (CEPT ERC Rec 70-03 Annex 1 / ETSI EN 300 220 / BAKOM):

```
+---------------------------------------------------------------------------------------------+
|                   4-CHANNEL LORA 868/869 MHz SPECTRUM ARCHITECTURE (SSOT v2)                |
+---------------------------------------------------------------------------------------------+
|                                                                                             |
|  CHANNEL 1: 868.200 MHz (SF7 / BW 125 kHz / CR 4/5 / +14 dBm / 1% DC / OPEN)                |
|  * STRICTLY group announcement only (NO GPS, telemetry, or voice!)                          |
|  * Ephemeral X25519 ECDH key exchange to assign private group channels                      |
|  * Sole deliberate plaintext exception: open crash/siren emergency eCall (0xFF)             |
|                                                                                             |
|  CHANNEL 2: 868.450 MHz (SF8 / BW 250 kHz / CR 4/5 / +14 dBm / 1% DC / AES-128-GCM)         |
|  * Ephemeral group session key (K_group derived from CH1 ECDH)                              |
|  * Tactical convoy telemetry, relative radar (0x20) & lifecycle control (0x22)              |
|  * Link-State bridging status ("First-Receiver-Wins" arbitration 0x21)                      |
|                                                                                             |
|  CHANNEL 3: 868.000 MHz (SF9 / BW 125 kHz / CR 4/7 / +14 dBm / 1% DC / AES-128-GCM)         |
|  * Clean integer MHz (Waveshare USB-TO-LoRa-HF AT+TXCH=18 compatible; 145 dB link budget)   |
|  * Per-device HKDF keys (Dev->Home) & pairwise BLE-ECDH key (Bike<->Keyfob PCBA 07)         |
|  * Periodic motion/parked beacons (>= 30 s moving / 15-60 min parked),                      |
|    Keyfob Arm/Disarm (0x31), Theft Alarm (0x32), Long-Term Storage Battery Health (0x33)    |
|                                                                                             |
|  CHANNEL 4: 869.525 MHz (SF7 / BW 250 kHz / CR 4/5 / +22 dBm / 10% DC / AES-128-GCM)        |
|  * Subband h1.6 / g3 (869.400-869.650 MHz): EU/CH-legal up to +27 dBm (500 mW) & 10% DC!    |
|  * Ephemeral group session key (K_group)                                                    |
|  * Discrete Codec2 PTT voice bursts (0x40, 2x<=243 B SX1262 fragments) & Split-Rescue (0x41)|
+---------------------------------------------------------------------------------------------+
```

### 1.1 RF Parameters & ETSI / BAKOM Compliance

All four channels rely on the hardware **16-bit LoRa CRC of the SX1262 (`CrcOn = 0x01`)**, Explicit Header, `SyncWord = 0x1424` (Private Network), and **zero** redundant software CRC bytes in the payload.

| Channel | Frequency & Occupied Band | Subband (ERC 70-03) | TX Max / DC | SF / BW / CR | Preamble | Protection | Typ. Airtime |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **CH 1 (Discovery)** | **`868.200 MHz`**<br>`868.138–868.263` | `h1.4` (`868.0–868.6`) | `+14 dBm` / `1 %` | `SF7 / 125 kHz / CR 4/5` | 8 | **Open** *(Announce, ECDH, eCall only)* | `67–118 ms` |
| **CH 2 (Group Data)** | **`868.450 MHz`**<br>`868.325–868.575` | `h1.4` (`868.0–868.6`) | `+14 dBm` / `1 %` | `SF8 / 250 kHz / CR 4/5` | 8 | **AES-128-GCM** *(K_group)* | `37–45 ms` |
| **CH 3 (Home & Fob)** | **`868.000 MHz`**<br>`867.938–868.063` | `h1.3/h1.4` (`AT+TXCH=18`) | `+14 dBm` / `1 %` | `SF9 / 125 kHz / CR 4/7` | 12 | **AES-128-GCM** *(HKDF / BLE-ECDH)* | `243–300 ms` |
| **CH 4 (Voice & Split)** | **`869.525 MHz`**<br>`869.400–869.650` | **`h1.6 / g3`** (`869.40–869.65`) | **`+22 dBm` / `10 %`** | `SF7 / 250 kHz / CR 4/5` | 8 | **AES-128-GCM** *(K_group)* | `31 ms` *(Split)*<br>`185 ms/Frag` *(Voice)* |

> [!IMPORTANT]
> * **Non-Overlapping Guard Bands:** **`75.0 kHz`** between CH 3 (`868.000`) and CH 1 (`868.200`), **`62.5 kHz`** between CH 1 (`868.200`) and CH 2 (`868.450`), and **`25.0 kHz`** to the upper `868.600 MHz` band edge.
> * **Subband `h1.6` (`869.400–869.650 MHz`):** Under CEPT ERC Rec 70-03 Annex 1, the entire `250 kHz` window may be operated as a single wideband channel (`BW 250 kHz`) at up to **`+27 dBm` (500 mW ERP)** and **`10 %` duty cycle (`360 s/h`)**. This makes the SX1262's `+22 dBm` PA 100 % EU/CH-legal on Channel 4 and completely decoupled from the `1 %` duty-cycle budget of `h1.4`.
> * **Channel 3 Duty Cycle & Waveshare Compatibility:** At `28 bytes` wire length, airtime at `SF9 / BW 125 kHz / CR 4/7` is exactly **`300.0 ms`**. The `1 %` limit (`36 s/h`) permits up to **120 packets/hour** (`>= 30 s` interval while moving, `15–60 min` parked, plus immediate events for Low-Battery Dying Gasp and tamper/theft alarms).

### 1.2 Per-Device Key Model (HKDF + BLE-ECDH) & TX/RX Key Routing

A single shared household key across all devices is prohibited, because losing or extracting a single Keyfob (`PCBA 07`) or Wishmesh tag would otherwise compromise every bike and tag. At the same time, OMB eliminates all manual hex-key copy/pasting:

1. **Smart-Home Container (`HOME_MASTER_KEY` + HKDF-SHA256):**
   * The Waveshare / Home Assistant container holds exactly **one** auto-generated 256-bit `HOME_MASTER_KEY` that **never** leaves the container.
   * During one-time onboarding, every device (bike, fob, Wishmesh tag) receives a random 16-bit `key_id` and **only** its derived 128-bit device key `K_dev_home = HKDF-SHA256(HOME_MASTER_KEY, info="omb-ch3-home", salt=key_id_le)[0..15]`.
   * The container maintains **no** per-device key database; on RX it derives `K_dev_home` in `O(1)` from `key_id` and checks only a small `revoked_key_ids` blocklist. A lost Keyfob is revoked with one click while all other devices remain 100 % isolated.
2. **Direct Bike ↔ Keyfob Link (`K_omb_fob` via BLE-ECDH — 100 % Smart-Home Independent):**
   * During one-time BLE pairing, `PCBA 01` and `PCBA 07` automatically negotiate an independent pairwise 128-bit key `K_omb_fob` (+ random `key_id`) via X25519 ECDH (up to 4 fobs per bike, individually revocable — works completely without any smart home).
3. **Backend-Agnostic 18-Byte BLE-GATT Provisioning (`OmbHomeKeyProvision_t`):**
   * OMB (`PCBA 01`), Smart-Keyfob (`PCBA 07`), and Wishmesh tags expose exactly **one** standardized 18-byte BLE-GATT characteristic (`key_id[2]` + `aes128_key[16]`) while in active pairing/config mode:
     * **Smartphone Proxy Peering (Custom Smart-Home App):** Phone next to the motorcycle (Wi-Fi/cellular to Raspberry Pi + BLE to OMB) fetches `(key_id, K_dev_home)` from the Pi and writes the 18 bytes directly via BLE-GATT to the bike — 1 click, no need to bring the bike indoors.
     * **QR / OMB PWA / WebUSB:** Any other smart-home backend (Home Assistant, CLI, Node-RED) delivers the exact same 18 bytes via QR code or Web API to the same interface.
     * **Wishmesh Tags:** Enable BLE briefly on first boot or button press for provisioning, persist `(key_id, K_tag_home)` to flash, and permanently disable BLE afterwards (0 µA BLE draw).
4. **Direction Bit `dir` (Reflection & Nonce-Collision Protection):**
   * The `dir` bit in `chan_flags` (bit 5) is authenticated as part of **AAD** *and* embedded in the **12-byte AES-GCM IV** (`key_id[2] || chan_flags[1] || 0x00 || epoch_or_0[4] || frame_cnt[4]`). `frame_cnt` is checkpointed in NVS so GCM nonces are never reused across reboots.

| Sender | Action / Packet Type | Logical Target | Key Slot & `key_id` | `dir` Bit | Receiver Verification (RX) |
| :--- | :--- | :--- | :--- | :---: | :--- |
| **Fob (`PCBA 07`)** | Button 1/2: `ARM`, `DISARM`, `ALARM_ACK`, `FIND_BIKE` (`0x31`) | `TARGET_BIKE` | `K_omb_fob` (`KID_OMB_FOB`) | `0` | `PCBA 01` checks `paired_fobs[key_id]`, `dir==0`, `frame_cnt > last` |
| **Fob (`PCBA 07`)** | Status / Low-Batt Dying Gasp / SOS (`0x30`) | `TARGET_HOME` | `K_fob_home` (`KID_FOB_HOME`) | `0` | Container checks `!revoked`, `dir==0`, `HKDF(MASTER, key_id)` |
| **Bike (`PCBA 01`)** | Periodic Beacon (`0x30`), Storage Health (`0x33`) | `TARGET_HOME` | `K_omb_home` (`KID_OMB_HOME`) | `0` | Container checks `!revoked`, `dir==0`, `HKDF(MASTER, key_id)` |
| **Bike (`PCBA 01`)** | `ARM/DISARM` Ack (`0x31`) | `TARGET_FOB[i]` | `K_omb_fob[i]` (`KID_OMB_FOB[i]`) | `1` | `PCBA 07` checks `key_id==KID_OMB_FOB`, `dir==1`, `frame_cnt > last` |
| **Bike (`PCBA 01`)** | Theft / Tamper Alarm (`0x32`) | `TARGET_FOB[i]` **+** `TARGET_HOME` | 1× `K_omb_fob[i]` (`dir=1`) + 1× `K_omb_home` (`dir=0`) | `1` / `0` | Fob vibrates directly **and** Home Assistant alerts in parallel |
| **Bike (`PCBA 01`)** | Convoy Radar / FRW (`0x20–0x22`) & Voice / Split (`0x40–0x41`) | `TARGET_GROUP` | `K_group` (`KID_GROUP`) | `0` | Convoy bikes verify active `group_id` & `K_group` |
| **Wishmesh Tag** | Periodic Status / Low-Batt (`0x30`) | `TARGET_HOME` | `K_tag_home` (`KID_TAG_HOME`) | `0` | Container checks `!revoked`, `dir==0`, `HKDF(MASTER, key_id)` |

---

## 2. Hierarchical Zero-Touch Group Lifecycle: Micro-Cluster, Macro-Merge & Staggered Dispersion

A fundamental weakness of legacy motorcycle intercoms is manual start-of-ride pairing: riders must press buttons, sync apps, or scan QR codes. OpenMotorBridge introduces a **completely zero-touch, hierarchical group lifecycle** that models real-world rides seamlessly from home departure through large-group tours back to the ride home:

```
+-----------------------------------------------------------------------------------------+
|                    HIERARCHICAL ZERO-TOUCH GROUP LIFECYCLE                              |
+-----------------------------------------------------------------------------------------+
|                                                                                         |
|  [ 1. HOME SETUP / DISTRIBUTED START ]  Close buddies / family start in proximity       |
|                                         -> Instant autonomous MICRO-CLUSTER (FOB chan)  |
|                                         (Undisturbed ride to main group meeting point)  |
|             |                                                                           |
|             v                                                                           |
|  [ 2. MACRO-MERGE AT MEETING POINT ]    Multiple micro-clusters & solo riders gather    |
|                                         Standstill (v = 0 km/h, radius < 40 m)          |
|                                         Staggered departure buffer (60-120 s)           |
|             |                           -> Shared MACRO-CLUSTER AES-128-GCM Key         |
|             v                           (Micro-cluster remains intact as sub-layer!)    |
|                                                                                         |
|  [ 3. TOUR / MULTI-ROUTE CHECK ]        Heading learning window: automatic clean split  |
|                                         if sub-groups depart toward different routes    |
|             |                                                                           |
|       +-----+-------------------------+                                                 |
|       v                               v                                                 |
|  [ 4. COFFEE BREAK (GROUP_PAUSED) ]  [ 5. IN-FLIGHT FLYBY / DOUBT-TIMER ]               |
|  * Standstill & Ignition OFF         * Rolling mid-ride join (< 50 m vector)            |
|  * 60-min Deep-Sleep NVS/RTC Persist * Doubt grace period on missed turn (15-30 s)      |
|  * Seamless resume < 50 ms                                                              |
|             |                                                                           |
|             v                                                                           |
|  [ 6. END-OF-TRIP DISPERSION ]       Final parking lot: PRE_DISPERSE on standstill      |
|                                      Fanning out closes Macro-Session silently          |
|             |                                                                           |
|             v                                                                           |
|  [ 7. RIDE HOME IN MICRO-CLUSTER ]   Underlying Micro-Group (family / buddies)          |
|                                      stays active automatically for the ride home!      |
+-----------------------------------------------------------------------------------------+
```

### 2.1 Stage 1: Distributed Start & Autonomous Micro-Cluster (Home Setup / Buddy Group)
In real life, closely connected riders (family, partners on two bikes, or neighbors) start together at home rather than at the main group meeting point:
* **Spatio-Temporal Sliding Window (Home-Start Tolerance):** When two or more OMB bikes start within home proximity ($d < 500\,\text{m}$) inside a 15-minute window (or share a Smart-Keyfob buddy profile), they **automatically form an autonomous Micro-Cluster**.
* **Undisturbed Approach:** During the 20- to 45-minute ride to the main meeting point, voice audio and routing operate over this private Micro-Channel with zero manual configuration.

### 2.2 Stage 2: Macro-Merge at the Meeting Point (Standstill Detection & Staggered Departure Buffer)
At the official meeting point (highway rest area, fuel station, or mountain pass base), multiple Micro-Clusters and solo riders assemble:
1. **Standstill Cluster ($v = 0\,\text{km/h}$ & radius $< 40\,\text{m}$):** Arriving nodes detect the gathering phase, transition to `PRE_MERGE_DISCOVERY`, and exchange discrete discovery beacons (`0x10`) on Channel 1.
2. **Staggered Departure Buffer (Convoy Tolerance):**
   * When a 10- to 20-bike group rolls out, motorcycles never depart at the exact same second; traffic lights and fuel exits spread departures across 60 to 120 seconds.
   * The lifecycle engine evaluates acceleration and heading with a dynamic tolerance buffer.
3. **Macro-Cluster AES-128-GCM Key Generation (`K_group`):**
   * Once the convoy aligns on the same departure axis ($\Delta\text{Heading} < 30^\circ$, $v > 25\,\text{km/h}$ for $90\,\text{s}$), the temporary leader (lowest MAC / highest capability score) generates a shared **128-bit AES-GCM Macro-Group Session Key (`K_group`)** and distributes it encrypted via X25519 ECDH (`0x11`).
4. **Dual-Layer Topology:**
   * **Macro-Layer (Main Group):** Default for convoy intercom, hazard alerts, radar warnings, and Link-State bridging.
   * **Micro-Layer (Buddy Subgroup):** Remains persistently stored in the background as a direct sub-channel (e.g. selectable via double-PTT).

### 2.3 Stage 3: Multi-Route Departure & Direction-Specific Sub-Groups
If multiple groups heading to different destinations meet at the same popular starting point (e.g. relaxed cruisers vs. spirited pass riders):
* During the first 3 minutes of riding, the firmware monitors directional vectors (**Heading Learning Phase**).
* If one set of bikes turns north and another south, the system **automatically and cleanly partitions into two autonomous sub-groups** with distinct session keys — zero false split alarms.

### 2.4 Stage 4: Fuel-Stop & Coffee-Break Protection (Context-Aware `GROUP_PAUSED` & 60-Minute NVS/RTC Persistence)
During tour stops, the group must neither break apart nor drain the starter battery:
* **Standstill Detection:** When all nodes settle to $0\,\text{km/h}$ within a $< 30\,\text{m}$ radius, the state machine enters `GROUP_PAUSED`.
* **False-Split Immunity:** Short movements to an air pump or parking lane are completely ignored by the split detector.
* **15-Minute Active Rundown & 60-Minute NVS/RTC Persistence:** After 15 minutes (`900 s`) of ignition OFF, the Central Box transitions into Deep Sleep with SX1262 CH3 Sentry (`< 1.2 mA` total / `< 150 µA` MCU). Full group state (`K_group` AES-128-GCM key, member table, roles) remains preserved in RTC-RAM and NVS for 60 minutes.
* Upon turning ignition back ON within 60 minutes, the entire group resumes in **$< 50\,\text{ms}$** without re-running discovery or ECDH handshakes.

### 2.5 Stage 5: In-Flight Join & Proximity-Flyby (Mid-Ride Rendezvous)
When a rider joins the convoy mid-tour (picked up at a rest area or merging onto a highway):
* **Proximity-Flyby Criteria:**
  1. Approach to distance $d < 50\,\text{m}$.
  2. Synchronized speed: $\Delta v < 15\,\text{km/h}$.
  3. Aligned course: $\Delta\text{Heading} < 20^\circ$ sustained for at least **$30\,\text{seconds}$**.
* **One-Click Confirmation (Anti-TTS):** Once met, a discrete local dual-tone chime in the rider's own helmet, a Keyfob haptic pulse, and a HUD/PWA banner indicate the new peer in range. A single press of the handlebar PTT confirms the join and exchanges `K_group` via ECDH in $< 200\,\text{ms}$.

### 2.6 Stage 6: Staggered End-of-Trip Dispersion & Micro-Cluster Restoration
The official end of a group ride requires clean, silent macro dissolution without severing ride-home buddy links:
1. **End-of-Trip Standstill (`PRE_DISPERSE`):**
   * At the final gathering spot, riders shut off engines ($v = 0\,\text{km/h}$, IMU quiet, KL15 OFF). After 5 minutes of standstill, the state machine enters `PRE_DISPERSE`.
2. **Silent Macro-Disperse:**
   * As riders say goodbye and depart in diverging directions, the engine recognizes the angular fan-out.
   * The **Macro-Session closes completely silently** — no split or emergency alarms trigger.
3. **Automatic Micro-Cluster Preservation (The Ride-Home Advantage):**
   * While the Macro-Group ends, the **original Micro-Cluster (family / buddies from Stage 1) remains 100 % active and is automatically restored as the primary channel!**
   * Buddies continue talking effortlessly all the way home without ever pressing a button.

### 2.7 Stage 7: The "Doubt-Timer" for Missed Turns vs. Planned Route Departure
* When a rider unexpectedly diverges from the convoy's trajectory (e.g., missed highway exit):
* **Doubt-Timer Activation ($15\dots 30\,\text{seconds}$):** The node transitions temporarily into `DOUBT_SPLIT`.
* **Scenario A (Missed Turn):** If the rider slows down or stops after a few seconds looking for the junction, the split state stays armed and signals discretely via local dual-tone chime, Keyfob haptic pulse, and HUD/PWA banner (*"Possible Course Loss / Split"*, Anti-TTS) before escalating to CH4 (`0x41`).
* **Scenario B (Planned Departure):** If the rider continues at cruising speed along the new route, the state machine declares a clean `GRACEFUL_LEAVE` once the timer expires.

### 2.8 Assistance Principle: Discrete Signaling (Human-in-the-Loop) Instead of Audio Paternalism
Aligned with the core architectural philosophy (*"Empower the Lead, Don't Replace Him"*, see [Chapter 01](01_system_architecture.md)), OpenMotorBridge strictly refuses paternalistic audio hijacking:

1. **Heterogeneous Groups & Tactical Anchor Placement:**
   * In mixed rides, often only 2 or 3 motorcycles carry OpenMotorBridge (e.g. Lead-Anchor, Mid-Bridge, Sweep-Anchor) while 10 other riders wear standalone third-party headsets (Sena or Cardo) without LoRa or telemetry.
   * The front-most OMB rider is not even guaranteed to be the road captain (the guide may ride a pure Sena headset at position 1).
2. **Strict Ban on Unsolicited Robotic Announcements:**
   * The system **never** injects synthesized TTS voice announcements into foreign group meshes. A sudden robot voice (*"Warning Guide: Convoy split!"*) disrupts concentration, embarrasses the rider on a shared radio channel, and undermines human leadership.
3. **Discrete, Private Signaling:**
   * When a convoy split or technical fault is detected, alerts go **exclusively to OMB riders**:
     * **Haptic:** Distinct vibration pattern on the Smart-Keyfob (`PCBA 07`) inside the jacket pocket.
     * **Acoustic (Local Only):** Subtle dual-tone chime exclusively in the rider's own helmet — never in the group mesh.
     * **Visual:** Cockpit HUD / PWA banner or brief double-flash on the mirror warning LEDs.
4. **Human Sovereignty & Natural Voice:**
   * The OMB rider feels/sees the cue, checks mirrors or HUD, and decides autonomously:
     * *"Is it me?"* (Did I fall behind?) → Adjust own pace.
     * *"Is someone missing behind me?"* → Press PTT if needed and tell the lead in a natural human voice (*"Hey Klaus, ease off a bit, two riders got caught at the light behind us"*).
   * Technology acts as a subtle, respectful co-pilot strengthening human judgment rather than replacing it.

---

## 3. Loop-Free Link-State Audio Bridging Graph

When a group mixes headset ecosystems (e.g. Rider A on Sena Mesh 3.0, Rider B on Cardo DMC, Rider C carrying both), **no uncontrolled echo feedback loop** may ever occur:

```
                   LOOP-FREE AUDIO BRIDGING GRAPH
                   
  [ RIDER 1 (SENA) ] <-- Sena Mesh --> [ OMB NODE A (Sena + Cardo) ]
                                                    |
                                                    | Translation: Sena -> Cardo
                                                    v
  [ RIDER 2 (CARDO) ] <-- Cardo DMC --> [ OMB NODE B (Sena + Cardo) ]
             |                                      |
             +----------- BLOCKED! -----------------+
             (Node B detects via LoRa: Node A is already bridging!
              No reverse translation Cardo -> Sena -> Zero Echo!)
```

### 3.1 Decoupling from Legacy DLE & Precomputed Routing Matrices
* In v10.0, the **OMM Universal Tri-Band Module (`PCBA 09/10`)** (2.4 GHz HD-Mesh, BT-Bridge & 446 MHz PMR/DMR) is an optional cartridge for Bay 1 or Bay 2 (`PCBA 03`). Bridging arbitration therefore **must not depend on a central OMM leader**.
* Each node autonomously discovers its attached cartridge classes (Sena Mesh, Cardo DMC, OMM 2.4G HD-Mesh, Midland PMR446/DMR) and computes its **Capability Score**:
  $$\text{Score}_{\text{Bridge}} = S_{\text{HW\_Combo}} + S_{\text{RSSI}} + S_{\text{PWR}} + S_{\text{HYST}}$$
* Every `ESP32-S31` holds an **offline-precomputed Link-State Matrix** defining primary and backup bridge roles for every possible group hardware constellation.
* **Separation of Rider/Pillion & Gateways:** Rider and pillion helmets connect 100 % wirelessly via Bluetooth 5.1 (`Feasycom FSC-BT802`, `U13`/`U14`) directly to the Central Box. In **Private Cabin Whisper Mode** (pillion PTT), pillion speech remains strictly local (rider helmet only) and is never replicated into bridges or LoRa.

### 3.2 First-Receiver-Wins (FRW) Arbitration via LoRa
When a voice packet arrives simultaneously at two bikes capable of bridging between Sena and Cardo (or OMM and PMR/DMR):
1. **First Receiver Wins:** The node whose audio pipeline detects speech first broadcasts a short arbitration frame on LoRa Channel 2 in **$< 8\,\text{ms}$**:
   `PKT_FRW_BRIDGE_LOCK (0x21) { Source: SENA, Target: CARDO, Node: 0x4A, Seq: 1042 }`
2. **Suppression on Neighboring Nodes:** All other dual-cartridge bikes receive this LoRa lock and suppress their own forwarding between those target nets for the duration of speech activity ($+ 400\,\text{ms}$ hangover).
3. **Result:** Exactly one node translates at any instant. Double-injection, phase echoes, and 5-slot backbone congestion are eliminated.

### 3.3 Do-Not-Translate (DNT) Header Flag & Anti-Loop Protection
* Whenever an audio stream is bridged across networks (e.g. Sena → Cardo), the translating node sets a digital control flag (`FLAG_DO_NOT_TRANSLATE`).
* When another OMB bike receives that stream on the Cardo side, its DSP pipeline immediately recognizes the DNT flag indicating the audio originated in Sena.
* **Hard Gate:** Reverse translation back into Sena is **hard-blocked** in both arbitration and DSP mixer logic. Acoustic feedback loops are physically impossible.

### 3.4 Strict LoRa Voice One-Way Rule
The 868/869 MHz sub-GHz band has tight bandwidth and regulatory duty-cycle limits. Therefore one inviolable rule applies:
* **LoRa Voice Fallback transmits EXCLUSIVELY the local rider's own microphone signal!**
* Audio received from any local 2.4 GHz mesh (Sena, Cardo, OMM) must **never** be re-injected into LoRa.
* This prevents a single separated bike from flooding the LoRa channel with uncontrolled group chatter.

---

## 4. Tactical LoRa Fallback Engine & PTT Voice Bursts (Channel 4: 869.525 MHz)

If 2.4 GHz intercom connectivity drops in mountain passes for longer than the $15\dots 30\,\text{s}$ Doubt-Timer, the system escalates to **Channel 4 (`869.525 MHz`, `SF7 / BW 250 kHz / CR 4/5`, `+22 dBm`, `10 %` DC, AES-128-GCM `K_group`)**:

```
+-----------------------------------------------------------------------------------------+
|                   LORA TACTICAL VOICE FALLBACK ENGINE (CH 4: 869.525 MHz)               |
+-----------------------------------------------------------------------------------------+
|                                                                                         |
|  [ CONVOY SPLIT ] --> Doubt-Timer expired (15..30 s)                                    |
|                                  |                                                      |
|                                  v                                                      |
|  [ STAGE 1: SPLIT BEACON ]   PKT_SPLIT_RESCUE_BEACON (0x41, 30 B Wire, Airtime ~31 ms)  |
|                                  |                                                      |
|                                  v                                                      |
|  [ STAGE 2: DISCRETE ALERT ] Local dual-tone helmet chime + Keyfob haptic pulse         |
|                              + Cockpit HUD/PWA Banner (Strict Anti-TTS Policy!)         |
|                                  |                                                      |
|                                  v                                                      |
|  [ STAGE 3: CODEC2 PTT ]     PKT_VOICE_BURST (0x40): 3 s voice (450 B) split into       |
|                              2x<=225 B SX1262 fragments (~185 ms/frag = ~370 ms total)  |
|                              Transmits STRICTLY local rider microphone only             |
+-----------------------------------------------------------------------------------------+
```

1. **Stage 1 — Tactical Split-Rescue Beacon (`0x41` on Channel 4, `869.525 MHz`, `+22 dBm`):**
   * Transmits encrypted (`K_group`) high-precision GPS coordinates (SAM-M10Q), speed, heading, vehicle voltage, split reason, and split age. Wire size is `30 bytes`, airtime only $\approx 31\,\text{ms}$ (comfortably within the `10 %` `h1.6` subband).
2. **Stage 2 — Discrete Private Signaling (Strict Anti-TTS Human-in-the-Loop Policy):**
   * In line with Section 2.8, Central Boxes never generate synthesized robot announcements (no TTS in foreign group meshes and no automatic PMR446 broadcast).
   * Instead, OMB riders receive a discrete three-channel alert: **local dual-tone chime exclusively in their own helmet**, distinct **haptic pattern on the Smart-Keyfob (`PCBA 07`)**, and a **Cockpit HUD / PWA banner** showing distance, bearing, and bike status (*e.g. "Michael · 1.8 km behind · Stopped"*). The rider stays in full control and speaks to the group naturally via PTT if needed.
3. **Stage 3 — Discrete PTT Voice Bursts via Codec2 (1200 bps) / Opus (6 kbps) (`0x40` on Channel 4):**
   * If the separated rider needs assistance, they press and hold the handlebar PTT (no continuous audio streaming!).
   * The `ESP32-S31` encodes 3 seconds of speech into `450 bytes` of Codec2 and splits it cleanly into **2 SX1262-FIFO-compliant fragments** of max `225 bytes` audio (`243 bytes` wire `< 255 B` SX1262 FIFO limit).
   * Transmission takes ~`185 ms` per fragment (`~370 ms` total) at EU/CH-legal `+22 dBm` and `10 %` duty cycle (`360 s/h` → > 950 voice bursts/hour) with $1\dots 15\,\text{km}$ reach across alpine ridges.

---

## 5. Unified Binary LoRa v2 Packet Format (`magic = 0xAB`, All 4 Channels)

Every packet across **all four channels** shares the exact same packed (`__attribute__((packed))`, Little-Endian) **8-byte base header**. **Zero** redundant software CRC bytes are carried in the payload:
* **PHY Layer (all 4 channels):** Semtech SX1262 hardware 16-bit LoRa CRC (`CrcOn = 0x01`).
* **Crypto Layer (CH 2, CH 3, CH 4):** 4-byte AES-128-GCM auth tag covering header (AAD) + ciphertext.

```cpp
// Unified 8-byte header across all 4 LoRa channels
struct __attribute__((packed)) OmbLoraHeader_t {
    uint8_t  magic_ver;     // 0xAB = OMB LoRa v2
    uint8_t  chan_flags;    // Bit 7..6: channel_id (0=CH1, 1=CH2, 2=CH3, 3=CH4)
                            // Bit 5:    dir (0=Dev->Home / Fob->Bike / Tx, 1=Bike->Fob / Reply)
                            // Bit 4:    encrypted (1=AES-128-GCM + 4B Tag; 0=allowed on CH1 ONLY!)
                            // Bit 3..0: reserved (0)
    uint16_t key_id;        // CH3: Per-Device / Bike-Fob Key-ID | CH2/4: group_id | CH1: 0/Target
    uint32_t frame_cnt;     // Monotonic 32-bit nonce (anti-replay + part of 12-B GCM IV)
};

// Immediately following inner frame (when encrypted==1, fully AES-128-GCM encrypted + 4B auth_tag):
// [ uint8_t pkt_type | uint8_t src_id | payload[M] ] (+ uint8_t auth_tag[4] when encrypted==1)
```

> [!IMPORTANT]
> Any packet with `encrypted == 0` arriving on Channel 2, 3, or 4 is unconditionally dropped by the parser. On Channels 2, 3, and 4, even `pkt_type` and `src_id` reside **inside** the AES-128-GCM ciphertext.

### 5.1 Channel 1 — Open Discovery, ECDH & Emergency (`868.200 MHz`, `encrypted = 0`)

#### `0x10` — Group Announcement (`PKT_GROUP_ANNOUNCE`, 18 B Payload / 28 B Wire, ~67 ms)
Deliberately carries **no GPS, rider names, or vehicle telemetry** — used solely for discovering and assigning private group channels:
```cpp
struct __attribute__((packed)) OmbGroupAnnouncePayload_t {
    uint16_t group_id;          // Ephemeral 16-bit group ID (= key_id on CH2/CH4)
    uint8_t  lifecycle_state;   // 0=PRE_MERGE, 1=ACTIVE_CONVOY, 2=PAUSED, 3=MICRO_CLUSTER
    uint8_t  member_count;      // Active member count (1..32)
    uint8_t  data_chan_idx;     // Private data channel slot (0 = default CH2 868.450 MHz)
    uint8_t  voice_chan_idx;    // Private voice slot (0 = default CH4 869.525 MHz)
    uint8_t  heading_div2;      // Coarse heading (0..179 -> 0..358 deg)
    uint8_t  speed_bucket;      // 0=Stopped, 1=Urban, 2=Country, 3=Highway
    uint8_t  leader_cap_flags;  // Bitmask: Sena/Cardo/OMM/PMR bridge capabilities
    uint8_t  join_policy;       // 0=OPEN_FLYBY, 1=LEADER_CONFIRM (PTT), 2=INVITE_ONLY
    uint64_t group_nonce_hash;  // 8-byte session binding against cross-group spoofing
};
```

#### `0x11` — Ephemeral X25519 ECDH Handshake (`PKT_ECDH_HANDSHAKE`, 36–56 B Payload / 46–66 B Wire, ~90–118 ms)
```cpp
struct __attribute__((packed)) OmbEcdhHandshakePayload_t {
    uint8_t  step;              // 0=JOIN_REQ (Joiner->Leader), 1=JOIN_ACK (Leader->Joiner)
    uint8_t  target_src_id;     // Target node ID (0xFF for JOIN_REQ)
    uint16_t group_id;          // Target group_id from PKT_GROUP_ANNOUNCE
    uint8_t  ephem_pubkey[32];  // Sender's ephemeral X25519 public key
    uint8_t  wrapped_key[16];   // step=1 only: AES-GCM(ECDH_shared, K_group)
    uint8_t  wrap_tag[4];       // step=1 only: 4-byte GCM auth tag over wrapped_key
};
```

#### `0xFF` — Open Emergency & Siren Exception (`PKT_EMERGENCY_ECALL`, 19 B Payload / 29 B Wire, ~67 ms)
Deliberately broadcast unencrypted on CH 1 (in parallel with encrypted alerts to Group CH 4 & Home CH 3) during true crash/siren emergencies:
```cpp
struct __attribute__((packed)) OmbEmergencyEcallPayload_t {
    uint8_t  alert_subtype;     // 0x01=Siren/Emergency Vehicle, 0x02=Crash/eCall, 0x03=SOS
    uint64_t sender_uid;        // 64-bit hardware UID
    int32_t  lat_1e7;           // Crash location WGS84 * 1e7
    int32_t  lon_1e7;
    uint16_t valid_duration_ms; // Alert validity window (e.g. 10000 ms)
};
```

### 5.2 Channel 2 — Private Convoy Data & FRW (`868.450 MHz`, `encrypted = 1`, `K_group`)

#### `0x20` — Tactical Relative Radar & Telemetry (`PKT_GROUP_RADAR`, 15 B Payload / 29 B Wire, ~45 ms)
```cpp
struct __attribute__((packed)) OmbGroupRadarPayload_t {
    int32_t  lat_1e7;           // WGS84 * 1e7
    int32_t  lon_1e7;           // WGS84 * 1e7
    int16_t  altitude_m;        // Altitude MSL (-500 .. +8000 m)
    uint8_t  speed_kmh;         // 0 .. 255 km/h
    uint8_t  heading_div2;      // Heading / 2 (0..179 -> 0..358 deg)
    int8_t   lean_angle_deg;    // Lean angle (-60 .. +60 deg)
    uint8_t  status_flags;      // Bit 0: GNSS-Lock, Bit 1: KL15, Bit 2: Split-Warn, Bit 3..7: State
    uint8_t  batt_soc_pct;      // 0..100 %
};
```

#### `0x21` — First-Receiver-Wins Audio Arbitration (`PKT_FRW_BRIDGE_LOCK`, 6 B Payload / 20 B Wire, ~37 ms)
```cpp
struct __attribute__((packed)) OmbFrwBridgeLockPayload_t {
    uint8_t  source_net;        // 0=SENA, 1=CARDO, 2=OMM_24G, 3=PMR_DMR
    uint8_t  target_net;        // Target network for audio translation
    uint8_t  bridge_state;      // 0=RELEASE, 1=ACQUIRE, 2=HOLD
    uint8_t  dnt_flags;         // Bit 0: FLAG_DO_NOT_TRANSLATE active
    uint16_t lock_seq;          // Speech phase sequence number
};
```

#### `0x22` — Group Lifecycle Control (`PKT_GROUP_CONTROL`, 6 B Payload / 20 B Wire, ~37 ms)
```cpp
struct __attribute__((packed)) OmbGroupControlPayload_t {
    uint8_t  ctrl_cmd;          // 1=PAUSED, 2=RESUME, 3=PRE_DISPERSE, 4=SPLIT_ALERT, 5=KEY_ROTATE
    uint8_t  target_node;       // 0xFF = broadcast all, else target node ID
    uint16_t param_u16;         // Sub-group ID or timeout in seconds
    uint16_t distance_m;        // Separation distance in meters on SPLIT_ALERT
};
```

### 5.3 Channel 3 — Private Smart Home, Smart-Keyfob & Sentry (`868.000 MHz`, `encrypted = 1`)

#### `0x30` — Periodic Tracker Beacon (`PKT_TRACKER_BEACON`, 14 B Payload / 28 B Wire, ~300 ms → `TARGET_HOME`)
```cpp
struct __attribute__((packed)) OmbTrackerBeaconPayload_t {
    int32_t  lat_1e5;           // WGS84 * 1e5 (~1.1 m resolution, 0 if no fix)
    int32_t  lon_1e5;
    uint8_t  speed_kmh;         // 0 .. 255 km/h
    uint16_t batt_mv;           // Battery voltage in mV
    uint8_t  device_class;      // 0=WISHMESH_TAG, 1=OMB_BIKE, 2=SMART_KEYFOB
    uint8_t  state_flags;       // Bit 0: GNSS-Valid, Bit 1: Moving, Bit 2: Parked/Armed,
                                // Bit 3: Low-Batt Dying Gasp, Bit 4: KL15/Charging
    uint8_t  temp_c_offset40;   // Ambient temperature + 40 (-40..+215 C)
};
```

#### `0x31` — Smart-Keyfob Command & Ack (`PKT_KEYFOB_CMD`, 6 B Payload / 20 B Wire, ~243 ms → `K_omb_fob`)
```cpp
struct __attribute__((packed)) OmbKeyfobCmdPayload_t {
    uint8_t  cmd;               // 0x01=ARM, 0x02=DISARM, 0x03=ALARM_ACK, 0x04=FIND_BIKE,
                                // 0x05=STATUS_REQ, 0x80=ACK_REPLY (dir=1 Bike->Fob)
    uint8_t  armed_state;       // 0=DISARMED, 1=ARMED, 2=ALARM_ACTIVE
    uint16_t ref_frame_cnt_lo;  // Low 16 bits of acknowledged command frame_cnt
    uint8_t  bike_soc_pct;      // Bike UPS SoC (0..100 %)
    uint8_t  fob_soc_pct;       // Keyfob SoC (0..100 %)
};
```

#### `0x32` — Bike-Sentry Theft / Tamper Alarm (`PKT_BIKE_ALARM`, 14 B Payload / 28 B Wire, ~300 ms → `TARGET_FOB` + `TARGET_HOME`)
```cpp
struct __attribute__((packed)) OmbBikeAlarmPayload_t {
    uint8_t  alarm_source;      // 0x01=BCM, 0x02=IMU_MOVE/SHOCK, 0x03=CASSETTE_THEFT, 0x04=BATT_CUT
    uint8_t  severity;          // 1=WARN, 2=CRITICAL_THEFT
    int32_t  lat_1e5;           // Last known parked coordinates
    int32_t  lon_1e5;
    uint16_t v_kl30_mv;         // Starter battery voltage in mV
    uint8_t  ups_soc_pct;       // Internal UPS SoC (0..100 %)
    uint8_t  flags;             // Bit 0: Buddy-Relay, Bit 1: Siren active
};
```

#### `0x33` — Standby & Long-Term Storage Battery Health (`PKT_BATTERY_HEALTH`, 10 B Payload / 24 B Wire, ~271 ms → `TARGET_HOME`)
```cpp
struct __attribute__((packed)) OmbBatteryHealthPayload_t {
    uint16_t v_kl30_mv;         // Starter battery voltage in mV (GPIO 49 ADC1_CH7)
    uint16_t v_ups_mv;          // Central Box UPS LiPo voltage in mV (GPIO 45 ADC1_CH3)
    uint8_t  soc_ups_pct;       // Central Box UPS SoC (0..100 %)
    uint8_t  soc_fob_pct;       // Last known Keyfob SoC (0xFF = unknown)
    int8_t   temp_celsius;      // Ambient / NTC temperature (-40 .. +85 C)
    uint8_t  alert_flags;       // Bit 0: KL30 Warn, Bit 1: KL30 Crit, Bit 2: UPS Warn,
                                // Bit 3: Fob Warn, Bit 4: Long-Term Storage Hibernate
    uint16_t sleep_interval_min;// Next scheduled RTC wakeup interval in minutes
};
```

### 5.4 Channel 4 — Private Voice Fallback & Split Rescue (`869.525 MHz`, `+22 dBm`, `encrypted = 1`, `K_group`)

#### `0x40` — Discrete Codec2 PTT Voice Burst (`PKT_VOICE_BURST`, 4 B Subheader + 1..225 B Audio → max 243 B Wire, ~185 ms/Frag)
```cpp
struct __attribute__((packed)) OmbVoiceBurstHeader_t {
    uint8_t  codec_id;          // 0x01=Codec2_1200bps, 0x02=Codec2_700C, 0x03=Opus_6kbps
    uint8_t  talk_burst_id;     // Rolling ID of this PTT voice burst
    uint8_t  frag_idx;          // 0-based fragment index (0 .. frag_total-1)
    uint8_t  frag_total;        // Total fragment count (e.g. 2 for 3 s Codec2)
    // Immediately following: codec_data[1..225] (length from SX1262 RxBufferStatus)
};
```

#### `0x41` — Long-Range Split-Rescue Beacon (`PKT_SPLIT_RESCUE_BEACON`, 16 B Payload / 30 B Wire, ~31 ms)
```cpp
struct __attribute__((packed)) OmbSplitRescuePayload_t {
    int32_t  lat_1e7;           // High-precision GPS position of separated rider
    int32_t  lon_1e7;
    uint8_t  speed_kmh;         // 0 = bike stopped (for HUD/PWA status display)
    uint8_t  heading_div2;      // Heading / 2
    uint16_t v_kl30_mv;         // Vehicle voltage (breakdown detection)
    uint8_t  split_reason;      // 0=DOUBT_EXPIRED, 1=MANUAL_PTT, 2=STALLED, 3=CRASH_FOLLOWUP
    uint8_t  batt_soc_pct;      // 0..100 %
    uint16_t split_age_s;       // Seconds since 2.4 GHz intercom loss
};
```

---

## 6. Interfaces & Cross-References

1. **OMM 2.4 GHz HD-Audio Cartridge Module:**  
   Specification of the 2.4 GHz swap cartridge for Bay 1 or Bay 2, the TDMA superframe model, and PWA multicast/encryption channels are documented in [04b - OMM 2.4 GHz Intercom & OEM Cartridge](04b_omm_intercom_module.md).
2. **Dead Reckoning (ADR), IMU Sensor Fusion & Telemetry Blackbox:**  
   The 15-state Error-State Kalman Filter (ES-EKF) fusing u-blox SAM-M10Q GNSS with CAN wheel speed, lean-angle telemetry, and 1-PPS action-camera sync is documented in [06 - Telemetry, Sensor Fusion, Blackbox & WebDAV](06_telemetry_blackbox_webdav.md).
