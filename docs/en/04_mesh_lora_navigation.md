# 04 - Mesh Network, LoRa & GNSS Navigation

This document specifies the communication and positioning architecture of OpenMotorBridge v10.0 Standardized Node Architecture: the OpenMotorMesh (OMM) protocol with **Dynamic Leader Election (DLE)**, large group convoy partitioning, the **868 MHz LoRa Long-Range fallback**, and the **10 Hz Multi-GNSS engine (u-blox SAM-M10Q)** with dead-reckoning and video telemetry synchronization.

---

## 1. Dual-PHY Hybrid Mesh Architecture (2.4 GHz HiFi & 868 MHz LoRa)

To balance wide audio bandwidth with long-range offroad resilience, OpenMotorBridge combines two complementary radio layers:

```
+------------------------------------------------------------------------+
|                   HYBRID DUAL-PHY RADIO ARCHITECTURE                   |
+-----------------------------------+------------------------------------+
| LAYER 1: 2.4 GHz Proximity Mesh   | LAYER 2: 868 MHz LoRa Backbone     |
+-----------------------------------+------------------------------------+
| * Frequency: 2.402 - 2.480 GHz    | * 4-Ch EU/CH: 868.000/200/450 & 869.525 MHz |
| * Full-Duplex Intercom & OMM Sled | * Modulation: LoRa CSS (BW 125/250 kHz)     |
| * Codec: Opus 24k / Intercom Mesh | * Codec: Codec2 1200 bps PTT (CH4 +22 dBm)  |
| * Range: Up to 1.2 km line-of-sight| * Range: Up to 15.0 km non-LOS/Pass         |
| * Dedicated Pod 1 & 2 RF Flanks   | * Unified 0xAB AES-128-GCM Packet Format    |
+-----------------------------------+------------------------------------+
```

### 1.1 Universal, Clean RF & Spectrum Architecture
The system cleanly separates all frequency bands to completely prevent receiver desensitization (De-Sensing):
* **Shielded 4-Wire Automotive Bus (Physical Backbone):** Replaced legacy 6.5 GHz UWB in v10.0. Interconnects Front Node (PCBA 05), Central Box (PCBA 01), and saddlebag pods (PCBA 03) via shielded automotive 4-wire cable (`VCC_BUS` 12V/PD, `GND`, `USB_D-`, `USB_D+`) routed through the Harley frame wire caddy with zero tank lifting, offering $< 0.2\,\text{ms}$ latency and native USB 2.0 WebUSB flashing.
* **868 MHz LoRa (Central Box PCBA 01):** Integrated directly on the Central Box mainboard and powered by the UPS battery rail for 24/7 theft sentry and emergency group-split fallback. Uses an internal Taoglas FXP895 flex antenna in the enclosure lid.
* **Multi-GNSS & Cockpit Sensors (Front Node PCBA 05):** u-blox SAM-M10Q (with integrated $15 \times 15\,\text{mm}$ patch antenna), TI TMP117 ($\pm 0.1^\circ\text{C}$ precision temp), and TI OPT3001 ambient light sensor mounted in the cold air scoop via Qwiic port `J12`.
* **2.4 GHz:** Exclusively reserved for helmet audio links (Pod 1 Sena SPIDER X Slim, Pod 2 Cardo Packtalk Edge) and smartphone BLE. OMM 2.4 GHz operates as an optional swap cartridge in Pod 1 or Pod 2 (never co-located in the same enclosure with Sena/Cardo).

### 1.2 4-Channel LoRa 868/869 MHz RF Plan & ETSI / BAKOM Compliance (SSOT v2)

The Semtech SX1262 transceiver on the Central Box (`PCBA 01`, 32 MHz TCXO @ 1.8 V) and Smart-Keyfob (`PCBA 07`) operates across **four non-overlapping channels** governed by [`data/lora_rf_plan.json`](../../data/lora_rf_plan.json). All four channels use SX1262 **hardware 16-bit LoRa CRC (`CrcOn = 0x01`)**, Explicit Header, `SyncWord = 0x1424`, and **no** redundant software CRC inside the payload:

