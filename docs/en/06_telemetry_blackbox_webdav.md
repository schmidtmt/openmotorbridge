# 06 - Telemetry Blackbox, SDIO Ringbuffer & WebDAV Sync

This document specifies the storage and telemetry subsystem of OpenMotorBridge v10.0 Standardized Node Architecture: the 4-bit high-speed SDIO bus, the GDPR/BGH-compliant rolling ringbuffer with cryptographic HMAC-SHA256 integrity chaining, the automated TLS-secured WebDAV cloud upload, and the **low-power USB Mass Storage Class (MSC) mode** for direct PC access.

---

## 1. High-Speed SDIO Storage Interface (4-Bit @ 40 MHz)

* **Interface:** Native 4-bit SDIO bus operating at 40 MHz on `J2` (Push-Push MicroSD slot) of `PCBA 01`, wired directly to `ESP32-S31-WROOM-1U`: **`GPIO 55` (`SD_CLK`), `GPIO 59` (`SD_CMD`), `GPIO 58` (`SD_DAT0`), `GPIO 50` (`SD_DAT1`), `GPIO 51` (`SD_DAT2`), `GPIO 52` (`SD_DAT3`)** (Rev 10.1 SSOT, synchronized with [`07_pcba_hardware_architecture.md`](07_pcba_hardware_architecture.md) and [`sdio_ring_buffer.h`](../../firmware/main_controller/src/sdio_ring_buffer.h)).
* **Throughput:** Continuous write speeds $> 12\,\text{MB/s}$ (enabling uninterrupted 10 Hz GPX, IMU, and audio telemetry logging via `esp_vfs_fat_sdmmc_mount()`).
* **Filesystem:** FAT32 with dynamic sector buffering (32 kB cluster size) and real-time capacity queries via `esp_vfs_fat_info()`.
* **Failsafe:** The integrated `BQ24075` UPS buffer guarantees clean `fsync` + `sdio_track_finalize()` closing of FAT file allocation tables during abrupt power losses.

---

## 2. Sensor Fusion & Automotive Dead Reckoning (ADR Engine)

The telemetry subsystem fuses data from the multi-constellation GNSS receiver (**u-blox SAM-M10Q** with integrated $15 \times 15\,\text{mm}$ patch antenna on the Front Node via `J12` Qwiic), the 6-axis IMU (**Bosch BMI270**) on the Central Box, and optional motorcycle wheel speed inputs (via CAN-bus or ABS sensor pulse line) in a **15-State Error-State Extended Kalman Filter (ES-EKF)**:

```
[ u-blox SAM-M10Q GNSS (10 Hz) ] --(I2C / 4-Wire USB)--+
[ CAN-Bus Wheel Speed / Velocity ] ---(10-20 Hz)-----+-> [ 15-State Extended Kalman Filter ] --> [ MicroSD: tour.gpx ]
[ Bosch BMI270 Gyro / Accel (I2C) ] --(50-100 Hz)----+        (Dead Reckoning Engine)            (With Lean Angle & G-Force)
```

### 2.1 Continuous Tunnel and Mountain Gorge Tracking
* When satellite signals are lost in tunnels, underpasses, dense tree canopy, or narrow mountain ravines:
  * Wheel speed provides precise traveled distance increments ($\Delta s = v \cdot \Delta t$).
  * The BMI270 gyro continuously integrates pitch, roll, and yaw turns.
  * The recorded trajectory advances smoothly on the road centerline without route freezing, clipping, or jumping.

### 2.2 Rejection of Multipath Outliers (Alpine Pass Cliff Filtering)
GNSS multipath reflections (e.g. $40\,\text{m}$ lateral position spikes caused by satellite signals bouncing off vertical rock faces) are automatically detected and discarded: The IMU confirms to the EKF that no matching lateral acceleration occurred physically, keeping the track locked to the actual road.

### 2.3 A-GPS Cold-Start Acceleration & Underground Parking Resilience (COMM_67)

After multi-day storage or when starting inside an underground garage/carport, a standalone GNSS receiver typically requires $28\dots 60+\,\text{seconds}$ to decode broadcast ephemeris at $50\,\text{bit/s}$ from weak satellite signals (Time-To-First-Fix / TTFF).

OpenMotorBridge eliminates this cold-start delay using the intelligent **ESP32-C5 5 GHz Wi-Fi 6 Uplink Manager** on the Front Node (`PCBA 05`), combined with regional filtering and resilient state machine logic:

