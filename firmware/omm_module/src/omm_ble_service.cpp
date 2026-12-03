#include "omm_ble_service.h"
#include "omm_module_config.h"

#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "driver/uart.h"

#if defined(CONFIG_BT_ENABLED) && defined(CONFIG_BT_NIMBLE_ENABLED)
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "host/ble_hs.h"
#include "host/util/util.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"
#endif

static const char *TAG = "OMM_BLE";

static bool s_initialized = false;
static bool s_connected = false;
static omm_ble_cmd_cb_t s_cmd_cb = NULL;
static OmmBleTelemetry_t s_last_telemetry = {};
static OmmLeAudioConfig_t s_le_audio_cfg = {
    .le_audio_enabled = 1,
    .sample_rate_hz = 48000,
    .frame_duration_ms = 10,
    .octets_per_frame = 100, // 80 kbps LC3 stream
    .bi_directional = 1,     // Bi-directional Full-Duplex Stereo
    .latency_ms = 20         // Sub-25ms low latency
};

static uint8_t s_cached_ptt       = 0;
static uint8_t s_cached_mesh_mode = 0;
static uint8_t s_cached_channel   = OMM_MESH_DEFAULT_CHAN;
static uint8_t s_cached_volume    = 80;

#if defined(CONFIG_BT_ENABLED) && defined(CONFIG_BT_NIMBLE_ENABLED)
// =============================================================================
// Mode A: Local NimBLE 5.3 GATT Server (when C6 local BT is enabled)
// =============================================================================
static const ble_uuid16_t s_svc_omm_uuid       = BLE_UUID16_INIT(OMM_BLE_SERVICE_UUID);
static const ble_uuid16_t s_chr_ptt_uuid       = BLE_UUID16_INIT(OMM_CHAR_UUID_PTT);
static const ble_uuid16_t s_chr_mode_uuid      = BLE_UUID16_INIT(OMM_CHAR_UUID_MESH_MODE);
static const ble_uuid16_t s_chr_chan_uuid      = BLE_UUID16_INIT(OMM_CHAR_UUID_CHANNEL);
static const ble_uuid16_t s_chr_vol_uuid       = BLE_UUID16_INIT(OMM_CHAR_UUID_VOLUME);
static const ble_uuid16_t s_chr_telem_uuid     = BLE_UUID16_INIT(OMM_CHAR_UUID_TELEMETRY);
static const ble_uuid16_t s_chr_lc3_uuid       = BLE_UUID16_INIT(OMM_CHAR_UUID_LE_AUDIO_LC3);

static bool s_synced = false;
static uint8_t s_own_addr_type = BLE_OWN_ADDR_PUBLIC;
static uint16_t s_conn_handle = BLE_HS_CONN_HANDLE_NONE;
static uint16_t s_val_handle_ptt   = 0;
static uint16_t s_val_handle_mode  = 0;
static uint16_t s_val_handle_chan  = 0;
static uint16_t s_val_handle_vol   = 0;
static uint16_t s_val_handle_telem = 0;
static uint16_t s_val_handle_lc3   = 0;

static void omm_ble_start_advertising(void);

