#include "ble_obd2_client.h"
#include "can_bus_manager.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "esp_log.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "host/ble_hs.h"
#include "host/ble_gap.h"
#include "host/ble_gatt.h"

static const char *TAG = "BLE_OBD2";

#define NVS_NS_OBD2 "omb_obd2"

// Standard vGate iCar Pro BLE 4.0 / ELM327 BLE 16-bit Service & Characteristics
static const ble_uuid16_t s_obd_svc_fff0_uuid  = BLE_UUID16_INIT(0xFFF0);
static const ble_uuid16_t s_obd_chr_notify_u16 = BLE_UUID16_INIT(0xFFF1);
static const ble_uuid16_t s_obd_chr_write_u16  = BLE_UUID16_INIT(0xFFF2);

// OBDLink CX / Nordic UART Service (NUS) 128-bit UUID
static const ble_uuid128_t s_obd_svc_nus_uuid =
    BLE_UUID128_INIT(0x9E, 0xCA, 0xDC, 0x24, 0x0E, 0xE5, 0xA9, 0xE0, 0x93, 0xF3, 0xA3, 0xB5, 0x01, 0x00, 0x40, 0x6E);

static BleObd2State_t s_obd = {};
static uint16_t s_conn_handle = BLE_HS_CONN_HANDLE_NONE;
static uint16_t s_chr_write_handle = 0;
static uint16_t s_chr_notify_handle = 0;
static bool s_connecting = false;
static bool s_elm_initialized = false;
static uint8_t s_poll_step = 0;

static char s_rx_line[96];
static size_t s_rx_len = 0;

static int obd_gap_event(struct ble_gap_event *event, void *arg);

static bool parse_hex_byte(const char *p, uint8_t *out) {
    unsigned int v = 0;
    if (sscanf(p, "%2x", &v) == 1) {
        *out = (uint8_t)v;
        return true;
    }
    return false;
}

static void parse_elm327_line(const char *line) {
    if (!line || !line[0]) return;
    // Strip spaces to normalize both "41 0D 50" and "410D50"
    char compact[64];
    size_t j = 0;
    for (size_t i = 0; line[i] && j < sizeof(compact) - 1; i++) {
        char c = line[i];
        if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')) {
            compact[j++] = c;
        }
    }
    compact[j] = '\0';

    if (j < 6 || strncasecmp(compact, "41", 2) != 0) return;

    uint8_t pid = 0, a = 0, b = 0;
    if (!parse_hex_byte(compact + 2, &pid) || !parse_hex_byte(compact + 4, &a)) return;
    bool has_b = (j >= 8) && parse_hex_byte(compact + 6, &b);

    switch (pid) {
        case 0x0D: // Vehicle Speed (km/h)
            s_obd.speed_kmh = (float)a;
            s_obd.rx_pid_count++;
            break;
        case 0x0C: // Engine RPM = ((A*256)+B)/4
            if (has_b) {
                s_obd.engine_rpm = (float)(((uint16_t)a << 8) | b) * 0.25f;
                s_obd.rx_pid_count++;
            }
            break;
        case 0x05: // Coolant Temperature = A - 40 C
            s_obd.coolant_temp_c = (float)((int)a - 40);
            s_obd.rx_pid_count++;
            break;
        case 0x2F: // Fuel Tank Level (%) = A * 100 / 255
            s_obd.fuel_level_pct = ((float)a * 100.0f) / 255.0f;
            s_obd.rx_pid_count++;
            break;
        default:
            return;
    }

    can_bus_update_ble_obd2_telemetry(s_obd.speed_kmh, s_obd.engine_rpm,
                                      s_obd.coolant_temp_c, s_obd.fuel_level_pct);
}

static void obd_send_cmd(const char *cmd) {
    if (s_conn_handle == BLE_HS_CONN_HANDLE_NONE || s_chr_write_handle == 0 || !cmd) return;
    ble_gattc_write_flat(s_conn_handle, s_chr_write_handle, cmd, (uint16_t)strlen(cmd), NULL, NULL);
}