#### 2.3.1 Underground Parking & Dead-Zone Probing (Non-Blocking Exponential Backoff)
* **Zero Busy-Wait / No Blocking `while(true)` Loop:** When starting in an underground parking garage with no Home Wi-Fi and no mobile reception, the E22 Uplink Manager enters `E22_STATE_OFFLINE_PROBING`.
* **Exponential Scan Intervals ($2\,\text{s} \to 4\,\text{s} \to 8\,\text{s} \to 16\,\text{s} \to \max 30\,\text{s}$):** Network scanning never starves the FreeRTOS supervisor, cockpit OLED HUD, SW3526 fast charging, or handlebar PTT.
* **Cellular Data Verification (`E22_STATE_CHECKING_CELLULAR_INTERNET`):** If the system associates with the rider's phone hotspot while still underground (phone Wi-Fi active, but 0 bars cellular service), the uplink is **not** prematurely declared online. A non-blocking reachability probe checks connectivity with backoff ($2\,\text{s} \to 4\,\text{s} \to 8\,\text{s} \to \max 20\,\text{s}$) until the bike emerges into cellular coverage.
* **AssistNow Autonomous (`CFG-ANA-USE_ANA = 1`):** In complete offline scenarios (neither Home Wi-Fi nor Phone Hotspot available), the Front Node automatically configures the u-blox SAM-M10Q via UBX-CFG-VALSET for internal on-chip orbit prediction (*AssistNow Autonomous*). The module predicts satellite orbits for up to 6 days using previously received broadcast data — delivering a 3D fix in $< 10\,\text{s}$ upon roll-out without requiring any cloud connection.

#### 2.3.2 Real-World Ride-Start Routine, Dynamic Hotspot Announcement (COMM_69) & Hotspot Latch
* **Dynamic Hotspot Announcement via Bluetooth (COMM_69 / USB Packet `0x1D`):**
  1. At ignition ON (`KL15 ON`), the smartphone automatically pairs via Bluetooth with the Front Node (`U2` FSC-BT802) or Central Box (`U9` FSC-BT802).
  2. The Android Companion App (`bar.f0o.omb`) or configured smartphone routine (e.g. Samsung Modes & Routines / Automate / Tasker) triggers the mobile Wi-Fi hotspot upon establishing Bluetooth connection to `OpenMotorBridge`.
  3. **Zero Fuzzy SSID Guessing (`*iPhone*`, `*Pixel*`):** Over the established Bluetooth link (BLE GATT Characteristic or FSC-BT802 SPP Bridge), the smartphone companion app transmits `USB_PKT_PHONE_HOTSPOT_ANNOUNCE` (`0x1D` / `UsbPhoneHotspotAnnouncePkt` containing SSID, WPA passphrase, `hotspot_active`, and `has_cellular_data`).
  4. The Front Node dynamically adopts these credentials at runtime, eliminating manual SSID entry and fragile name pattern matching.
* **The Problem: Smartphone Hotspot Idle Timeout (2 to 5 minutes):**
  * Android and iOS automatically turn off mobile hotspots after $2\dots 5\,\text{minutes}$ if **no** client device associates ("Turn off hotspot automatically when no devices are connected").
  * If the motorcycle remained on Home Wi-Fi during the entire preparation phase (putting on gear, phone in glovebox, gloves on) and only switched upon riding off (`speed >= 15 km/h`), the phone's hotspot would have already timed out and shut down!
* **The Solution: Proactive Hotspot Latch (Client Keep-Alive):**
  1. Upon ignition ON, the Front Node connects to Home Wi-Fi for the first $\sim 1\dots 3\,\text{seconds}$ to download the compact A-GPS ephemeris payload ($< 8\,\text{kB}$).
  2. Immediately upon completing the A-GPS download (or after a 4s settling dwell), the Front Node proactively hands over to the Smartphone Hotspot (`m_phone_ssid`).
  3. **Effect:** The smartphone registers the Front Node as an active Wi-Fi client ("1 device connected"). This **immediately disarms and stops the smartphone's hotspot idle shutoff timer**.
  4. The rider can now take as long as needed (e.g. 5 to 10 minutes idling in Neutral) without the hotspot turning off.
* **Seamless Departure Handover:**
  * When the rider shifts into gear and rides off (**Gear engaged / out of Neutral** AND **Speed $\ge 15\,\text{km/h}$ for $> 3\,\text{seconds}$**, OR Home Wi-Fi RSSI drops below $-85\,\text{dBm}$), the system is already firmly anchored to the Smartphone Hotspot.
  * In active ride mode (`m_ride_in_progress = true`), scanning for stationary home networks is suppressed to prevent signal bouncing at traffic lights.

* **Dormant Sleep / Suspension for Absent Smartphone & Missing Roaming (`E22_STATE_OFFLINE_SUSPENDED`):**
  * **Scenario 1: Smartphone Forgotten / Battery Dead / Phone Switched Off:**
    * Presence detection relies primarily on Bluetooth: If the smartphone is not connected via Bluetooth (`m_phone_bt_connected == false`), OMB immediately knows the phone is not with the rider.
    * It makes **zero sense** on a 4-hour ride to continuously scan the 2.4/5 GHz RF band every 30 seconds.
    * After 3 unsuccessful boot probes without Bluetooth, the Front Node places Wi-Fi scanning into dormant sleep (`E22_STATE_OFFLINE_SUSPENDED`).
    * **Wake-Up Triggers:** The manager wakes up immediately when the smartphone connects via Bluetooth, or when the motorcycle pauses at a stop for $> 15\,\text{seconds}$ in Neutral (e.g. at a fuel station where the rider might power on the phone).
  * **Scenario 2: Touring Abroad without Data Roaming / Prolonged Dead Zones:**
    * The Phone Hotspot associates, but the phone lacks cellular internet (e.g. touring abroad without international data roaming).
    * After 6 unsuccessful internet checks ($\sim 2\,\text{minutes}$), connectivity probing throttles down to **15-minute intervals**.
    * **Effect:** The Wi-Fi association to the phone stays intact (preventing the phone from shutting off the hotspot), but pointless DNS/HTTP pings every 30 seconds are eliminated.
    * Upon stopping at a rest area ($> 15\,\text{s}$ Neutral & $0\,\text{km/h}$), an immediate check is triggered in case the rider turned on roaming.