static int omm_gatt_access_cb(uint16_t conn_handle, uint16_t attr_handle,
                              struct ble_gatt_access_ctxt *ctxt, void *arg) {
    (void)conn_handle;
    (void)attr_handle;
    (void)arg;
    uint16_t uuid16 = ble_uuid_u16(ctxt->chr->uuid);

    if (ctxt->op == BLE_GATT_ACCESS_OP_READ_CHR) {
        const void *src = NULL;
        uint16_t len = 1;
        switch (uuid16) {
            case OMM_CHAR_UUID_PTT:          src = &s_cached_ptt; break;
            case OMM_CHAR_UUID_MESH_MODE:    src = &s_cached_mesh_mode; break;
            case OMM_CHAR_UUID_CHANNEL:      src = &s_cached_channel; break;
            case OMM_CHAR_UUID_VOLUME:       src = &s_cached_volume; break;
            case OMM_CHAR_UUID_TELEMETRY:    src = &s_last_telemetry; len = sizeof(s_last_telemetry); break;
            case OMM_CHAR_UUID_LE_AUDIO_LC3: src = &s_le_audio_cfg; len = sizeof(s_le_audio_cfg); break;
            default: return BLE_ATT_ERR_ATTR_NOT_FOUND;
        }
        int rc = os_mbuf_append(ctxt->om, src, len);
        return (rc == 0) ? 0 : BLE_ATT_ERR_INSUFFICIENT_RES;
    }

    if (ctxt->op == BLE_GATT_ACCESS_OP_WRITE_CHR) {
        uint8_t buf[16] = {};
        uint16_t rx_len = 0;
        int rc = ble_hs_mbuf_to_flat(ctxt->om, buf, sizeof(buf), &rx_len);
        if (rc != 0 || rx_len < 1) return BLE_ATT_ERR_INVALID_ATTR_VALUE_LEN;

        switch (uuid16) {
            case OMM_CHAR_UUID_PTT:          s_cached_ptt = buf[0]; break;
            case OMM_CHAR_UUID_MESH_MODE:    s_cached_mesh_mode = buf[0]; break;
            case OMM_CHAR_UUID_CHANNEL:      s_cached_channel = buf[0]; break;
            case OMM_CHAR_UUID_VOLUME:       s_cached_volume = buf[0]; break;
            case OMM_CHAR_UUID_LE_AUDIO_LC3:
                if (rx_len == sizeof(OmmLeAudioConfig_t)) {
                    memcpy(&s_le_audio_cfg, buf, sizeof(OmmLeAudioConfig_t));
                }
                break;
            default:
                return BLE_ATT_ERR_WRITE_NOT_PERMITTED;
        }
        if (s_cmd_cb) s_cmd_cb(uuid16, buf, rx_len);
        return 0;
    }
    return BLE_ATT_ERR_UNLIKELY;
}

static const struct ble_gatt_svc_def s_gatt_svcs[] = {
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = &s_svc_omm_uuid.u,
        .characteristics = (struct ble_gatt_chr_def[]) {
            {
                .uuid = &s_chr_ptt_uuid.u,
                .access_cb = omm_gatt_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_WRITE_NO_RSP | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &s_val_handle_ptt,
            },
            {
                .uuid = &s_chr_mode_uuid.u,
                .access_cb = omm_gatt_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &s_val_handle_mode,
            },
            {
                .uuid = &s_chr_chan_uuid.u,
                .access_cb = omm_gatt_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &s_val_handle_chan,
            },
            {
                .uuid = &s_chr_vol_uuid.u,
                .access_cb = omm_gatt_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &s_val_handle_vol,
            },
            {
                .uuid = &s_chr_telem_uuid.u,
                .access_cb = omm_gatt_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &s_val_handle_telem,
            },
            {
                .uuid = &s_chr_lc3_uuid.u,
                .access_cb = omm_gatt_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &s_val_handle_lc3,
            },
            { 0 }
        },
    },
    { 0 }
};

static int omm_gap_event(struct ble_gap_event *event, void *arg) {
    (void)arg;
    switch (event->type) {
        case BLE_GAP_EVENT_CONNECT:
            if (event->connect.status == 0) {
                s_conn_handle = event->connect.conn_handle;
                s_connected = true;
            } else {
                s_conn_handle = BLE_HS_CONN_HANDLE_NONE;
                s_connected = false;
                omm_ble_start_advertising();
            }
            break;
        case BLE_GAP_EVENT_DISCONNECT:
            s_conn_handle = BLE_HS_CONN_HANDLE_NONE;
            s_connected = false;
            omm_ble_start_advertising();
            break;
        case BLE_GAP_EVENT_ADV_COMPLETE:
            if (!s_connected) omm_ble_start_advertising();
            break;
        default:
            break;
    }
    return 0;
}

static void omm_ble_start_advertising(void) {
    if (!s_initialized || !s_synced || s_connected) return;
    struct ble_hs_adv_fields fields = {};
    fields.flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP;
    const char *name = ble_svc_gap_device_name();
    fields.name = reinterpret_cast<const uint8_t *>(name);
    fields.name_len = static_cast<uint8_t>(strlen(name));
    fields.name_is_complete = 1;
    fields.uuids16 = &s_svc_omm_uuid;
    fields.num_uuids16 = 1;
    fields.uuids16_is_complete = 1;
    ble_gap_adv_set_fields(&fields);

    struct ble_gap_adv_params adv_params = {};
    adv_params.conn_mode = BLE_GAP_CONN_MODE_UND;
    adv_params.disc_mode = BLE_GAP_DISC_MODE_GEN;
    ble_gap_adv_start(s_own_addr_type, NULL, BLE_HS_FOREVER, &adv_params, omm_gap_event, NULL);
}