static int obd_chr_disc_cb(uint16_t conn_handle, const struct ble_gatt_error *error,
                           const struct ble_gatt_chr *chr, void *arg) {
    (void)arg;
    if (error->status == 0 && chr) {
        if (ble_uuid_cmp(&chr->uuid.u, &s_obd_chr_write_u16.u) == 0 ||
            (chr->properties & (BLE_GATT_CHR_PROP_WRITE | BLE_GATT_CHR_PROP_WRITE_NO_RSP))) {
            if (s_chr_write_handle == 0) s_chr_write_handle = chr->val_handle;
        }
        if (ble_uuid_cmp(&chr->uuid.u, &s_obd_chr_notify_u16.u) == 0 ||
            (chr->properties & BLE_GATT_CHR_PROP_NOTIFY)) {
            if (s_chr_notify_handle == 0) {
                s_chr_notify_handle = chr->val_handle;
                uint8_t cccd[2] = { 0x01, 0x00 };
                ble_gattc_write_flat(conn_handle, chr->val_handle + 1, cccd, sizeof(cccd), NULL, NULL);
            }
        }
    } else if (error->status == BLE_HS_EDONE) {
        if (s_chr_write_handle != 0) {
            s_obd.connected = true;
            s_elm_initialized = false;
            ESP_LOGI(TAG, "BLE OBD2 GATT ready (write=0x%04X, notify=0x%04X) -> initializing ELM327...",
                     s_chr_write_handle, s_chr_notify_handle);
            obd_send_cmd("ATZ\r");
        }
    }
    return 0;
}

static int obd_svc_disc_cb(uint16_t conn_handle, const struct ble_gatt_error *error,
                           const struct ble_gatt_svc *svc, void *arg) {
    (void)arg;
    if (error->status == 0 && svc) {
        ble_gattc_disc_all_chrs(conn_handle, svc->start_handle, svc->end_handle, obd_chr_disc_cb, NULL);
    }
    return 0;
}

static int obd_gap_event(struct ble_gap_event *event, void *arg) {
    (void)arg;
    switch (event->type) {
        case BLE_GAP_EVENT_DISC: {
            if (!s_obd.enabled || s_connecting || s_conn_handle != BLE_HS_CONN_HANDLE_NONE) return 0;
            struct ble_hs_adv_fields fields;
            if (ble_hs_adv_parse_fields(&fields, event->disc.data, event->disc.length_data) != 0) return 0;

            bool is_obd = false;
            if (fields.name && fields.name_len >= 4) {
                char nm[32] = {};
                size_t n = (fields.name_len < sizeof(nm) - 1) ? fields.name_len : sizeof(nm) - 1;
                memcpy(nm, fields.name, n);
                if (strstr(nm, "OBD") || strstr(nm, "vLinker") || strstr(nm, "V-LINK") || strstr(nm, "IOS-Vlink")) {
                    is_obd = true;
                }
            }
            for (int i = 0; i < fields.num_uuids16 && !is_obd; i++) {
                if (fields.uuids16[i].value == 0xFFF0) is_obd = true;
            }
            if (is_obd) {
                s_connecting = true;
                ble_gap_disc_cancel();
                int rc = ble_gap_connect(BLE_OWN_ADDR_PUBLIC, &event->disc.addr, 10000, NULL, obd_gap_event, NULL);
                if (rc != 0) s_connecting = false;
            }
            break;
        }
        case BLE_GAP_EVENT_CONNECT:
            s_connecting = false;
            if (event->connect.status == 0) {
                s_conn_handle = event->connect.conn_handle;
                s_chr_write_handle = 0;
                s_chr_notify_handle = 0;
                ble_gattc_disc_svc_by_uuid(s_conn_handle, &s_obd_svc_fff0_uuid.u, obd_svc_disc_cb, NULL);
                ble_gattc_disc_svc_by_uuid(s_conn_handle, &s_obd_svc_nus_uuid.u, obd_svc_disc_cb, NULL);
            }
            break;
        case BLE_GAP_EVENT_DISCONNECT:
            if (event->disconnect.conn.conn_handle == s_conn_handle) {
                s_conn_handle = BLE_HS_CONN_HANDLE_NONE;
                s_chr_write_handle = 0;
                s_chr_notify_handle = 0;
                s_obd.connected = false;
                s_elm_initialized = false;
                ESP_LOGW(TAG, "BLE OBD2 dongle disconnected.");
            }
            break;
        case BLE_GAP_EVENT_NOTIFY_RX:
            if (event->notify_rx.conn_handle == s_conn_handle) {
                uint8_t buf[64];
                uint16_t len = OS_MBUF_PKTLEN(event->notify_rx.om);
                if (len > sizeof(buf)) len = sizeof(buf);
                os_mbuf_copydata(event->notify_rx.om, 0, len, buf);
                for (uint16_t i = 0; i < len; i++) {
                    char ch = (char)buf[i];
                    if (ch == '\r' || ch == '\n' || ch == '>') {
                        if (s_rx_len > 0) {
                            s_rx_line[s_rx_len] = '\0';
                            parse_elm327_line(s_rx_line);
                            s_rx_len = 0;
                        }
                    } else if (s_rx_len < sizeof(s_rx_line) - 1) {
                        s_rx_line[s_rx_len++] = ch;
                    }
                }
            }
            break;
        default:
            break;
    }
    return 0;
}

