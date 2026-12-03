#include "webdav_cloud_uploader.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "esp_log.h"
#include "esp_http_client.h"
#include "esp_heap_caps.h"
#include "e22_wifi_uplink_manager.h"
#include "usb_vehicle_backbone.h"

static const char *TAG = "WEBDAV_CLOUD";

WebdavCloudUploader& WebdavCloudUploader::instance() {
    static WebdavCloudUploader inst;
    return inst;
}

WebdavCloudUploader::WebdavCloudUploader()
    : m_transfer_active(false)
    , m_current_file_id(0)
    , m_expected_size(0)
    , m_received_bytes(0)
    , m_expected_seq(0)
    , m_rx_buffer(nullptr)
    , m_rx_buffer_capacity(0) {
    memset(&m_config, 0, sizeof(m_config));
    strncpy(m_config.server_url, "https://cloud.local/remote.php/dav/files/user/omb_tracks/", sizeof(m_config.server_url) - 1);
    strncpy(m_config.username, "omb_rider", sizeof(m_config.username) - 1);
    strncpy(m_config.password, "secure_token", sizeof(m_config.password) - 1);
    strncpy(m_config.target_dir, "/omb_tracks", sizeof(m_config.target_dir) - 1);
    memset(m_current_filename, 0, sizeof(m_current_filename));
}

esp_err_t WebdavCloudUploader::init() {
    ESP_LOGI(TAG, "Initializing Front Node WebDAV Cloud Uploader (TCU Endpoint)...");

    // Register backbone callbacks for GPX transfer protocol
    UsbVehicleBackbone::instance().set_gpx_transfer_start_callback(
        [this](const UsbGpxTransferStartPkt &start_pkt, UsbNodeType source) {
            this->on_gpx_transfer_start(start_pkt, source);
        }
    );

    UsbVehicleBackbone::instance().set_gpx_data_chunk_callback(
        [this](const UsbGpxDataChunkPkt &chunk_pkt, UsbNodeType source) {
            this->on_gpx_data_chunk(chunk_pkt, source);
        }
    );

    UsbVehicleBackbone::instance().set_gpx_transfer_end_callback(
        [this](const UsbGpxTransferEndPkt &end_pkt, UsbNodeType source) {
            this->on_gpx_transfer_end(end_pkt, source);
        }
    );

    return ESP_OK;
}

void WebdavCloudUploader::set_config(const WebdavCloudConfig_t *cfg) {
    if (cfg) {
        m_config = *cfg;
        ESP_LOGI(TAG, "WebDAV Cloud Config updated: URL=%s", m_config.server_url);
    }
}

void WebdavCloudUploader::handle_ignition_off_sync_trigger() {
    ESP_LOGI(TAG, "⚡ KL15 OFF: Initiating Internet Uplink Reachability Check (Phone Hotspot -> Home Wi-Fi)...");

    // Cascade check: 1. Phone Hotspot (5 GHz Wi-Fi 6 via ESP32-C5) -> 2. Home/Garage Wi-Fi -> 3. Offline
    CloudUplinkState uplink_state = E22WifiUplinkManager::instance().check_and_connect_for_sync(4000);

    UsbCloudUplinkStatusPkt status_pkt = {};
    status_pkt.status = (uint8_t)uplink_state;
    status_pkt.rssi_dbm = E22WifiUplinkManager::instance().get_rssi();
    strncpy(status_pkt.active_ssid, E22WifiUplinkManager::instance().get_active_ssid(), sizeof(status_pkt.active_ssid) - 1);

    ESP_LOGI(TAG, "Reporting Cloud Uplink Status to Central Box: state=%d (%s), RSSI=%d dBm, SSID='%s'",
             (int)status_pkt.status,
             (uplink_state == CLOUD_UPLINK_OFFLINE) ? "OFFLINE" :
             (uplink_state == CLOUD_UPLINK_READY_PHONE) ? "READY_PHONE" : "READY_GARAGE",
             status_pkt.rssi_dbm, status_pkt.active_ssid);

    // Send status to Central Box (PCBA 01)
    UsbVehicleBackbone::instance().send_cloud_uplink_status(USB_NODE_CENTRAL_BOX, status_pkt);
}

