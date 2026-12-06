# 09 - Firmware Architecture, FreeRTOS Tasks & Rollback-OTA

*Note: All CAD, electronic, and block diagrams reflect the standardized v10.0 node architecture (PCBA 01 through 10).*

This document specifies the system-wide firmware architecture of OpenMotorBridge v10.0 (Native USB-PD & Edge-AI Generation): the multi-core allocation of the **`ESP32-S31-WROOM-1U`** host MCU on the Central Box (`PCBA 01`), the **`ESP32-S31-WROOM-1U` + `ESP32-C5-WROOM-1U`** Front Node (`PCBA 05`), the deterministic **4-Wire Automotive USB 2.0 & 12V Backbone (`+12V_BUS`, `GND`, `D+`, `D-`, latency < 0.2 ms)** across the `USB2517I` 7-port hub to all satellite nodes, the **Dual-Power Input Engine** (12V DTM `J1` via `LM5164-Q1` + `PMEG4050EP` reverse-polarity protection & 5V USB-C Service Input `J3` via `LM66100` ideal-diode OR-ing), the **5-Gesture Trigger Engine** for symmetrical under-perch mirror pods (`PCBA 05C`), the SPIFFS/LittleFS profile engine, and the **Dual-Bank Rollback-OTA & Central Bus-DFU architecture**.

---

## 1. Multi-Core & Multi-MCU System Architecture

In v10.0, the overall system is standardized onto a ruggedized, shielded **4-wire Automotive 12V & USB 2.0 bus**. All data, audio, and control links between Central Box and external nodes operate over wire with deterministic latency ($< 0.2\,\text{ms}$) and local USB-PD regulation (up to 60 W at Front Node via `SW3526`, 30 W in Pods via `SW3516H`):

```
+----------------------------------------------------------------------------------------+
|                        FIRMWARE CONTROLLERS IN CONCERT (v10.0)                         |
+------------------------------------------------------+---------------------------------+
| 1. CENTRAL BOX (ESP32-S31-WROOM-1U, PCBA 01)          | 2. FRONT NODE (ESP32-S31+C5, PCBA 05) |
+------------------------------------------------------+---------------------------------------+
| * Core 0: USB2517I 7-Port Host Engine, SX1262 LoRa   | * Core 0: USB Backbone Client,        |
|   868/869 MHz, Quad eFuse, BLE, Pod & Bus-DFU Disp.  |   SAM-M10Q GNSS, CAN, SW3526 PD       |
| * Core 1: 48 kHz SIMD Audio-DSP, Raised-Cosine       | * Core 1: Knowles Wind-DSP,           |
|   Ducking, AGC, 3x Feasycom FSC-BT802 BT 5.1 Hub     |   OLED UI, FSC-BT802 Headunit         |
+------------------------------------------------------+---------------------------------------+
| 3. SATELLITE PODS (ESP32-C6-MINI-1U, PCBA 03)        | 4. REAR RADAR (ESP32-C5-WROOM-1U, PCBA 08)|
+------------------------------------------------------+---------------------------------------+
| * USB 2.0 Device & SW3516 30W USB-PD Controller      | * Wheeltec MR20 77-GHz mmWave         |
| * ES8388 + CH554E Audio Codec / OMM_DETECT Auto-Sense| * 20 Hz Tracking Vectors via          |
| * OptoMOS PTT Keying & Dual AO3400A Cold-Start Pulse |   USB-CDC / WS2812B Strobe LED        |
+------------------------------------------------------+---------------------------------+
```

### 1.1 Central Box `ESP32-S31-WROOM-1U` Host Controller Core Allocation (`PCBA 01`)

#### CORE 0 (Communication, Telemetry, 4-Wire USB Backbone & Power Management):
- **Automotive USB Backbone Host Engine (`uwb_vehicle_backbone.cpp`):** Manages the USB 2.0 High-Speed connection across the onboard `USB2517I-JZX` 7-port hub to Front Node (`PCBA 05`), saddlebag pods (`PCBA 03`), and Rear Radar (`PCBA 08`). Receives handlebar PTT and gesture events ($< 0.15\,\text{ms}$), Knowles MEMS acoustic noise readings, 10 Hz Multi-GNSS packets, and pod telemetry.
- **Dual-Power Input Monitoring:** Monitors generation of the 5V system rail (12V vehicle net `J1` Deutsch DTM06-6S via `LM5164-Q1` buck converter and 5V USB-C Service Input `J3` via `LM66100` ideal diode). Enables benchtop diagnostics and flashing of the Central Box over a single USB-C cable (note: flashing satellite nodes via Central Bus-DFU requires 12V at `J1` or local satellite power because `U12` is powered from `KL30_IN`).
- **Staggered Power Sequencing (`power_sequencer.cpp`):** Controls the 4-channel automotive smart switch **`TI TPS4H160-Q1` (`U12`, `IN1..IN4 = GPIO 53 / 35 / 40 / 42`, Rev 10.1 SSOT)** on `PCBA 01` to eliminate inrush current spikes:
  - $T = 0\,\text{ms}$: Central Box (`PCBA 01`) and Front Node (`PCBA 05`, `IN1 = GPIO 53`) boot synchronously upon ignition ON (`KL15`).
  - $T = 200\,\text{ms}$: Pod 1 (`IN2 = GPIO 35`, +12V via eFuse with soft-start ramp).
  - $T = 350\,\text{ms}$: Pod 2 (`IN3 = GPIO 40`, +12V via eFuse with soft-start ramp).
  - $T = 500\,\text{ms}$: Rear Radar (`IN4 = GPIO 42`, +12V switched on Branch 4).
