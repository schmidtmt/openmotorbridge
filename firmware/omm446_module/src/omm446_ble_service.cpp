#include "omm446_ble_service.h"

#include <stdio.h>
#include <string.h>
#include "esp_log.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "host/ble_hs.h"
#include "host/util/util.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"

static const char *TAG = "OMM446_BLE";

// =============================================================================
// OMM 446 MHz PMR/DMR NimBLE GATT Server (PCBA 10, ESP32-C6)
//   Primary Service: 0xFE46 (OMM446_BLE_SERVICE_UUID)
//     0x0001: PTT (R/W/N)
//     0x0002: Mode Analog/DMR (R/W/N)
//     0x0003: Channel 1..16 (R/W/N)
//     0x0004: CTCSS Subtone 0..38 (R/W)
//     0x0005: DMR Color Code 1..16 (R/W)
//     0x0006: Squelch 1..8 (R/W)
//     0x0007: RF Power 0.2W/0.5W (R/W/N)
//     0x0008: Telemetry Packed Struct (R/N)
// =============================================================================
static const ble_uuid16_t s_svc_omm446_uuid    = BLE_UUID16_INIT(OMM446_BLE_SERVICE_UUID);
static const ble_uuid16_t s_chr_ptt_uuid       = BLE_UUID16_INIT(OMM446_CHAR_UUID_PTT);
static const ble_uuid16_t s_chr_mode_uuid      = BLE_UUID16_INIT(OMM446_CHAR_UUID_MODE);
static const ble_uuid16_t s_chr_chan_uuid      = BLE_UUID16_INIT(OMM446_CHAR_UUID_CHANNEL);
static const ble_uuid16_t s_chr_ctcss_uuid     = BLE_UUID16_INIT(OMM446_CHAR_UUID_CTCSS);
static const ble_uuid16_t s_chr_cc_uuid        = BLE_UUID16_INIT(OMM446_CHAR_UUID_DMR_COLOR_CODE);
static const ble_uuid16_t s_chr_squelch_uuid   = BLE_UUID16_INIT(OMM446_CHAR_UUID_SQUELCH);
static const ble_uuid16_t s_chr_power_uuid     = BLE_UUID16_INIT(OMM446_CHAR_UUID_POWER_LEVEL);
static const ble_uuid16_t s_chr_telem_uuid     = BLE_UUID16_INIT(OMM446_CHAR_UUID_TELEMETRY);

static bool s_initialized = false;
static bool s_synced = false;
static bool s_connected = false;
static uint8_t s_own_addr_type = BLE_OWN_ADDR_PUBLIC;
static uint16_t s_conn_handle = BLE_HS_CONN_HANDLE_NONE;

static uint16_t s_val_handle_ptt   = 0;
static uint16_t s_val_handle_mode  = 0;
static uint16_t s_val_handle_chan  = 0;
static uint16_t s_val_handle_power = 0;
static uint16_t s_val_handle_telem = 0;

static omm446_ble_cmd_cb_t s_cmd_cb = NULL;
static Omm446BleTelemetry_t s_last_telemetry = {};
static uint8_t s_cached_ptt   = 0;
static uint8_t s_cached_mode  = 0;
static uint8_t s_cached_chan  = 8;
static uint8_t s_cached_ctcss = 0;
static uint8_t s_cached_cc    = 1;
static uint8_t s_cached_sql   = 3;
static uint8_t s_cached_pwr   = 0;

static void omm446_start_advertising(void);