| Channel | Frequency & Band | Subband (ERC 70-03) | Max TX / DC | SF / BW / CR | Preamble | Protection | Typ. Airtime |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **CH 1 (Discovery)** | **`868.200 MHz`**<br>`868.138–868.263` | `h1.4` (`868.0–868.6`) | `+14 dBm` / `1 %` | `SF7 / 125 kHz / CR 4/5` | 8 | **Open** *(Announce, X25519 ECDH, eCall `0xFF` only — NO telemetry/GPS/voice)* | `67–118 ms` |
| **CH 2 (Group Data)** | **`868.450 MHz`**<br>`868.325–868.575` | `h1.4` (`868.0–868.6`) | `+14 dBm` / `1 %` | `SF8 / 250 kHz / CR 4/5` | 8 | **AES-128-GCM** *(Ephemeral `K_group`)* | `37–45 ms` |
| **CH 3 (Home & Fob)** | **`868.000 MHz`**<br>`867.938–868.063` | `h1.3/h1.4` (`AT+TXCH=18`) | `+14 dBm` / `1 %` | `SF9 / 125 kHz / CR 4/7` | 12 | **AES-128-GCM** *(Per-Device HKDF / BLE-ECDH)* | `243–300 ms` |
| **CH 4 (Voice & Split)** | **`869.525 MHz`**<br>`869.400–869.650` | **`h1.6 / g3`** (`869.40–869.65`) | **`+22 dBm` / `10 %`** | `SF7 / 250 kHz / CR 4/5` | 8 | **AES-128-GCM** *(Ephemeral `K_group`)* | `31 ms` *(Split)*<br>`185 ms/Frag` *(Voice)* |

* **Per-Device Key Isolation (Zero Manual Hex-Key Entry):** The Waveshare USB-TO-LoRa-HF container (`AT+TXCH=18`, transparent UART↔LoRa modem) holds a single auto-generated 256-bit `HOME_MASTER_KEY` and derives each device key on-the-fly via `K_dev_home = HKDF-SHA256(HOME_MASTER_KEY, "omb-ch3-home", key_id_le)[0..15]`. Each device stores only its own derived key (`K_omb_home`, `K_fob_home`, `K_tag_home`), so a lost keyfob or tag reveals zero other device keys and is revoked via a single `key_id` blacklist entry.
* **Direct Bike ↔ Keyfob Link (`K_omb_fob`):** Established automatically via one-time BLE X25519 ECDH pairing (up to 4 paired keyfobs per bike, individually revocable, 100 % independent of any Smart-Home system). The `dir` bit (`0` = Dev→Home / Fob→Bike, `1` = Bike→Fob reply/alarm) is authenticated in both AAD and the 12-byte GCM IV, preventing reflection attacks and bidirectional nonce collisions.
* **Backend-Agnostic 18-Byte BLE-GATT Provisioning (`OmbHomeKeyProvision_t`):** `PCBA 01`, `PCBA 07`, and Wishmesh tags expose one minimal 18-byte BLE-GATT write (`key_id[2] || aes128_key[16]`, writable only in active pairing mode). A rider's smartphone app can act as a live **Proxy-Peering** bridge (fetching `(key_id, K_dev_home)` from the Raspi/Smart-Home server over Wi-Fi/cellular and writing it via BLE at the motorcycle), or any other backend can deliver the same 18 bytes via QR/WebUSB. Wishmesh tags enable BLE briefly for onboarding and disable BLE permanently afterward.

---

## 2. Layer 2: 802.11s-Light Loop Prevention & Managed Forwarding

OpenMotorMesh implements routing and loop-prevention mechanisms adapted from IEEE 802.11s directly on Layer 2:

```
 0                   1                   2                   3
 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
| Mesh Control  |   Hop Limit   |     Mesh Sequence Number      |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                     Originator Node MAC                       |
|                       (Bytes 0..3)                            |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|  Originator MAC (4..5)        |      Target Node MAC (0..1)   |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                      Target MAC (2..5)                        |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
| Payload: 6LoWPAN / IPv6 Multicast / RTP / Opus Audio ...      |
```

* **Hop Limit (TTL):** Decremented at each relay hop ($T_{\text{max}} = 5$).
* **Sequence Cache:** Each node maintains a 64-entry sequence cache; duplicates are discarded immediately in hardware.

### 2.1 Layer-2 Frame Header C++ Struct & Duplicate Filter
```cpp
struct MeshHeader_t {
    uint8_t  meshFlags;     // Priority & Type Flags (Bit 0..2: Prio, Bit 3..7: Type)
    uint8_t  hopLimit;      // TTL decrement per hop (Loop prevention, Default = 5)
    uint16_t meshSeqNum;    // Monotonic transmission ID
    uint8_t  originMac[6];  // Originator node MAC (derived from DS2401 UID)
    uint8_t  targetMac[6];  // Multicast (ff:ff:...) or Unicast Node MAC
} __attribute__((packed));

void onRawPacketReceived(uint8_t* rawData, size_t len) {
    if (len < sizeof(MeshHeader_t)) return;
    
    MeshHeader_t* meshHdr = (MeshHeader_t*)rawData;
    uint8_t* payload = rawData + sizeof(MeshHeader_t);
    size_t payloadLen = len - sizeof(MeshHeader_t);

    // 1. Layer-2 Loop & Duplicate Filter
    if (meshHdr->hopLimit == 0) return;
    if (checkAndRegisterL2Duplicate(meshHdr->originMac, meshHdr->meshSeqNum)) {
        return; // Duplicate discarded -> Saves CPU and DMA overhead
    }

    // 2. Local Processing (Audio playout or radar decoding)
    processL3Payload(payload, payloadLen);

    // 3. Managed Forwarding: Relay transmission if node is elected master
    if (currentRideMode == MODE_RELAY_AR) {
        meshHdr->hopLimit--;
        broadcastForward(rawData, len);
    }
}
```

---

## 3. Layer 3 & 4: 6LoWPAN, IPv6 Multicast & Audio Streaming

* **Multicast Routing:** Voice payloads are transmitted via IPv6 Multicast to group addresses (e.g. `ff02::1`). A single packet reaches all convoy participants without unicast duplication.
* **Header Compression (6LoWPAN per RFC 6282):** Compresses the 40-byte IPv6 header down to 2 to 4 bytes for minimal RF airtime overhead.
* **Autonomous Addressing (SLAAC):** Each node derives its Link-Local address (`fe80::/64`) autonomously from the 64-bit DS2401 silicon UID.

---

## 4. Dynamic Leader Election (DLE) Algorithm

The mesh dynamically and autonomously elects the optimal gateway master (Cluster Head) within each RF cell:

$$\text{Score}_{\text{DLE}} = S_{\text{HW}} + S_{\text{PWR}} + S_{\text{GNSS}} + S_{\text{LORA}} + S_{\text{UPTIME}} + S_{\text{MIC}}$$

| Parameter | Condition | Points |
| :--- | :--- | :---: |
| **S_HW (Hardware Tier)** | Sena Apex (Mesh 3.0) OR Cardo Edge (DMC Gen2) docked | **+60 Pts** |
| | Sena Legacy / Cardo DMC Gen1 docked | +30 Pts |
| **S_PWR (Power Supply)** | Ignition Active (KL15 > 12.5 V via LM5164) | **+20 Pts** |
| | UPS Battery Buffer Mode (> 3.8 V) | +5 Pts |
| **S_GNSS (Position Lock)**| 3D Fix with PDOP < 1.5 & 1-PPS Lock | **+10 Pts** |
| **S_LORA (Link Quality)** | Average neighbor RSSI > -85 dBm | **+10 Pts** |
| **S_MIC (Acoustic Sensor)**| IP67 Front Ambient Mic active (`FEAT_ENV_MIC`) | **+5 Pts** |
| **S_UPTIME (Hysteresis Guard)**| Currently active leader (prevents thrashing) | **+15 Pts** |

