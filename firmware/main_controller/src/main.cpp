#include <stdio.h>
#include <time.h>
#include <sys/time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_log.h"
#include "esp_sleep.h"
#include "esp_timer.h"
#include "nvs_flash.h"
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"

#include "main_box_config.h"
#include "audio_dsp_pipeline.h"
#include "ble_service_server.h"
#include "sdio_ring_buffer.h"
#include "gpx_sync_manager.h"
#include "gnss_omm_bridge.h"
#include "adr_ekf_filter.h"
#include "omm_flasher.h"
#include "can_bus_manager.h"
#include "radar_processor.h"
#include "action_cam_ble_manager.h"
#include "sx1262_lora_engine.h"
#include "tpms_ble_scanner.h"
#include "ble_obd2_client.h"
#include "bluetooth_audio_manager.h"
#include "baro_weather_trend.h"
#include "hardware_inventory.h"
#include "usb_vehicle_backbone.h"
#include "uwb_cartridge_dispatcher.h"
#include "uwb_radar_parser.h"
#include "power_sequencer.h"
#include "pairing_roaming_mgr.h"
#include "group_split_rescue_engine.h"

static const char *TAG = "OMB_MAIN_V10";

// Real ESP32-S31 ADC1 Channels (soc/esp32s31/include/soc/adc_channel.h)
#define PIN_ADC_BAT         MAIN_ADC_CH_BAT_SENSE   // GPIO 45 (ADC1_CH3) 1S LiPo UPS Divider
#define PIN_ADC_NTC_SENSE   MAIN_ADC_CH_BAT_NTC     // GPIO 48 (ADC1_CH6) J5.3 10k NTC Thermistor
#define PIN_ADC_KL30        MAIN_ADC_CH_KL30_SENSE  // GPIO 49 (ADC1_CH7) KL30 Starter Battery Divider
#define PIN_STATUS_LED      PIN_MAIN_RGB_LED_DATA   // GPIO 60 (U2 Pad 26) WS2812B-2020

static adc_oneshot_unit_handle_t adc1_handle = NULL;
static adc_cali_handle_t adc1_cali_handle = NULL;

// Power Supervisor Schwellwerte & 3-Stufen Timing
#define VOLTAGE_IGN_THRESHOLD_V     11.8f // KL30 / Zuendung Schwellwert
#define VOLTAGE_CUTOFF_AGM_V        11.8f // Hard Cut-off AGM/Gel Starterbatterie
#define VOLTAGE_WARN_KL30_V         12.0f // Fruehwarnung Langzeit-Standzeit (LoRa CH3 0x33)
#define VOLTAGE_UPS_LOW_V            3.4f // LiPo-USV Tiefentladeschutz
#define RUN_DOWN_TIMEOUT_SEC         900  // 15 Minuten aktiver Run-Down (Tankstopp + Cam + WebDAV)
#define HIBERNATE_TIMEOUT_SEC       259200 // 72 Stunden -> Langzeit-Standzeit Hibernate (Regenphase / Winter)

static bool s_ignition_active = false;
static float s_v_ign = 0.0f;
static float s_v_kl30 = 12.6f;
static float s_v_bat = 4.1f;
static float s_ntc_temp_c = 24.5f;
static float s_last_speed_kmh = 0.0f;
static double s_last_lat = 0.0;
static double s_last_lon = 0.0;

// WS2812B Status LED State Machine
typedef enum {
    LED_NORMAL_PULSE_GREEN,
    LED_BLE_PAIRING_BLUE,
    LED_UPS_BATTERY_YELLOW,
    LED_WARNING_ERROR_RED,
    LED_OMM_LEADER_PURPLE,
    LED_ACTIONCAM_MARKER_WHITE
} SystemLedState;

static SystemLedState s_led_state = LED_NORMAL_PULSE_GREEN;

static void set_system_led_state(SystemLedState state) {
    s_led_state = state;
}

static void init_adc(void) {
    adc_oneshot_unit_init_cfg_t init_config = {
        .unit_id = ADC_UNIT_1,
        .ulp_mode = ADC_ULP_MODE_DISABLE,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, &adc1_handle));

    adc_oneshot_chan_cfg_t chan_config = {
        .atten = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, PIN_ADC_BAT, &chan_config));
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, PIN_ADC_KL30, &chan_config));
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, PIN_ADC_NTC_SENSE, &chan_config));

