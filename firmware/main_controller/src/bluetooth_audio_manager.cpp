#include "bluetooth_audio_manager.h"
#include "main_box_config.h"
#include "group_split_rescue_engine.h"
#include "usb_vehicle_backbone.h"
#include <string.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "psa/crypto.h"
#if CONFIG_BT_NIMBLE_ENABLED
#include "host/ble_hs.h"
#include "host/ble_store.h"
#endif

static const char* TAG = "QCC3086_AUDIO";

#define NVS_NAMESPACE "bt_audio"
#define UART_BUF_SIZE 1024

// =============================================================================
// Qualcomm QCC3086 Triple-SoC Controller Definitions (PCBA 01)
// =============================================================================
enum {
    QCC_CHIP_PHONE = 0, // U9:  Smartphone Link (A2DP Sink, HFP 1.8 Gateway)
    QCC_CHIP_HELM1 = 1, // U13: Sozius Helm 1 (A2DP Source, aptX/LC3, Mic Return)
    QCC_CHIP_HELM2 = 2, // U14: Fahrer Helm 2 (A2DP Source, aptX HD/Adaptive, Mic Return)
    QCC_CHIP_COUNT = 3
};

typedef struct {
    uart_port_t   uart_port;
    gpio_num_t    pin_tx;
    gpio_num_t    pin_rx;
    gpio_num_t    pin_en;
    QueueHandle_t uart_queue;
    const char   *label;
} QccController_t;

static QccController_t s_qcc_chips[QCC_CHIP_COUNT] = {
    {
        .uart_port  = BT802_PHONE_UART_PORT,  // UART_NUM_1
        .pin_tx     = PIN_MAIN_BT_UART_TX,    // GPIO 7 (U2.11 -> U9.17)
        .pin_rx     = PIN_MAIN_BT_UART_RX,    // GPIO 6 (U2.10 -> U9.18)
        .pin_en     = PIN_MAIN_BT_EN,         // GPIO 1 (U2.9  -> U9.3)
        .uart_queue = NULL,
        .label      = "U9 (Phone Link)"
    },
    {
        .uart_port  = BT802_HELM1_UART_PORT,  // UART_NUM_2
        .pin_tx     = PIN_MAIN_HELM1_UART_TX, // GPIO 33 (U2.13 -> U13.17)
        .pin_rx     = PIN_MAIN_HELM1_UART_RX, // GPIO 34 (U2.14 -> U13.18)
        .pin_en     = PIN_MAIN_HELM1_EN,      // GPIO 0  (U2.8  -> U13.3)
        .uart_queue = NULL,
        .label      = "U13 (Helm 1 / Fahrer)"
    },
    {
        .uart_port  = BT802_HELM2_UART_PORT,  // UART_NUM_0
        .pin_tx     = PIN_MAIN_HELM2_UART_TX, // GPIO 56 (U2.38 -> U14.17)
        .pin_rx     = PIN_MAIN_HELM2_UART_RX, // GPIO 57 (U2.39 -> U14.18)
        .pin_en     = PIN_MAIN_HELM2_EN,      // GPIO 43 (U2.29 -> U14.3)
        .uart_queue = NULL,
        .label      = "U14 (Helm 2 / Sozius)"
    }
};

static QueueSetHandle_t s_qcc_queue_set = NULL;

static inline int role_to_chip(uint8_t role) {
    return (role == BT_ROLE_PAX) ? QCC_CHIP_HELM2 : QCC_CHIP_HELM1;
}

static inline uint8_t role_to_headset_idx(uint8_t role) {
    return (role == BT_ROLE_PAX) ? 1 : 0;
}

static BtHeadsetInfo_t s_headsets[2] = {
    {
        .role = BT_ROLE_RIDER,
        .state = BT_STATE_DISCONNECTED,
        .mac = {0x00, 0x1A, 0x7D, 0xDA, 0x71, 0x13},
        .name = "Rider Helmet (aptX HD)",
        .battery_pct = 90,
        .rssi_dbm = -52,
        .latency_ms = 18,
        .codec = BT_CODEC_APTX_ADAPTIVE,
        .volume_pct = 85,
        .is_mic_active = true
    },
    {
        .role = BT_ROLE_PAX,
        .state = BT_STATE_DISCONNECTED,
        .mac = {0x00, 0x1B, 0xDC, 0x44, 0x90, 0x2A},
        .name = "Passenger Helmet (A2DP / LC3)",
        .battery_pct = 95,
        .rssi_dbm = -56,
        .latency_ms = 19,
        .codec = BT_CODEC_LC3,
        .volume_pct = 80,
        .is_mic_active = true
    }
};