### 4.1 Node Capability Vector & Smart Convoy Functions
Nodes announce their hardware feature set in periodic DLE beacon frames:

```cpp
enum OmmFeatureBits : uint8_t {
    FEAT_DUAL_MESH_BRIDGE  = (1 << 0), // Sena + Cardo active (+60 Pts)
    FEAT_LORA_HIGH_POWER   = (1 << 1), // SX1262 +22 dBm PA
    FEAT_GNSS_1PPS_LOCK    = (1 << 2), // Hardware timecode reference
    FEAT_CAN_TELEMETRY     = (1 << 3), // OBD2 / CAN-Bus active
    FEAT_ENV_MIC_ACTIVE    = (1 << 4), // Front Ambient Mic active (+5 Pts)
    FEAT_USV_BAT_BUFFER    = (1 << 5)  // UPS battery buffer capable
};
```

1. **🚨 Convoy Siren Early Warning:**
   * When the front mic of the lead motorcycle detects emergency sirens ($350\dots 1000\,\text{Hz}$ warble from an approaching emergency vehicle at an intersection), the node transmits an `ALERT_SIREN_APPROACHING` broadcast packet.
   * Following riders receive an acoustic warning beep in their helmet before the vehicle is directly audible to them.
2. **🎙️ Guide Pass-Through (Toll / Border Control Channel):**
   * At toll booths or checkpoints, the convoy leader can route their front ambient mic into the group mesh for 10 seconds via handlebar button, broadcasting instructions clearly to all group members.

### 4.2 Adaptive Tiered QoS (Bandwidth & Range Cascades)
To prevent sudden communication dropouts, OMM operates a 3-tier cascade:
1. **Tier 1 - Proximity (< 500 m, 2.4 GHz):** Full-Duplex HD Voice, A2DP Music Sharing, and Nav Ducking active. LoRa sends background pings (Duty Cycle $< 0{,}1\,\%$).
2. **Tier 2 - Edge Range (500 m - 1.2 km):** As Link Quality drops, Music Sharing pauses automatically to dedicate 100% of RF channel bandwidth to speech.
3. **Tier 3 - Extended / Severed (1 km - 15 km, 868 MHz LoRa):**
   * Music Sharing: OFF.
   * GPS Convoy Radar & Telemetry: 100% active on cockpit dashboard.
   * Voice: Automatic fallback to Codec2 (1200 bps narrow-band PTT radio).

### 4.3 Cluster Partitioning & Inter-Cluster Gateway Relay
When a convoy is divided by terrain or traffic lights, automatic cluster partitioning activates:

```mermaid
sequenceDiagram
    participant VG as Lead Group (Bikes 1-3)
    participant L1 as Leader 1 (Bike 1)
    participant L2 as Leader 2 (Bike 4)
    participant HG as Trailing Group (Bikes 4-6)

    Note over VG,HG: Unified Convoy (Leader 1 active on 2.4 GHz)
    Note over VG,HG: Group splits (e.g. traffic light turns red)
    HG->>HG: 2.4 GHz Beacon from Leader 1 lost -> DLE re-election
    HG->>L2: Bike 4 elected autonomous Leader 2
    Note over VG: Local 2.4 GHz Mesh active (HD Voice)
    Note over HG: Local 2.4 GHz Mesh active (HD Voice)
    HG->>L2: Bike 5 speaks in trailing group 2.4 GHz mesh
    L2->>L2: VAD Trigger: Voice active locally, cluster severed
    L2->>L1: Send Codec2 Audio Packet (300 B) via 868 MHz LoRa
    L1->>VG: Decompress & inject audio into Lead Group 2.4 GHz mesh
    Note over VG: Lead Group hears: "Stopped at red light!"
```