static int omm446_gatt_access_cb(uint16_t conn_handle, uint16_t attr_handle,
                                 struct ble_gatt_access_ctxt *ctxt, void *arg) {
    (void)conn_handle;
    (void)attr_handle;
    (void)arg;

    uint16_t uuid16 = ble_uuid_u16(ctxt->chr->uuid);

    if (ctxt->op == BLE_GATT_ACCESS_OP_READ_CHR) {
        const void *src = NULL;
        uint16_t len = 1;
        switch (uuid16) {
            case OMM446_CHAR_UUID_PTT:            src = &s_cached_ptt; break;
            case OMM446_CHAR_UUID_MODE:           src = &s_cached_mode; break;
            case OMM446_CHAR_UUID_CHANNEL:        src = &s_cached_chan; break;
            case OMM446_CHAR_UUID_CTCSS:          src = &s_cached_ctcss; break;
            case OMM446_CHAR_UUID_DMR_COLOR_CODE: src = &s_cached_cc; break;
            case OMM446_CHAR_UUID_SQUELCH:        src = &s_cached_sql; break;
            case OMM446_CHAR_UUID_POWER_LEVEL:    src = &s_cached_pwr; break;
            case OMM446_CHAR_UUID_TELEMETRY:
                src = &s_last_telemetry;
                len = sizeof(Omm446BleTelemetry_t);
                break;
            default:
                return BLE_ATT_ERR_ATTR_NOT_FOUND;
        }
        int rc = os_mbuf_append(ctxt->om, src, len);
        return (rc == 0) ? 0 : BLE_ATT_ERR_INSUFFICIENT_RES;
    }

    if (ctxt->op == BLE_GATT_ACCESS_OP_WRITE_CHR) {
        uint8_t buf[16] = {};
        uint16_t rx_len = 0;
        int rc = ble_hs_mbuf_to_flat(ctxt->om, buf, sizeof(buf), &rx_len);
        if (rc != 0 || rx_len < 1) {
            return BLE_ATT_ERR_INVALID_ATTR_VALUE_LEN;
        }

        switch (uuid16) {
            case OMM446_CHAR_UUID_PTT:            s_cached_ptt   = buf[0]; break;
            case OMM446_CHAR_UUID_MODE:           s_cached_mode  = buf[0]; break;
            case OMM446_CHAR_UUID_CHANNEL:        s_cached_chan  = buf[0]; break;
            case OMM446_CHAR_UUID_CTCSS:          s_cached_ctcss = buf[0]; break;
            case OMM446_CHAR_UUID_DMR_COLOR_CODE: s_cached_cc    = buf[0]; break;
            case OMM446_CHAR_UUID_SQUELCH:        s_cached_sql   = buf[0]; break;
            case OMM446_CHAR_UUID_POWER_LEVEL:    s_cached_pwr   = buf[0]; break;
            default:
                return BLE_ATT_ERR_WRITE_NOT_PERMITTED;
        }

        if (s_cmd_cb != NULL) {
            s_cmd_cb(uuid16, buf, rx_len);
        }
        return 0;
    }

    return BLE_ATT_ERR_UNLIKELY;
}

static const struct ble_gatt_svc_def s_gatt_svcs[] = {
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = &s_svc_omm446_uuid.u,
        .characteristics = (struct ble_gatt_chr_def[]) {
            {
                .uuid = &s_chr_ptt_uuid.u,
                .access_cb = omm446_gatt_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_WRITE_NO_RSP | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &s_val_handle_ptt,
            },
            {
                .uuid = &s_chr_mode_uuid.u,
                .access_cb = omm446_gatt_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &s_val_handle_mode,
            },
            {
                .uuid = &s_chr_chan_uuid.u,
                .access_cb = omm446_gatt_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &s_val_handle_chan,
            },
            {
                .uuid = &s_chr_ctcss_uuid.u,
                .access_cb = omm446_gatt_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE,
            },
            {
                .uuid = &s_chr_cc_uuid.u,
                .access_cb = omm446_gatt_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE,
            },
            {
                .uuid = &s_chr_squelch_uuid.u,
                .access_cb = omm446_gatt_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE,
            },
            {
                .uuid = &s_chr_power_uuid.u,
                .access_cb = omm446_gatt_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &s_val_handle_power,
            },
            {
                .uuid = &s_chr_telem_uuid.u,
                .access_cb = omm446_gatt_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &s_val_handle_telem,
            },
            { 0 }
        },
    },
    { 0 }
};

static int omm446_gap_event(struct ble_gap_event *event, void *arg) {
    (void)arg;
    switch (event->type) {
        case BLE_GAP_EVENT_CONNECT:
            if (event->connect.status == 0) {
                s_conn_handle = event->connect.conn_handle;
                s_connected = true;
                ESP_LOGI(TAG, "BLE Central connected (conn_handle=%u)", (unsigned)s_conn_handle);
            } else {
                s_conn_handle = BLE_HS_CONN_HANDLE_NONE;
                s_connected = false;
                omm446_start_advertising();
            }
            break;

        case BLE_GAP_EVENT_DISCONNECT:
            ESP_LOGI(TAG, "BLE Central disconnected (reason=%d) -> restarting advertising",
                     event->disconnect.reason);
            s_conn_handle = BLE_HS_CONN_HANDLE_NONE;
            s_connected = false;
            omm446_start_advertising();
            break;

        case BLE_GAP_EVENT_ADV_COMPLETE:
            if (!s_connected) {
                omm446_start_advertising();
            }
            break;

        default:
            break;
    }
    return 0;
}

