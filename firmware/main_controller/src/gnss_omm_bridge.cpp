#include "gnss_omm_bridge.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_mac.h"
#include "esp_timer.h"
#include "sdio_ring_buffer.h"
#include "sx1262_lora_engine.h"
#include "can_bus_manager.h"
#include "radar_processor.h"
#include "baro_weather_trend.h"
#include "usb_vehicle_backbone.h"

static const char *TAG = "GNSS_BRIDGE";

static bool s_pod3_connected = false;
static uint32_t s_last_pod3_rx_ms = 0;

static GnssData_t s_latest_gnss = {
    .latitude = 0.0,
    .longitude = 0.0,
    .altitude = 0.0f,
    .speed_kmh = 0.0f,
    .heading_deg = 0.0f,
    .pdop = 99.9f,
    .satellites_visible = 0,
    .has_3d_fix = false,
    .utc_time = ""
};

esp_err_t gnss_omm_bridge_init(void) {
    ESP_LOGI(TAG, "Initializing GNSS & OMM Bridge Engine (v9.6 Clean UWB Telemetry Architecture)...");
    s_latest_gnss.has_3d_fix = false;
    s_pod3_connected = false;
    return ESP_OK;
}

void gnss_bridge_update_from_telemetry(double lat, double lon, float alt, float speed, float heading, uint8_t sats, bool fix, uint32_t utc_epoch, uint16_t utc_ms, float pressure_hpa, float temp_c) {
    uint32_t now_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);
    s_last_pod3_rx_ms = now_ms;
    s_pod3_connected = fix;

    s_latest_gnss.latitude = lat;
    s_latest_gnss.longitude = lon;
    s_latest_gnss.altitude = alt;
    s_latest_gnss.speed_kmh = speed;
    s_latest_gnss.heading_deg = heading;
    s_latest_gnss.satellites_visible = sats;
    s_latest_gnss.has_3d_fix = fix;

    time_t now_sec = (utc_epoch > 1700000000) ? (time_t)utc_epoch : time(NULL);
    struct tm timeinfo;
    gmtime_r(&now_sec, &timeinfo);
    strftime(s_latest_gnss.utc_time, sizeof(s_latest_gnss.utc_time), "%Y-%m-%dT%H:%M:%S", &timeinfo);
    size_t time_len = strlen(s_latest_gnss.utc_time);
    if (time_len < sizeof(s_latest_gnss.utc_time) - 6) {
        snprintf(s_latest_gnss.utc_time + time_len, sizeof(s_latest_gnss.utc_time) - time_len, ".%03uZ", utc_ms % 1000);
    }

    if (fix) {
        // SDIO Blackbox GPX Track Logging
        sdio_track_append_point(lat, lon, alt, speed, 0.0f, s_latest_gnss.utc_time);

        // Feed GNSS context to Astronomical Solar/Tunnel Dimmer
        radar_update_gnss_context((float)lat, (float)lon, (uint32_t)now_sec, true);

        // Feed GNSS altitude, speed, real barometric pressure and ambient temp to Autarkic Barometric Weather Trend
        baro_weather_update(pressure_hpa, alt, temp_c, speed);
    }
}

GnssData_t gnss_bridge_get_latest_data(void) {
    return s_latest_gnss;
}

bool gnss_bridge_is_pod3_connected(void) {
    uint32_t now_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);
    return (s_pod3_connected && (now_ms - s_last_pod3_rx_ms < 3000));
}

esp_err_t gnss_bridge_send_omm_packet(const uint8_t *payload, size_t length) {
    // Sendet OMM-Frame über den All-UWB Backbone
    return UwbVehicleBackbone::instance().send_packet(UWB_NODE_BROADCAST, UWB_PKT_NODE_ANNOUNCE, payload, length);
}