1. **Sub-Leader Election:** The trailing group detects lost sync beacons ($T_{\text{timeout}} > 500\,\text{ms}$) and instantly elects Bike 4 as local Leader 2.
2. **Local HD Audio Maintained:** Both clusters maintain local high-bandwidth 2.4 GHz intercom without interruption.
3. **LoRa Cross-Gateway Bridge:** When voice is spoken in either sub-group, the local leader compresses it to Codec2 (1200 bps) and beams it across the 868 MHz LoRa link to the remote leader for local re-injection.
4. **Cluster Fusion (Re-Merge):** When the trailing group closes distance ($< 400\,\text{m}$), Leader 2 detects Leader 1, yields master role, and closes the LoRa bridge seamlessly.

### 4.4 Unified LoRa v2 Packet Format (`magic = 0xAB`, All 4 Channels, Zero Software CRC)

All packets across CH 1–CH 4 share one packed little-endian **8-byte base header** (`OmbLoraHeader_t`). Software CRC fields are eliminated completely because SX1262 hardware 16-bit CRC (`CrcOn = 0x01`) protects every frame at the PHY layer, and CH 2/3/4 add a **4-byte AES-128-GCM authentication tag** over header AAD + ciphertext:

```cpp
struct __attribute__((packed)) OmbLoraHeader_t {
    uint8_t  magic_ver;     // 0xAB = OMB LoRa v2 unified frame
    uint8_t  chan_flags;    // Bit 7..6: channel_id (0=CH1, 1=CH2, 2=CH3, 3=CH4)
                            // Bit 5:    dir (0=Dev->Home / Fob->Bike / Tx, 1=Bike->Fob / Reply)
                            // Bit 4:    encrypted (1=AES-128-GCM + 4B tag; 0=open CH1 ONLY)
                            // Bit 3..0: reserved (0)
    uint16_t key_id;        // CH3: per-device/link key_id | CH2/4: group_id | CH1: 0/target
    uint32_t frame_cnt;     // Monotonic 32-bit anti-replay counter (NVS checkpointed)
};
// Followed by: [ uint8_t pkt_type | uint8_t src_id | payload[M] ]
// (Encrypted via AES-128-GCM + 4-byte auth_tag on CH2/CH3/CH4; plaintext on CH1 only!)
```

#### Channel 1 Open Discovery, X25519 ECDH & Emergency eCall (`868.200 MHz`, `encrypted = 0`)
* **`0x10` `PKT_GROUP_ANNOUNCE`** (18 B payload / 28 B wire, ~67 ms): `group_id (u16)`, `lifecycle_state (u8)`, `member_count (u8)`, `data_chan_idx (u8)`, `voice_chan_idx (u8)`, `heading_div2 (u8)`, `speed_bucket (u8)`, `leader_cap_flags (u8)`, `join_policy (u8)`, `group_nonce_hash (u64)` — *strictly no GPS or vehicle telemetry*.
* **`0x11` `PKT_ECDH_HANDSHAKE`** (36–56 B payload / 46–66 B wire, ~90–118 ms): `step (u8: 0=JOIN_REQ, 1=JOIN_ACK)`, `target_src_id (u8)`, `group_id (u16)`, `ephem_pubkey[32]` (X25519), plus `wrapped_key[16]` + `wrap_tag[4]` on `step=1`.
* **`0xFF` `PKT_EMERGENCY_ECALL`** (19 B payload / 29 B wire, ~67 ms): `alert_subtype (u8: 1=Siren, 2=Crash_eCall, 3=SOS)`, `sender_uid (u64)`, `lat_1e7 (i32)`, `lon_1e7 (i32)`, `valid_duration_ms (u16)` — *sole deliberate plaintext emergency exception on CH 1 (also sent encrypted on CH 4 & CH 3)*.

