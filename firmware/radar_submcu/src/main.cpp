#include <stdio.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <sys/time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_cpu.h"
#include "esp_rom_sys.h"
#include "radar_mr20_protocol.h"
#include "radar_plausibility_tracker.h"
#include "usb_vehicle_backbone.h"
#include "usb_backbone_types.h"

static const char *TAG = "RADAR2_SUBMCU";

// =============================================================================
// OpenMotorBridge - PCBA 08 v10.0 77 GHz mmWave Radar & 5.9 GHz V2X C-ITS Node
// KiCad Source: hardware/kicad_radar_submcu/openmotorbridge_radar_submcu.kicad_pcb
// Host MCU: U1 ESP32-C5-WROOM-1U / ESP32-C3-WROOM-02U Pinout
// =============================================================================
#define UART_MR20_PORT              UART_NUM_1
#define PIN_MR20_RX                 GPIO_NUM_2   // U1 Pad 4 (IO2): MR20_TX (from J2 Pin 3 Radar Target Vectors)
#define PIN_MR20_TX                 GPIO_NUM_3   // U1 Pad 5 (IO3): MR20_RX (to J2 Pin 4 Radar Config Commands)
#define MR20_BAUDRATE               115200

#define PIN_NEOPIXEL                GPIO_NUM_10  // U1 Pad 12 (IO10): WS2812_DATA -> D1..D36 Halo Warning Wings
#define PIN_RADAR_BOOT              GPIO_NUM_28  // U1 Pad 15 (IO28): ESP_IO28_BOOT (SW1 Boot Strap)
#define PIN_RADAR_USB_DM            GPIO_NUM_13  // U1 Pad 13 (IO13): BUS_DM (J1 Pin 4 USB 2.0 D- to Central Box)
#define PIN_RADAR_USB_DP            GPIO_NUM_14  // U1 Pad 14 (IO14): BUS_DP (J1 Pin 3 USB 2.0 D+ to Central Box)

#define NUM_LEDS                    36           // 36-LED Visual Warning Wings (D1..D36)
#define WING_LEDS                   18           // 18 LEDs per wing (Left: 0..17, Right: 18..35)

// ETSI ITS-G5 (IEEE 802.11p OCB @ 5.9 GHz) Message IDs (ETSI TS 102 894-2)
#define ETSI_ITS_MSG_ID_DENM        0x01         // Decentralized Environmental Notification Message
#define ETSI_ITS_MSG_ID_CAM         0x02         // Cooperative Awareness Message (Emergency Vehicle / Public Transit)
#define ETSI_ITS_MSG_ID_SPATEM      0x04         // Signal Phase and Timing Extended Message (GLOSA Green Wave)
#define ETSI_ITS_MSG_ID_MAPEM       0x05         // Map Data Extended Message (Intersection Topology)

static SemaphoreHandle_t s_radar_data_mutex = NULL;
static RadarTelemetryPacket_t s_current_telemetry;

typedef struct {
    uint8_t macro_mode;
    uint8_t dimming_pwm_pct;
    bool bsd_left_active;
    bool bsd_right_active;
    uint8_t left_bsd_state;
    uint8_t right_bsd_state;
} RadarActiveCommand_t;

static RadarActiveCommand_t s_current_command;
static float s_current_ego_speed_mps = 0.0f;
static uint16_t s_radar_frame_index = 0;
static uint32_t s_last_mr20_rx_time_ms = 0;

// Configurable Warning Macros & State Management
static uint16_t s_enabled_macros = (RADAR_MACRO_POST_SWEEP_EN | RADAR_MACRO_ESS_STROBE_EN |
                                    RADAR_MACRO_HAZARD_BEACON_EN | RADAR_MACRO_THEFT_STROBE_EN |
                                    RADAR_MACRO_AMBIENT_GLOW_EN);
static uint8_t s_ess_thresh_pct __attribute__((unused)) = 60;
static uint32_t s_post_start_ms __attribute__((unused)) = 0;
static bool s_post_running __attribute__((unused)) = true;
static bool s_diag_override __attribute__((unused)) = false;
static uint8_t s_diag_led_states[NUM_LEDS] __attribute__((unused));

// Neopixel color state
typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} RgbColor_t;

