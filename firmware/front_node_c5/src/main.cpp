#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_log.h"
#include "esp_event.h"
#include "esp_wifi.h"
#include "esp_private/wifi.h"
#include "esp_mac.h"
#include "esp_heap_caps.h"
#include "nvs_flash.h"
#include "driver/gpio.h"
#include "driver/sdio_slave.h"
#include "c5_sdio_protocol.h"

static const char *TAG = "FRONT_C5_SLAVE";

// PCBA 05 KiCad U9 ESP32-C5-WROOM-1U Host Interrupt Pin
#define C5_PIN_HOST_IRQ         GPIO_NUM_23  // U9 Pin 21 (IO23) -> U1 Pad 37 (GPIO58 / C5_IRQ)
#define C5_SDIO_RX_BUF_COUNT    6
#define C5_SDIO_RX_BUF_SIZE     1664
#define C5_SDIO_TX_QUEUE_DEPTH  8

static SemaphoreHandle_t s_sdio_tx_mutex = NULL;
static uint16_t s_tx_seq = 0;
static uint8_t s_sta_mac[6] = {};
static bool s_sta_associated = false;
static char s_connected_ssid[33] = {};
static uint8_t s_connected_bssid[6] = {};
static uint8_t s_connected_channel = 0;

static sdio_slave_buf_handle_t s_rx_handles[C5_SDIO_RX_BUF_COUNT] = {};
static uint8_t *s_rx_buffers[C5_SDIO_RX_BUF_COUNT] = {};

static void c5_pulse_host_irq(void) {
    gpio_set_level(C5_PIN_HOST_IRQ, 1);
    esp_rom_delay_us(15);
    gpio_set_level(C5_PIN_HOST_IRQ, 0);
}

static esp_err_t c5_sdio_send_packet(C5SdioPktType_t pkt_type, const void *payload, uint16_t payload_len) {
    if (payload_len > C5_SDIO_MAX_FRAME_LEN) return ESP_ERR_INVALID_SIZE;

    size_t total_len = sizeof(C5SdioFrameHdr_t) + payload_len;
    size_t dma_len = (total_len + 3u) & ~3u;
    uint8_t *dma_buf = static_cast<uint8_t *>(heap_caps_malloc(dma_len, MALLOC_CAP_DMA));
    if (!dma_buf) return ESP_ERR_NO_MEM;

    C5SdioFrameHdr_t *hdr = reinterpret_cast<C5SdioFrameHdr_t *>(dma_buf);
    hdr->magic = C5_SDIO_MAGIC;
    hdr->pkt_type = static_cast<uint8_t>(pkt_type);
    hdr->flags = 0;
    hdr->payload_len = payload_len;
    hdr->seq = ++s_tx_seq;
    if (payload_len > 0 && payload != NULL) {
        memcpy(dma_buf + sizeof(C5SdioFrameHdr_t), payload, payload_len);
    }

    esp_err_t ret = ESP_FAIL;
    if (s_sdio_tx_mutex && xSemaphoreTake(s_sdio_tx_mutex, pdMS_TO_TICKS(50)) == pdTRUE) {
        // Reclaim completed DMA TX buffers before queuing a new one
        void *done_buf = NULL;
        while (sdio_slave_send_get_finished(&done_buf, 0) == ESP_OK) {
            if (done_buf) heap_caps_free(done_buf);
        }

        ret = sdio_slave_send_queue(dma_buf, total_len, dma_buf, pdMS_TO_TICKS(20));
        if (ret == ESP_OK) {
            c5_pulse_host_irq();
        } else {
            heap_caps_free(dma_buf);
        }
        xSemaphoreGive(s_sdio_tx_mutex);
    } else {
        heap_caps_free(dma_buf);
    }
    return ret;
}