static void omm_ble_on_sync(void) {
    ble_hs_util_ensure_addr(0);
    if (ble_hs_id_infer_auto(0, &s_own_addr_type) != 0) s_own_addr_type = BLE_OWN_ADDR_PUBLIC;
    s_synced = true;
    omm_ble_start_advertising();
}

static void omm_ble_host_task(void *param) {
    (void)param;
    nimble_port_run();
    nimble_port_freertos_deinit();
}

#else
// =============================================================================
// Mode B: CoEx-Free Dual-Engine UART Bridge to U6 (ESP32-PICO-V3-02, Ch 04b §3.2)
//   U1 ESP32-C6 dedicates 100% of its 2.4 GHz radio to ESP-NOW audio (CONFIG_BT_ENABLED=n).
//   U6 ESP32-PICO-V3-02 hosts BT Classic + BLE GATT 0xFE45 over UART0 (GPIO 16 TX / GPIO 17 RX).
//   Binary Frame Format: [0xAA, 0x55, msg_type, char_lo, char_hi, payload_len, payload..., xor_crc]
//     msg_type 0x01: Link State from U6       (payload[0]: 1=connected, 0=disconnected)
//     msg_type 0x02: GATT Write from U6       (forwarded to s_cmd_cb)
//     msg_type 0x03: GATT Read Request from U6 (U1 replies with msg_type 0x04)
//     msg_type 0x04: GATT Notify/Read Resp U1->U6
// =============================================================================
#define OMM_BT_COPROC_UART_PORT UART_NUM_0
#define OMM_BT_FRAME_SYNC0      0xAA
#define OMM_BT_FRAME_SYNC1      0x55
#define OMM_BT_MSG_LINK_STATE   0x01
#define OMM_BT_MSG_GATT_WRITE   0x02
#define OMM_BT_MSG_GATT_READ    0x03
#define OMM_BT_MSG_GATT_NOTIFY  0x04

static uint8_t omm_bt_calc_xor(const uint8_t *buf, size_t len) {
    uint8_t x = 0;
    for (size_t i = 0; i < len; ++i) x ^= buf[i];
    return x;
}

static esp_err_t omm_bt_send_frame(uint8_t msg_type, uint16_t char_uuid,
                                   const void *payload, uint8_t payload_len) {
    if (!s_initialized || payload_len > 32) return ESP_ERR_INVALID_STATE;

    uint8_t frame[7 + 32];
    frame[0] = OMM_BT_FRAME_SYNC0;
    frame[1] = OMM_BT_FRAME_SYNC1;
    frame[2] = msg_type;
    frame[3] = static_cast<uint8_t>(char_uuid & 0xFF);
    frame[4] = static_cast<uint8_t>((char_uuid >> 8) & 0xFF);
    frame[5] = payload_len;
    if (payload_len > 0 && payload != NULL) {
        memcpy(&frame[6], payload, payload_len);
    }
    frame[6 + payload_len] = omm_bt_calc_xor(&frame[2], 4 + payload_len);

    int written = uart_write_bytes(OMM_BT_COPROC_UART_PORT, frame, 7 + payload_len);
    return (written == (int)(7 + payload_len)) ? ESP_OK : ESP_FAIL;
}

static void omm_bt_handle_read_req(uint16_t char_uuid) {
    switch (char_uuid) {
        case OMM_CHAR_UUID_PTT:          omm_bt_send_frame(OMM_BT_MSG_GATT_NOTIFY, char_uuid, &s_cached_ptt, 1); break;
        case OMM_CHAR_UUID_MESH_MODE:    omm_bt_send_frame(OMM_BT_MSG_GATT_NOTIFY, char_uuid, &s_cached_mesh_mode, 1); break;
        case OMM_CHAR_UUID_CHANNEL:      omm_bt_send_frame(OMM_BT_MSG_GATT_NOTIFY, char_uuid, &s_cached_channel, 1); break;
        case OMM_CHAR_UUID_VOLUME:       omm_bt_send_frame(OMM_BT_MSG_GATT_NOTIFY, char_uuid, &s_cached_volume, 1); break;
        case OMM_CHAR_UUID_TELEMETRY:    omm_bt_send_frame(OMM_BT_MSG_GATT_NOTIFY, char_uuid, &s_last_telemetry, sizeof(s_last_telemetry)); break;
        case OMM_CHAR_UUID_LE_AUDIO_LC3: omm_bt_send_frame(OMM_BT_MSG_GATT_NOTIFY, char_uuid, &s_le_audio_cfg, sizeof(s_le_audio_cfg)); break;
        default: break;
    }
}