static void omm446_start_advertising(void) {
    if (!s_initialized || !s_synced || s_connected) return;

    struct ble_hs_adv_fields fields = {};
    fields.flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP;
    const char *name = ble_svc_gap_device_name();
    fields.name = reinterpret_cast<const uint8_t *>(name);
    fields.name_len = static_cast<uint8_t>(strlen(name));
    fields.name_is_complete = 1;
    fields.uuids16 = &s_svc_omm446_uuid;
    fields.num_uuids16 = 1;
    fields.uuids16_is_complete = 1;
    ble_gap_adv_set_fields(&fields);

    struct ble_gap_adv_params adv_params = {};
    adv_params.conn_mode = BLE_GAP_CONN_MODE_UND;
    adv_params.disc_mode = BLE_GAP_DISC_MODE_GEN;
    adv_params.itvl_min = 160;
    adv_params.itvl_max = 240;

    int rc = ble_gap_adv_start(s_own_addr_type, NULL, BLE_HS_FOREVER,
                               &adv_params, omm446_gap_event, NULL);
    if (rc != 0 && rc != BLE_HS_EALREADY) {
        ESP_LOGW(TAG, "ble_gap_adv_start failed (rc=%d)", rc);
    }
}

static void omm446_ble_on_reset(int reason) {
    ESP_LOGW(TAG, "NimBLE host reset (reason=%d)", reason);
}

static void omm446_ble_on_sync(void) {
    ble_hs_util_ensure_addr(0);
    if (ble_hs_id_infer_auto(0, &s_own_addr_type) != 0) {
        s_own_addr_type = BLE_OWN_ADDR_PUBLIC;
    }
    s_synced = true;
    ESP_LOGI(TAG, "NimBLE synced -> advertising '%s' (Service 0x%04X)",
             OMM446_BLE_DEV_NAME, (unsigned)OMM446_BLE_SERVICE_UUID);
    omm446_start_advertising();
}

static void omm446_ble_host_task(void *param) {
    (void)param;
    nimble_port_run();
    nimble_port_freertos_deinit();
}

esp_err_t omm446_ble_service_init(omm446_ble_cmd_cb_t cmd_cb) {
    if (s_initialized) return ESP_OK;

    ESP_LOGI(TAG, "Initializing OMM 446 MHz NimBLE 5.3 GATT Server (Service 0x%04X)...",
             (unsigned)OMM446_BLE_SERVICE_UUID);
    s_cmd_cb = cmd_cb;
    s_connected = false;
    s_conn_handle = BLE_HS_CONN_HANDLE_NONE;

    esp_err_t ret = nimble_port_init();
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "nimble_port_init failed: %s", esp_err_to_name(ret));
        return ret;
    }

    ble_hs_cfg.reset_cb = omm446_ble_on_reset;
    ble_hs_cfg.sync_cb = omm446_ble_on_sync;

    ble_svc_gap_init();
    ble_svc_gatt_init();
    ble_svc_gap_device_name_set(OMM446_BLE_DEV_NAME);

    int rc = ble_gatts_count_cfg(s_gatt_svcs);
    if (rc != 0) {
        ESP_LOGE(TAG, "ble_gatts_count_cfg failed (rc=%d)", rc);
        return ESP_FAIL;
    }
    rc = ble_gatts_add_svcs(s_gatt_svcs);
    if (rc != 0) {
        ESP_LOGE(TAG, "ble_gatts_add_svcs failed (rc=%d)", rc);
        return ESP_FAIL;
    }

    s_initialized = true;
    nimble_port_freertos_init(omm446_ble_host_task);
    return ESP_OK;
}

static esp_err_t omm446_notify_bytes(uint16_t val_handle, const void *data, size_t len) {
    if (!s_connected || s_conn_handle == BLE_HS_CONN_HANDLE_NONE || val_handle == 0) {
        return ESP_OK;
    }
    struct os_mbuf *om = ble_hs_mbuf_from_flat(data, static_cast<uint16_t>(len));
    if (!om) return ESP_ERR_NO_MEM;
    int rc = ble_gatts_notify_custom(s_conn_handle, val_handle, om);
    return (rc == 0) ? ESP_OK : ESP_FAIL;
}

esp_err_t omm446_ble_notify_telemetry(const Omm446BleTelemetry_t *telem) {
    if (!telem) return ESP_ERR_INVALID_ARG;
    memcpy(&s_last_telemetry, telem, sizeof(Omm446BleTelemetry_t));
    s_cached_chan = telem->current_channel;
    s_cached_mode = telem->current_mode;
    s_cached_ptt  = telem->is_transmitting;
    return omm446_notify_bytes(s_val_handle_telem, telem, sizeof(Omm446BleTelemetry_t));
}

esp_err_t omm446_ble_notify_channel(uint8_t channel) {
    s_cached_chan = channel;
    return omm446_notify_bytes(s_val_handle_chan, &s_cached_chan, sizeof(s_cached_chan));
}

esp_err_t omm446_ble_notify_mode(uint8_t mode) {
    s_cached_mode = mode;
    return omm446_notify_bytes(s_val_handle_mode, &s_cached_mode, sizeof(s_cached_mode));
}

esp_err_t omm446_ble_notify_ptt(uint8_t ptt_state) {
    s_cached_ptt = ptt_state;
    return omm446_notify_bytes(s_val_handle_ptt, &s_cached_ptt, sizeof(s_cached_ptt));
}