static void c5_send_sta_status_evt(void) {
    C5SdioStaStatusEvt_t evt = {};
    evt.associated = s_sta_associated ? 1 : 0;
    memcpy(evt.sta_mac, s_sta_mac, sizeof(evt.sta_mac));
    memcpy(evt.bssid, s_connected_bssid, sizeof(evt.bssid));
    strncpy(evt.ssid, s_connected_ssid, sizeof(evt.ssid) - 1);
    evt.channel = s_connected_channel;
    evt.band_5ghz = (s_connected_channel >= 36) ? 1 : 0;
    evt.rssi_dbm = -127;

    if (s_sta_associated) {
        wifi_ap_record_t ap_info = {};
        if (esp_wifi_sta_get_ap_info(&ap_info) == ESP_OK) {
            evt.rssi_dbm = ap_info.rssi;
            evt.channel = ap_info.primary;
            evt.band_5ghz = (ap_info.primary >= 36) ? 1 : 0;
            memcpy(evt.bssid, ap_info.bssid, 6);
        }
    }
    c5_sdio_send_packet(C5_SDIO_PKT_EVT_STA_STATUS, &evt, sizeof(evt));
}

// Wi-Fi L2 RX Callback: forwards every 802.3 Ethernet frame received on 5 GHz Wi-Fi STA over SDIO to U1 S31
static esp_err_t c5_wifi_l2_rx_cb(void *buffer, uint16_t len, void *eb) {
    if (buffer != NULL && len > 0 && len <= C5_SDIO_MAX_FRAME_LEN) {
        c5_sdio_send_packet(C5_SDIO_PKT_ETH_DATA, buffer, len);
    }
    if (eb != NULL) {
        esp_wifi_internal_free_rx_buffer(eb);
    }
    return ESP_OK;
}

static void c5_wifi_event_handler(void *arg, esp_event_base_t event_base,
                                  int32_t event_id, void *event_data) {
    (void)arg;
    if (event_base != WIFI_EVENT) return;

    if (event_id == WIFI_EVENT_STA_CONNECTED) {
        const wifi_event_sta_connected_t *ev = static_cast<const wifi_event_sta_connected_t *>(event_data);
        s_sta_associated = true;
        s_connected_channel = ev->channel;
        memcpy(s_connected_bssid, ev->bssid, 6);
        size_t copy_len = (ev->ssid_len < sizeof(s_connected_ssid) - 1) ? ev->ssid_len : (sizeof(s_connected_ssid) - 1);
        memcpy(s_connected_ssid, ev->ssid, copy_len);
        s_connected_ssid[copy_len] = '\0';
        esp_wifi_internal_reg_rxcb(WIFI_IF_STA, c5_wifi_l2_rx_cb);
        ESP_LOGI(TAG, "STA associated to '%s' (Ch %u, %s)", s_connected_ssid,
                 (unsigned)s_connected_channel, (s_connected_channel >= 36) ? "5 GHz" : "2.4 GHz");
        c5_send_sta_status_evt();
    } else if (event_id == WIFI_EVENT_STA_DISCONNECTED) {
        s_sta_associated = false;
        s_connected_channel = 0;
        memset(s_connected_bssid, 0, sizeof(s_connected_bssid));
        s_connected_ssid[0] = '\0';
        esp_wifi_internal_reg_rxcb(WIFI_IF_STA, NULL);
        ESP_LOGW(TAG, "STA disconnected -> notifying U1 host");
        c5_send_sta_status_evt();
    }
}

static void c5_handle_scan_cmd(const C5SdioScanCmd_t *cmd) {
    C5SdioScanResultEvt_t res = {};
    res.phone_rssi = -127;
    res.home_rssi = -127;

    wifi_scan_config_t sc = {};
    sc.scan_type = WIFI_SCAN_TYPE_ACTIVE;
    sc.show_hidden = false;
    if (esp_wifi_scan_start(&sc, true) == ESP_OK) {
        uint16_t ap_num = 16;
        wifi_ap_record_t aps[16] = {};
        if (esp_wifi_scan_get_ap_records(&ap_num, aps) == ESP_OK) {
            for (uint16_t i = 0; i < ap_num; ++i) {
                const char *ap_ssid = reinterpret_cast<const char *>(aps[i].ssid);
                if (cmd->phone_ssid[0] != '\0' && strcmp(ap_ssid, cmd->phone_ssid) == 0) {
                    res.phone_found = 1;
                    res.phone_rssi = aps[i].rssi;
                    res.phone_channel = aps[i].primary;
                }
                if (cmd->home_ssid[0] != '\0' && strcmp(ap_ssid, cmd->home_ssid) == 0) {
                    res.home_found = 1;
                    res.home_rssi = aps[i].rssi;
                    res.home_channel = aps[i].primary;
                }
            }
        }
    }
    c5_sdio_send_packet(C5_SDIO_PKT_EVT_SCAN_RESULT, &res, sizeof(res));
}