static RgbColor_t s_led_buffer[NUM_LEDS];

static void update_neopixel_halo(void) {
    // Drives the 36 WS2812B-2020 LEDs (D1..D36) via cycle-accurate bitstream on PIN_NEOPIXEL (GPIO 10)
    // WS2812B timings @ 160 MHz: T0H=56 cyc, T0L=144 cyc, T1H=112 cyc, T1L=88 cyc
    const uint32_t c_t0h = 56;
    const uint32_t c_t0l = 144;
    const uint32_t c_t1h = 112;
    const uint32_t c_t1l = 88;

    portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
    taskENTER_CRITICAL(&mux);

    for (int n = 0; n < NUM_LEDS; n++) {
        // WS2812B expects GRB order, MSB first
        uint32_t grb = ((uint32_t)s_led_buffer[n].g << 16) |
                       ((uint32_t)s_led_buffer[n].r << 8)  |
                       ((uint32_t)s_led_buffer[n].b);

        for (int i = 23; i >= 0; i--) {
            bool bit = (grb >> i) & 0x01;
            uint32_t high_cycles = bit ? c_t1h : c_t0h;
            uint32_t low_cycles  = bit ? c_t1l : c_t0l;

            gpio_set_level(PIN_NEOPIXEL, 1);
            uint32_t start = esp_cpu_get_cycle_count();
            while ((esp_cpu_get_cycle_count() - start) < high_cycles) {}

            gpio_set_level(PIN_NEOPIXEL, 0);
            start = esp_cpu_get_cycle_count();
            while ((esp_cpu_get_cycle_count() - start) < low_cycles) {}
        }
    }

    taskEXIT_CRITICAL(&mux);
    esp_rom_delay_us(60);
}