- **LoRa 868/869 MHz Mesh Engine (`sx1262_lora_engine.cpp`):** Direct SPI link (`GPIO 10..12`, `CS=9`, `BUSY=3`, `DIO1=8`) to the onboard Semtech SX1262 transceiver (`U10`) on `PCBA 01` (24/7 UPS-buffered for theft sentry, Long-Term Storage monitoring, and group telemetry).
- **BLE GATT Server (`ble_service_server.cpp`):** Web-Bluetooth connection for the PWA dashboard (`0x180D`, `0x180A`, `0xFFE0`).
- **Group Split Fallback Engine (`group_split_rescue_engine.cpp`):** Automatic state machine escalating to LoRa CH4 (`869.525 MHz`, `+22 dBm`) Split-Rescue Beacon (`0x41`) and discrete Codec2 PTT Voice Bursts (`0x40`).
- **GPX Blackbox Sync Coordinator (`gpx_sync_manager.cpp`):** Coordinates sequential GPX track transfers over the 4-wire USB backbone upon ignition OFF (`KL15 = LOW`) to Front Node (TCU) with track-by-track handshake (`.uploaded` marker only on confirmed OK) and instant stop-sync upon rider walk-away.
- **SDIO Logging Task (`sdio_ring_buffer.cpp`):** 4-bit high-speed SD card logger (`GPIO 55/59/58/50/51/52`, Rev 10.1 SSOT) with rolling BGH privacy auto-purge (`esp_vfs_fat_info`) and SHA-256 chain + hardware eFuse signature.
- **ADR-EKF Filter (`adr_ekf_filter.cpp`):** 15-State sensor fusion fusing 10 Hz Multi-GNSS telemetry (from Front Node via USB) and onboard Bosch BMI270 6-axis IMU (`I2C 0x68`) for uninterrupted navigation through tunnels.

#### CORE 1 (Realtime Edge-AI Audio DSP & Feasycom FSC-BT802 Hub @ Highest Priority):
- **128-bit SIMD Vector Accelerator:** Real-time filtering of wind noise, acoustic transients, and engine rumble, plus acoustic scene classification directly on silicon.
- **Feasycom `FSC-BT802` Triple-Audio Hub (`bluetooth_audio_manager.cpp`):** Controls the 3 dedicated `FSC-BT802` (`CSR8670`, Bluetooth 5.1) transceivers (`U9`, `U13`, `U14` on `PCBA 01`) over AT-UART and pure digital I2S:
  - `U9`: Smartphone A2DP Sink (aptX/AAC/SBC), HFP 1.8 low-latency voice return (< 20 ms for calls/Siri) and AVRCP 1.6 handlebar controls.
  - `U13`: Rider Helmet A2DP Source (aptX Low Latency / AAC / SBC) and HFP 1.8 microphone uplink.
  - `U14`: Pillion Helmet A2DP Source (aptX / SBC) and HFP 1.8 microphone uplink.
  - Triple Uniform Part: 100% identical Feasycom `FSC-BT802` module footprint; **no** analog codec on `PCBA 01` (pure digital audio core).
- **I2S Audio DMA Receiver & Transmitter:** Ultra-low-latency pure digital I2S streaming between `ESP32-S31` DSP and the three `FSC-BT802` transceivers ($f_s = 48\,\text{kHz}, 24\,\text{bit}$, double-buffer of 128 samples = $2.67\,\text{ms}$).
- **Raised-Cosine Ducking Engine:** Click-free, continuously differentiable audio attenuation during intercom announcements or radar alerts.
- **Dynamic AGC Volume Scaling:** Smooth automatic scaling of helmet output volume based on Front Node aerodynamic wind noise.
- **Lookahead Brickwall Limiter:** Prevents digital clipping exceeding $0\,\text{dBFS}$.

---

## 2. Deterministic 4-Wire Automotive Bus (`usb_vehicle_backbone.cpp`)

All data, control, and audio links in the vehicle network employ the shielded 4-wire Automotive USB-PD & USB 2.0 bus (`VBUS`, `GND`, `D+`, `D-`):
- **Zero RF Congestion & Zero De-Sensing:** The physical wired bus completely eliminates UWB or RF backbone cross-talk in the cockpit or saddlebag flanks.
- **Deterministic Latency:** Bus transfer times $< 0.2\,\text{ms}$ over native USB 2.0 interrupt and bulk endpoints.
- **Automotive USB-PD:** Up to 60 W charging power per branch with dynamic power balancing.