static void omm_bt_coproc_rx_task(void *param) {
    (void)param;
    uint8_t rx_buf[128];
    uint8_t acc[64];
    size_t acc_len = 0;

    while (true) {
        int n = uart_read_bytes(OMM_BT_COPROC_UART_PORT, rx_buf, sizeof(rx_buf), pdMS_TO_TICKS(50));
        if (n <= 0) continue;

        for (int i = 0; i < n; ++i) {
            if (acc_len == 0 && rx_buf[i] != OMM_BT_FRAME_SYNC0) continue;
            if (acc_len == 1 && rx_buf[i] != OMM_BT_FRAME_SYNC1) { acc_len = 0; continue; }
            if (acc_len < sizeof(acc)) {
                acc[acc_len++] = rx_buf[i];
            } else {
                acc_len = 0;
                continue;
            }

            if (acc_len >= 6) {
                uint8_t plen = acc[5];
                if (plen > 32) { acc_len = 0; continue; }
                size_t total = (size_t)7 + plen;
                if (acc_len == total) {
                    uint8_t expected_crc = omm_bt_calc_xor(&acc[2], 4 + plen);
                    if (acc[6 + plen] == expected_crc) {
                        uint8_t mtype = acc[2];
                        uint16_t uuid16 = static_cast<uint16_t>(acc[3]) | (static_cast<uint16_t>(acc[4]) << 8);
                        if (mtype == OMM_BT_MSG_LINK_STATE && plen >= 1) {
                            s_connected = (acc[6] != 0);
                            ESP_LOGI(TAG, "U6 BT Co-Proc link state -> %s", s_connected ? "CONNECTED" : "DISCONNECTED");
                        } else if (mtype == OMM_BT_MSG_GATT_WRITE && plen >= 1) {
                            if (uuid16 == OMM_CHAR_UUID_PTT) s_cached_ptt = acc[6];
                            else if (uuid16 == OMM_CHAR_UUID_MESH_MODE) s_cached_mesh_mode = acc[6];
                            else if (uuid16 == OMM_CHAR_UUID_CHANNEL) s_cached_channel = acc[6];
                            else if (uuid16 == OMM_CHAR_UUID_VOLUME) s_cached_volume = acc[6];
                            else if (uuid16 == OMM_CHAR_UUID_LE_AUDIO_LC3 && plen == sizeof(s_le_audio_cfg)) {
                                memcpy(&s_le_audio_cfg, &acc[6], sizeof(s_le_audio_cfg));
                            }
                            if (s_cmd_cb) s_cmd_cb(uuid16, &acc[6], plen);
                        } else if (mtype == OMM_BT_MSG_GATT_READ) {
                            omm_bt_handle_read_req(uuid16);
                        }
                    }
                    acc_len = 0;
                }
            }
        }
    }
}
#endif