uint8_t omm_get_capabilities_vector(void) {
    uint8_t caps = FEAT_USV_BAT_BUFFER;
    caps |= FEAT_DUAL_MESH_BRIDGE; // Sena + Cardo (Hauptplatine Zentralbox)
    caps |= FEAT_LORA_HIGH_POWER;  // SX1262 LoRa direkt auf PCBA 01

    if (s_latest_gnss.has_3d_fix) {
        caps |= FEAT_GNSS_1PPS_LOCK;
    }

    // Front Node Hardware (Knowles SPH0645LM4H MEMS Fahrtwind-Mikrofon via 4-Wire USB 2.0)
    if (UsbVehicleBackbone::instance().is_peer_online(USB_NODE_FRONT_NODE)) {
        caps |= FEAT_ENV_MIC_ACTIVE;
    }

    // CAN-Bus Telemetrie (Lokal oder Remote via Front Node)
    if (can_bus_is_connected()) {
        caps |= FEAT_CAN_TELEMETRY;
    }

    return caps;
}

esp_err_t omm_broadcast_siren_alert(void) {
    ESP_LOGW(TAG, "🚨 SIREN DETECTED! Broadcasting ALERT_SIREN_APPROACHING to OMM group...");
    uint8_t siren_pkt[8] = { 0xFF, 0x53, 0x49, 0x52, 0x45, 0x4E, 0x01, 0xAA }; // [ALERT, S, I, R, E, N, ID, CHK]
    return gnss_bridge_send_omm_packet(siren_pkt, sizeof(siren_pkt));
}

static smart_keyfob_state_t s_keyfob_state = {
    .paired = false,
    .pager_mac = { 0 },
    .aes_key = { 0 },
    .tx_seq = 0,
    .buddy_mesh_relay = false,
    .keyfob_present = false,
    .battery_pct = 0,
    .rssi_dbm = -127
};

esp_err_t smart_keyfob_pair(const uint8_t *mac, const uint8_t *aes_key) {
    if (!mac) return ESP_ERR_INVALID_ARG;
    memcpy(s_keyfob_state.pager_mac, mac, 6);
    if (aes_key) {
        memcpy(s_keyfob_state.aes_key, aes_key, 16);
        uint16_t kid = (uint16_t)((mac[4] << 8) | mac[5]);
        if (kid == 0) kid = 0xF0B1u;
        sx1262_lora_add_paired_fob(kid, aes_key);
    }
    s_keyfob_state.paired = true;
    s_keyfob_state.tx_seq = 1;
    s_keyfob_state.keyfob_present = true;
    ESP_LOGI(TAG, "Smart-Keyfob paired (MAC: %02X:%02X:%02X:%02X:%02X:%02X)",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    return ESP_OK;
}

esp_err_t smart_keyfob_send_test_alert(void) {
    ESP_LOGI(TAG, "Sending Test Alert to Smart-Keyfob via CH3 AES-128-GCM...");
    return omm_broadcast_bike_alarm(0x04, 0.0f, 0.0f);
}

void smart_keyfob_set_buddy_relay(bool enable) {
    s_keyfob_state.buddy_mesh_relay = enable;
    ESP_LOGI(TAG, "Smart-Keyfob Buddy-Mesh-Relay set to: %s", enable ? "ENABLED" : "DISABLED");
}

void smart_keyfob_update_presence(bool present, int8_t rssi, uint8_t battery) {
    s_keyfob_state.keyfob_present = present;
    s_keyfob_state.rssi_dbm = rssi;
    s_keyfob_state.battery_pct = battery;
}

smart_keyfob_state_t* smart_keyfob_get_state(void) {
    return &s_keyfob_state;
}

esp_err_t omm_broadcast_bike_alarm(uint8_t alarm_source, float lat, float lon) {
    // Zero-False-Alarm: Suppress cassette ejection alarm ONLY when a paired keyfob is actually present
    if (alarm_source == 0x03 && s_keyfob_state.paired && s_keyfob_state.keyfob_present) {
        ESP_LOGI(TAG, "Legitimate Cassette Ejection (paired Smart-Keyfob present). Suppressing theft alarm.");
        return ESP_OK;
    }

    if (lat == 0.0f && lon == 0.0f) {
        lat = (float)s_latest_gnss.latitude;
        lon = (float)s_latest_gnss.longitude;
    }

    s_keyfob_state.tx_seq++;
    ESP_LOGW(TAG, "BIKE ALARM (source=0x%02X, seq=%lu) -> LoRa CH3 AES-128-GCM (Fob dir=1 + Home dir=0)",
             alarm_source, (unsigned long)s_keyfob_state.tx_seq);

    return sx1262_lora_send_bike_alarm(alarm_source, 2, lat, lon, 12600, 95);
}