static HfpCallState_t s_hfp_state = HFP_STATE_IDLE;
static bool s_auracast_enabled = false;
static uint32_t s_scan_timer_ms[2] = {0, 0};

static void qcc_send_cmd_to_chip(int chip_idx, const char *cmd) {
    if (!cmd || chip_idx < 0 || chip_idx >= QCC_CHIP_COUNT) return;
    ESP_LOGD(TAG, "[%s] TX: %s", s_qcc_chips[chip_idx].label, cmd);
    uart_write_bytes(s_qcc_chips[chip_idx].uart_port, cmd, strlen(cmd));
    uart_write_bytes(s_qcc_chips[chip_idx].uart_port, "\r\n", 2);
}

static void qcc_send_cmd(const char *cmd) {
    // Standardbefehle an Phone Link (U9)
    qcc_send_cmd_to_chip(QCC_CHIP_PHONE, cmd);
}

static void parse_qcc_response(int chip_idx, const char *line) {
    ESP_LOGD(TAG, "[%s] RX: %s", s_qcc_chips[chip_idx].label, line);

    if (chip_idx == QCC_CHIP_PHONE) {
        // U9: Smartphone HFP / Call States & A2DP Sink Status
        if (strncmp(line, "+HFP_STATUS:", 12) == 0) {
            int state = 0;
            if (sscanf(line + 12, "%d", &state) == 1) {
                s_hfp_state = (HfpCallState_t)state;
                group_split_set_hfp_call_state(s_hfp_state != HFP_STATE_IDLE);
                ESP_LOGI(TAG, "📞 [U9 Phone] HFP Call State updated: %d (%s)",
                         state, (state == HFP_STATE_RINGING) ? "RINGING" :
                                (state == HFP_STATE_CALL_ACTIVE) ? "CALL_ACTIVE" : "IDLE");
            }
        }
        return;
    }

    // U13 (Helm 1 / Sozius) oder U14 (Helm 2 / Fahrer)
    uint8_t idx = (chip_idx == QCC_CHIP_HELM1) ? 1 : 0;
    const char *role_str = (idx == 0) ? "Rider (U14)" : "Passenger (U13)";

    if (strncmp(line, "+BATTERY:", 9) == 0) {
        int pct = 0;
        if (sscanf(line + 9, "%d", &pct) == 1) {
            s_headsets[idx].battery_pct = (uint8_t)pct;
            ESP_LOGI(TAG, "🔋 [%s] Battery: %d%%", role_str, pct);
        }
    } else if (strncmp(line, "+CODEC:", 7) == 0) {
        char codec_str[24] = {0};
        if (sscanf(line + 7, "%23s", codec_str) == 1) {
            if (strstr(codec_str, "APTX_ADAPTIVE")) s_headsets[idx].codec = BT_CODEC_APTX_ADAPTIVE;
            else if (strstr(codec_str, "APTX_HD")) s_headsets[idx].codec = BT_CODEC_APTX_HD;
            else if (strstr(codec_str, "APTX_LL")) s_headsets[idx].codec = BT_CODEC_APTX_LL;
            else if (strstr(codec_str, "LC3"))     s_headsets[idx].codec = BT_CODEC_LC3;
            else if (strstr(codec_str, "AAC"))     s_headsets[idx].codec = BT_CODEC_AAC;
            else                                   s_headsets[idx].codec = BT_CODEC_SBC;
            ESP_LOGI(TAG, "🎧 [%s] Codec negotiated: %s", role_str, codec_str);
        }
    } else if (strncmp(line, "+CONNECT:", 9) == 0 || strstr(line, "+CONNECTED")) {
        s_headsets[idx].state = BT_STATE_CONNECTED;
        ESP_LOGI(TAG, "✅ [%s] Connected successfully.", role_str);
    } else if (strncmp(line, "+DISCONNECT:", 12) == 0 || strstr(line, "+DISCONNECTED")) {
        s_headsets[idx].state = BT_STATE_DISCONNECTED;
        ESP_LOGW(TAG, "⚠️ [%s] Disconnected.", role_str);
    } else if (strncmp(line, "+LINKKEY:", 9) == 0 || strncmp(line, "+PAIRED:", 8) == 0) {
        // Intercept 128-bit Link Key (LK) from Qualcomm controller for Phone 1 CTKD
        const char *data_start = (line[1] == 'L') ? (line + 9) : (line + 8);
        uint8_t mac[6] = {0};
        uint8_t lk[16] = {0};
        unsigned int m[6];
        if (sscanf(data_start, "%02x:%02x:%02x:%02x:%02x:%02x", &m[0], &m[1], &m[2], &m[3], &m[4], &m[5]) == 6) {
            for (int k = 0; k < 6; k++) mac[k] = (uint8_t)m[k];
            const char *comma = strchr(data_start, ',');
            if (comma) {
                const char *hex_key = comma + 1;
                for (int k = 0; k < 16; k++) {
                    unsigned int byte_val = 0;
                    if (sscanf(hex_key + (k * 2), "%02x", &byte_val) == 1) {
                        lk[k] = (uint8_t)byte_val;
                    }
                }
                uint8_t pod_id = (chip_idx == QCC_CHIP_HELM1) ? 2 : 1;
                bt_audio_set_pod_link_key(pod_id, mac, lk);
            }
        }
    }
}