#### Channel 2 Private Group Data & Link-State FRW (`868.450 MHz`, `encrypted = 1`, `K_group`)
* **`0x20` `PKT_GROUP_RADAR`** (15 B payload / 29 B wire, ~45 ms): `lat_1e7 (i32)`, `lon_1e7 (i32)`, `altitude_m (i16)`, `speed_kmh (u8)`, `heading_div2 (u8)`, `lean_angle_deg (i8)`, `status_flags (u8)`, `batt_soc_pct (u8)`.
* **`0x21` `PKT_FRW_BRIDGE_LOCK`** (6 B payload / 20 B wire, ~37 ms): `source_net (u8)`, `target_net (u8)`, `bridge_state (u8)`, `dnt_flags (u8)`, `lock_seq (u16)`.
* **`0x22` `PKT_GROUP_CONTROL`** (6 B payload / 20 B wire, ~37 ms): `ctrl_cmd (u8: PAUSED/RESUME/PRE_DISPERSE/SPLIT_ALERT/KEY_ROTATE)`, `target_node (u8)`, `param_u16 (u16)`, `distance_m (u16)`.

#### Channel 3 Private Smart Home, Smart-Keyfob & Bike-Sentry (`868.000 MHz`, `encrypted = 1`, `K_dev_home` / `K_omb_fob`)
* **`0x30` `PKT_TRACKER_BEACON`** (14 B payload / 28 B wire, ~300 ms → `TARGET_HOME`): `lat_1e5 (i32)`, `lon_1e5 (i32)`, `speed_kmh (u8)`, `batt_mv (u16)`, `device_class (u8: TAG/BIKE/FOB)`, `state_flags (u8: GNSS/Moving/Parked/LowBatt/KL15)`, `temp_c_offset40 (u8)`.
* **`0x31` `PKT_KEYFOB_CMD`** (6 B payload / 20 B wire, ~243 ms → `K_omb_fob`, `dir=0` Fob→Bike / `dir=1` Reply): `cmd (u8: ARM/DISARM/ALARM_ACK/FIND_BIKE/STATUS_REQ/ACK_REPLY)`, `armed_state (u8)`, `ref_frame_cnt_lo (u16)`, `bike_soc_pct (u8)`, `fob_soc_pct (u8)`.
* **`0x32` `PKT_BIKE_ALARM`** (14 B payload / 28 B wire, ~300 ms → `TARGET_FOB` + `TARGET_HOME`): `alarm_source (u8: BCM/IMU_MOVE/CASSETTE/BATT_CUT)`, `severity (u8)`, `lat_1e5 (i32)`, `lon_1e5 (i32)`, `v_kl30_mv (u16)`, `ups_soc_pct (u8)`, `flags (u8)`.
* **`0x33` `PKT_BATTERY_HEALTH`** (10 B payload / 24 B wire, ~271 ms → `TARGET_HOME`): `v_kl30_mv (u16)`, `v_ups_mv (u16)`, `soc_ups_pct (u8)`, `soc_fob_pct (u8)`, `temp_celsius (i8)`, `alert_flags (u8)`, `sleep_interval_min (u16)`.

#### Channel 4 Private Voice Fallback & Split Rescue (`869.525 MHz`, `+22 dBm`, `10 %` DC, `encrypted = 1`, `K_group`)
* **`0x40` `PKT_VOICE_BURST`** (4 B subheader + 1..225 B audio → max 243 B wire < 255 B SX1262 FIFO, ~185 ms/fragment): `codec_id (u8)`, `talk_burst_id (u8)`, `frag_idx (u8)`, `frag_total (u8)` + `codec_data[1..225]`.
* **`0x41` `PKT_SPLIT_RESCUE_BEACON`** (16 B payload / 30 B wire, ~31 ms): `lat_1e7 (i32)`, `lon_1e7 (i32)`, `speed_kmh (u8)`, `heading_div2 (u8)`, `v_kl30_mv (u16)`, `split_reason (u8)`, `batt_soc_pct (u8)`, `split_age_s (u16)`.

---

## 5. Universal Group-Split LoRa Fallback Engine & OMM 2.4 GHz Swap Cartridge