#### 2.3.3 Regional NVS Filtering & Paced I2C Injection
1. **Regional NVS Filter:** Using the last valid fix coordinates stored in NVS (`lat`, `lon`), the A-GPS client generates a targeted request:
   `GetOnlineData.ashx?token=...;gnss=gps,glo,gal,bds;datatype=eph,alm,aux,pos;lat=%.4f;lon=%.4f;pacc=50000`
   This slashes payload size from $> 50\,\text{kB}$ to **$< 8\,\text{kB}$** (only visible satellites within 50 km).
2. **Paced I2C Injection (128-Byte Slices with 8 ms Delay):** To avoid overflowing the u-blox SAM-M10Q I2C FIFO while active 10 Hz navigation is underway, UBX-MGA frames are injected in 128-byte slices spaced by $8\,\text{ms}$.
3. **Performance Metrics:**
   * **Cold-Start TTFF:** Drops from $\sim 30\,\text{s}$ to **$< 1\dots 1.5\,\text{s}$**.
   * **Acquisition Sensitivity:** Boosted by up to **$+15\,\text{dB}$** (down to $-158\,\text{dBm}$).
   * **Freshness Cache:** Valid for 4 hours; redundant downloads on short fuel stops are skipped.

---

## 3. MotoGP-Style Telemetry & GPX 2.0 XML Specification

Every trackpoint recorded at $10\,\text{Hz}$ is enriched with high-rate motorcycle dynamics:
* **Lean Angle Left/Right (°):** $\text{Lean\_Angle} = \arctan\left(\frac{v \cdot \dot{\psi}}{g}\right)$ (captured independently for left and right curves).
* **Longitudinal & Lateral G-Forces:** Calibrated acceleration ($+g$) and braking deceleration ($-g$) forces.
* **Ambient Temperature (°C):** High-precision ambient air temperature via the 2-tier architecture.
* **Engine RPM:** Direct $10\,\text{Hz}$ engine speed capture via vehicle CAN-bus broadcast.
* **Vehicle Battery Voltage:** Monitors alternator health and stator output under load.
* **1-PPS Hardware Timecode:** Sub-15ns jitter reference for frame-accurate action camera video overlays.
* **CAN Gear Position (`<omb:gear>`):** Active gear (0 = Neutral, 1..6) extracted from vehicle CAN-bus broadcast.
* **Intercom Link QoS (`<omb:comm_tier>`):** Active communication layer (`hd` = 2.4 GHz Opus HD-Voice, `lora` = 868 MHz Codec2 Fallback).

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

### 3.1 2-Tier Architecture for Ambient Temperature Sensing

To strictly avoid running cables through the steering stem to the wireless Front-Node while eliminating false readings from engine heat dissipation, OpenMotorBridge implements a 2-tier sensing design:

```
+-----------------------------------------------------------------------------+
|              2-TIER AMBIENT TEMPERATURE SENSING ARCHITECTURE                |
+-----------------------------------------------------------------------------+
| TIER 1: CAN-Bus Broadcast (BMW R1250/R1300 GS, Harley Pan America / HD-LAN) |
| * Reads OEM ambient/intake air temperature from CAN frames (ID 0x2D0 etc.)  |
| * 0 extra wires, 0 hardware cost, factory calibrated                        |
+-----------------------------------------------------------------------------+
| TIER 2: Front Node Cold-Air Scoop Sensing (Universal / CVO ST / Non-CAN)    |
| * Dedicated sensor (TI TMP117 ±0.1°C & OPT3001 light sensor on J12 Qwiic) on PCBA 05 |
| * Installation: Ram-air intake duct inside fairing / headlight scoop         |
| * Thermal Isolation: Eliminates false readings from engine heat trapped     |
|   around cylinder heads or radiator exhaust                                  |
| * 4-Wire Automotive Bus via Frame Caddy (Zero Tank Lifting): USB (< 0.2 ms) |
+-----------------------------------------------------------------------------+
```

### 3.2 Barometric Altitude Fusion (15-State Kalman Filter)