void task_qcc3086_hub(void *pvParameters) {
    ESP_LOGI(TAG, "Qualcomm QCC3086 Triple-SoC Supervisor Task started on Core 1.");

    char line_buffers[QCC_CHIP_COUNT][128];
    size_t line_indices[QCC_CHIP_COUNT] = {0, 0, 0};
    uint8_t dtmp[128];

    while (1) {
        if (!s_qcc_queue_set) {
            vTaskDelay(pdMS_TO_TICKS(100));
            continue;
        }

        QueueSetMemberHandle_t active_q = xQueueSelectFromSet(s_qcc_queue_set, portMAX_DELAY);
        if (!active_q) continue;

        for (int c = 0; c < QCC_CHIP_COUNT; c++) {
            if (active_q == s_qcc_chips[c].uart_queue) {
                uart_event_t event;
                if (xQueueReceive(s_qcc_chips[c].uart_queue, &event, 0)) {
                    if (event.type == UART_DATA) {
                        int len = uart_read_bytes(s_qcc_chips[c].uart_port, dtmp, event.size, pdMS_TO_TICKS(10));
                        for (int i = 0; i < len; i++) {
                            char ch = (char)dtmp[i];
                            if (ch == '\r' || ch == '\n') {
                                if (line_indices[c] > 0) {
                                    line_buffers[c][line_indices[c]] = '\0';
                                    parse_qcc_response(c, line_buffers[c]);
                                    line_indices[c] = 0;
                                }
                            } else if (line_indices[c] < sizeof(line_buffers[c]) - 1) {
                                line_buffers[c][line_indices[c]++] = ch;
                            }
                        }
                    } else if (event.type == UART_FIFO_OVF || event.type == UART_BUFFER_FULL) {
                        uart_flush_input(s_qcc_chips[c].uart_port);
                        xQueueReset(s_qcc_chips[c].uart_queue);
                    }
                }
                break;
            }
        }
    }
}