esp_err_t ble_obd2_client_init(void) {
    memset(&s_obd, 0, sizeof(s_obd));
    nvs_handle_t nvs;
    if (nvs_open(NVS_NS_OBD2, NVS_READONLY, &nvs) == ESP_OK) {
        uint8_t en = 0;
        if (nvs_get_u8(nvs, "enabled", &en) == ESP_OK) {
            s_obd.enabled = (en != 0);
        }
        nvs_close(nvs);
    }
    ESP_LOGI(TAG, "Support-Van BLE OBD2 Client initialized (enabled=%d).", s_obd.enabled ? 1 : 0);
    return ESP_OK;
}

esp_err_t ble_obd2_set_enabled(bool enabled) {
    s_obd.enabled = enabled;
    nvs_handle_t nvs;
    if (nvs_open(NVS_NS_OBD2, NVS_READWRITE, &nvs) == ESP_OK) {
        nvs_set_u8(nvs, "enabled", enabled ? 1 : 0);
        nvs_commit(nvs);
        nvs_close(nvs);
    }
    if (!enabled && s_conn_handle != BLE_HS_CONN_HANDLE_NONE) {
        ble_gap_terminate(s_conn_handle, BLE_ERR_REM_USER_CONN_TERM);
    } else if (enabled && s_conn_handle == BLE_HS_CONN_HANDLE_NONE && !s_connecting) {
        struct ble_gap_disc_params params = {};
        params.passive = 0;
        params.itvl = BLE_GAP_SCAN_ITVL_MS(120);
        params.window = BLE_GAP_SCAN_WIN_MS(60);
        ble_gap_disc(BLE_OWN_ADDR_PUBLIC, 10000, &params, obd_gap_event, NULL);
    }
    ESP_LOGI(TAG, "Support-Van BLE OBD2 Client %s.", enabled ? "ENABLED" : "DISABLED");
    return ESP_OK;
}

void ble_obd2_client_tick_1s(void) {
    if (!s_obd.enabled) return;
    if (!s_obd.connected || s_conn_handle == BLE_HS_CONN_HANDLE_NONE) return;

    if (!s_elm_initialized) {
        s_elm_initialized = true;
        obd_send_cmd("ATE0\r");
        obd_send_cmd("ATL0\r");
        obd_send_cmd("ATSP0\r");
        return;
    }

    // Round-robin read-only SAE J1979 Mode 01 PIDs (1 Hz cycle)
    static const char *kPids[4] = { "010D\r", "010C\r", "0105\r", "012F\r" };
    obd_send_cmd(kPids[s_poll_step & 0x03u]);
    s_poll_step++;
}

BleObd2State_t ble_obd2_get_state(void) {
    return s_obd;
}