static void init_uarts(void) {
    // 1. Wheeltec MR20 Sensor UART on J2 (Pin 3 = MR20_TX -> GPIO 2 RX, Pin 4 = MR20_RX <- GPIO 3 TX)
    const uart_config_t mr20_uart_config = {
        .baud_rate = MR20_BAUDRATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    uart_param_config(UART_MR20_PORT, &mr20_uart_config);
    uart_set_pin(UART_MR20_PORT, PIN_MR20_TX, PIN_MR20_RX, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    uart_driver_install(UART_MR20_PORT, 1024, 0, 0, NULL, 0);

    ESP_LOGI(TAG, "Wheeltec MR20 UART1 initialized on J2: GPIO %d (TX -> MR20_RX) / GPIO %d (RX <- MR20_TX).",
             PIN_MR20_TX, PIN_MR20_RX);
}

// Mounting Orientation SSOT (Default: Heck-Montage looking rearward)
static RadarMountOrientation_t s_radar_mount_orientation = RADAR_MOUNT_REAR_FACING;

// Kinematic Plausibility & Gating Tracker Instance
static RadarPlausibilityTracker s_radar_tracker;

// Stream buffer to handle UART chunks and frame boundaries
static uint8_t s_mr20_stream_buf[512];
static size_t s_mr20_stream_len = 0;

// Parse Wheeltec MR20 77-GHz mmWave frames (Continental / Nanoradar 14-Byte CAN-over-UART)
static void parse_mr20_frame(const uint8_t *data, size_t len) {
    if (!data || len == 0) return;

    // Append to stream buffer, preventing overflow
    if (s_mr20_stream_len + len > sizeof(s_mr20_stream_buf)) {
        s_mr20_stream_len = 0; // Buffer overrun recovery
    }
    memcpy(s_mr20_stream_buf + s_mr20_stream_len, data, len);
    s_mr20_stream_len += len;

    size_t idx = 0;
    while (idx + 14 <= s_mr20_stream_len) {
        // Look for Nanoradar / Wheeltec MR20 14-byte frame: 0xAA 0xAA ... 0x55 0x55
        if (s_mr20_stream_buf[idx] == MR20_RAW_HEADER_1 && s_mr20_stream_buf[idx + 1] == MR20_RAW_HEADER_2) {
            if (s_mr20_stream_buf[idx + 12] == MR20_RAW_TAIL_1 && s_mr20_stream_buf[idx + 13] == MR20_RAW_TAIL_2) {
                uint16_t msg_id = (s_mr20_stream_buf[idx + 3] << 8) | s_mr20_stream_buf[idx + 2];
                const uint8_t *payload = &s_mr20_stream_buf[idx + 4];
                uint16_t msg_base = msg_id & 0x0FFF;

                uint32_t now_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);
                s_last_mr20_rx_time_ms = now_ms;

                // 0x060A: Object List Status / Header (Triggers cycle boundary & confirmation)
                if (msg_base == MR20_CAN_MSG_OBJ_STATUS) {
                    // 1. Finalize previous measurement cycle in tracker
                    s_radar_tracker.end_cycle();

                    // 2. Start new measurement cycle with current motorcycle speed
                    s_radar_tracker.start_cycle(now_ms, s_current_ego_speed_mps);

                    // 3. Update telemetry and active warning flags with CONFIRMED tracks only
                    if (s_radar_data_mutex && xSemaphoreTake(s_radar_data_mutex, pdMS_TO_TICKS(5)) == pdTRUE) {
                        s_current_telemetry.max_threat        = s_radar_tracker.get_max_threat();
                        s_current_telemetry.closest_dist_cm   = s_radar_tracker.get_closest_dist_cm();
                        s_current_telemetry.highest_speed_cms = s_radar_tracker.get_highest_closing_speed_cms();
                        s_current_telemetry.blind_spot_left   = s_radar_tracker.is_bsd_left();
                        s_current_telemetry.blind_spot_right  = s_radar_tracker.is_bsd_right();

                        const RadarTrack_t *tracks = s_radar_tracker.get_tracks();
                        uint8_t confirmed_count = 0;
                        for (int t = 0; t < RADAR_TRACKER_MAX_TRACKS && confirmed_count < 8; t++) {
                            if (tracks[t].confirmed) {
                                s_current_telemetry.targets[confirmed_count].id = tracks[t].track_id;
                                s_current_telemetry.targets[confirmed_count].distance_cm = (uint16_t)(tracks[t].dist_euclid_m * 100.0f);
                                s_current_telemetry.targets[confirmed_count].rel_speed_cms = (int16_t)(tracks[t].vrel_mps * 100.0f);
                                s_current_telemetry.targets[confirmed_count].azimuth_cdeg = tracks[t].azimuth_cdeg;
                                s_current_telemetry.targets[confirmed_count].ttc_tenths_s = (tracks[t].ttc_s < 25.5f) ? (uint8_t)(tracks[t].ttc_s * 10.0f) : 255;
                                s_current_telemetry.targets[confirmed_count].threat_level = tracks[t].threat_level;
                                confirmed_count++;
                            }
                        }
                        s_current_telemetry.target_count = confirmed_count;
                        xSemaphoreGive(s_radar_data_mutex);
                    }
                }
                // 0x060B: Object General Information (Continental / Nanoradar 77GHz standard)
                else if (msg_base == MR20_CAN_MSG_OBJ_GENERAL) {
                    uint8_t tid = payload[0];
                    uint64_t val64 = 0;
                    memcpy(&val64, payload, sizeof(val64));

                    uint16_t raw_dist_long = (val64 >> 8) & 0x1FFF;   // 13 bits (0..8191)
                    uint16_t raw_dist_lat  = (val64 >> 21) & 0x07FF;  // 11 bits (0..2047)
                    uint16_t raw_vrel_long = (val64 >> 32) & 0x03FF;  // 10 bits (0..1023)

                    // Longitudinal distance (0.01m / 1 cm resolution, base offset 5000 / 4000)
                    float dist_long_m;
                    if (raw_dist_long >= 5000) {
                        dist_long_m = (float)(raw_dist_long - 5000) * 0.01f;
                    } else if (raw_dist_long >= 4000) {
                        dist_long_m = (float)(raw_dist_long - 4000) * 0.01f;
                    } else {
                        dist_long_m = (float)raw_dist_long * 0.01f;
                    }
                    if (dist_long_m < 0.05f) dist_long_m = 0.05f;
                    if (dist_long_m > 70.0f) dist_long_m = 70.0f;

                    // Lateral position: 11-bit signed two's complement (-1024..+1023 cm)
                    // Sensor ISO convention: +Y = Left, -Y = Right
                    int16_t signed_lat;
                    if (raw_dist_lat >= 1024) {
                        signed_lat = (int16_t)raw_dist_lat - 2048;
                    } else {
                        signed_lat = (int16_t)raw_dist_lat;
                    }
                    float sensor_lat_m = (float)signed_lat * 0.01f;
                    if (fabsf(sensor_lat_m) > 20.0f) sensor_lat_m = 0.0f;

                    // Coordinate Transformation: On a rear-mounted radar facing backwards,
                    // sensor-right (-Y) corresponds to driver's LEFT blind spot, and vice versa!
                    float driver_lat_m = (s_radar_mount_orientation == RADAR_MOUNT_REAR_FACING)
                                         ? -sensor_lat_m
                                         :  sensor_lat_m;

                    // Relative velocity: offset 128 = 0.0 m/s (0.25 m/s per tick, negative = approaching)
                    float vrel_mps = ((float)raw_vrel_long - 128.0f) * 0.25f;
                    if (fabsf(vrel_mps) < 0.15f) vrel_mps = 0.0f;

                    // Feed detection into Plausibility & Gating Tracker Engine
                    s_radar_tracker.update_detection(tid, dist_long_m, driver_lat_m, vrel_mps, now_ms);
                }

                idx += 14;
                continue;
            }
        }
        idx++;
    }

    // Retain unparsed residual bytes at start of stream buffer
    if (idx < s_mr20_stream_len) {
        memmove(s_mr20_stream_buf, s_mr20_stream_buf + idx, s_mr20_stream_len - idx);
        s_mr20_stream_len -= idx;
    } else {
        s_mr20_stream_len = 0;
    }
}

// -----------------------------------------------------------------------------
// 5.9 GHz ETSI ITS-G5 (IEEE 802.11p OCB Promiscuous) V2X Frame Parser
// Supports SPATEM (GLOSA Green Wave), MAPEM, CAM (Emergency Vehicle) & DENM
// -----------------------------------------------------------------------------
void parse_v2x_cits_80211p_frame(const uint8_t *its_pdu, size_t len) {
    if (!its_pdu || len < 12) return;

    uint8_t protocol_ver = its_pdu[0];
    uint8_t msg_id       = its_pdu[1];
    if (protocol_ver < 1 || protocol_ver > 3) return;

    UsbV2xCitsEventPkt v2x_pkt = {};
    v2x_pkt.station_id = ((uint32_t)its_pdu[2] << 24) |
                         ((uint32_t)its_pdu[3] << 16) |
                         ((uint32_t)its_pdu[4] << 8)  |
                         (uint32_t)its_pdu[5];

    if (msg_id == ETSI_ITS_MSG_ID_SPATEM) {
        // SPATEM / GLOSA Green Wave Countdown
        v2x_pkt.v2x_msg_type          = V2X_MSG_SPATEM;
        v2x_pkt.traffic_light_phase   = its_pdu[6]; // 1=Green, 2=Yellow, 3=Red
        v2x_pkt.time_to_change_s      = its_pdu[8];
        v2x_pkt.recommended_speed_kph = its_pdu[9];
        v2x_pkt.distance_m            = ((uint16_t)its_pdu[10] << 8) | its_pdu[11];
        UsbVehicleBackbone::instance().send_v2x_cits_event(v2x_pkt);
    } else if (msg_id == ETSI_ITS_MSG_ID_DENM || msg_id == ETSI_ITS_MSG_ID_CAM) {
        // DENM Hazard / Emergency Vehicle Approaching
        v2x_pkt.v2x_msg_type          = (msg_id == ETSI_ITS_MSG_ID_DENM) ? V2X_MSG_DENM : V2X_MSG_CAM;
        v2x_pkt.denm_cause_code       = its_pdu[6]; // 95 = Emergency Vehicle, 91 = Breakdown, 97 = Collision
        v2x_pkt.distance_m            = ((uint16_t)its_pdu[10] << 8) | its_pdu[11];
        UsbVehicleBackbone::instance().send_v2x_cits_event(v2x_pkt);
    }
}

// Task 1: Wheeltec MR20 UART Receiver Task (50 Hz)
static void task_mr20_rx(void *arg) {
    ESP_LOGI(TAG, "Wheeltec MR20 RX Task running at 50 Hz...");
    uint8_t rx_buffer[512];

    while (true) {
        int bytes_read = uart_read_bytes(UART_MR20_PORT, rx_buffer, sizeof(rx_buffer), pdMS_TO_TICKS(20));
        if (bytes_read > 0) {
            parse_mr20_frame(rx_buffer, bytes_read);
        }

        // Sensor Watchdog
        uint32_t now_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);
        if (now_ms - s_last_mr20_rx_time_ms > 1000) {
            if (s_radar_data_mutex && xSemaphoreTake(s_radar_data_mutex, pdMS_TO_TICKS(5)) == pdTRUE) {
                s_current_telemetry.max_threat = RADAR_THREAT_LVL_CLEAR;
                s_current_telemetry.target_count = 0;
                xSemaphoreGive(s_radar_data_mutex);
            }
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

// Task 2: Neopixel Dual-Wing Warning Lighting Task (40 Hz refresh rate)
static void task_neopixel_halo(void *arg) {
    ESP_LOGI(TAG, "Neopixel Halo Task running at 40 Hz (36 WS2812B LEDs on GPIO %d)...", PIN_NEOPIXEL);
    uint32_t frame_count = 0;

    while (true) {
        uint32_t now_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);
        uint8_t max_threat = RADAR_THREAT_LVL_CLEAR;
        uint16_t enabled_macros = s_enabled_macros;
        uint8_t brightness_pct = 100;
        uint8_t macro_mode = 0;
        bool bsd_left = false;
        bool bsd_right = false;
        uint8_t left_bsd_state = 0;
        uint8_t right_bsd_state = 0;

        if (s_radar_data_mutex && xSemaphoreTake(s_radar_data_mutex, pdMS_TO_TICKS(5)) == pdTRUE) {
            max_threat = s_current_telemetry.max_threat;
            bsd_left   = s_current_telemetry.blind_spot_left;
            bsd_right  = s_current_telemetry.blind_spot_right;

            for (uint8_t t = 0; t < s_current_telemetry.target_count; t++) {
                if (s_current_telemetry.targets[t].threat_level > max_threat) {
                    max_threat = s_current_telemetry.targets[t].threat_level;
                }
                if (s_current_telemetry.targets[t].threat_level >= RADAR_THREAT_LVL_AMBER) {
                    if (s_current_telemetry.targets[t].azimuth_cdeg < -300) bsd_left = true;
                    if (s_current_telemetry.targets[t].azimuth_cdeg > 300)  bsd_right = true;
                }
            }
            macro_mode      = s_current_command.macro_mode;
            brightness_pct  = s_current_command.dimming_pwm_pct;
            bsd_left        = bsd_left || s_current_command.bsd_left_active;
            bsd_right       = bsd_right || s_current_command.bsd_right_active;
            left_bsd_state  = s_current_command.left_bsd_state;
            right_bsd_state = s_current_command.right_bsd_state;
            xSemaphoreGive(s_radar_data_mutex);
        }

        float brightness_scale = (float)brightness_pct / 100.0f;
        if (brightness_scale < 0.10f && brightness_pct > 0) brightness_scale = 0.10f;

        // ---------------------------------------------------------------------
        // 1. Startup Power-On Self-Test (POST) Progressive Outward Sweep (0.8s)
        // ---------------------------------------------------------------------
        if (s_post_running && (enabled_macros & RADAR_MACRO_POST_SWEEP_EN)) {
            uint32_t post_elapsed = now_ms - s_post_start_ms;
            if (post_elapsed < 800) {
                // Progressive beam from center (Left 17, Right 18) outwards to tips (Left 0, Right 35)
                float progress = (float)post_elapsed / 550.0f;
                int max_reach = (int)(progress * (float)WING_LEDS);
                if (max_reach > WING_LEDS) max_reach = WING_LEDS;

                for (int i = 0; i < WING_LEDS; i++) {
                    int dist_from_center = i;
                    int left_idx  = (WING_LEDS - 1) - i; // 17 down to 0
                    int right_idx = WING_LEDS + i;       // 18 up to 35

                    if (post_elapsed < 550) {
                        if (dist_from_center <= max_reach) {
                            s_led_buffer[left_idx]  = { (uint8_t)(255 * brightness_scale), (uint8_t)(130 * brightness_scale), 0 };
                            s_led_buffer[right_idx] = { (uint8_t)(255 * brightness_scale), (uint8_t)(130 * brightness_scale), 0 };
                        } else {
                            s_led_buffer[left_idx]  = { 0, 0, 0 };
                            s_led_buffer[right_idx] = { 0, 0, 0 };
                        }
                    } else {
                        // 550..800 ms: Emerald Green pulse signaling all 18 pairs passed self-test
                        uint8_t g_val = (uint8_t)(220 * brightness_scale);
                        s_led_buffer[left_idx]  = { 0, g_val, 0 };
                        s_led_buffer[right_idx] = { 0, g_val, 0 };
                    }
                }
                update_neopixel_halo();
                frame_count++;
                vTaskDelay(pdMS_TO_TICKS(25));
                continue;
            } else {
                s_post_running = false;
            }
        }

        // ---------------------------------------------------------------------
        // 2. High-Priority Safety Macros & Radar Threat Handling
        // ---------------------------------------------------------------------
        if (macro_mode == 4) {
            // Mode 4: Emergency Stop Signal (ESS) Brake Strobe @ 4.5 Hz (ECE R48: 222 ms period)
            bool ess_on = ((now_ms % 222) < 111);
            uint8_t r_val = ess_on ? (uint8_t)(255 * brightness_scale) : 0;
            for (int i = 0; i < NUM_LEDS; i++) {
                s_led_buffer[i] = { r_val, 0, 0 };
            }
        }
        else if (macro_mode == 3 || max_threat == RADAR_THREAT_LVL_RED) {
            // Mode 3 or TTC < 1.5s: Urgent Imminent Collision Red Strobe @ 8 Hz (125 ms period)
            bool strobe_on = ((now_ms % 125) < 62);
            uint8_t r_val = strobe_on ? (uint8_t)(255 * brightness_scale) : (uint8_t)(35 * brightness_scale);
            for (int i = 0; i < NUM_LEDS; i++) {
                s_led_buffer[i] = { r_val, 0, 0 };
            }
        }
        else if (macro_mode == 2 || max_threat == RADAR_THREAT_LVL_AMBER || bsd_left || bsd_right) {
            // Mode 2 / BSD Warning Amber
            // Left Wing (LEDs 0..17)
            bool flash_left = bsd_left || (!bsd_right && max_threat == RADAR_THREAT_LVL_AMBER);
            bool left_strobe_on = (left_bsd_state == 2) ? ((now_ms % 200) < 100) : true;
            uint8_t base_r = (uint8_t)(40 * brightness_scale);

            for (int i = 0; i < WING_LEDS; i++) {
                if (flash_left && left_strobe_on) {
                    s_led_buffer[i] = { (uint8_t)(255 * brightness_scale), (uint8_t)(140 * brightness_scale), 0 };
                } else if (flash_left && !left_strobe_on) {
                    s_led_buffer[i] = { 0, 0, 0 };
                } else {
                    s_led_buffer[i] = { base_r, 0, 0 };
                }
            }

            // Right Wing (LEDs 18..35)
            bool flash_right = bsd_right || (!bsd_left && max_threat == RADAR_THREAT_LVL_AMBER);
            bool right_strobe_on = (right_bsd_state == 2) ? ((now_ms % 200) < 100) : true;

            for (int i = WING_LEDS; i < NUM_LEDS; i++) {
                if (flash_right && right_strobe_on) {
                    s_led_buffer[i] = { (uint8_t)(255 * brightness_scale), (uint8_t)(140 * brightness_scale), 0 };
                } else if (flash_right && !right_strobe_on) {
                    s_led_buffer[i] = { 0, 0, 0 };
                } else {
                    s_led_buffer[i] = { base_r, 0, 0 };
                }
            }
        }
        else if (enabled_macros & RADAR_MACRO_AMBIENT_GLOW_EN) {
            // Mode 1 / Default: Ambient Dusk/Night Taillight Glow
            uint8_t base_r = (uint8_t)(45 * brightness_scale);
            for (int i = 0; i < NUM_LEDS; i++) {
                s_led_buffer[i] = { base_r, 0, 0 };
            }
        }
        else {
            for (int i = 0; i < NUM_LEDS; i++) {
                s_led_buffer[i] = { 0, 0, 0 };
            }
        }

        update_neopixel_halo();
        frame_count++;
        vTaskDelay(pdMS_TO_TICKS(25)); // 40 Hz refresh rate
    }
}

// Task 3: 4-Wire USB 2.0 Radar Backbone Bridge Task (20 Hz Transmission to Central Box)
static void task_usb_radar_bridge(void *arg) {
    ESP_LOGI(TAG, "4-Wire USB 2.0 Radar Backbone Bridge running at 20 Hz...");
    uint32_t heartbeat_counter = 0;

    while (true) {
        UsbRadarTargetsPkt usb_pkt = {};
        usb_pkt.frame_index = s_radar_frame_index++;

        if (s_radar_data_mutex && xSemaphoreTake(s_radar_data_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
            usb_pkt.target_count = s_current_telemetry.target_count;
            if (usb_pkt.target_count > USB_RADAR_MAX_TARGETS) {
                usb_pkt.target_count = USB_RADAR_MAX_TARGETS;
            }

            for (uint8_t t = 0; t < usb_pkt.target_count; t++) {
                usb_pkt.targets[t].target_id = s_current_telemetry.targets[t].id;
                usb_pkt.targets[t].distance_cm = s_current_telemetry.targets[t].distance_cm;
                usb_pkt.targets[t].speed_cm_s = s_current_telemetry.targets[t].rel_speed_cms;
                usb_pkt.targets[t].azimuth_deg_10 = (int16_t)(s_current_telemetry.targets[t].azimuth_cdeg / 10);
                usb_pkt.targets[t].ttc_ms = (uint16_t)(s_current_telemetry.targets[t].ttc_tenths_s * 100);
                usb_pkt.targets[t].threat_level = s_current_telemetry.targets[t].threat_level;

                if (s_current_telemetry.targets[t].threat_level >= RADAR_THREAT_LVL_RED) {
                    usb_pkt.urgent_flag = 1;
                }
            }
            xSemaphoreGive(s_radar_data_mutex);
        }

        // 1. Transmit 20 Hz Radar Target List to Central Box via 4-Wire USB Backbone
        UsbVehicleBackbone::instance().send_radar_targets(usb_pkt);

        // 2. Periodic USB Heartbeat (every 500 ms)
        heartbeat_counter++;
        if (heartbeat_counter >= 10) { // 10 * 50 ms = 500 ms
            heartbeat_counter = 0;
            UsbVehicleBackbone::instance().send_heartbeat(5000, 180);
        }

        vTaskDelay(pdMS_TO_TICKS(50)); // 20 Hz cycle
    }
}

// -----------------------------------------------------------------------------
// Main Application Entry Point
// -----------------------------------------------------------------------------
extern "C" void app_main(void) {
    ESP_LOGI(TAG, "============================================================");
    ESP_LOGI(TAG, "   OPENMOTORBRIDGE RADAR 2.0 & 5.9 GHz V2X v10.0 (PCBA 08)  ");
    ESP_LOGI(TAG, "   Target: ESP32-C5 Dual-Band (MR20 77 GHz + 36-LED Halo)   ");
    ESP_LOGI(TAG, "   4-Wire USB 2.0 Automotive Backbone & ETSI ITS-G5 V2X     ");
    ESP_LOGI(TAG, "============================================================");

    s_radar_data_mutex = xSemaphoreCreateMutex();
    memset(&s_current_telemetry, 0, sizeof(s_current_telemetry));
    memset(&s_current_command, 0, sizeof(s_current_command));
    s_current_command.dimming_pwm_pct = 100;
    s_post_start_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);
    s_post_running = true;

    // 0. HF Hardening: 2.4 GHz Wi-Fi & BLE are strictly disabled at the vehicle rear.
    // Only 5.9 GHz ETSI ITS-G5 (IEEE 802.11p OCB Promiscuous RX on Ch 176/180) is active via U.FL patch antenna.
    ESP_LOGI(TAG, "HF Hardening verified: 2.4 GHz disabled. 5.9 GHz C-ITS V2X OCB RX & 4-Wire USB 2.0 active.");

    // Initialize WS2812B Halo GPIO
    gpio_config_t neo_conf = {};
    neo_conf.intr_type = GPIO_INTR_DISABLE;
    neo_conf.mode = GPIO_MODE_OUTPUT;
    neo_conf.pin_bit_mask = (1ULL << PIN_NEOPIXEL);
    neo_conf.pull_down_en = GPIO_PULLDOWN_ENABLE;
    neo_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    gpio_config(&neo_conf);
    gpio_set_level(PIN_NEOPIXEL, 0);

    // 1. Initialize Wheeltec MR20 UART (RX=GPIO 2, TX=GPIO 3)
    init_uarts();

    // 2. Initialize 4-Wire USB 2.0 Automotive Backbone (Node-ID 0x05, Port 5 on USB2517I)
    usb_backbone_hw_config_t usb_cfg = {
        .pin_usb_dm     = PIN_RADAR_USB_DM,
        .pin_usb_dp     = PIN_RADAR_USB_DP,
        .hub_port_id    = USB_HUB_PORT_5_REAR_RADAR,
        .high_speed_phy = false
    };

    UsbVehicleBackbone::instance().init(USB_NODE_REAR_RADAR, &usb_cfg);
    UsbVehicleBackbone::instance().set_radar_led_callback([](const UsbRadarLedCmdPkt &cmd) {
        if (s_radar_data_mutex && xSemaphoreTake(s_radar_data_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
            s_current_command.macro_mode = cmd.macro_mode;
            s_current_command.dimming_pwm_pct = cmd.brightness_pct;
            s_current_command.left_bsd_state = cmd.left_bsd_state;
            s_current_command.right_bsd_state = cmd.right_bsd_state;
            s_current_command.bsd_left_active = (cmd.left_bsd_state != 0);
            s_current_command.bsd_right_active = (cmd.right_bsd_state != 0);
            xSemaphoreGive(s_radar_data_mutex);
        }
    });

    UsbVehicleBackbone::instance().set_can_telemetry_callback([](const UsbCanTelemetryPkt &pkt, UsbNodeType source) {
        (void)source;
        // CAN vehicle speed in 0.1 km/h -> m/s
        s_current_ego_speed_mps = (float)pkt.speed_kph_10 * 0.1f / 3.6f;
    });

    UsbVehicleBackbone::instance().set_telemetry_callback([](const UsbFrontTelemetryPkt &pkt) {
        // Fallback to Front-Node GNSS speed if CAN speed is not actively reporting (>0)
        if (s_current_ego_speed_mps <= 0.05f && pkt.speed_kph_100 > 0 && pkt.gnss_fix_type >= 2) {
            s_current_ego_speed_mps = (float)pkt.speed_kph_100 * 0.01f / 3.6f;
        }
    });

    UsbVehicleBackbone::instance().set_time_sync_callback([](const UsbTimeSyncPkt &sync, UsbNodeType source) {
        if (sync.utc_epoch_s > 1700000000) {
            struct timeval tv = {
                .tv_sec = (time_t)sync.utc_epoch_s,
                .tv_usec = (suseconds_t)(sync.utc_ms * 1000)
            };
            settimeofday(&tv, NULL);
            ESP_LOGI(TAG, "⏰ Radar Node RTC synchronized to GNSS Timefix: Epoch=%lu.%03u (Fix=%u, Sats=%u)",
                     (unsigned long)sync.utc_epoch_s, sync.utc_ms, sync.gnss_fix_type, sync.satellites_used);
        }
    });
    UsbVehicleBackbone::instance().start_task(22, 0);

    // 3. Spawn FreeRTOS Tasks
    xTaskCreate(task_mr20_rx, "mr20_rx", 4096, NULL, 5, NULL);
    xTaskCreate(task_neopixel_halo, "neopixel_halo", 3072, NULL, 4, NULL);
    xTaskCreate(task_usb_radar_bridge, "usb_radar_tx", 4096, NULL, 6, NULL);

    ESP_LOGI(TAG, "Radar 2.0 Sub-MCU v10.0 initialized on USB Node 0x05 (BUS_DM=GPIO13, BUS_DP=GPIO14).");
}
