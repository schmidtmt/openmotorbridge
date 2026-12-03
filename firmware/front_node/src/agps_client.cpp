#include "agps_client.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_http_client.h"
#include "esp_timer.h"
#include "e22_wifi_uplink_manager.h"
#include "front_sensor_hub.h"

static const char *TAG = "AGPS_CLIENT";

#define AGPS_CHUNK_SIZE 1024
#define AGPS_FRESH_PERIOD_SEC (4 * 3600) // Fresh for 4 hours

static AgpsClientConfig_t s_config = {
    .service_url = "http://online-live1.services.u-blox.com/GetOnlineData.ashx?token=omb_assistnow_token;gnss=gps,glo,gal,bds;datatype=eph,alm,aux,pos",
    .token = "omb_assistnow_token",
    .last_fetch_timestamp = 0,
    .fetch_in_progress = false
};

static void agps_fetch_task(void *pvParameters) {
    ESP_LOGI(TAG, "Starting AssistNow Online ephemeris download via ESP32-C5 5 GHz Wi-Fi 6 uplink...");

    char dynamic_url[256];
    double lat = 0.0;
    double lon = 0.0;
    bool has_pos = FrontSensorHub::instance().get_last_known_position(&lat, &lon);

    esp_http_client_config_t http_cfg = {};
    if (has_pos && lat >= -90.0 && lat <= 90.0 && lon >= -180.0 && lon <= 180.0) {
        // Regional NVS Filter: Filter ephemeris to satellites visible at last known coordinates (50 km radius)
        // Reduces download payload from ~50 kB down to < 8 kB for rapid download even over marginal Wi-Fi
        snprintf(dynamic_url, sizeof(dynamic_url),
                 "http://online-live1.services.u-blox.com/GetOnlineData.ashx?token=%s;gnss=gps,glo,gal,bds;datatype=eph,alm,aux,pos;lat=%.4f;lon=%.4f;pacc=50000",
                 s_config.token, lat, lon);
        http_cfg.url = dynamic_url;
        ESP_LOGI(TAG, "Regional AssistNow filter active (Lat=%.4f, Lon=%.4f, Radius=50km) -> Payload optimized (<8 kB)", lat, lon);
    } else {
        http_cfg.url = s_config.service_url;
        ESP_LOGI(TAG, "No prior fix known: requesting global ephemeris data (~50 kB)...");
    }

    http_cfg.method = HTTP_METHOD_GET;
    http_cfg.timeout_ms = 8000;

    esp_http_client_handle_t client = esp_http_client_init(&http_cfg);
    if (!client) {
        ESP_LOGE(TAG, "Failed to initialize HTTP client for AssistNow");
        s_config.fetch_in_progress = false;
        vTaskDelete(NULL);
        return;
    }

    esp_err_t err = esp_http_client_open(client, 0);
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "Failed to connect to AssistNow service: %s", esp_err_to_name(err));
        esp_http_client_cleanup(client);
        s_config.fetch_in_progress = false;
        vTaskDelete(NULL);
        return;
    }

    int content_len = esp_http_client_fetch_headers(client);
    int status = esp_http_client_get_status_code(client);
    ESP_LOGI(TAG, "AssistNow HTTP response: %d (Content-Length: %d)", status, content_len);

    if (status == 200) {
        uint8_t buffer[512];
        int read_bytes = 0;
        size_t total_injected = 0;

        // Paced I2C injection: 128-byte slices with 8 ms delay to prevent SAM-M10Q I2C input buffer overflow
        const size_t i2c_slice_size = 128;

        while ((read_bytes = esp_http_client_read(client, (char *)buffer, sizeof(buffer))) > 0) {
            size_t offset = 0;
            while (offset < (size_t)read_bytes) {
                size_t slice = (read_bytes - offset > i2c_slice_size) ? i2c_slice_size : (read_bytes - offset);
                esp_err_t inj_err = FrontSensorHub::instance().inject_assistnow_mga(&buffer[offset], slice);
                if (inj_err == ESP_OK) {
                    total_injected += slice;
                } else {
                    ESP_LOGW(TAG, "I2C injection failed at offset %zu (%s)", total_injected, esp_err_to_name(inj_err));
                }
                offset += slice;
                vTaskDelay(pdMS_TO_TICKS(8)); // 8 ms pacing delay between 128B slices
            }
        }

        s_config.last_fetch_timestamp = (uint32_t)(esp_timer_get_time() / 1000000);
        ESP_LOGI(TAG, "✓ AssistNow Online MGA injection complete! (%zu bytes injected into SAM-M10Q with 8ms pacing)", total_injected);
    } else {
        ESP_LOGW(TAG, "AssistNow service returned HTTP %d", status);
    }

    esp_http_client_close(client);
    esp_http_client_cleanup(client);

    s_config.fetch_in_progress = false;
    vTaskDelete(NULL);
}

esp_err_t agps_client_init(void) {
    ESP_LOGI(TAG, "Initializing u-blox AssistNow A-GPS Client (COMM_67)...");
    return ESP_OK;
}

esp_err_t agps_client_trigger_fetch(void) {
    if (s_config.fetch_in_progress) {
        ESP_LOGW(TAG, "AssistNow fetch already in progress, skipping.");
        return ESP_ERR_INVALID_STATE;
    }

    if (agps_client_is_data_fresh()) {
        ESP_LOGI(TAG, "AssistNow ephemeris is fresh (< 4h old). Skipping redundant download.");
        return ESP_OK;
    }

    if (!E22WifiUplinkManager::instance().is_connected()) {
        ESP_LOGI(TAG, "No Wi-Fi uplink active on E22. Deferring A-GPS fetch.");
        return ESP_ERR_NOT_FOUND;
    }

    s_config.fetch_in_progress = true;
    BaseType_t ret = xTaskCreate(agps_fetch_task, "agps_task", 4096, NULL, 5, NULL);
    return (ret == pdPASS) ? ESP_OK : ESP_FAIL;
}

bool agps_client_is_data_fresh(void) {
    if (s_config.last_fetch_timestamp == 0) return false;
    uint32_t now = (uint32_t)(esp_timer_get_time() / 1000000);
    return (now - s_config.last_fetch_timestamp) < AGPS_FRESH_PERIOD_SEC;
}