```cpp
enum UsbBackbonePktType : uint8_t {
    // --- Node Management & System Heartbeat ---
    USB_DESC_NODE_ANNOUNCE     = 0x01,  // Boot Handshake: Node Type (Front, Pod 1/2, Radar), UID, FW Version
    USB_PKT_NODE_HEARTBEAT     = 0x02,  // 1 Hz Heartbeat: Uptime, VBUS Voltage, Current Draw, Bus Status
    USB_PKT_GESTURE_EVENT      = 0x03,  // 5-Gesture Handlebar Trigger (< 0.15 ms Latency): Short, Double, Triple, Long, Hold

    // --- Consolidated Telemetry (10 Hz Frame) & Peripherals ---
    USB_PKT_FRONT_TELEMETRY    = 0x04,  // Consolidated 10 Hz Frame: GNSS PVT + Wind-RMS + TMP117 + Lux + CAN
    USB_PKT_POWER_DELIVERY_STAT= 0x05,  // Front Node 30W Fast-Charging Status, Current Draw, Qi Puck Telemetry

    // --- Control Commands & System Synchronization ---
    USB_CMD_POWER_CYCLE        = 0x10,  // Central Box -> Front Node / Pods: Cold Boot & Power Gating
    USB_CMD_CONFIG             = 0x11,  // Central Box -> Satellites: Ignition Sync & Sleep State
    USB_CMD_PAIRING_REQUEST    = 0x12,  // Pairing routine upon SW1 button press (60s window)
    USB_PKT_WIFI_UPLOAD_TRIGGER= 0x17,  // Central Box -> Front Node: Post-Ride Wi-Fi Sync / WebDAV Upload Trigger
    USB_PKT_CLOUD_UPLINK_STATUS= 0x18,  // Front Node -> Central Box: Cloud Uplink State (0 = OFFLINE, 1 = READY_PHONE, 2 = READY_GARAGE)
    USB_PKT_GPX_TRANSFER_START = 0x19,  // Central Box -> Front Node: Initiate GPX Track Transfer (ID, filename, size)
    USB_PKT_GPX_DATA_CHUNK     = 0x1A,  // Central Box -> Front Node: GPX Data Chunk (96B segmented)
    USB_PKT_GPX_TRANSFER_END   = 0x1B,  // Central Box -> Front Node: Conclude GPX Transfer (CRC32)
    USB_PKT_GPX_TRACK_RESULT   = 0x1C,  // Front Node -> Central Box: Result per Track (0 = OK/HTTP 201, 1 = ERROR)

    // --- Pod Control & Interface Protocol (Pods 1 & 2) ---
    USB_DESC_POD_ANNOUNCE      = 0x20,  // Handshake: Hardware Class, Model ID, UID, Status, USB-PD Profile
    USB_CMD_POD_CONTROL        = 0x21,  // Central Box -> Pod: PTT Trigger, BLE Command, Audio Routing
    USB_PKT_POD_ACK            = 0x22,  // Pod -> Central Box: Execution Acknowledgment & Status

    // --- Digital Automotive-USB Backbone (DFU, CDC Telemetry & Codec Audio) ---
    USB_PKT_AUDIO_STREAM_DOWN  = 0x24,  // Central Box -> Pods: Master Mix to Headsets (Mic + Navigation + TTS)
    USB_PKT_AUDIO_STREAM_UP    = 0x25,  // Pods -> Central Box: Intercom Spk-Out / Helmet Audio to Central Box
    USB_PKT_AUDIO_MEDIA_UP     = 0x26,  // Front Node -> Central Box: Music / Navigation Prompts

    // --- Radar 2.0 (PCBA 08 via CAN/UART): Pre-filtering & LED Macro Control ---
    USB_PKT_RADAR_TARGETS      = 0x30,  // 20 Hz Pre-filtered Target List (TTC, Distance, Azimuth) + URGENT Flag
    USB_PKT_RADAR_LED_CMD      = 0x31,  // Central Box -> Radar: Macro Command (Idle, Warning, Prio-1 Strobe)

    // --- Zero-Disassembly WebUSB DFU Flashing ---
    USB_PKT_FW_UPDATE_PUSH     = 0x50,  // Host -> Nodes: Block-wise Firmware Update via USB 2.0
    USB_PKT_FW_UPDATE_DONE     = 0x51   // Nodes -> Host: Flash Acknowledgment / Reboot Ready
};
```

### 2.1 Handlebar PTT Latency Budget
1. **Handlebar Switch Closure:** $12\,\mu\text{s}$ hardware Schmitt-trigger debouncing at Front Node.
2. **Front Node `ESP32-S31` GPIO Interrupt:** $15\,\mu\text{s}$ ISR execution time & gesture detector.
3. **USB 2.0 Interrupt Transfer (Front -> Central Box):** $60\,\mu\text{s}$ transit time across shielded 4-wire bus.
4. **Central Box ESP32-S31 Core 0 Dispatcher:** $20\,\mu\text{s}$ event parsing & PTT routing.
5. **Pod Interface OptoMOS / Digital Audio:** $< 10\,\mu\text{s}$ switching time of OptoMOS relay `CPC1017N` or digital USB audio stream.
* **Total Glass-to-Glass Latency:** **$\approx 0.12\,\text{ms}$** (over 80 times faster than the human perceptual threshold of $10\,\text{ms}$).

### 2.2 Dual-Power Input Management & Benchtop Testing
- **Active Reverse-Polarity & Back-Feed Protection (Zero Back-Feed):**
  - **12V Vehicle Net Path (`J1` Deutsch DTM-6):** A **TI `LM5164-Q1`** (`U1`) 100V synchronous step-down buck converter efficiently generates `VCC_5V` from the 12V vehicle supply. Transients are clamped primarily by an `SMBJ33CA` TVS diode (`D2`).
  - **5V Service & Diagnostic Path (`J3` USB-C):** A **TI `LM66100`** (`D3`) ideal-diode completely isolates the 5V USB feed (`USBC_VBUS`) from the internal `VCC_5V` rail, preventing any back-feed into the diagnostic laptop or programmer.
  - **3.3V Logic Rail:** Generated downstream by the ultra-low-IQ LDO **`U11` (`TPS7A0533`)**.
- **Two Distinct Operating Modes:**
  - **1. Vehicle & Full Testbench Mode (12V at `J1`):** Full operational power. All four `TPS4H160-Q1` Smart Switch branches (`U12` on `J6`: Front Node 60W USB-PD via `SW3526`, Saddlebag Pods 30W USB-PD via `SW3516H`, Rear Radar, 12V solenoids) as well as the `BQ24075` UPS charger and internal logic are fully powered. In this mode, all satellite nodes can be flashed and operated synchronously via **Zero-Disassembly Bus-DFU**.
  - **2. Workbench & Diagnostic Mode (5V via `J3` USB-C):** Powers the 5V and 3.3V logic of the Central Box (`ESP32-S31`, `USB2517I` 7-port hub, DSP, LoRa, IMU) directly. Allows host MCU flashing, sensor calibration, and system diagnostics on the desk from standard 5V USB power or PC USB ports without a 12V bench power supply. **Important P01 Restriction:** Because the quad smart switch `U12` is connected directly to `KL30_IN` (12V), peripheral branches on `J6` are not energized in pure USB-C mode. To flash or test satellites on the workbench via Bus-DFU, either 12V must be supplied to `J1` or the satellite must be powered via its local USB-C port.