OpenMotorBridge solves the critical problem of convoy separations during alpine rides through an autonomous, multi-tier fallback engine:

### 5.1 Automatic Tiered Failover (Group-Split Rescue Engine)
1. **Heartbeat Link Supervision:**
   * The Central Box continuously monitors the connection health of the active intercom mesh (Pod 1 Sena, Pod 2 Cardo, or OMM).
   * If the RF link to any group member drops for **$> 5.0\,\text{s}$** (e.g. falling behind a mountain pass ridge or engine breakdown), OMB instantly executes Tier 1:
2. **Tier 1 - Encrypted Split Rescue Beacon (`0x41` on CH 4, `869.525 MHz`, `+22 dBm`, `10 %` DC):**
   * Transmits an AES-128-GCM encrypted 30-byte wire frame (`airtime ≈ 31 ms`, 100% legal inside EU/CH `h1.6` subband).
   * Contents: Node ID, precision GNSS coordinates (SAM-M10Q), speed, heading, starter battery voltage, split reason, and vehicle stop flag.
3. **Tier 2 - Acoustic Text-to-Speech (TTS) In-Helmet Announcement:**
   * The Central Box of the remaining convoy members synthesizes a clear voice alert directly into the headsets of the road captain and group:
     > *"🚨 Alert: Lukas 1.4 km behind, vehicle stopped."*
   * Zero-Distraction: The lead rider does not need to pull over or divert attention to an LCD screen.
4. **Tier 3 - Discrete PTT Voice Burst via Codec2 (1200 bps) (`0x40` on CH 4, `869.525 MHz`, `+22 dBm`):**
   * If the separated rider requires immediate assistance, pressing the handlebar PTT keys a discrete voice burst (never a continuous stream).
   * OpenMotorBridge compresses a **3-second voice message** using **Codec2 (1200 bps)** into **450 bytes**, split cleanly into **2 SX1262-FIFO-compliant fragments** (≤ 225 B audio / 243 B wire each, `< 255 B` FIFO cap).
   * Transmission over CH 4 takes **$\approx 185\,\text{ms}$ per fragment ($\approx 370\,\text{ms}$ total)** — legally compliant inside the `10 %` (`360 s/h`) subband (> 950 bursts/hour), penetrating $1\dots 15\,\text{km}$ through mountainous terrain.

### 5.2 OMM 2.4 GHz as an Optional Pod Inlay / Module (Pod 1 / Pod 2)
* For pure OpenMotorMesh group rides or support vehicle convoys (Mode B), riders can insert the **OMM 2.4 GHz Module** (PCBA 09 UCS Module or PCBA 03 with ESP32-C6) into Pod 1 or Pod 2.
* Power and digital audio are supplied directly through the shielded 4-wire automotive USB-PD bus into the monolithic pod via native USB Audio Class (UAC2). See **[Chapter 04b](04b_omm_intercom_module.md)** for full hardware and RF specifications.

### 5.3 Architectural Decision: Why Decentralized LoRa Mesh over Cellular (LTE-M / Cloud)?

Conventional telematics systems rely on cellular modems (LTE-M / NB-IoT) connected to centralized cloud backends. For motorcycle group touring, this paradigm was intentionally rejected:

| Criterion | Centralized Cloud Architecture (LTE-M / NB-IoT) | OpenMotorBridge Decentralized (4-Wire Bus + 868 MHz LoRa) |
| :--- | :--- | :--- |
| **Mountain Pass Coverage** | **Frequently 0%** (Dead zones across Alpine passes, gorges, remote trails) | **100% Autonomous** (Direct vehicle-to-vehicle peer-to-peer radio) |
| **Recurring Cost** | Monthly SIM subscriptions, cloud server fees | **Permanently $0 / 0 €** (License-free ISM band, zero operating expenses) |
| **Privacy & GDPR** | Live location profiles logged on remote corporate servers | **100% Sovereign** (Local SD storage, zero external tracking vectors) |
| **Emergency Alert Latency** | 400-1500 ms (round-trip through cellular base stations & broker) | **< 35 ms** (Instant direct RF broadcast to nearby transceivers) |
| **Long-Term Viability** | Bricked if startup server shuts down or API changes | **Indefinite Lifespan** (100% open-source local embedded firmware) |