In addition to GNSS 3D height, a Bosch BMP390 / BMP581 barometric pressure sensor on the Central Box (PCBA 01) measures relative vertical displacement down to $\pm 10\,\text{cm}$. The 15-state Error-State Extended Kalman Filter continuously cross-references barometric delta with u-blox SAM-M10Q 3D GNSS fixes during steady cruise to auto-calibrate QNH reference pressure without any manual zeroing required by the rider.

### 3.3 Shift Counter State Machine & Radio Link QoS Fallback Tracking

1. **Shift Counter State Machine:**
   * Parsed from `<omb:gear>` CAN telemetry, detecting upshifts (`shifts_up`) and downshifts (`shifts_down`).
   * A debounce filter ignores transient neutral blips (`1 -> N -> 2` registers as 1 upshift) to prevent artificial shift inflating.
   * `shifts_per_km` provides an objective metric for aggressive twisty shifting vs. calm highway cruising.

2. **Intercom QoS & LoRa Fallback Tracking:**
   * Every fallback from 2.4 GHz Opus HD-Voice to 868 MHz Codec2 LoRa is tagged (`<omb:comm_tier>lora</omb:comm_tier>`).
   * Computes HD-Voice availability (`comm_hd_pct`), total fallback count (`comm_lora_fallback_count`), and cumulative fallback duration (`comm_lora_fallback_duration_s`).

### 3.4 Direct Drive & Audio Mode Coupling (Zero-Overkill Scorecards)

Rather than introducing cluttered configuration menus, OpenMotorBridge couples telemetry reporting directly to the 3 active modes from `🎛️ Audio-Routing & Operating Modes`:

```
+-----------------------------------------------------------------------------+
|                   TELEMETRY SCORECARDS BY OPERATING MODE                    |
+-----------------------------------------------------------------------------+
| MODE 1: Single Rider Mode 🏍️ (Sport & Dynamic Telemetry)                    |
| * Lean angles L/R, corner density (turns/km), % time at lean (≥20°)          |
| * Shift Counter (Total, Up/Down, Shifts/km), G-Forces, Panic Brakes, Max RPM|
+-----------------------------------------------------------------------------+
| MODE 0: Standard Mesh Bridge 👥 (Group & Intercom QoS)                      |
| * Radio availability (% HD-Voice), LoRa fallback count/duration, Drops       |
| * Formation pace (Ø km/h), total turns, electrical bus stability            |
+-----------------------------------------------------------------------------+
| MODE 2: Cruise Mode 🛣️ (Cruising & Touring Comfort)                         |
| * Net/pause times, elevation gain/loss, ambient temperature range            |
| * Braking smoothness (panic-free braking), cruising pace, shift index        |
+-----------------------------------------------------------------------------+
```

The PWA Tour Inspector features 3 instantaneous pills (`[ 🏍️ Sportlich ]`, `[ 👥 Gruppe / Funk ]`, `[ 🛣️ Cruising ]`) to switch scorecard perspectives on the fly.

### 3.5 GPS Co-Existence & RF De-Sensing Protection (up to +22 dBm on CH4)

Operating high-power LoRa bursts — specifically `+22 dBm` (`160 mW`) on **Channel 4 (`869.525 MHz`, ETSI `h1.6`)** as well as `+14 dBm` on Channels 1–3 (`868.0–868.6 MHz`, ETSI `h1.4`) — near a sensitive GNSS receiver requires deliberate RF isolation. OpenMotorBridge resolves this through a robust 3-tier protection architecture:
1. **Maximum Physical Separation ($> 1.2\,\text{m}$ Distance):** The Semtech SX1262 LoRa transceiver sits on Central Box `PCBA 01` under the seat (with Taoglas FXP895 flex antenna in the lid pocket), while the SAM-M10Q GNSS receiver sits at the very front of the fairing/windshield. Free-space path loss between both locations exceeds $> 45\,\text{dB}$.
2. **Integrated SAW Bandpass Filtering:** The SAM-M10Q module integrates a steep surface acoustic wave (SAW) filter ahead of its internal LNA, providing $> 50\,\text{dB}$ attenuation across the 868/869 MHz band.
3. **Inertial EKF Bridging:** The 15-state EKF Dead Reckoning engine uses 50 Hz IMU inertial data to seamlessly bridge any transient SNR dip during packet bursts.

### 3.6 Inter-Vehicle Swarm Telemetry over LoRa Channel 2 (`868.450 MHz`, Swarm Radar)

To increase group riding safety, all paired motorcycles exchange vehicle-dynamics telemetry cyclically over the AES-128-GCM-encrypted **LoRa Channel 2 network (`868.450 MHz` / `SF8` / `BW 250 kHz`, max `+14 dBm`, `PKT_GROUP_RADAR 0x20`)**:

```
+----------------------------------------------------------------------------------------+
|                     INTER-VEHICLE SWARM TELEMETRY EXCHANGE                             |
+----------------------------------------------------------------------------------------+
|                                                                                        |
| [ BIKE A (Lead) ] ---> LoRa CH2 0x20 (29 B Wire) -------> [ BIKE B (Follower) ]        |
| * GPS Pos (WGS84 1e7)  (Airtime ~45 ms @ 868.450 MHz)     * Compute relative vector    |
| * Speed: 84 km/h       (AES-128-GCM + 4 B Auth-Tag)       * Distance: 240 m ahead      |
| * Heading: 142 deg                                        * Bearing: 12 deg right      |
| * Lean Angle: 38 deg                                      * Live Radar & HUD display   |
| * Hazard Flag: ABS / Hard Brake (> -0.7g) --------------> * Discrete helmet alert chime|
+----------------------------------------------------------------------------------------+
```

1. **Compact CH2 Swarm Telemetry Frame (`0x20`):**
   * Each node broadcasts every 2 to 5 seconds (dynamically accelerating to $2\,\text{Hz}$ during cornering or hard braking) a compact 15 B payload (29 B wire incl. `0xAB` header + 4 B AES-128-GCM tag) containing latitude, longitude, altitude, speed, heading, lean angle, and status flags.
2. **Relative Vector Computation on Local `ESP32-S31`:**
   * The local Kalman filter computes relative distance $d$ and bearing $\theta$ to every group member for real-time rendering on the tactical PWA group radar.
3. **Proactive Hazard & Braking Warning:**
   * When a lead bike's IMU registers emergency braking ($a_{\text{lon}} < -0.7\,\text{g}$) or ABS intervention, following bikes receive a cockpit warning and local dual-tone helmet chime in **$< 35\,\text{ms}$** — long before brake lights become visible around a blind corner.

---

## 4. Track Lifecycle & Intelligent Segmentation

* **Auto-Start:** Creates a new ride file (`YYYY-MM-DD_HH-MM-SS.gpx`) as soon as ignition (KL15) is ON and the motorcycle has moved for $> 10\,\text{s}$ at speed $> 5\,\text{km/h}$.
* **Segment Split (`<trkseg>`):** During traffic lights or brief fuel stops under 15 minutes, the file remains open while a new `<trkseg>` segment is appended, eliminating wandering GPS clusters while stationary.
* **Auto-Finalization:** After 15 minutes of continuous standstill or 60 seconds after ignition OFF, the GPX XML structure cleanly closes with `</gpx>` and queues for WebDAV synchronization.

---

## 5. Rolling Ringbuffer & Court Admissibility (BGH VI ZR 233/17 & GDPR)

To comply with European data privacy regulations (GDPR Art. 5 & 25) and German Federal Court of Justice rulings (BGH VI ZR 233/17) regarding unprompted surveillance in road traffic:

```
+-------------------------------------------------------------+
|          GDPR-COMPLIANT ROLLING RINGBUFFER ARCHITECTURE      |
+-------------------------------------------------------------+
| * Continuous rolling buffer directory: /tracks/             |
| * Auto-Purge Threshold: Free space < 200 MB                 |
| * Oldest unprotected track segments overwritten in 50MB blk |
| * Manual highlight protection via handlebar switch (*.fav)  |
| * Crash sensor trigger: Impact > 4G locks last 15 min.      |
+-------------------------------------------------------------+
```

1. **Rolling Ringbuffer (`sdio_purge_old_tracks_if_needed()`):** Normal riding data in `/sdcard/tracks/` is monitored via `esp_vfs_fat_info()`; when free space drops below `200 MB`, the ringbuffer manager iterates over unprotected `.gpx` files using POSIX `opendir()`/`readdir()`/`stat()` and unlinks (`unlink()`) the oldest segments by `st_mtime` until at least `250 MB` of free space is restored.
2. **Crash Freeze & Highlight Lock (`sdio_track_lock_incident()` / `sdio_track_lock_favorite()`):** If the Bosch BMI270 IMU detects a severe deceleration impact ($> 4{,}0\,\text{g}$) or the rear radar flags an imminent collision (`urgent_alert_active`), the active segment is locked via `sdio_track_lock_incident()`. If the rider presses the handlebar camera/bookmark switch (`USB_BTN_CAM_HIGHLIGHT`), `sdio_track_lock_favorite()` is triggered. Upon file finalization (`sdio_track_finalize()`), the firmware atomically renames the segment to `*.crash.gpx` or `*.fav.gpx` — permanently exempting it from automatic ringbuffer purging.
3. **Cryptographic Integrity (`<omb:hw_hmac_sha256>` via SHA-256 Chain & Hardware eFuse Key):** Every written trackpoint updates a continuous `mbedtls_sha256` hash chain in [`sdio_ring_buffer.cpp`](../../firmware/main_controller/src/sdio_ring_buffer.cpp). On file finalization (`sdio_track_finalize()`), the controller seals the segment chain via `mbedtls_md_hmac` using the hardware-unique device key derived from the `ESP32-S31` eFuse block (`EFUSE_BLK_KEY0` / Factory MAC) and embeds `chain_prev_sha256`, `segment_sha256`, and `hw_hmac_sha256` right before `</gpx>`. This provides an automated, hardware-bound integrity seal to detect bit-flips, file alteration, or sector corruption (tamper-evident integrity seal, not asymmetric PKI / not a 3rd-party digital signature).