static void c5_handle_host_frame(const uint8_t *buf, size_t len) {
    if (!buf || len < sizeof(C5SdioFrameHdr_t)) return;
    const C5SdioFrameHdr_t *hdr = reinterpret_cast<const C5SdioFrameHdr_t *>(buf);
    if (hdr->magic != C5_SDIO_MAGIC) return;
    if (sizeof(C5SdioFrameHdr_t) + hdr->payload_len > len) return;

    const uint8_t *payload = buf + sizeof(C5SdioFrameHdr_t);
    switch (static_cast<C5SdioPktType_t>(hdr->pkt_type)) {
        case C5_SDIO_PKT_ETH_DATA:
            if (s_sta_associated && hdr->payload_len > 0) {
                esp_wifi_internal_tx(WIFI_IF_STA, const_cast<uint8_t *>(payload), hdr->payload_len);
            }
            break;

        case C5_SDIO_PKT_CTRL_CONNECT:
            if (hdr->payload_len >= sizeof(C5SdioConnectCmd_t)) {
                const C5SdioConnectCmd_t *cmd = reinterpret_cast<const C5SdioConnectCmd_t *>(payload);
                wifi_config_t wcfg = {};
                strncpy(reinterpret_cast<char *>(wcfg.sta.ssid), cmd->ssid, sizeof(wcfg.sta.ssid) - 1);
                strncpy(reinterpret_cast<char *>(wcfg.sta.password), cmd->pass, sizeof(wcfg.sta.password) - 1);
                wcfg.sta.threshold.authmode = (cmd->pass[0] != '\0') ? WIFI_AUTH_WPA2_PSK : WIFI_AUTH_OPEN;
                wcfg.sta.threshold.rssi_5g_adjustment = cmd->prefer_5ghz ? 20 : 0;
#if CONFIG_SOC_WIFI_SUPPORT_5G
                esp_wifi_set_band_mode(cmd->prefer_5ghz ? WIFI_BAND_MODE_5G_ONLY : WIFI_BAND_MODE_AUTO);
#endif
                esp_wifi_disconnect();
                esp_wifi_set_config(WIFI_IF_STA, &wcfg);
                esp_wifi_connect();
                ESP_LOGI(TAG, "Host CTRL_CONNECT -> SSID '%s' (prefer_5ghz=%u)", cmd->ssid, (unsigned)cmd->prefer_5ghz);
            }
            break;

        case C5_SDIO_PKT_CTRL_DISCONNECT:
            esp_wifi_disconnect();
            break;

        case C5_SDIO_PKT_CTRL_SCAN:
            if (hdr->payload_len >= sizeof(C5SdioScanCmd_t)) {
                c5_handle_scan_cmd(reinterpret_cast<const C5SdioScanCmd_t *>(payload));
            }
            break;

        case C5_SDIO_PKT_CTRL_QUERY_STATUS:
            c5_send_sta_status_evt();
            break;

        default:
            break;
    }
}