void WebdavCloudUploader::on_gpx_transfer_start(const UsbGpxTransferStartPkt &start_pkt, UsbNodeType source) {
    ESP_LOGI(TAG, "Incoming GPX Track Transfer: ID=0x%08lX, Name='%s', Size=%lu bytes from Node 0x%02X",
             (unsigned long)start_pkt.file_id, start_pkt.filename, (unsigned long)start_pkt.file_size, (unsigned int)source);

    m_current_file_id = start_pkt.file_id;
    m_expected_size = start_pkt.file_size;
    m_received_bytes = 0;
    m_expected_seq = 0;
    strncpy(m_current_filename, start_pkt.filename, sizeof(m_current_filename) - 1);

    // Allocate / reallocate staging buffer in SPIRAM or internal RAM
    if (m_rx_buffer_capacity < m_expected_size) {
        if (m_rx_buffer) {
            free(m_rx_buffer);
            m_rx_buffer = nullptr;
        }
        // Try allocating in PSRAM first, fallback to internal RAM
        m_rx_buffer = (uint8_t*)heap_caps_malloc(m_expected_size + 64, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        if (!m_rx_buffer) {
            m_rx_buffer = (uint8_t*)malloc(m_expected_size + 64);
        }
        if (m_rx_buffer) {
            m_rx_buffer_capacity = m_expected_size + 64;
        } else {
            m_rx_buffer_capacity = 0;
            ESP_LOGE(TAG, "Failed to allocate %lu bytes for GPX transfer staging buffer!", (unsigned long)m_expected_size);
            UsbGpxTrackResultPkt res = {
                .file_id = m_current_file_id,
                .result = GPX_RESULT_ERR_SERVER,
                .http_status = 500
            };
            UsbVehicleBackbone::instance().send_gpx_track_result(USB_NODE_CENTRAL_BOX, res);
            m_transfer_active = false;
            return;
        }
    }

    m_transfer_active = true;
}

void WebdavCloudUploader::on_gpx_data_chunk(const UsbGpxDataChunkPkt &chunk_pkt, UsbNodeType source) {
    if (!m_transfer_active || chunk_pkt.file_id != m_current_file_id) {
        ESP_LOGW(TAG, "Ignoring unexpected GPX chunk for file_id=0x%08lX (current=0x%08lX)",
                 (unsigned long)chunk_pkt.file_id, (unsigned long)m_current_file_id);
        return;
    }

    if (chunk_pkt.chunk_seq != m_expected_seq) {
        ESP_LOGW(TAG, "GPX chunk sequence mismatch: expected %u, got %u", m_expected_seq, chunk_pkt.chunk_seq);
    }
    m_expected_seq = chunk_pkt.chunk_seq + 1;

    if (m_rx_buffer && (m_received_bytes + chunk_pkt.chunk_len <= m_rx_buffer_capacity)) {
        memcpy(m_rx_buffer + m_received_bytes, chunk_pkt.data, chunk_pkt.chunk_len);
        m_received_bytes += chunk_pkt.chunk_len;
    } else {
        ESP_LOGE(TAG, "GPX buffer overflow! (%lu + %u > %u)",
                 (unsigned long)m_received_bytes, chunk_pkt.chunk_len, (unsigned int)m_rx_buffer_capacity);
    }
}

void WebdavCloudUploader::on_gpx_transfer_end(const UsbGpxTransferEndPkt &end_pkt, UsbNodeType source) {
    if (!m_transfer_active || end_pkt.file_id != m_current_file_id) {
        return;
    }

    ESP_LOGI(TAG, "GPX Transfer End received: %lu bytes total (expected %lu). Pushing to WebDAV...",
             (unsigned long)m_received_bytes, (unsigned long)m_expected_size);

    uint16_t http_status = 0;
    esp_err_t err = execute_webdav_put(m_current_filename, m_rx_buffer, m_received_bytes, &http_status);

    // If PUT failed due to connection loss (e.g. rider walked away with phone):
    if (err != ESP_OK || (http_status != 200 && http_status != 201 && http_status != 204)) {
        ESP_LOGW(TAG, "PUT '%s' failed (err=%s, status=%u). Checking if rider walked away with phone AP...",
                 m_current_filename, esp_err_to_name(err), http_status);

        // Check if a known Home / Garage Wi-Fi is available
        CloudUplinkState fallback_st = E22WifiUplinkManager::instance().try_fallback_to_home_wifi();
        if (fallback_st == CLOUD_UPLINK_READY_GARAGE) {
            ESP_LOGI(TAG, "✓ Switched to Garage Wi-Fi '%s'! Notifying Central Box and retrying upload...",
                     E22WifiUplinkManager::instance().get_active_ssid());

            // Notify Central Box about the new active uplink
            UsbCloudUplinkStatusPkt st_pkt = {};
            st_pkt.status = (uint8_t)CLOUD_UPLINK_READY_GARAGE;
            st_pkt.rssi_dbm = E22WifiUplinkManager::instance().get_rssi();
            strncpy(st_pkt.active_ssid, E22WifiUplinkManager::instance().get_active_ssid(), sizeof(st_pkt.active_ssid) - 1);
            UsbVehicleBackbone::instance().send_cloud_uplink_status(USB_NODE_CENTRAL_BOX, st_pkt);

            // Retry WebDAV PUT over the new Garage Wi-Fi
            http_status = 0;
            err = execute_webdav_put(m_current_filename, m_rx_buffer, m_received_bytes, &http_status);
        } else {
            // Rider walked away and NO alternative Wi-Fi is reachable -> send STOP SYNC (OFFLINE) to Central Box!
            ESP_LOGW(TAG, "⚡ Rider walked away and no alternative Wi-Fi available. Sending STOP SYNC (OFFLINE) to Central Box.");
            UsbCloudUplinkStatusPkt offline_pkt = {};
            offline_pkt.status = (uint8_t)CLOUD_UPLINK_OFFLINE;
            offline_pkt.rssi_dbm = 0;
            offline_pkt.active_ssid[0] = '\0';
            UsbVehicleBackbone::instance().send_cloud_uplink_status(USB_NODE_CENTRAL_BOX, offline_pkt);
        }
    }

    UsbGpxTrackResultPkt res = {};
    res.file_id = m_current_file_id;
    res.http_status = http_status;

    if (err == ESP_OK && (http_status == 200 || http_status == 201 || http_status == 204)) {
        res.result = GPX_RESULT_OK;
        ESP_LOGI(TAG, "✓ WebDAV PUT '%s' successful! (HTTP %u). Reporting OK to Central Box.",
                 m_current_filename, http_status);
    } else {
        res.result = (http_status == 0) ? GPX_RESULT_ERR_OFFLINE : GPX_RESULT_ERR_SERVER;
        ESP_LOGE(TAG, "✗ WebDAV PUT '%s' failed! (err=%s, HTTP %u). Reporting ERROR to Central Box.",
                 m_current_filename, esp_err_to_name(err), http_status);
    }

    // Handshake back to Central Box: Central Box marks .uploaded ONLY on GPX_RESULT_OK
    UsbVehicleBackbone::instance().send_gpx_track_result(USB_NODE_CENTRAL_BOX, res);

    m_transfer_active = false;
}

esp_err_t WebdavCloudUploader::execute_webdav_put(const char *filename, const uint8_t *data, size_t len, uint16_t *out_http_status) {
    if (!data || len == 0 || !filename) {
        if (out_http_status) *out_http_status = 400;
        return ESP_ERR_INVALID_ARG;
    }

    char remote_url[256];
    size_t base_len = strlen(m_config.server_url);
    bool has_slash = (base_len > 0 && m_config.server_url[base_len - 1] == '/');
    snprintf(remote_url, sizeof(remote_url), "%s%s%s",
             m_config.server_url, has_slash ? "" : "/", filename);

    esp_http_client_config_t cfg = {};
    cfg.url = remote_url;
    cfg.username = m_config.username;
    cfg.password = m_config.password;
    cfg.auth_type = HTTP_AUTH_TYPE_BASIC;
    cfg.method = HTTP_METHOD_PUT;
    cfg.timeout_ms = 15000;

    esp_http_client_handle_t client = esp_http_client_init(&cfg);
    if (!client) {
        if (out_http_status) *out_http_status = 500;
        return ESP_FAIL;
    }

    esp_http_client_set_header(client, "Content-Type", "application/gpx+xml");

    esp_err_t err = esp_http_client_open(client, (int)len);
    if (err != ESP_OK) {
        esp_http_client_cleanup(client);
        if (out_http_status) *out_http_status = 0;
        return err;
    }

    int written = esp_http_client_write(client, (const char *)data, (int)len);
    if (written < 0) {
        esp_http_client_close(client);
        esp_http_client_cleanup(client);
        if (out_http_status) *out_http_status = 0;
        return ESP_FAIL;
    }

    esp_http_client_fetch_headers(client);
    int status = esp_http_client_get_status_code(client);
    if (out_http_status) {
        *out_http_status = (uint16_t)status;
    }

    esp_http_client_close(client);
    esp_http_client_cleanup(client);

    return (status == 200 || status == 201 || status == 204) ? ESP_OK : ESP_FAIL;
}