---

## 6. Map-Matching & Universal GPX Export (Web-App Pipeline)

```
[ MicroSD: tour_raw.gpx ] --(BLE / WebDAV)--> [ Web Dashboard / Smartphone ]
                                                      |
                                                      v
                                       [ Map-Matching Engine (OSRM / Valhalla) ]
                                                      |
                         +----------------------------+----------------------------+
                         v                                                         v
           [ Clean Navigation Route (.gpx) ]                          [ Visual Track Overlay (.gpx) ]
           (20-50 placed Shaping Points for                            (1:1 smoothed line for
            Garmin, Kurviger, Calimoto, TomTom)                        Google Maps, Komoot, Relive)
```

1. **Automated Road Snapping:**
   * The Web-App leverages routing engines (OSRM or Valhalla) to snap raw GPS coordinates mathematically to the OpenStreetMap road network, eliminating parking lot wandering and GPS drift.
2. **Motorcycle GPS Export (Shaping Points):**
   * The app generates clean, routing-ready `.gpx` files with strategically placed shaping points.
   * Directly importable into **Garmin Tread/Zūmo, BMW ConnectedRide, Kurviger, Calimoto, or TomTom** without unwanted recalculation.

---

## 7. Automatic Post-Ride WebDAV / Nextcloud Upload & Telematics Control Unit (TCU)

```
MOTORCYCLE ENTERS GARAGE / PARKING POSITION (IGNITION OFF / KL15 = LOW)
+---------------------------------------------------------------------------------------------------+
| 1. Central Box (PCBA 01) finalizes GPX track on MicroSD (sdio_track_finalize())                   |
| 2. Central Box triggers Front Node (PCBA 05) via 4-wire USB backbone (USB_PKT_WIFI_UPLOAD_TRIGGER)|
| 3. Front Node (ESP32-C5 5 GHz Wi-Fi 6) runs network reachability cascade:                        |
|    a) Phone Hotspot (2.4 / 5 GHz Wi-Fi 6) reachable & internet verified?                            |
|    b) Fallback: Configured Home / Garage Wi-Fi reachable?                                         |
|    c) Neither (deep underground garage / dead zone) -> reports CLOUD_UPLINK_OFFLINE to Central Box|
| 4. Central Box evaluates USB_PKT_CLOUD_UPLINK_STATUS:                                              |
|    - If OFFLINE: Aborts immediately, preserves all tracks unflagged on MicroSD, enters sleep.     |
|    - If READY: Initiates sequential track-by-track push over USB backbone (96-byte chunks)        |
| 5. Front Node (WebdavCloudUploader) streams track via WebDAV PUT (TLS 1.3) to Nextcloud           |
| 6. Handshake per track: Front Node reports USB_PKT_GPX_TRACK_RESULT (0x1C):                       |
|    - Only upon OK (HTTP 201/204) does Central Box create <track>.gpx.uploaded on MicroSD!         |
|    - Only after OK does Central Box push the next track. On error: halts with zero data loss.     |
| 7. Walk-Away Protection: If rider walks away with phone during sync, Front Node falls back to     |
|    Garage Wi-Fi (retry) or dispatches Stop-Sync (OFFLINE) -> Central Box halts cleanly.          |
+---------------------------------------------------------------------------------------------------+
```

* **Architectural Principle: Front Node as the Sole Web/HTTP Client (TCU):**
  To protect Central Box's (`PCBA 01`) `ESP32-S31` and its real-time I2S/TDM audio DSP pipeline (48 kHz / 24-bit across 3x Feasycom FSC-BT802) from network and TLS jitter, and to prevent redundant IP stacks across nodes, the Central Box executes **zero Wi-Fi STA and zero HTTP/TLS clients**. All external IP communication is handled exclusively by Front Node (`PCBA 05`) via its dedicated 5 GHz Wi-Fi 6 co-processor (`U9 ESP32-C5-WROOM-1U-N8R8T2`, 1T1R via `ANT1`) over the 4-bit SDIO (`ESP-Hosted`) bus:
  - **Central Box:** Manages the FAT32 filesystem on MicroSD (`/sdcard/tracks/`) via [`gpx_sync_manager.cpp`](../../firmware/main_controller/src/gpx_sync_manager.cpp) and coordinates the sequential transfer over the wired 4-wire USB backbone.
  - **Front Node:** Operates as the vehicle's Telematics Control Unit (TCU) via [`webdav_cloud_uploader.cpp`](../../firmware/front_node/src/webdav_cloud_uploader.cpp) and [`e22_wifi_uplink_manager.cpp`](../../firmware/front_node/src/e22_wifi_uplink_manager.cpp), receiving chunks and streaming them via HTTPS `PUT` (TLS 1.3 / Basic Auth) to the destination server.