esp_err_t omm_ble_service_init(omm_ble_cmd_cb_t cmd_cb) {
    if (s_initialized) return ESP_OK;
    s_cmd_cb = cmd_cb;
    s_connected = false;

#if defined(CONFIG_BT_ENABLED) && defined(CONFIG_BT_NIMBLE_ENABLED)
    ESP_LOGI(TAG, "Initializing local NimBLE GATT Server '%s' (Service 0x%04X)...",
             OMM_BLE_DEV_NAME, (unsigned)OMM_BLE_SERVICE_UUID);
    esp_err_t ret = nimble_port_init();
    if (ret != ESP_OK) return ret;
    ble_hs_cfg.sync_cb = omm_ble_on_sync;
    ble_svc_gap_init();
    ble_svc_gatt_init();
    ble_svc_gap_device_name_set(OMM_BLE_DEV_NAME);
    if (ble_gatts_count_cfg(s_gatt_svcs) != 0) return ESP_FAIL;
    if (ble_gatts_add_svcs(s_gatt_svcs) != 0) return ESP_FAIL;
    s_initialized = true;
    nimble_port_freertos_init(omm_ble_host_task);
    return ESP_OK;
#else
    ESP_LOGI(TAG, "Initializing CoEx-Free Dual-Engine UART Bridge to U6 ESP32-PICO-V3-02 (TX=%d RX=%d @ %d Bd)...",
             OMM_PIN_BT_UART_TX, OMM_PIN_BT_UART_RX, OMM_BT_UART_BAUD);
    uart_config_t bt_uart_cfg = {
        .baud_rate = OMM_BT_UART_BAUD,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    esp_err_t ret = uart_param_config(OMM_BT_COPROC_UART_PORT, &bt_uart_cfg);
    if (ret != ESP_OK) return ret;
    ret = uart_set_pin(OMM_BT_COPROC_UART_PORT, OMM_PIN_BT_UART_TX, OMM_PIN_BT_UART_RX,
                       UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    if (ret != ESP_OK) return ret;
    ret = uart_driver_install(OMM_BT_COPROC_UART_PORT, 512, 512, 0, NULL, 0);
    if (ret != ESP_OK) return ret;

    s_initialized = true;
    xTaskCreate(omm_bt_coproc_rx_task, "omm_bt_bridge", 3072, NULL, 4, NULL);
    // Announce initial LE Audio / GATT config to U6 Co-Processor
    omm_bt_send_frame(OMM_BT_MSG_GATT_NOTIFY, OMM_CHAR_UUID_LE_AUDIO_LC3,
                      &s_le_audio_cfg, sizeof(s_le_audio_cfg));
    return ESP_OK;
#endif
}

bool omm_ble_is_connected(void) {
    return s_connected;
}

esp_err_t omm_ble_notify_telemetry(const OmmBleTelemetry_t *telemetry) {
    if (!telemetry) return ESP_ERR_INVALID_ARG;
    memcpy(&s_last_telemetry, telemetry, sizeof(OmmBleTelemetry_t));
    if (!s_initialized || !s_connected) return ESP_OK;

#if defined(CONFIG_BT_ENABLED) && defined(CONFIG_BT_NIMBLE_ENABLED)
    if (s_conn_handle == BLE_HS_CONN_HANDLE_NONE || s_val_handle_telem == 0) return ESP_OK;
    struct os_mbuf *om = ble_hs_mbuf_from_flat(telemetry, sizeof(OmmBleTelemetry_t));
    if (!om) return ESP_ERR_NO_MEM;
    return (ble_gatts_notify_custom(s_conn_handle, s_val_handle_telem, om) == 0) ? ESP_OK : ESP_FAIL;
#else
    return omm_bt_send_frame(OMM_BT_MSG_GATT_NOTIFY, OMM_CHAR_UUID_TELEMETRY,
                             telemetry, sizeof(OmmBleTelemetry_t));
#endif
}

esp_err_t omm_ble_notify_state(uint16_t char_uuid, uint8_t value) {
    if (char_uuid == OMM_CHAR_UUID_PTT) s_cached_ptt = value;
    else if (char_uuid == OMM_CHAR_UUID_MESH_MODE) s_cached_mesh_mode = value;
    else if (char_uuid == OMM_CHAR_UUID_CHANNEL) s_cached_channel = value;
    else if (char_uuid == OMM_CHAR_UUID_VOLUME) s_cached_volume = value;

    if (!s_initialized || !s_connected) return ESP_OK;

#if defined(CONFIG_BT_ENABLED) && defined(CONFIG_BT_NIMBLE_ENABLED)
    uint16_t handle = 0;
    if (char_uuid == OMM_CHAR_UUID_PTT) handle = s_val_handle_ptt;
    else if (char_uuid == OMM_CHAR_UUID_MESH_MODE) handle = s_val_handle_mode;
    else if (char_uuid == OMM_CHAR_UUID_CHANNEL) handle = s_val_handle_chan;
    else if (char_uuid == OMM_CHAR_UUID_VOLUME) handle = s_val_handle_vol;
    if (s_conn_handle == BLE_HS_CONN_HANDLE_NONE || handle == 0) return ESP_OK;
    struct os_mbuf *om = ble_hs_mbuf_from_flat(&value, sizeof(value));
    if (!om) return ESP_ERR_NO_MEM;
    return (ble_gatts_notify_custom(s_conn_handle, handle, om) == 0) ? ESP_OK : ESP_FAIL;
#else
    return omm_bt_send_frame(OMM_BT_MSG_GATT_NOTIFY, char_uuid, &value, sizeof(value));
#endif
}