---

## 6. Automotive Dead Reckoning (ADR) & Sensor Fusion

The GNSS subsystem in the Front Node (**u-blox SAM-M10Q** on `J12` in the cold air scoop) is coupled to the 6-axis IMU (**Bosch BMI270**) and motorcycle wheel speed sensors via a **15-State Error-State Kalman Filter (ES-EKF)**:

```
[ u-blox SAM-M10Q GNSS (10 Hz) ] --(I2C / 4-Wire Bus)-+
[ CAN-Bus Wheel Speed / Velocity ] ---(10-20 Hz)-----+-> [ 15-State Extended Kalman Filter ] --> [ MicroSD: tour.gpx ]
[ Bosch BMI270 Gyro / Accel (I2C) ] --(50-100 Hz)----+        (Dead Reckoning Engine)            (With Lean Angle & G-Force)
```

### 6.1 Continuous Tunnel and Mountain Gorge Tracking
* When satellite signals are lost in tunnels or deep alpine canyons, the Kalman filter continuously integrates wheel velocity and angular yaw/pitch rates.
* Prevents route freezing or erratic map snapping.

### 6.2 MotoGP-Style Telemetry in GPX 2.0 Format
Each trackpoint records comprehensive vehicle dynamics:
* **Lean Angle Left/Right (°):** $\text{Lean\_Angle} = \arctan\left(\frac{v \cdot \dot{\psi}}{g}\right)$
* **Longitudinal and Lateral Acceleration (Braking and acceleration G-forces)**
* **Vehicle Battery Voltage and Satellite Metrics**

```xml
<trkpt lat="47.3769" lon="8.5417">
  <ele>408.2</ele>
  <time>2026-08-23T09:15:00.100Z</time>
  <extensions>
    <omb:telemetry>
      <omb:lean_angle>44.2</omb:lean_angle>
      <omb:speed_kmh>84.6</omb:speed_kmh>
      <omb:accel_g_lon>-0.72</omb:accel_g_lon>
      <omb:battery_v>12.6</omb:battery_v>
      <omb:satellites>18</omb:satellites>
    </omb:telemetry>
  </extensions>
</trkpt>
```

---

## 7. Actioncam Control & 1-PPS Precision Video Synchronization

OpenMotorBridge controls mounted action cameras wirelessly via handlebar controls and embeds sensor telemetry into video containers:

1. **1-PPS Hardware Timestamping:** The GNSS receiver outputs a 1 Hz pulse on `PIN_GNSS_PPS` with $< 15\,\text{ns}$ jitter, keeping video footage and lean angle logs synchronized frame-accurately over multiple hours.
2. **Supported Camera Protocols:**
   * **GoPro (Hero 9/10/11/12/13):** Open GoPro BLE API (GATT Service `0xFEA6`).
   * **Insta360 (X3 / X4 / Ace Pro):** Emulates official Insta360 GPS Smart Remote; telemetry is written natively into GPMF/INSV streams.
   * **DJI (Osmo Action 3/4/5 Pro):** DJI BLE Remote protocol.
3. **Handlebar Switch Gestures (Dual-Input: OEM CAN TRIP Button or Hardware Switch on `J3`):**
   * **Short Tap (< 300 ms):** Start / Stop recording (wakes camera from BLE deep standby; double-beep audio confirmation in helmet).
   * **Press & Hold (> 300 ms):** PTT Push-to-Talk (mesh intercom speech channel active while held).
   * **Double-Click:** Video highlight marker (HiLight tag in MP4/INSV metadata and GPX track).
   * **Apex Auto-Trigger:** Lean angles exceeding $45^\circ$ automatically generate a highlight tag.