* **Deterministic USB Backbone Handshake (Track-by-Track):**
  1. `USB_PKT_WIFI_UPLOAD_TRIGGER` (Opcode `0x17`): Central Box triggers Front Node upon ignition OFF.
  2. `USB_PKT_CLOUD_UPLINK_STATUS` (Opcode `0x18`): Front Node reports uplink status (`CLOUD_UPLINK_OFFLINE = 0x00`, `CLOUD_UPLINK_READY_PHONE = 0x01`, `CLOUD_UPLINK_READY_GARAGE = 0x02`), RSSI in dBm, and active SSID.
  3. `USB_PKT_GPX_TRANSFER_START` (Opcode `0x19`): Central Box initiates track transfer with File ID, file size, and filename.
  4. `USB_PKT_GPX_DATA_CHUNK` (Opcode `0x1A`): Central Box streams data in 96-byte blocks (`USB_GPX_CHUNK_SIZE`), cleanly fitting within the 128-byte USB backbone frame ceiling.
  5. `USB_PKT_GPX_TRANSFER_END` (Opcode `0x1B`): Central Box concludes track with total byte count and IEEE 802.3 CRC-32 checksum.
  6. `USB_PKT_GPX_TRACK_RESULT` (Opcode `0x1C`): Front Node acknowledges track with `GPX_RESULT_OK` (HTTP 200, 201, 204) or error code (`GPX_RESULT_ERR_OFFLINE`, `GPX_RESULT_ERR_SERVER`, `GPX_RESULT_ERR_CRC`).
  7. **Upload Flag Integrity:** Central Box creates `<filename>.gpx.uploaded` **strictly** upon receiving `GPX_RESULT_OK`. In case of dead zones, disconnects, or server errors, unfinished files remain unflagged and automatically retry on the next trip.

* **Walk-Away Protection (Rider walks away with smartphone):**
  If the rider parks and walks away with their smartphone in their pocket, the Phone AP drops:
  - Front Node detects the drop and immediately checks for configured Home/Garage Wi-Fi via `try_fallback_to_home_wifi()`.
  - **Success:** Front Node connects to Garage Wi-Fi, reports `CLOUD_UPLINK_READY_GARAGE`, and immediately retries the in-progress track upload directly from its RAM staging buffer. Sync continues seamlessly.
  - **No Wi-Fi in range (e.g. scenic stop / roadside parking):** Front Node sends `USB_PKT_CLOUD_UPLINK_STATUS (OFFLINE)` as an explicit **Stop-Sync command** to Central Box. Central Box aborts the push loop immediately without waiting, preserves all remaining tracks unflagged on MicroSD, and initiates graceful sleep.

### 7.1 Cloud Storage Architecture: Nextcloud vs. Lightweight Google Drive WebDAV Proxy (`omb.f0o.bar`)

While power users with a private Nextcloud or Synology NAS point directly to their native WebDAV URL, riders without home servers can deploy the lightweight **OpenMotorBridge Google Drive WebDAV Proxy**:

1. **Advantages of a Cloud Service Architecture:**
   * **100% Platform Independent:** Operates identically for iPhone riders (zero $99/year Apple Developer fee required) and Android users alike.
   * **Fully Autonomous & Phone-Free:** The motorcycle syncs independently upon reconnecting to home Wi-Fi (or on the road via the mobile proxy) without requiring the rider's phone to be awake.
2. **Why Avoid Heavy Rclone Binaries?**
   * Rclone ships a 100MB+ binary with dozens of unnecessary cloud backends and heavy state engines.
   * OpenMotorBridge's WebDAV requirements are strictly minimal: an HTTP `PUT /tracks/<filename>.gpx` (typical file size 200 KB to 3 MB) with HTTP Basic Auth.
3. **Microservice Architecture (`omb-gdrive-bridge` on `omb.f0o.bar`):**
   * A lean Python/FastAPI container (< 30 MB RAM) ingests the WebDAV `PUT` stream.
   * Using a stored Google OAuth2 refresh token (Google Drive API v3), the GPX file streams directly into the target folder `omb/tracks/` in Google Drive.
   * Returns HTTP `201 Created` upon completion.
   * **Smart Home Hook & Rich Ride Summary Statistics:** Immediately following upload, publishes structured telemetry events via MQTT (`omb/tracks/uploaded` as JSON and `omb/tracks/summary` as formatted text) and/or Webhook:
     * **Times & Net Moving Time:** Gross departure and arrival timestamps, true net moving time (automatic standstill filter $< 3\,\text{km/h}$), and total pause duration.
     * **Elevation & Cumulative Climb:** Min/Max altitude above sea level and cumulative elevation gain ($\sum \Delta h_{\text{up}}$) and descent ($\sum \Delta h_{\text{down}}$).
     * **Ambient Temperature:** Min, max, and tour average ambient temperature ($T_{\min}, T_{\max}, T_{\text{avg}}$).
     * **Speed Metrics:** Maximum speed ($v_{\max}$) and true net average moving speed ($\bar{v}_{\text{net}}$).
     * **Vehicle Dynamics (G-Forces):** Maximum forward acceleration ($+g$) and maximum braking deceleration ($-g$).
     * **Lean Angle Analysis:** Maximum lean angle tracked independently for left and right turns.
     * **Corner Counter:** Hysteresis state-machine detecting left, right, and total corner counts.
     * **Engine Speed (CAN):** Maximum and average engine RPM.
     * **Electrical Health:** Minimum and average vehicle battery voltage during the tour.