---

## 3. BLE GATT Server Architecture (`ble_service_server.cpp`)

The system exposes standardized Bluetooth SIG services as well as vendor-specific characteristics for the PWA dashboard:

| Service UUID | Characteristic UUID | Properties | Function & Data Payload |
| :--- | :--- | :--- | :--- |
| **`0x180D`** (Audio RMS & Env)       | **`0x2A37`** | Notify | Knowles MEMS wind noise level (50 Hz, dB(A)) & TMP117 temperature. |
| **`0x180A`** (Device Information)    | **`0x2A24`** | Read   | Hardware revision (`OMB-v10.0`), Serial, Firmware build. |
| **`0xFFE0`** (Proprietary Control)   | **`0xFFE1`** | Write  | Control commands: `0x01` Profile switch, `0x02` Reset, `0x09` Pod Control Opcode. |
| **`0xFFE0`** (Proprietary Telemetry) | **`0xFFE2`** | Notify | 10 Hz Telemetry stream: Lean-Angle (Roll/Pitch), Speed, TTC, Radar warning. |
| **`0xFFE0`** (Pod Status)            | **`0xFFE3`** | Notify/Read | Pod status 1 & 2: 64-bit UID, hardware class, USB-PD profile, status. |

---

## 4. Universal Group Split Fallback Engine (`group_split_rescue_engine.cpp`)

During tours across mountainous terrain or dense forests, 2.4 GHz intercom connections (Sena Mesh / Cardo DMC) drop beyond approximately $800\dots 1200\,\text{m}$ once line-of-sight is obstructed. The integrated **Group Split Fallback Engine** in v10.0 prevents groups from fragmenting:

```
               GROUP SPLIT FALLBACK ENGINE STATE MACHINE (SSOT v2)
+---------------------------------------------------------------------------------+
| 1. NORMAL STATUS: LINE-OF-SIGHT CONNECTED                                       |
|    * Pod 1 (Sena Mesh) & Pod 2 (Cardo DMC / OMM) active with FRW+DNT guard      |
|    * HD-Audio stream in helmet; LoRa CH2 (868.450 MHz) transmits telemetry 0x20 |
+---------------------------------------------------------------------------------+
|                                     v (Drop / route divergence detected)        |
| 2. DOUBT-TIMER (15..30 s configurable — false-alarm immunity)                   |
|    * Evaluates speed & heading vector (missed turn vs. GRACEFUL_LEAVE)          |
|    * Keeps intercom channels uncluttered; avoids premature escalation           |
+---------------------------------------------------------------------------------+
|                                     v (Doubt-Timer expired)                     |
| 3. RESCUE LEVEL 1: LoRa CH4 SPLIT-RESCUE BEACON (0x41 @ 869.525 MHz, +22 dBm)   |
|    * Range up to 15 km (LOS) or 3-5 km in mountains (10 % DC, AES-128-GCM)      |
|    * Transmits GPS, bearing, speed, voltage & split duration (30 B wire)        |
|    * Discrete alert: Local helmet chime + Keyfob haptic + Cockpit HUD/PWA       |
|      (Strict Anti-TTS Policy: ZERO robot TTS injected into foreign meshes!)     |
+---------------------------------------------------------------------------------+
|                                     v (Rider holds handlebar PTT)               |
| 4. RESCUE LEVEL 2: DISCRETE LoRa CH4 CODEC2 PTT VOICE BURSTS (0x40)             |
|    * 3 s local rider speech (450 B Codec2) in 2x <= 225 B SX1262 fragments      |
|    * One-Way Rule: STRICTLY local microphone only; NO PMR446 analog TTS!        |
+---------------------------------------------------------------------------------+
```

---

## 5. Pod Control (PCBA 03) & Symmetrical 5-Gesture Mirror-Pod Engine

### 5.1 Dynamic Pod & Model Identification (Hardware Descriptors & Profile Matrix)
To flexibly interface modern OEM communicators without brittle mechatronic solenoids, `PCBA 03` uses a pure digital and electrical identification scheme:
1. **USB 2.0 Descriptor Handshake:** On boot, the carrier board reports its 16-bit model ID, hardware class, and 64-bit UID natively over USB 2.0 to the Central Box.
2. **Harness Auto-Sense:** Automatically identifies whether a Sena SPIDER X Slim (micro-cable whip at `J_AUDIO_PWR`), Cardo Packtalk Edge (Air-Mount & USB-C port), OMM UCS 2.4 GHz module (ES8388 Codec / USB-CDC), analog radio (Midland PMR446), or hermetic dry-box is installed.

| Model ID | Base Class | Model Name | Physical Interface | Control & Audio Characteristics |
| :---: | :---: | :--- | :--- | :--- |
| **`0x0101`** | Class A | **Sena SPIDER X Slim** | Micro-cable whip at `J_AUDIO_PWR` | 3.85V Direct-DC, ES8388 Line-In/Out, BLE GATT |
| **`0x0102`** | Class A | **Sena +Mesh Adapter** | Internal USB-C charging port | Pure Bluetooth/Audio gateway; USB-PD charging |
| **`0x0201`** | Class B | **Cardo Packtalk Edge / Pro**| Air-Mount & USB-C charging port | DMC Gen2, USB-PD charging ("Charge while Riding") |
| **`0x0301`** | Class C | **OMM UCS 2.4 GHz Module** | Native USB 2.0 Port | Hardware-Codec ES8388 Audio, USB-CDC/DFU, IPv6-Mesh |
| **`0x0401`** | Class D | **Midland PMR446 (G9 Pro)** | 2-Pin dual jack pigtail | OptoMOS PTT keying (`CPC1017N`), galvanically isolated |
| **`0x0000`** | Class 0 | **Dry-Box / Luggage Bay** | Zero audio peripherals | Pure 30W/60W USB-PD charge port for phone/powerbank |