static void task_sdio_slave_rx(void *param) {
    (void)param;
    ESP_LOGI(TAG, "4-Bit SDIO Slave RX Bridge Task running...");

    while (true) {
        sdio_slave_buf_handle_t rx_handle = NULL;
        uint8_t *rx_addr = NULL;
        size_t rx_len = 0;
        esp_err_t ret = sdio_slave_recv(&rx_handle, &rx_addr, &rx_len, pdMS_TO_TICKS(100));
        if (ret == ESP_OK && rx_handle != NULL) {
            c5_handle_host_frame(rx_addr, rx_len);
            sdio_slave_recv_load_buf(rx_handle);
        }

        // Reclaim finished TX buffers periodically even when RX is quiet
        if (s_sdio_tx_mutex && xSemaphoreTake(s_sdio_tx_mutex, pdMS_TO_TICKS(5)) == pdTRUE) {
            void *done_buf = NULL;
            while (sdio_slave_send_get_finished(&done_buf, 0) == ESP_OK) {
                if (done_buf) heap_caps_free(done_buf);
            }
            xSemaphoreGive(s_sdio_tx_mutex);
        }
    }
}

extern "C" void app_main(void) {
    ESP_LOGI(TAG, "============================================================");
    ESP_LOGI(TAG, "  OpenMotorBridge PCBA 05 - U9 ESP32-C5 5 GHz Wi-Fi 6 Slave ");
    ESP_LOGI(TAG, "  4-Bit SDIO L2 Bridge to U1 ESP32-S31 (ANT1 5 GHz U.FL)    ");
    ESP_LOGI(TAG, "============================================================");

    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    s_sdio_tx_mutex = xSemaphoreCreateMutex();

    gpio_config_t irq_cfg = {};
    irq_cfg.pin_bit_mask = (1ULL << C5_PIN_HOST_IRQ);
    irq_cfg.mode = GPIO_MODE_OUTPUT;
    gpio_config(&irq_cfg);
    gpio_set_level(C5_PIN_HOST_IRQ, 0);

    // 1. Initialize 5 GHz Wi-Fi 6 STA Radio
    wifi_init_config_t winit = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&winit));
    ESP_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID,
                                                        &c5_wifi_event_handler, NULL, NULL));
    ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_RAM));
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_start());
#if CONFIG_SOC_WIFI_SUPPORT_5G
    ESP_ERROR_CHECK(esp_wifi_set_band_mode(WIFI_BAND_MODE_AUTO));
#endif
    esp_wifi_get_mac(WIFI_IF_STA, s_sta_mac);

    // 2. Initialize 4-Bit SDIO Slave Hardware Peripheral
    sdio_slave_config_t sdio_cfg = {
        .timing = SDIO_SLAVE_TIMING_PSEND_PSAMPLE,
        .sending_mode = SDIO_SLAVE_SEND_PACKET,
        .send_queue_size = C5_SDIO_TX_QUEUE_DEPTH,
        .recv_buffer_size = C5_SDIO_RX_BUF_SIZE,
        .event_cb = NULL,
        .flags = SDIO_SLAVE_FLAG_DEFAULT_SPEED
    };
    ESP_ERROR_CHECK(sdio_slave_initialize(&sdio_cfg));

    for (int i = 0; i < C5_SDIO_RX_BUF_COUNT; ++i) {
        s_rx_buffers[i] = static_cast<uint8_t *>(heap_caps_malloc(C5_SDIO_RX_BUF_SIZE, MALLOC_CAP_DMA));
        if (s_rx_buffers[i]) {
            s_rx_handles[i] = sdio_slave_recv_register_buf(s_rx_buffers[i]);
            if (s_rx_handles[i]) {
                sdio_slave_recv_load_buf(s_rx_handles[i]);
            }
        }
    }
    ESP_ERROR_CHECK(sdio_slave_start());

    // Announce initial MAC & readiness to U1 ESP32-S31 host
    c5_send_sta_status_evt();

    xTaskCreate(task_sdio_slave_rx, "c5_sdio_rx", 4096, NULL, 12, NULL);
    ESP_LOGI(TAG, "U9 ESP32-C5 5 GHz Wi-Fi 6 SDIO Slave ready (STA MAC %02X:%02X:%02X:%02X:%02X:%02X)",
             s_sta_mac[0], s_sta_mac[1], s_sta_mac[2], s_sta_mac[3], s_sta_mac[4], s_sta_mac[5]);
}