esp_err_t bluetooth_audio_manager_init(void) {
    ESP_LOGI(TAG, "Initializing Qualcomm QCC3086 Bluetooth 5.4 Triple-SoC Audio Engine (U9 Phone, U13 Helm 1, U14 Helm 2)...");

    // 1. Hardware Reset / Enable Sequence für alle drei QCC3086
    uint64_t en_pin_mask = (1ULL << PIN_MAIN_BT_EN) |
                           (1ULL << PIN_MAIN_HELM1_EN) |
                           (1ULL << PIN_MAIN_HELM2_EN);
    gpio_config_t en_cfg = {
        .pin_bit_mask = en_pin_mask,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&en_cfg);

    // Alle drei Chips in Reset halten (LOW), 50 ms warten, dann freigeben (HIGH)
    gpio_set_level(PIN_MAIN_BT_EN, 0);
    gpio_set_level(PIN_MAIN_HELM1_EN, 0);
    gpio_set_level(PIN_MAIN_HELM2_EN, 0);
    vTaskDelay(pdMS_TO_TICKS(50));
    gpio_set_level(PIN_MAIN_BT_EN, 1);
    gpio_set_level(PIN_MAIN_HELM1_EN, 1);
    gpio_set_level(PIN_MAIN_HELM2_EN, 1);
    vTaskDelay(pdMS_TO_TICKS(100)); // Boot-ROM Initialisierung abwarten

    // 2. QueueSet für 3 parallele UARTs anlegen
    s_qcc_queue_set = xQueueCreateSet(60);

    // 3. Konfiguriere alle drei Hardware-UARTs (UART1, UART2, UART0)
    uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    for (int c = 0; c < QCC_CHIP_COUNT; c++) {
        ESP_ERROR_CHECK(uart_param_config(s_qcc_chips[c].uart_port, &uart_config));
        ESP_ERROR_CHECK(uart_set_pin(s_qcc_chips[c].uart_port,
                                     s_qcc_chips[c].pin_tx, s_qcc_chips[c].pin_rx,
                                     UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
        ESP_ERROR_CHECK(uart_driver_install(s_qcc_chips[c].uart_port, UART_BUF_SIZE * 2,
                                            UART_BUF_SIZE * 2, 20, &s_qcc_chips[c].uart_queue, 0));
        xQueueAddToSet(s_qcc_chips[c].uart_queue, s_qcc_queue_set);
        ESP_LOGI(TAG, "  ✓ %s initialisiert auf UART %d (TX GPIO %d, RX GPIO %d, EN GPIO %d)",
                 s_qcc_chips[c].label, s_qcc_chips[c].uart_port,
                 s_qcc_chips[c].pin_tx, s_qcc_chips[c].pin_rx, s_qcc_chips[c].pin_en);
    }

    // 4. Gespeicherte NVS-Pairings laden
    nvs_handle_t nvs;
    esp_err_t err = nvs_open(NVS_NAMESPACE, NVS_READONLY, &nvs);
    if (err == ESP_OK) {
        size_t len = 6;
        uint8_t mac[6];
        if (nvs_get_blob(nvs, "rider_mac", mac, &len) == ESP_OK) {
            memcpy(s_headsets[0].mac, mac, 6);
            ESP_LOGI(TAG, "Loaded Rider MAC from NVS: %02X:%02X:%02X:%02X:%02X:%02X",
                     mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
        }
        len = 6;
        if (nvs_get_blob(nvs, "pax_mac", mac, &len) == ESP_OK) {
            memcpy(s_headsets[1].mac, mac, 6);
            ESP_LOGI(TAG, "Loaded Passenger MAC from NVS: %02X:%02X:%02X:%02X:%02X:%02X",
                     mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
        }
        nvs_close(nvs);
    }

    // 5. Hardware-Initialisierungsbefehle senden:
    // U9: Phone Link (A2DP Sink, HFP 1.8 Gateway)
    qcc_send_cmd_to_chip(QCC_CHIP_PHONE, "AT+INIT");
    qcc_send_cmd_to_chip(QCC_CHIP_PHONE, "AT+A2DP_SINK=1");
    qcc_send_cmd_to_chip(QCC_CHIP_PHONE, "AT+HFP_CFG=1,WIDEBAND");
    qcc_send_cmd_to_chip(QCC_CHIP_PHONE, "AT+I2S_CFG=SLAVE,48000,24");

    // U13: Helm 1 / Sozius (A2DP Source, aptX/LC3, Mic Return)
    qcc_send_cmd_to_chip(QCC_CHIP_HELM1, "AT+INIT");
    qcc_send_cmd_to_chip(QCC_CHIP_HELM1, "AT+A2DP_SOURCE=1");
    qcc_send_cmd_to_chip(QCC_CHIP_HELM1, "AT+APTX_MODE=ADAPTIVE_LL");
    qcc_send_cmd_to_chip(QCC_CHIP_HELM1, "AT+HFP_MIC=1");
    qcc_send_cmd_to_chip(QCC_CHIP_HELM1, "AT+I2S_CFG=SLAVE,48000,24");

    // U14: Helm 2 / Fahrer (A2DP Source, aptX HD/Adaptive, Mic Return)
    qcc_send_cmd_to_chip(QCC_CHIP_HELM2, "AT+INIT");
    qcc_send_cmd_to_chip(QCC_CHIP_HELM2, "AT+A2DP_SOURCE=1");
    qcc_send_cmd_to_chip(QCC_CHIP_HELM2, "AT+APTX_MODE=ADAPTIVE_LL");
    qcc_send_cmd_to_chip(QCC_CHIP_HELM2, "AT+HFP_MIC=1");
    qcc_send_cmd_to_chip(QCC_CHIP_HELM2, "AT+I2S_CFG=SLAVE,48000,24");

    // Automatischer Reconnect bei gespeicherten MAC-Adressen
    char cmd[64];
    snprintf(cmd, sizeof(cmd), "AT+A2DP_CONNECT=1,%02X%02X%02X%02X%02X%02X",
             s_headsets[0].mac[0], s_headsets[0].mac[1], s_headsets[0].mac[2],
             s_headsets[0].mac[3], s_headsets[0].mac[4], s_headsets[0].mac[5]);
    qcc_send_cmd_to_chip(QCC_CHIP_HELM2, cmd);

    snprintf(cmd, sizeof(cmd), "AT+A2DP_CONNECT=1,%02X%02X%02X%02X%02X%02X",
             s_headsets[1].mac[0], s_headsets[1].mac[1], s_headsets[1].mac[2],
             s_headsets[1].mac[3], s_headsets[1].mac[4], s_headsets[1].mac[5]);
    qcc_send_cmd_to_chip(QCC_CHIP_HELM1, cmd);

    // 6. UART Supervisor Task auf Core 1 starten
    xTaskCreatePinnedToCore(task_qcc3086_hub, "qcc3086_hub_task", 4096, NULL, 21, NULL, 1);

    // 7. Inject stored Pod 1 & Pod 2 Phone 1 bonding secrets into NimBLE Security Store
    bt_audio_inject_ble_bonding_key(1);
    bt_audio_inject_ble_bonding_key(2);

    ESP_LOGI(TAG, "Qualcomm QCC3086 Triple-SoC Hub initialized successfully (Dual-Helm aptX HD + Phone Link).");
    return ESP_OK;
}

void bt_audio_start_scan(uint8_t role, uint32_t duration_s) {
    uint8_t idx = role_to_headset_idx(role);
    int chip = role_to_chip(role);
    s_headsets[idx].state = BT_STATE_SCANNING;
    s_scan_timer_ms[idx] = duration_s * 1000;

    char cmd[32];
    snprintf(cmd, sizeof(cmd), "AT+INQUIRY=1,%lu", duration_s);
    qcc_send_cmd_to_chip(chip, cmd);
    ESP_LOGI(TAG, "Sent QCC3086 Inquiry Scan to %s for Role %d (Duration: %lu s)",
             s_qcc_chips[chip].label, role, duration_s);
}

bool bt_audio_pair_device(uint8_t role, const uint8_t *mac) {
    if (!mac) return false;
    uint8_t idx = role_to_headset_idx(role);
    int chip = role_to_chip(role);
    memcpy(s_headsets[idx].mac, mac, 6);
    s_headsets[idx].state = BT_STATE_CONNECTING;

    // Sende Connect-Befehl an den zuständigen Helm-QCC-Controller
    char cmd[64];
    snprintf(cmd, sizeof(cmd), "AT+A2DP_CONNECT=1,%02X%02X%02X%02X%02X%02X",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    qcc_send_cmd_to_chip(chip, cmd);

    // In NVS persistieren
    nvs_handle_t nvs;
    if (nvs_open(NVS_NAMESPACE, NVS_READWRITE, &nvs) == ESP_OK) {
        const char* key = (role == BT_ROLE_PAX) ? "pax_mac" : "rider_mac";
        nvs_set_blob(nvs, key, mac, 6);
        nvs_commit(nvs);
        nvs_close(nvs);
        ESP_LOGI(TAG, "Persisted paired headset MAC to NVS key '%s'.", key);
    }
    return true;
}

void bt_audio_disconnect(uint8_t role) {
    uint8_t idx = role_to_headset_idx(role);
    int chip = role_to_chip(role);
    s_headsets[idx].state = BT_STATE_DISCONNECTED;

    qcc_send_cmd_to_chip(chip, "AT+A2DP_DISCONNECT=1");
    ESP_LOGI(TAG, "Sent QCC3086 Disconnect to %s for Role %d.", s_qcc_chips[chip].label, role);
}

bool bt_audio_is_connected(uint8_t role) {
    uint8_t idx = role_to_headset_idx(role);
    return (s_headsets[idx].state == BT_STATE_CONNECTED || s_headsets[idx].state == BT_STATE_STREAMING);
}

void bt_audio_get_headset_info(uint8_t role, BtHeadsetInfo_t *out_info) {
    if (!out_info) return;
    uint8_t idx = role_to_headset_idx(role);
    memcpy(out_info, &s_headsets[idx], sizeof(BtHeadsetInfo_t));
}

void bt_audio_set_volume(uint8_t role, uint8_t volume_pct) {
    if (volume_pct > 100) volume_pct = 100;
    uint8_t idx = role_to_headset_idx(role);
    int chip = role_to_chip(role);
    s_headsets[idx].volume_pct = volume_pct;

    char cmd[32];
    snprintf(cmd, sizeof(cmd), "AT+AVRCP_VOL=1,%d", volume_pct);
    qcc_send_cmd_to_chip(chip, cmd);
    ESP_LOGI(TAG, "QCC3086 [%s]: Volume set to %d%% via AVRCP", s_qcc_chips[chip].label, volume_pct);
}

void bt_audio_set_aptx_mode(uint8_t role, bool low_latency) {
    int chip = role_to_chip(role);
    char cmd[48];
    snprintf(cmd, sizeof(cmd), "AT+APTX_MODE=1,%s", low_latency ? "ADAPTIVE_LL" : "HD_HIFI");
    qcc_send_cmd_to_chip(chip, cmd);
    ESP_LOGI(TAG, "QCC3086 [%s]: aptX mode configured: %s",
             s_qcc_chips[chip].label, low_latency ? "Low Latency (<20ms)" : "HD 24-bit/48kHz");
}

void bt_audio_enable_auracast(bool enable, const char *broadcast_name) {
    s_auracast_enabled = enable;
    char cmd[80];
    if (enable) {
        snprintf(cmd, sizeof(cmd), "AT+AURACAST=1,\"%s\"", broadcast_name ? broadcast_name : "OpenMotorBridge_Live");
    } else {
        snprintf(cmd, sizeof(cmd), "AT+AURACAST=0");
    }
    // Auracast auf beiden Helm-Transmittern (U13 und U14) aktivieren
    qcc_send_cmd_to_chip(QCC_CHIP_HELM1, cmd);
    qcc_send_cmd_to_chip(QCC_CHIP_HELM2, cmd);
    ESP_LOGI(TAG, "QCC3086: LE Audio Auracast broadcast %s on both helmet transceivers", enable ? "ENABLED" : "DISABLED");
}

bool bt_audio_is_auracast_active(void) {
    return s_auracast_enabled;
}

void bt_audio_request_front_speaker_mode(FscBt802OperatingMode mode) {
    ESP_LOGI(TAG, "Requesting Front-Node Infotainment Bridge Mode: %s",
             (mode == BT802_MODE_HEADSET_SINK) ? "Mode A (Headset Sink)" : "Mode B (Speaker Source)");
    uint8_t payload[2] = { static_cast<uint8_t>(mode), 0x01 };
    UsbVehicleBackbone::instance().send_generic_packet(
        USB_PKT_FRONT_BT_MODE_CMD,
        payload,
        sizeof(payload),
        USB_NODE_FRONT_NODE
    );
}

void bt_audio_hfp_answer(void) {
    ESP_LOGI(TAG, "📞 QCC3086 U9 HFP: Answering incoming phone call (ATA)...");
    qcc_send_cmd_to_chip(QCC_CHIP_PHONE, "AT+ATA");
    s_hfp_state = HFP_STATE_CALL_ACTIVE;
    group_split_set_hfp_call_state(true);
}

void bt_audio_hfp_hangup(void) {
    ESP_LOGI(TAG, "📞 QCC3086 U9 HFP: Terminating / rejecting phone call (ATH)...");
    qcc_send_cmd_to_chip(QCC_CHIP_PHONE, "AT+ATH");
    s_hfp_state = HFP_STATE_IDLE;
    group_split_set_hfp_call_state(false);
}

HfpCallState_t bt_audio_hfp_get_state(void) {
    return s_hfp_state;
}

bool bt_audio_handle_ptt_event(uint8_t click_type) {
    // Modales Abfangen von Lenkertasten bei anklopfenden oder laufenden Telefonaten
    if (s_hfp_state == HFP_STATE_RINGING) {
        if (click_type == 1) { // Single click: Annehmen
            bt_audio_hfp_answer();
        } else if (click_type == 2) { // Double click: Abweisen
            bt_audio_hfp_hangup();
        }
        return true; // Modal konsumiert
    } else if (s_hfp_state == HFP_STATE_CALL_ACTIVE) {
        if (click_type == 3) { // Long press: Auflegen
            bt_audio_hfp_hangup();
        } else if (click_type == 1) { // Single click: Mikrofon-Mute toggeln
            qcc_send_cmd_to_chip(QCC_CHIP_PHONE, "AT+HFP_MIC_TOGGLE");
        }
        return true; // Modal konsumiert
    }
    return false; // Normalbetrieb, PTT passiert durch zu Funk / Action-Cam
}

size_t bt_audio_write_stream_samples(uint8_t role, const int16_t *samples, size_t count) {
    if (!samples || count == 0) return 0;
    uint8_t idx = role_to_headset_idx(role);
    if (s_headsets[idx].state == BT_STATE_CONNECTED) {
        s_headsets[idx].state = BT_STATE_STREAMING;
    }
    return count;
}

void bt_audio_update(uint32_t delta_ms) {
    for (int i = 0; i < 2; i++) {
        if (s_headsets[i].state == BT_STATE_SCANNING) {
            if (s_scan_timer_ms[i] > delta_ms) {
                s_scan_timer_ms[i] -= delta_ms;
            } else {
                s_scan_timer_ms[i] = 0;
                s_headsets[i].state = BT_STATE_CONNECTED;
                ESP_LOGI(TAG, "Scan window ended for Role %d. Returning to CONNECTED state.", s_headsets[i].role);
            }
        }
    }
}

// =============================================================================
// Phone 1 Cryptographic Identity & CTKD Link-Key Bridge (Cardo & Sena BLE GATT)
// =============================================================================
static PodBondingSecrets_t s_pod_secrets[2] = {0}; // Index 0: Pod 1 (Left), Index 1: Pod 2 (Right)

void bt_audio_derive_ctkd_ltk(const uint8_t *link_key, uint8_t *out_ble_ltk) {
    if (!link_key || !out_ble_ltk) return;

    // Bluetooth SIG Core Spec Vol 3 Part H Section 2.2.8:
    // CTKD h6(W, D) = AES-CMAC_W(D) with D = "tmp1" (4 octets: 0x74, 0x6D, 0x70, 0x31)
    const uint8_t diversifier[4] = {'t', 'm', 'p', '1'};

    psa_crypto_init();

    psa_key_attributes_t attributes = PSA_KEY_ATTRIBUTES_INIT;
    psa_key_id_t key_id = 0;

    psa_set_key_usage_flags(&attributes, PSA_KEY_USAGE_SIGN_MESSAGE);
    psa_set_key_algorithm(&attributes, PSA_ALG_CMAC);
    psa_set_key_type(&attributes, PSA_KEY_TYPE_AES);
    psa_set_key_bits(&attributes, 128);

    psa_status_t status = psa_import_key(&attributes, link_key, 16, &key_id);
    if (status == PSA_SUCCESS) {
        size_t cmac_length = 0;
        status = psa_mac_compute(key_id, PSA_ALG_CMAC, diversifier, sizeof(diversifier),
                                 out_ble_ltk, 16, &cmac_length);
        psa_destroy_key(key_id);
        if (status == PSA_SUCCESS && cmac_length == 16) {
            ESP_LOGD(TAG, "🔑 CTKD h6() AES-CMAC derivation completed via PSA Crypto.");
            return;
        }
        ESP_LOGW(TAG, "psa_mac_compute returned %d, falling back to raw copy.", (int)status);
    } else {
        ESP_LOGW(TAG, "psa_import_key returned %d.", (int)status);
    }

    // Fallback copy
    memcpy(out_ble_ltk, link_key, 16);
}

void bt_audio_set_pod_link_key(uint8_t pod_id, const uint8_t *mac, const uint8_t *link_key) {
    if (pod_id < 1 || pod_id > 2 || !mac || !link_key) return;
    uint8_t idx = pod_id - 1;

    memcpy(s_pod_secrets[idx].mac, mac, 6);
    memcpy(s_pod_secrets[idx].link_key, link_key, 16);
    bt_audio_derive_ctkd_ltk(link_key, s_pod_secrets[idx].ble_ltk);
    s_pod_secrets[idx].valid = true;

    ESP_LOGI(TAG, "🔑 [Pod %d] Phone 1 Credentials imported from Qualcomm QCC3086!", pod_id);
    ESP_LOGI(TAG, "   MAC: %02X:%02X:%02X:%02X:%02X:%02X",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    ESP_LOGI(TAG, "   Derived BLE LTK: %02X%02X%02X%02X...%02X%02X (Ready for Cardo/Sena GATT auth)",
             s_pod_secrets[idx].ble_ltk[0], s_pod_secrets[idx].ble_ltk[1],
             s_pod_secrets[idx].ble_ltk[2], s_pod_secrets[idx].ble_ltk[3],
             s_pod_secrets[idx].ble_ltk[14], s_pod_secrets[idx].ble_ltk[15]);

    // Persist to NVS for zero-delay boot reconnect
    nvs_handle_t nvs_h;
    if (nvs_open(NVS_NAMESPACE, NVS_READWRITE, &nvs_h) == ESP_OK) {
        char key_name[16];
        snprintf(key_name, sizeof(key_name), "pod%d_sec", pod_id);
        nvs_set_blob(nvs_h, key_name, &s_pod_secrets[idx], sizeof(PodBondingSecrets_t));
        nvs_commit(nvs_h);
        nvs_close(nvs_h);
    }

    // Seamlessly inject Phone 1 CTKD LTK into ESP32-S31 NimBLE Security Store
    bt_audio_inject_ble_bonding_key(pod_id);
}

esp_err_t bt_audio_inject_ble_bonding_key(uint8_t pod_id) {
    if (pod_id < 1 || pod_id > 2) return ESP_ERR_INVALID_ARG;
    uint8_t idx = pod_id - 1;

    PodBondingSecrets_t sec;
    if (!s_pod_secrets[idx].valid) {
        if (!bt_audio_get_pod_secrets(pod_id, &sec)) {
            ESP_LOGD(TAG, "No valid Phone 1 secrets available for Pod %d to inject into NimBLE.", pod_id);
            return ESP_ERR_NOT_FOUND;
        }
    } else {
        memcpy(&sec, &s_pod_secrets[idx], sizeof(PodBondingSecrets_t));
    }

#if CONFIG_BT_NIMBLE_ENABLED
    struct ble_store_value_sec sec_val;
    memset(&sec_val, 0, sizeof(sec_val));
    sec_val.peer_addr.type = BLE_ADDR_PUBLIC;
    memcpy(sec_val.peer_addr.val, sec.mac, 6);
    sec_val.key_size = 16;
    sec_val.ltk_present = 1;
    sec_val.authenticated = 1;
    sec_val.sc = 1; // LE Secure Connections CTKD
    memcpy(sec_val.ltk, sec.ble_ltk, 16);

    int rc = ble_store_write_peer_sec(&sec_val);
    if (rc == 0) {
        ESP_LOGI(TAG, "🔐 [Pod %d] Injected Phone 1 CTKD LTK into NimBLE Security Store!", pod_id);
        ESP_LOGI(TAG, "   Peer BD_ADDR: %02X:%02X:%02X:%02X:%02X:%02X",
                 sec.mac[0], sec.mac[1], sec.mac[2], sec.mac[3], sec.mac[4], sec.mac[5]);
        ESP_LOGI(TAG, "   LTK: %02X%02X%02X%02X...%02X%02X (Authenticated Phone 1 Companion active)",
                 sec.ble_ltk[0], sec.ble_ltk[1], sec.ble_ltk[2], sec.ble_ltk[3],
                 sec.ble_ltk[14], sec.ble_ltk[15]);
        return ESP_OK;
    } else {
        ESP_LOGW(TAG, "⚠️ [Pod %d] Failed to write peer sec to NimBLE store: rc=%d", pod_id, rc);
        return ESP_FAIL;
    }
#else
    ESP_LOGI(TAG, "🔐 [Pod %d] CTKD LTK stored (NimBLE disabled in build).", pod_id);
    return ESP_OK;
#endif
}

bool bt_audio_get_pod_secrets(uint8_t pod_id, PodBondingSecrets_t *out_secrets) {
    if (pod_id < 1 || pod_id > 2 || !out_secrets) return false;
    uint8_t idx = pod_id - 1;

    if (!s_pod_secrets[idx].valid) {
        // Try load from NVS
        nvs_handle_t nvs_h;
        if (nvs_open(NVS_NAMESPACE, NVS_READONLY, &nvs_h) == ESP_OK) {
            char key_name[16];
            snprintf(key_name, sizeof(key_name), "pod%d_sec", pod_id);
            size_t req_len = sizeof(PodBondingSecrets_t);
            if (nvs_get_blob(nvs_h, key_name, &s_pod_secrets[idx], &req_len) == ESP_OK) {
                s_pod_secrets[idx].valid = true;
            }
            nvs_close(nvs_h);
        }
    }

    if (s_pod_secrets[idx].valid) {
        memcpy(out_secrets, &s_pod_secrets[idx], sizeof(PodBondingSecrets_t));
        return true;
    }
    return false;
}