4. **Self-Hosted & Zero-Trust Privacy (Zero Third-Party Drive Access):**
   * **Full Data Sovereignty:** OpenMotorBridge does not operate a centralized cloud harvesting service. The `omb-gdrive-bridge` microservice is published as an open-source container template (`Dockerfile` / `podman-compose.yml`).
   * **Private Google Credentials:** Each rider runs the container on their personal infrastructure (e.g. home server, Synology Docker, Raspberry Pi, Unraid, or private VPS) and configures their own Google Cloud API credentials.
   * **Zero Liability & Zero GDPR Risk:** No user ever grants the OpenMotorBridge maintainers access or tokens to their Google Drive. GPS routes, lean angle profiles, and driving logs remain strictly under personal control.
   * **Source Code & Setup Walkthrough:** Production source code, Dockerfile, and the interactive token generator CLI are located in [`apps/gdrive_webdav_bridge/`](../../apps/gdrive_webdav_bridge/README.md).

---

## 8. Minimal USB Mass Storage Class (MSC) Mode

Connecting the Central Box to a PC, Mac, or tablet via USB-C while the motorcycle ignition is OFF activates the **Minimal USB MSC Mode**:

```
+-------------------------------------------------------------+
|             MINIMAL USB MASS STORAGE CLASS MODE             |
+-------------------------------------------------------------+
| * VBUS detection (5V on native USB-C port)                  |
| * Smart Switch (U12) & BT transceivers remain UNPOWERED       |
| * Wireless modules (LoRa, Mesh, Bluetooth) remain DISABLED  |
| * Current draw from USB port: < 80 mA (Zero battery drain)  |
| * MicroSD card mounts instantly as standard flash drive     |
+-------------------------------------------------------------+
```

* **No Tools Required:** The MicroSD card stays safely sealed inside the IP67 enclosure. The computer immediately detects the drive `OPENMOTOR`.
* **Instant Access:** Rides can be opened directly in Google Earth, BaseCamp, GPXSee, or Kurviger.

---

## 9. Actioncam Control & 1-PPS Frame-Accurate Time Synchronization

OpenMotorBridge controls paired action cameras wirelessly via Bluetooth Low Energy (BLE) and embeds high-precision sensor metadata directly into recorded video footage:

```
+----------------------------------------------------------------------------------------+
|               FRAME-ACCURATE ACTIONCAM CONTROL & SENSOR DATA EMBEDDING                 |
+----------------------------------------------------------------------------------------+
|                                                                                        |
| [ u-blox SAM-M10Q GNSS ] -- 1-PPS Hardware Pulse (< 15 ns) -> [ ESP32-S31 FRONT-NODE ] |
|                                                                        |               |
|                                            +---------------------------+-------------+ |
|                                            v                                         v |
|                                [ BLE REMOTE GATT CONTROL ]              [ GPX/GPMF ]   |
|                                * GoPro Open GoPro BLE API (0xFEA6)      * Lean Angle   |
|                                * Insta360 Smart Remote Emulation        * Speed & G    |
|                                * DJI Osmo Action Remote Protocol        * Video Sync   |
+----------------------------------------------------------------------------------------+
```

1. **1-PPS Hardware Timestamps:**
   * The GNSS receiver drives `PIN_GNSS_PPS` with a 1 Hz hardware pulse ($< 15\,\text{ns}$ jitter), keeping video frames, acceleration vectors, and lean angles frame-accurate across multi-hour rides.
2. **Supported Camera Protocols:**
   * **GoPro (Hero 9 / 10 / 11 / 12 / 13):** Official Open GoPro BLE API (GATT Service `0xFEA6`).
   * **Insta360 (X3 / X4 / Ace Pro):** Native Insta360 GPS Smart Remote emulation embedding sensor tracks directly into INSV containers.
   * **DJI (Osmo Action 3 / 4 / 5 Pro):** DJI BLE Remote protocol.
3. **Handlebar Switch Gestures (`IDLE` State):**
   * **Short Click ($< 300\,\text{ms}$):** Record Start / Stop (wakes camera via BLE; local confirmation chime in helmet).
   * **Double Click ($2\times < 250\,\text{ms}$):** Video Highlight Tag (sets HiLight marker in MP4/INSV and GPX waypoint).
   * **Automatic Apex Marker:** Lean angles exceeding $45^\circ$ automatically trigger a highlight tag on the `ESP32-S31`.
   * *(Note: During active or incoming phone calls, handlebar PTT switches are modally isolated for call handling per [03 - Audio DSP & Telephony](03_audio_dsp_acoustics.md)).*