### 5.2 Symmetrical Dual Under-Perch Mirror Pods & 5-Gesture Engine (`PCBA 05C`)
The two identical mirror pods ([`PCBA 05C`](07_pcba_hardware_architecture.md#73-pcba-05c-symmetrical-under-perch-mirror-pod)) mounted under the mirror perches provide tactile thumb control and bilateral Blind Spot Detection (BSD):
* **5 Gesture Triggers:** Each switch autonomously detects `SHORT_CLICK`, `DOUBLE_CLICK`, `TRIPLE_CLICK`, `LONG_PRESS`, and `HOLD_GATE`.
* **100% Free Button Mapping:** Via the PWA dashboard, each gesture is freely assignable to any action in the OMB Action Catalog (e.g. Push-to-Talk, Voice Assistant Siri/Google, Waze 1-Click Hazard Pin, Action-Cam Tags for Insta360/GoPro/DJI, Radar Mute, Garage Door via BLE).

---

## 6. FreeRTOS Task Architecture & Scheduling Matrix (Central Box & Front Node)

The overall system orchestrates specialized tasks across the two host microcontrollers:

| Task Name | MCU / Core | Priority | Stack | Trigger / Rate | IPC / Interface | Responsibility & Function |
| :--- | :--- | :---: | :---: | :---: | :--- | :--- |
| **`audio_dsp_task`** | Central Box (Core 1) | **24** | 8 KB | 48 kHz DMA ISR | FreeRTOS StreamBuffer | Zero-latency I2S audio mix, SIMD AI noise filter, ducking & AGC. |
| **`usb_backbone_task`**| Central Box (Core 0) | **22** | 6 KB | USB Host IRQ / Event | FreeRTOS StreamBuffer | 4-Wire Automotive USB 2.0 host engine for Front Node & Pods (< 0.2 ms). |
| **`bt802_hub_task`**  | Central Box (Core 1) | **21** | 4 KB | UART DMA ISR / Queue | FreeRTOS Queue / UART1| 3x Feasycom FSC-BT802 (BT 5.1) Supervisor: Smartphone Link, Dual-Helmet Audio & HFP. |
| **`lora_mesh_task`**  | Central Box (Core 0) | **20** | 4 KB | SX1262 IRQ / Timer  | FreeRTOS Queue        | 868/869 MHz 4-Channel LoRa v2 protocol, theft sentry & Group Split Rescue. |
| **`gesture_engine_task`**| Front Node (Core 0)| **24** | 2 KB | GPIO Edge ISR       | USB TX Queue          | Processes mirror pod switches Left/Right, generates 5 gestures (< 0.15 ms). |
| **`radar_task`**      | Central Box (Core 0) | **16** | 4 KB | CAN / UART DMA ISR  | FreeRTOS Queue        | 20 Hz Radar target vectors from Wheeltec MR20; TTC computation & Prio-1 ducking. |
| **`adr_ekf_task`**    | Central Box (Core 0) | **15** | 4 KB | 50 Hz Timer         | I2C / CAN Buffer      | 15-State Kalman filter (SAM-M10Q GNSS + BMI270 IMU + CAN speed). |
| **`power_mgmt_task`** | Central Box (Core 0) | **14** | 2 KB | Boot-Event / Timer  | GPIO / ADC1 Power     | Automotive Smart Switch (U12 TPS4H160-Q1), LM5164-Q1 / KL30 / BAT_SENSE / Long-Term Storage. |
| **`ble_server_task`** | Central Box (Core 0) | **10** | 4 KB | Event-Driven        | NimBLE Stack          | Web-Bluetooth PWA dashboard (GATT services `0x180D`/`0x180A`/`0xFFE0`). |
| **`sdio_log_task`**   | Central Box (Core 0) | **8**  | 8 KB | 10 Hz Ringbuffer    | FreeRTOS RingBuffer   | 4-Bit SDIO blackbox logging with HMAC-SHA-256 integrity seal. |
| **`gpx_sync_task`**   | Central Box / Front (TCU) | **3** | 8 KB | Graceful Shutdown | USB Backbone -> C5 TLS 1.3 | Sequential GPX push to Front Node (`ESP32-C5`), WebDAV upload via Phone Hotspot / Home Wi-Fi. |
| **`front_gnss_task`** | Front Node (Core 0)  | **20** | 4 KB | 10 Hz I2C DMA       | J12 Qwiic / USB TX    | u-blox SAM-M10Q UBX-NAV-PVT parsing, TMP117 Temp & OPT3001 Lux. |
| **`front_mems_task`** | Front Node (Core 1)  | **18** | 4 KB | 48 kHz DMA          | Vector-DSP Filter     | Knowles I2S digital microphone A-weighting & RMS tracking via Xtensa DSP. |
| **`front_can_task`**  | Front Node (Core 0)  | **16** | 4 KB | TWAI Interrupt      | CAN Message Queue     | Reads cockpit CAN (if J2 connected), CPC1017N auto-termination. |
| **`front_pwr_task`**  | Front Node (Core 0)  | **10** | 2 KB | 10 Hz Timer         | GPIO Load Switch      | SW3526 30W USB-PD monitoring for Qi puck & USB-C, auto-off. |

---

## 7. LittleFS Pod Profile Engine & JSON Storage Schema

Upon pod connection and USB descriptor announcement (`USB_DESC_POD_ANNOUNCE`), the pod manager loads the configuration from `/storage/profiles/<UID>.json`:

```json
{
  "profile_schema": 3,
  "uid": "01:A4:7B:3F:00:00:00:1E",
  "device_name": "Sena SPIDER X Slim Direct Cradle",
  "hardware_class": "0x01",
  "power": {
    "vcc_enabled": true,
    "usb_pd_profile": "9V_3A",
    "direct_dc_mv": 3850,
    "max_current_ma": 600,
    "soft_start_ms": 50
  },
  "audio": {
    "input_gain_db": 6.0,
    "output_gain_db": 0.0,
    "ducking_priority": 3,
    "auto_agc_enabled": true,
    "clip_limit_dbfs": -0.5
  },
  "direct_interface": {
    "enabled": true,
    "opto_key_mode": "sena_spider_mesh",
    "ble_gatt_control": true
  },
  "mesh_routing": {
    "dle_bonus_points": 60,
    "protocol_family": "sena_mesh_3"
  }
}
```

* **Zero-Trust Fallback (`disabled.json`):** On unknown UID, short-circuit, or empty bay, the VBUS MOSFET remains disabled (`vcc_enabled: false`), the audio codec is muted to `-96 dB`, and DLE score falls to `0`.

---

## 8. Modular Hardware Topology & Graceful Degradation

OpenMotorBridge is designed as a **decoupled, fault-tolerant modular building block**. No subsystem can prevent the Central Box from operating:

| Configuration | Installed Components | System Behavior & Graceful Degradation |
| :--- | :--- | :--- |
| **Tier 1: Minimal Core** | Central Box only<br>*(No Front Node)* | * **Audio Bridge & Intercoms fully operational:** Pod 1 & 2 mix with zero latency via 4-wire bus.<br>* **LoRa 868 MHz Mesh active:** Direct UPS-buffered 24/7 theft sentry & tracking.<br>* **CAN-Bus active:** Speed, RPM & BCM telemetry via Cable 1 (DTM-6 pins 4/5) under seat.<br>* **IMU active:** Bosch BMI270 provides lean angle, pitch & vibration sensing.<br>* **ADR-EKF:** Operates in pure Dead Reckoning mode supported by IMU & wheel speed.<br>* **USB Host:** Passively monitors ports for hotplug events. |
| **Tier 2: Full System with Front Node** | Central Box + Front Node | * All Tier 1 features + deterministic 4-wire USB backbone (< 0.2 ms).<br>* u-blox SAM-M10Q Multi-GNSS with 10 Hz PVT fix & precision time synchronization.<br>* TI TMP117 black ice warning ($\pm 0.1\,^\circ\text{C}$) & TI OPT3001 ambient light sensor.<br>* FSC-BT802 Infotainment bridge for bike navigation voice capture.<br>* SW3526 30W fast charging for Qi puck (15W inductive) and USB-C.<br>* Symmetrical Under-Perch Mirror Pods (< 0.15 ms) with 5-gesture engine and Knowles dynamic acoustic wind AGC. |
| **Tier 3: Rear Radar Option** | Central Box + Front Node + Radar | * All Tier 2 features + Wheeltec MR20 77 GHz (PCBA 08).<br>* 4-wire power & high-speed data from 16-Pin Periphery Header (Branch 4).<br>* Acoustic alert pings in helmet, optical alert wings & mirror BSD LEDs.<br>* Automatic action-cam bookmarks upon critical radar TTC (< 2.5 s). |

### 8.1 Protection Mechanisms Against Missing Data (Zero-Crash Policy)
1. **Asynchronous Non-Blocking Interfaces:** Communications via USB, LoRa (SPI), and Radar use FreeRTOS timeouts (`pdMS_TO_TICKS(50)`). There are **zero blocking `while(1)` polling loops**.
2. **Dynamic DLE Capabilities (`omm_get_capabilities_vector`):** The Central Box advertises only those hardware flags in mesh packets that physically respond.
3. **Sensor-Fusion Autonomy (`adr_ekf_filter.cpp`):** If GNSS is lost, the EKF transitions immediately to **Dead Reckoning** supported by IMU and wheel speed.
4. **Fault-Tolerant Audio Mixer (`audio_dsp_pipeline.cpp`):** If the Front Node Knowles MEMS is missing, AGC defaults to nominal unity gain (`1.0f`).

---

## 9. Autonomous Group Lifecycle State Machine, Coffee Break Persistence & Telephony Management

### 9.1 Hierarchical Zero-Touch Discovery: Micro-Cluster (Home Setup) & Macro-Merge at Meeting Point
Coordinating group rides requires neither smartphone apps nor manual handlebar configuration. The system operates with a hierarchical two-tier architecture:
1. **Tier 1: Distributed Start & Autonomous Micro-Cluster (Home Setup):**
   * When closely connected riders (e.g. family, partners on two bikes, or close friends) start in close physical proximity ($d < 500\,\text{m}$, time window $\Delta t < 15\,\text{min}$), their OMB Central Boxes **immediately form an autonomous Micro-Cluster** via the Smart-Keyfob channel profile.
   * During the ride to the main group meeting point, voice communications and routing remain private and zero-latency over this micro channel.
2. **Tier 2: Macro-Merge at Group Rendezvous Point (Stationary Detection & Discovery):**
   * At the common meeting point (e.g. highway rest stop, gas station), multiple micro-clusters and solo riders gather while stationary ($v = 0\,\text{km/h}$, $d < 40\,\text{m}$).
   * The nodes detect the gathering and switch into `PRE_MERGE_DISCOVERY`. Over LoRa Channel 1, they exchange discrete discovery beacons.

### 9.2 Staggered Rollout Buffer (Convoy Tolerance) & Multi-Route Sub-Groups
1. **Staggered Rollout Buffer:**
   * When a large group of 10 to 20 riders rolls out, motorcycles never depart at the exact same instant, stretching out over 60 to 120 seconds.
   * The algorithm accommodates this staggered departure using an acceleration and heading filter.
2. **Generating the Macro-Cluster Session Key:**
   * Once the convoy aligns along the same travel axis ($\Delta\text{Heading} < 30^\circ$, $v > 25\,\text{km/h}$ for $90\,\text{s}$), a temporary master (lowest MAC address) generates a shared **128-bit AES-GCM group session key (`K_group`)** and distributes it encrypted via X25519 ECDH (`0x11`) to all members.
   * **Dual-Layer Topology:** The large group uses the macro channel for convoy radio, hazard alerts, and Link-State bridging. The underlying micro-cluster remains active as a memory sub-layer.
3. **Multi-Route Departure:**
   * If multiple groups with different itineraries gather at the same origin, firmware monitors directional vectors over the first 3 minutes (**Heading Learning Phase**).
   * If vectors diverge, the system autonomously forks into two independent sub-groups without false alarms.

### 9.3 The "Doubt-Timer" on Route Divergence (False Alarm Prevention)
If a rider deviates from the shared route vector (e.g. missed highway exit or unexpected turn):
* **Start of Doubt-Timer ($T_{\text{doubt}} = 15\dots 30\,\text{s}$):** The system flags the rider as temporarily in `DOUBT_SPLIT`.
* **Scenario A (Missed Turn):** If the rider stops or slows down drastically after a few seconds, a discrete local dual-tone helmet chime, Keyfob haptic pulse, and HUD/PWA banner alert the rider (strict Anti-TTS policy) before escalating to LoRa CH4 (`0x41`).
* **Scenario B (Intentional Departure):** If the rider continues at high speed along the diverging route, the state machine declares a clean group departure (`GROUP_LEFT`) upon expiration of $T_{\text{doubt}}$.

### 9.4 Coffee Break Protection & 60-Minute NVS/RTC Deep Sleep Persistence
During stops (gas stations, restaurant, café), the group must stay bonded without draining motorcycle batteries:
1. **Stationary Cluster ($v = 0\,\text{km/h}$ & Radius $< 30\,\text{m}$):** When all bikes halt and switch off engines, the state machine transitions to `GROUP_PAUSED`.
2. **15-Minute Active Rundown & Deep Sleep:** After 15 minutes (`900 s`) of inactivity (covering fuel stops, 10-min action-cam hold, and WebDAV sync), the Central Box powers down all four `U12` peripheral branches and places the `ESP32-S31` into Deep Sleep with SX1262 CH3 Sentry (`< 1.2 mA` total / `< 150 µA` MCU).
3. **Persisting Group State in NVS & RTC-RAM:** Before sleep, the firmware saves the following to non-volatile storage:
   * 128-bit AES-GCM group session keys (`K_group`, macro & micro)
   * Complete participant list (node UIDs, callsigns, roles)
   * Active group channel and mesh sequence numbers
   * Last known GNSS reference coordinate
4. **Seamless Reconstitution within 60 Minutes:** When riders turn ignition back ON within 60 minutes, firmware reloads the group state in $< 50\,\text{ms}$ from NVS/RTC-RAM. The group is **instantly ready without requiring re-discovery**.

### 9.5 Spontaneous In-Flight Group Join (Proximity Flyby & Route Intercept)
If a rider meets the group en route (e.g. joining at a pre-arranged highway interchange):
* **Proximity Flyby Criterion:** If an OMB node approaches within $< 50\,\text{m}$ and rides for $\ge 30\,\text{s}$ on the same course vector ($\Delta v < 15\,\text{km/h}$, heading $\Delta \theta < 15^\circ$), the master issues a discrete invitation beacon.
* **One-Click Confirmation (Anti-TTS):** A discrete local dual-tone chime, Keyfob haptic pulse, and HUD/PWA banner indicate the new peer in range. A single click on the handlebar PTT confirms joining; `K_group` transfers via ECDH in $< 200\,\text{ms}$.

### 9.6 Staggered End-of-Trip Dispersion & Micro-Cluster Re-Activation
At the end of a day tour, the large group separates cleanly and silently while preserving the micro-cluster:
1. **End-of-Trip Standstill (`PRE_DISPERSE`):** At the final destination, all riders switch off engines ($v = 0\,\text{km/h}$, KL15 OFF). After 5 minutes, the state machine enters `PRE_DISPERSE`.
2. **Silent Macro-Disperse:** When participants depart in different compass directions, the macro session terminates silently with zero false alarms.
3. **Automatic Micro-Cluster Preservation for the Ride Home:**
   * The underlying micro-cluster (family / riding buddies) **automatically re-engages as the primary communication channel**.
   * The group speaks privately for the entire journey home without manual reconfiguration.

### 9.7 Smartphone Call Detection (HFP 1.8 via Feasycom `FSC-BT802 U9`) & Intelligent PTT Protection
When an incoming phone call arrives on the paired smartphone, the dedicated **Feasycom `FSC-BT802` Transceiver (`U9`, Bluetooth 5.1)** detects `RINGING` / `CALL_ACTIVE` via Hands-Free Profile (HFP 1.8) and notifies the `ESP32-S31` over UART (`+HFPSTAT`) in $< 1\,\text{ms}$:
1. **Microphone Mute to Group:** The helmet microphone is instantly decoupled from intercom and mesh channels. The private phone conversation is never broadcast to the riding group.
2. **PTT-Lock (Command Interception):** During an active phone call, handlebar PTT buttons are **strictly locked against secondary functions**:
   * A click on PTT will not trigger action-cam tags, bookmarks, or PMR radio transmissions.
   * Button events route transparently to the `FSC-BT802` (`U9`) (`AT+HFPANSW` to answer / `AT+HFPCHUP` to hang up).
3. **Prio-1 Safety Overlay (Radar & SOS):** Critical radar collision warnings (Prio 1) and group emergency alerts remain active, injected clearly into the helmet with $-12\,\text{dB}$ ducking applied to phone audio.
4. **Automatic Reconnect:** Once the call terminates (`CALL_TERMINATED`), the audio matrix returns to normal mixed intercom operation in $< 100\,\text{ms}$.

### 9.8 Alarm Dispatch & Target Audience Routing: Discrete Signaling (Human-in-the-Loop)
Guided by the principle *"Support the lead rider, do not replace them"* ([Chapter 01](01_system_architecture.md)) and the reality of mixed-manufacturer riding groups ([Chapter 04](04_mesh_lora_navigation.md)), firmware enforces strictly hierarchical and discrete alarm dispatching in the unified **LoRa v2 (`0xAB`) frame format** (0 B software CRC thanks to SX1262 HW-CRC16 + 4 B AES-128-GCM auth tag):

```c
typedef enum {
    SCOPE_SELF_ONLY   = 0x01, // Sole rider (Radar blind spot, sensor fault, local uncertainty)
    SCOPE_MICRO_BUDDY = 0x02, // Personal micro-cluster (family/close friends from home start)
    SCOPE_LEAD_SWEEP  = 0x04, // Tactical OMB anchors (lead navigator and sweep rider)
    SCOPE_ALL_MACRO   = 0x08  // Entire convoy (strictly Prio-1 SOS / crash emergency / wrong-way driver)
} AlarmTargetScope;

// Embedded inside OmbLoraHeader_t (magic_ver = 0xAB, encrypted = 1, 4 B AES-128-GCM tag, 0 B SW-CRC)
typedef struct __attribute__((packed)) {
    uint8_t  pkt_type;        // PKT_BIKE_ALARM (0x32 on CH3) or PKT_SPLIT_RESCUE_BEACON (0x41 on CH4)
    uint8_t  src_id;          // Node ID of triggering bike
    uint8_t  alarm_severity;  // 1 = INFO, 2 = WARNING (Split/Doubt), 3 = CRITICAL (SOS/Crash/Theft)
    uint8_t  target_scope;    // Bitmask of AlarmTargetScope
    uint16_t reason_code;     // e.g. CONVOY_SPLIT_SUSPECTED, IMU_TAMPER, TIRE_PRESSURE_LOSS
    int32_t  lat_1e7;         // WGS84 latitude * 1e7
    int32_t  lon_1e7;         // WGS84 longitude * 1e7
    uint16_t v_bat_mv;        // Vehicle / UPS voltage in mV
} OmbAlarmPayload_t;          // SX1262 Hardware-CRC16 + 4 B AES-128-GCM Auth Tag (zero SW-CRC!)
```

#### Local Actuator Cascade Instead of Robotic TTS
When a node receives an encrypted LoRa v2 alarm frame (or triggers an alert locally), the local actuator priority matrix engages:

```
[Alarm Event]
      |
      +---> 1. Smart-Keyfob (PCBA 07) : Haptic vibration pattern (LRA motor in jacket pocket)
      +---> 2. Local Helmet Audio     : Subtle dual-tone chime (ONLY in rider's headset via BLE)
      +---> 3. Mirror LEDs (PCBA 05)  : Brief double blink on rear-view mirror (peripheral field)
      +---> 4. PWA Dashboard (BLE/WiFi): Visual warning banner with distance and bearing vector
      |
      X (BLOCKED): No automated robotic TTS injection into third-party meshes (Sena / Cardo)!
```

#### Rider Sovereignty & Operational Flow
1. **Zero Disruption to Group Mesh:** The group voice channel (Sena/Cardo) remains completely free of automated synthetic voices.
2. **Swift Self-Assessment:** The rider feels keyfob haptics, glances at the mirror or dashboard, and assesses:
   * *Case A (Falling behind):* Rider recognizes gap -> accelerates or adjusts pace without bothering the group.
   * *Case B (Convoy behind has split):* Rider notices in mirror or HUD that sweep bike is missing -> presses handlebar PTT and alerts the tour guide with their natural human voice (*"Hey lead, ease up briefly, someone is stuck at the switchback"*).
3. **Alignment with Chapter 01:** Technology acts as a discreet digital co-pilot in the background, leaving leadership, social nuance, and tactical decision-making 100% in human hands.

---

## 10. Build, Flash & HIL Verification Guide (Developer Guide)

For step-by-step ESP-IDF v6.1+ toolchain setup (`esp32s31`, `esp32c6`, `esp32c5`, `esp32c3`), building all seven firmware targets (`main_controller`, `front_node`, `pod_gateway`, `keyfob_pager`, `radar_submcu`, `omm_module`, `omm446_module`), generating SPIFFS filesystem images (`build/storage.bin` @ `0x5E0000`), and **Central Bus-DFU flashing** via the `USB2517I` hub backbone, see [`firmware/README.md`](../../firmware/README.md):

> [!TIP]
> The complete step-by-step guide with all CLI commands, partition tables, and Central Bus-DFU workflows is documented in:  
> [`firmware/README.md`](../../firmware/README.md)

### 10.1 Quick Reference: Build & Simulation Commands

```bash
# Build all 7 firmware targets with their verified SoC targets (esp32s31 / esp32c6 / esp32c5 / esp32c3):
./tools/build_firmware.sh all

# Run the system-wide v10.0 HIL simulation & consistency audit suite:
python3 tools/run_all_simulations.py
```