#if ADC_CALI_SCHEME_CURVE_FITTING_SUPPORTED
    adc_cali_curve_fitting_config_t cali_config = {
        .unit_id = ADC_UNIT_1,
        .chan = PIN_ADC_KL30,
        .atten = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    adc_cali_create_scheme_curve_fitting(&cali_config, &adc1_cali_handle);
#elif ADC_CALI_SCHEME_LINE_FITTING_SUPPORTED
    adc_cali_line_fitting_config_t cali_config = {
        .unit_id = ADC_UNIT_1,
        .atten = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    adc_cali_create_scheme_line_fitting(&cali_config, &adc1_cali_handle);
#endif
}

static float read_voltage_kl30(void) {
    // KL30 Spannungsteiler: R_TOP = 100k, R_BOT = 22k -> Teilerfaktor 122/22 = 5.54545
    const float divider_ratio = (100.0f + 22.0f) / 22.0f;
    int raw = 0, voltage_mv = 0;
    if (adc1_handle) {
        adc_oneshot_read(adc1_handle, PIN_ADC_KL30, &raw);
        if (adc1_cali_handle) {
            adc_cali_raw_to_voltage(adc1_cali_handle, raw, &voltage_mv);
            return (voltage_mv * divider_ratio) / 1000.0f;
        }
    }
    return (raw * 3.3f * divider_ratio) / 4095.0f;
}

static float read_voltage_vign(void) {
    // Digital KL15_SENSE on GPIO 3 (Active High via R3/D4/Q1) combined with KL30 battery voltage
    bool kl15_high = (gpio_get_level(PIN_MAIN_KL15_SENSE) != 0);
    return kl15_high ? read_voltage_kl30() : 0.0f;
}

static float read_voltage_bat(void) {
    int raw = 0, voltage_mv = 0;
    if (adc1_handle) {
        adc_oneshot_read(adc1_handle, PIN_ADC_BAT, &raw);
        if (adc1_cali_handle) {
            adc_cali_raw_to_voltage(adc1_cali_handle, raw, &voltage_mv);
            return (voltage_mv * 2.0f) / 1000.0f;
        }
    }
    return (raw * 3.3f * 2.0f) / 4095.0f;
}

static float read_lipo_ntc_temp_c(void) {
    // J5 Pin 3: 10k NTC Thermistor voltage divider on GPIO 15 (BAT_NTC)
    int raw = 0;
    if (adc1_handle) {
        adc_oneshot_read(adc1_handle, PIN_ADC_NTC_SENSE, &raw);
    }
    if (raw <= 100 || raw >= 3950) {
        return 25.0f; // Nominal fallback if benchtop without NTC pack
    }
    return 25.0f + ((2048 - raw) * 0.015f);
}

// -----------------------------------------------------------------------------
// v10.0 Unified 4-Wire USB 2.0 Backbone Callbacks
// -----------------------------------------------------------------------------
static void on_usb_ptt_event(const UsbPttEventPkt &pkt, UsbNodeType source) {
    ESP_LOGI(TAG, "⚡ USB HID PTT Event from Node 0x%02X: Button %d, Event %d (< 1 ms Latenz)",
             (uint8_t)source, pkt.button_id, pkt.event_type);

    uint8_t click_type = 1; // 1 = Short, 2 = Double, 3 = Long
    if (pkt.event_type == USB_PTT_CLICK_DOUBLE) click_type = 2;
    else if (pkt.event_type == USB_PTT_CLICK_LONG) click_type = 3;

    // 1. Priority 1: Modal Smartphone Call Protection (Feasycom FSC-BT802 HFP 1.8)
    // Intercepts PTT for AT+ATA / AT+ATH when a phone call is ringing or active!
    if (bt_audio_handle_ptt_event(click_type)) {
        ESP_LOGI(TAG, "📞 PTT event consumed modally by FSC-BT802 HFP Call Protection.");
        return;
    }

    // 2. Priority 2: Human-in-the-Loop Group Split Confirmation (Doubt-Timer / Rescue Level 2)
    // Double-Click = "Alles OK / Verlassen", Long-Press = "Technischer Stopp / Bitte warten"
    if (group_split_handle_human_loop_ptt(click_type)) {
        return;
    }

    // 3. Normal Handlebar / Pod Button Dispatch
    if (pkt.button_id == USB_BTN_INTERCOM_PTT) {
        if (click_type == 3) {
            // Long-Press on Intercom PTT: toggle local CH4 / Funk PTT TX gate
            static bool s_local_ptt_latched = false;
            s_local_ptt_latched = !s_local_ptt_latched;
            audio_trigger_driver_ptt(s_local_ptt_latched, false);
        } else {
            uwb_cartridge_toggle_mesh(USB_NODE_POD_BAY1);
        }
    } else if (pkt.button_id == USB_BTN_CAM_HIGHLIGHT) {
        set_system_led_state(LED_ACTIONCAM_MARKER_WHITE);
        action_cam_trigger_hilight_tag("HANDLEBAR_PTT");
        sdio_track_add_video_marker("actioncam_v10", 0);
        sdio_track_lock_favorite("HANDLEBAR_BOOKMARK");
        vTaskDelay(pdMS_TO_TICKS(200));
        set_system_led_state(s_ignition_active ? LED_NORMAL_PULSE_GREEN : LED_UPS_BATTERY_YELLOW);
    } else if (pkt.button_id == USB_BTN_MEDIA_VOICE) {
        AudioOperationMode next_mode = (AudioOperationMode)((audio_get_operation_mode() + 1) % 3);
        audio_set_operation_mode(next_mode);
    }
}

static void on_usb_front_telemetry(const UsbFrontTelemetryPkt &telem) {
    // 1. Knowles SPH0645LM4H MEMS Fahrtwindpegel -> Dynamische AGC & VOX-Nachführung im DSP
    float speed_kmh = telem.speed_kph_100 / 100.0f;
    s_last_speed_kmh = speed_kmh;
    float heading = telem.heading_deg_100 / 100.0f;
    float noise_gain = (telem.wind_noise_dba > 70) ? (telem.wind_noise_dba - 70) * 0.2f : 0.0f;

    audio_set_front_wind_noise_spl((float)telem.wind_noise_dba);
    audio_set_ambient_transparency(true, speed_kmh, noise_gain);
    audio_update_standstill_proximity(speed_kmh, tpms_ble_get_nearest_partner_rssi());

    // Smart Docking Correlation (PCBA 05 SW3526 USB-PD / 15W Qi load vs BLE chargingchange)
    bool dock_charging = ((telem.status_flags & (FRONT_STAT_SW3526_PD_ACTIVE | FRONT_STAT_QI_CHARGING_ACTIVE)) != 0);
    ble_smart_dock_update_front_power(dock_charging, s_ignition_active);

    // 2. SAM-M10Q Multi-GNSS Fix + TMP117 + OPT3001 (Sensor-Puck J_SENSOR_EXT)
    if (telem.gnss_fix_type >= 2) {
        double lat = (double)telem.latitude_1e7 / 1e7;
        double lon = (double)telem.longitude_1e7 / 1e7;
        s_last_lat = lat;
        s_last_lon = lon;
        float alt_m = (float)telem.altitude_mm / 1000.0f;
        adr_ekf_update_gnss(lat, lon, alt_m, 1.2f, true);

        // Synchronize Central Box RTC to atomic GNSS time if valid
        if ((telem.status_flags & FRONT_STAT_GNSS_TIME_VALID) && telem.utc_epoch_s > 1700000000) {
            time_t cur = time(NULL);
            if (cur < 1700000000 || (telem.utc_epoch_s > (uint32_t)cur ? (telem.utc_epoch_s - (uint32_t)cur) : ((uint32_t)cur - telem.utc_epoch_s)) > 2) {
                struct timeval tv = {
                    .tv_sec = (time_t)telem.utc_epoch_s,
                    .tv_usec = (suseconds_t)(telem.utc_ms * 1000)
                };
                settimeofday(&tv, NULL);
                ESP_LOGI(TAG, "⏰ Central Box system clock synchronized to GNSS atomic time: Epoch=%lu.%03u",
                         (unsigned long)telem.utc_epoch_s, telem.utc_ms);
            }

            // Distribute Timefix to all vehicle nodes (Pods, Radar) via USB Backbone (0x14) every 10 seconds or on first lock
            static uint32_t s_last_time_broadcast_sec = 0;
            if (telem.utc_epoch_s - s_last_time_broadcast_sec >= 10) {
                s_last_time_broadcast_sec = telem.utc_epoch_s;
                UsbTimeSyncPkt sync_pkt = {
                    .utc_epoch_s = telem.utc_epoch_s,
                    .utc_ms = telem.utc_ms,
                    .gnss_fix_type = telem.gnss_fix_type,
                    .satellites_used = telem.satellites_used,
                    .master_uptime_ms = (uint32_t)(esp_timer_get_time() / 1000ULL)
                };
                UsbVehicleBackbone::instance().send_time_sync(sync_pkt);
            }
        }

        float press_hpa = (telem.baro_pressure_pa >= 30000 && telem.baro_pressure_pa <= 125000)
                          ? ((float)telem.baro_pressure_pa / 100.0f) : 1013.25f;
        float temp_c = (float)telem.ambient_temp_c_100 / 100.0f;

        gnss_bridge_update_from_telemetry(lat, lon, alt_m, speed_kmh, heading, telem.satellites_used, true, telem.utc_epoch_s, telem.utc_ms, press_hpa, temp_c);
        group_split_update(speed_kmh, lat, lon, heading);
    } else {
        // Bei fehlendem 3D-GNSS-Fix (z. B. Tunnel, Tiefgarage) Wettertrend mit letzter bekannter Höhe weiterpflegen
        float press_hpa = (telem.baro_pressure_pa >= 30000 && telem.baro_pressure_pa <= 125000)
                          ? ((float)telem.baro_pressure_pa / 100.0f) : 1013.25f;
        float temp_c = (float)telem.ambient_temp_c_100 / 100.0f;
        baro_weather_update(press_hpa, gnss_bridge_get_latest_data().altitude, temp_c, speed_kmh);
    }
}

static void on_usb_generic_packet(UsbBackbonePktType type, const uint8_t *payload, size_t len, UsbNodeType source) {
    if (type == USB_PKT_AUDIO_STREAM_UP && len >= sizeof(UsbAudioStreamUpPkt)) {
        const UsbAudioStreamUpPkt* up_pkt = reinterpret_cast<const UsbAudioStreamUpPkt*>(payload);
        audio_dsp_feed_cartridge_upstream(source, up_pkt);
    } else if (type == USB_PKT_POD_BONDING_KEY && len >= sizeof(UsbPodBondingKeyPkt)) {
        const UsbPodBondingKeyPkt* key_pkt = reinterpret_cast<const UsbPodBondingKeyPkt*>(payload);
        ESP_LOGI(TAG, "🔑 Received USB_PKT_POD_BONDING_KEY from Node 0x%02X for Pod %d (MAC: %02X:%02X:%02X:%02X:%02X:%02X)",
                 (uint8_t)source, key_pkt->pod_id,
                 key_pkt->mac[0], key_pkt->mac[1], key_pkt->mac[2],
                 key_pkt->mac[3], key_pkt->mac[4], key_pkt->mac[5]);
        bt_audio_set_pod_link_key(key_pkt->pod_id, key_pkt->mac, key_pkt->link_key);
    }
}

void task_power_supervisor(void *pvParameters) {
    ESP_LOGI(TAG, "v10.1 Power Supervisor Task started (KL15 GPIO 3, KL30 ADC1_CH7, TPS4H160-Q1 IN1..IN4 & NTC JEITA)...");
    uint32_t ignition_off_timer_sec = 0;
    bool low_kl30_warn_sent = false;

    while (true) {
        s_v_kl30 = read_voltage_kl30();
        s_v_ign  = read_voltage_vign();
        s_v_bat  = read_voltage_bat();
        s_ntc_temp_c = read_lipo_ntc_temp_c();

        // Update Dual-Power (LM66100 J3 USB-C vs. 12V + LiPo UPS) & JEITA NTC Guard
        power_sequencer_update_telemetry(s_v_ign, s_v_bat, s_ntc_temp_c);

        // Long-Term Storage / Low-KL30 Battery Health Alert via LoRa CH3 (0x33)
        if (s_v_kl30 > 6.0f && s_v_kl30 < VOLTAGE_WARN_KL30_V && !low_kl30_warn_sent) {
            low_kl30_warn_sent = true;
            uint8_t ups_soc = (s_v_bat > 3.2f) ? (uint8_t)(((s_v_bat - 3.2f) / 1.0f) * 100.0f) : 0u;
            if (ups_soc > 100u) ups_soc = 100u;
            sx1262_lora_send_battery_warning((uint16_t)(s_v_kl30 * 1000.0f), ups_soc);
            ESP_LOGW(TAG, "KL30 Starter Battery LOW (%.2f V < %.1f V) -> Sent CH3 PKT_BATTERY_HEALTH (0x33)!",
                     s_v_kl30, VOLTAGE_WARN_KL30_V);
        } else if (s_v_kl30 >= 12.4f) {
            low_kl30_warn_sent = false;
        }

        bool ign_now = (gpio_get_level(PIN_MAIN_KL15_SENSE) != 0);

        if (ign_now != s_ignition_active) {
            s_ignition_active = ign_now;
            sx1262_lora_set_ignition_state(s_ignition_active);
            ESP_LOGI(TAG, "Ignition state changed: %s (KL30 = %.2f V, V_IGN = %.2f V, V_UPS = %.2f V, NTC = %.1f C)",
                     s_ignition_active ? "ON" : "OFF", s_v_kl30, s_v_ign, s_v_bat, s_ntc_temp_c);

            // Front-Node Zuendungs-Sync ueber 4-Draht USB 2.0 Backbone (USB_CMD_CONFIG 0x11)
            uint8_t ign_payload[2] = { 0x01 /* Sub-Cmd: Ignition State */, (uint8_t)(s_ignition_active ? 1 : 0) };
            UsbVehicleBackbone::instance().send_packet(USB_NODE_FRONT_NODE, USB_CMD_CONFIG, ign_payload, sizeof(ign_payload));

            if (s_ignition_active) {
                ignition_off_timer_sec = 0;
                set_system_led_state(LED_NORMAL_PULSE_GREEN);
                find_my_set_dual_beacon(false);
                sdio_track_start_new();
                // Staggered TPS4H160-Q1 4-Branch Smart Switch Power-On (IN1..IN4) + Pod Boot
                power_sequencer_trigger_boot();
                uwb_cartridge_power_on_all();
            } else {
                // Zuendung AUS: 15-Minuten Tier-1 Aktiver Run-Down (Tankstopp + 10-Min Cam + WebDAV Sync + 60-Min Coffee-Break NVS)
                ESP_LOGI(TAG, "Initiating Tier-1 Active Rundown (15 min: Fuel Stop / ActionCam / WebDAV / Coffee-Break NVS)...");
                set_system_led_state(LED_UPS_BATTERY_YELLOW);
                group_split_persist_to_nvs();
                sdio_track_finalize();
                gpx_sync_manager_execute_post_ride_sync(25000);
                find_my_set_dual_beacon(true);
            }
        }

        // Fuse CAN wheel speed fallback (e.g. in tunnels) & notify Radar ESS longitudinal deceleration
        static float s_prev_fused_speed_kmh = 0.0f;
        float fused_speed_kmh = s_last_speed_kmh;
        if (fused_speed_kmh < 0.5f && can_bus_is_connected()) {
            fused_speed_kmh = can_bus_get_vehicle_speed_kmh();
        }
        float accel_x_g = (fused_speed_kmh - s_prev_fused_speed_kmh) / (3.6f * 9.81f);
        s_prev_fused_speed_kmh = fused_speed_kmh;
        radar_notify_vehicle_dynamics(fused_speed_kmh, accel_x_g);

        // Optional CAN battery cross-check when vehicle profile exposes battery_voltage
        if (can_bus_has_signal("battery_voltage")) {
            float can_batt_v = 0.0f;
            if (can_bus_get_signal("battery_voltage", &can_batt_v) && can_batt_v > 8.0f && s_v_kl30 < 6.0f) {
                s_v_kl30 = can_batt_v;
            }
        }

        // Sync passive BLE TPMS valve cap values into BLE telemetry store
        tpms_sensor_val_t tpms_f = {}, tpms_r = {};
        if (tpms_ble_scanner_get_values(&tpms_f, &tpms_r)) {
            ble_tpms_update(tpms_f.pressure_bar, tpms_r.pressure_bar, tpms_f.temp_c, tpms_r.temp_c);
        }

        // Check barometric thunderstorm trend, Black Ice Guard & pairing window status LED
        BaroWeatherStatus_t wx = baro_weather_get_status();
        if (wx.storm_warning_active && wx.should_display_on_dash) {
            ESP_LOGW(TAG, "Baro Storm Warning active (dP/dt=%.2f hPa/h)", wx.pressure_change_1h_hpa);
        }
        if (pairing_mgr_is_pairing_active()) {
            set_system_led_state(LED_BLE_PAIRING_BLUE);
        }

        // Autonomous IMU Crash Detector (> 6.5 g + > 70 deg + motionless) & Park Shock / Pod Tamper Guard (REQ-32)
        bool bike_armed = sx1262_lora_is_bike_armed();
        adr_ekf_set_park_guard(bike_armed, s_ignition_active);
        AdrEkfState_t ekf_guard = adr_ekf_get_state();
        if (ekf_guard.crash_detected) {
            ESP_LOGE(TAG, "AUTONOMOUS CRASH DETECTED (peak=%.2fg, lean=%.1f deg) -> CH1 eCall 0xFF + Cam Lock!",
                     ekf_guard.peak_accel_g, ekf_guard.lean_angle_deg);
            sx1262_lora_send_emergency_ecall(0x01, s_last_lat, s_last_lon, 30000);
            action_cam_trigger_hilight_tag("ECALL_CRASH");
            sdio_track_lock_incident("ECALL_CRASH");
            adr_ekf_clear_safety_alerts(true, false);
        }
        if (ekf_guard.park_shock_detected && !s_ignition_active && bike_armed) {
            static uint32_t s_last_imu_alarm_s = 0;
            uint32_t now_s = (uint32_t)(esp_timer_get_time() / 1000000ULL);
            if (now_s - s_last_imu_alarm_s >= 15u) {
                s_last_imu_alarm_s = now_s;
                omm_broadcast_bike_alarm(0x02 /* IMU shock */, (float)s_last_lat, (float)s_last_lon);
            }
            adr_ekf_clear_safety_alerts(false, true);
        }

        // Update Smart Docking state on ignition changes even if Front-Node telemetry is paused
        ble_smart_dock_update_front_power(ble_smart_dock_get_state().dock_power_active, s_ignition_active);

        // Update Central BLE Action-Cam Manager (Auto-Record > 10 km/h, Fuel-Stop Filter, Auto Event-Tagging)
        RadarOverview_t rad_ov = uwb_radar_get_overview();
        action_cam_update_tick(fused_speed_kmh, s_ignition_active, rad_ov.urgent_alert_active, radar_is_ess_active());
        if (rad_ov.urgent_alert_active) {
            sdio_track_lock_incident("RADAR_COLLISION_ALERT");
        }

        // Broadcast Action-Cam status to Front-Node Cockpit OLED/HUD (COMM_54)
        CentralCamAndBeaconStatus_t cam_st = action_cam_get_status();
        UsbCamStatusFeedPkt cam_feed = {
            .connected = (uint8_t)(cam_st.connected ? 1 : 0),
            .recording = (uint8_t)(cam_st.recording ? 1 : 0),
            .brand = (uint8_t)cam_st.brand,
            .battery_pct = cam_st.battery_pct,
            .remaining_min = cam_st.remaining_min,
            .hilight_count = (uint16_t)cam_st.hilight_tags_count,
            .rssi_dbm = -65
        };
        UsbVehicleBackbone::instance().send_cam_status(cam_feed);

        // Tier-2 Park Sentry Deep Sleep (after 15-min Rundown, or hard cutoff KL30 < 11.8 V / UPS < 3.4 V)
        // Note: Group session stays persisted in NVS/RTC for < 50 ms resume across 60-min coffee breaks;
        // periodic RTC timer wakeup (6 h) handles > 72 h Long-Term Storage KL30 Battery-Health beacons.
        if (!s_ignition_active && !power_sequencer_get_diagnostics().benchtop_usb_only_mode) {
            ignition_off_timer_sec++;
            bool hard_cutoff = (s_v_kl30 > 6.0f && s_v_kl30 < VOLTAGE_CUTOFF_AGM_V) || (s_v_bat < VOLTAGE_UPS_LOW_V);
            if (ignition_off_timer_sec >= RUN_DOWN_TIMEOUT_SEC || hard_cutoff) {
                ESP_LOGW(TAG, "Entering Tier-2 Park Sentry / Long-Term Storage Deep Sleep (cutoff=%d, KL30=%.2fV)...",
                         hard_cutoff ? 1 : 0, s_v_kl30);
                uwb_cartridge_power_off_all();
                power_sequencer_trigger_shutdown();
                sx1262_lora_enter_sentry_mode();
                // Wake on KL15 ignition OR 6-hour RTC timer for Long-Term Storage KL30 monitoring (> 72 h)
                esp_sleep_enable_timer_wakeup(6ULL * 3600ULL * 1000000ULL);
#if SOC_PM_SUPPORT_EXT0_WAKEUP
                esp_sleep_enable_ext0_wakeup(PIN_MAIN_KL15_SENSE, 1);
#elif SOC_PM_SUPPORT_EXT1_WAKEUP
                esp_sleep_enable_ext1_wakeup(1ULL << PIN_MAIN_KL15_SENSE, ESP_EXT1_WAKEUP_ANY_HIGH);
#endif
                esp_deep_sleep_start();
            }
        }

        // USB 2.0 Backbone Heartbeat (1 Hz)
        UsbVehicleBackbone::instance().send_heartbeat(5000, (int16_t)(s_ntc_temp_c * 10));

        // Poll LoRa SX1262 RX (Keyfob Arm/Disarm commands & Group/Split packets)
        sx1262_lora_poll_rx();

        // Adaptive Smart Home LoRa CH3 Beacon (ETSI 1% DC compliant: >= 30 s moving, 15 min parked)
        static uint32_t s_lora_beacon_timer_sec = 0;
        s_lora_beacon_timer_sec++;
        bool is_moving = (s_last_speed_kmh > 3.0f);
        uint32_t beacon_interval = is_moving ? OMB_LORA_CH3_MIN_MOVING_BEACON_S : OMB_LORA_CH3_PARKED_HEARTBEAT_S;

        if (s_lora_beacon_timer_sec >= beacon_interval) {
            s_lora_beacon_timer_sec = 0;
            uint16_t vehicle_batt_mv = (uint16_t)(s_v_ign * 1000.0f);
            uint8_t flags = LORA_FLAG_NONE;
            if (vehicle_batt_mv > 0 && vehicle_batt_mv < 11900) {
                flags |= LORA_FLAG_LOW_BATT;
            }
            sx1262_lora_send_smarthome_beacon(LORA_NODE_VEHICLE_MOTORCYCLE,
                                              s_last_lat, s_last_lon,
                                              s_last_speed_kmh,
                                              vehicle_batt_mv,
                                              is_moving,
                                              flags);
        }

        // Notify PWA Dashboard over NimBLE GATT
        HardwareInventoryState_t hw_st = hw_inventory_get_state();
        CartridgeBayState_t bay1 = uwb_cartridge_get_bay_state(USB_NODE_POD_BAY1);
        CartridgeBayState_t bay2 = uwb_cartridge_get_bay_state(USB_NODE_POD_BAY2);

        // Armed Intercom-Pod Tamper / Unexpected Ejection Alarm (0x03, suppressed if Keyfob present)
        static bool s_prev_bay1_active = false;
        static bool s_prev_bay2_active = false;
        if (!s_ignition_active && bike_armed && ((s_prev_bay1_active && !bay1.active) || (s_prev_bay2_active && !bay2.active))) {
            omm_broadcast_bike_alarm(0x03 /* Pod tamper */, (float)s_last_lat, (float)s_last_lon);
        }
        s_prev_bay1_active = bay1.active;
        s_prev_bay2_active = bay2.active;

        group_split_report_intercom_contact(bay1.active || bay2.active);
        AdrEkfState_t ekf_st = adr_ekf_get_state();

        GroupStatus_t grp_st = group_split_get_status();
        uint8_t rescue_byte = (uint8_t)grp_st.rescue_level;
        if (grp_st.doubt_timer_active) {
            rescue_byte |= 0x80;
        }
        if (sx1262_lora_is_bike_armed()) {
            rescue_byte |= 0x40;
        }

        SystemTelemetry_t telem = {
            .v_ign_volts = s_v_ign,
            .v_bat_volts = s_v_bat,
            .remote_bat_pct = 100, // Wired via Front-Node J_POD_L/R
            .operation_mode = (uint8_t)audio_get_operation_mode(),
            .port1_active = bay1.active,
            .port2_active = bay2.active,
            .pod3_gnss_fix = UsbVehicleBackbone::instance().is_peer_online(USB_NODE_FRONT_NODE),
            .lean_angle_deg = (int8_t)ekf_st.lean_angle_deg,
            .spare = { (uint8_t)grp_st.lifecycle_state, rescue_byte },
            .hw_baseline_mask = hw_st.baseline_mask,
            .hw_current_mask = hw_st.current_mask,
            .hw_lost_mask = hw_st.lost_mask
        };
        ble_server_notify_telemetry(&telem);

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

extern "C" void app_main(void) {
    ESP_LOGI(TAG, "============================================================");
    ESP_LOGI(TAG, "   OpenMotorBridge v10.1 - Unified 4-Wire USB 2.0 Backbone  ");
    ESP_LOGI(TAG, "   Central Box (PCBA 01: ESP32-S31 + USB2517I + 3x BT802)   ");
    ESP_LOGI(TAG, "============================================================");

    // 1. NVS Flash Initialization
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    // 2. Quad Automotive Smart Switch Power Sequencer (U12 TPS4H160-Q1) & Status RGB LED (GPIO 60)
    power_sequencer_init();

    gpio_config_t io_conf = {};
    io_conf.intr_type = GPIO_INTR_DISABLE;
    io_conf.mode = GPIO_MODE_OUTPUT;
    io_conf.pin_bit_mask = (1ULL << PIN_STATUS_LED);
    gpio_config(&io_conf);
    gpio_set_level(PIN_STATUS_LED, 1);

    init_adc();

    // 3. Initialize Onboard & Bus Subsystems
    hw_inventory_init();
    sx1262_lora_init();             // U10 Semtech SX1262 868/869 MHz 4-Channel LoRa on PCBA 01
    action_cam_ble_manager_init();  // Central Box NimBLE Action-Cam Client
    audio_dsp_init();               // Pure Digital I2S DSP Pipeline -> Triple FSC-BT802 (U9/U13/U14)
    adr_ekf_init();                 // U5 Bosch BMI270 6-Axis IMU + GNSS Sensor Fusion
    sdio_storage_init();            // J2 4-Bit SDIO MicroSD Blackbox
    gpx_sync_manager_init();
    gnss_omm_bridge_init();
    pairing_roaming_mgr_init();
    group_split_rescue_engine_init();
    omm_flasher_init();             // Central Zero-Disassembly USB-Bus DFU & OTA Engine
    can_bus_manager_init();         // U6 TCAN334G CAN-FD (GPIO 36 / GPIO 37)
    radar_processor_init();
    ble_server_init();
    tpms_ble_scanner_init();
    ble_obd2_client_init();
    bluetooth_audio_manager_init(); // Feasycom FSC-BT802 Triple BT 5.1 Hub (U9/U13/U14)
    baro_weather_init();

    // 4. Start Unified 4-Wire USB 2.0 Automotive Backbone (U8 USB2517I-JZX Port 1: GPIO 19/20)
    UsbVehicleBackbone::instance().init(USB_NODE_CENTRAL_BOX);
    UsbVehicleBackbone::instance().set_ptt_callback(on_usb_ptt_event);
    UsbVehicleBackbone::instance().set_telemetry_callback(on_usb_front_telemetry);
    UsbVehicleBackbone::instance().set_generic_packet_callback(on_usb_generic_packet);
    UsbVehicleBackbone::instance().set_pod_bonding_key_callback([](const UsbPodBondingKeyPkt &key_pkt, UsbNodeType source) {
        ESP_LOGI(TAG, "🔑 Direct Callback: UsbPodBondingKeyPkt from Node 0x%02X for Pod %d", (uint8_t)source, key_pkt.pod_id);
        bt_audio_set_pod_link_key(key_pkt.pod_id, key_pkt.mac, key_pkt.link_key);
    });
    UsbVehicleBackbone::instance().set_sd_block_req_callback([](const UsbSdBlockReqPkt &req, UsbNodeType source) {
        sdio_serve_sector_request(&req, (uint8_t)source);
    });
    UsbVehicleBackbone::instance().set_cam_trigger_callback([](const UsbCamTriggerPkt &trig, UsbNodeType source) {
        if (trig.trigger_type == CAM_TRIGGER_HILIGHT_TAG) {
            action_cam_trigger_hilight_tag("MANUAL_PTT");
        } else if (trig.trigger_type == CAM_TRIGGER_REC_TOGGLE) {
            action_cam_toggle_rec();
        }
    });
    UsbVehicleBackbone::instance().start_task(22, 0);

    uwb_cartridge_dispatcher_init();
    uwb_radar_parser_init();

    // 5. Boot-Time Hardware Inventory Scan & POST Matrix Dispatch to PCBA 08
    hw_inventory_scan_and_evaluate();
    HardwareInventoryState_t init_hw = hw_inventory_get_state();
    if (init_hw.has_critical_loss) {
        set_system_led_state(LED_WARNING_ERROR_RED);
        ESP_LOGW(TAG, "⚠️ System starts with HARDWARE LOSS: Check missing USB/BLE modules!");
    } else {
        set_system_led_state(LED_NORMAL_PULSE_GREEN);
    }

    // 6. Launch FreeRTOS Tasks with strict Dual-Core Isolation
    // CORE 1: Deterministic Real-Time Audio DSP Pipeline (48 kHz / 24-Bit)
    xTaskCreatePinnedToCore(task_audio_dsp, "AudioDSP", 8192, NULL, configMAX_PRIORITIES - 1, NULL, 1);

    // CORE 0: USB 2.0 Backbone, Sensor-Fusion, CAN-FD, LoRa, BLE & Power Supervisor
    xTaskCreatePinnedToCore(task_adr_ekf_fusion, "ADR_EKF", 4096, NULL, 15, NULL, 0);
    xTaskCreatePinnedToCore(task_can_bus_manager, "CAN_Bus", 4096, NULL, 16, NULL, 0);
    xTaskCreatePinnedToCore(task_radar_processor, "RadarProc", 4096, NULL, 16, NULL, 0);
    xTaskCreatePinnedToCore(task_ble_services, "BLE_Server", 6144, NULL, 10, NULL, 0);
    xTaskCreatePinnedToCore(task_power_supervisor, "PowerSup", 4096, NULL, 14, NULL, 0);

    ESP_LOGI(TAG, "✓ OpenMotorBridge v10.0 Central Box (PCBA 01) is fully OPERATIONAL.");
}
