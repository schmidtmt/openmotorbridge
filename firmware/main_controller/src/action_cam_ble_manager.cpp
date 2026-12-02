#include "action_cam_ble_manager.h"
#include "usb_vehicle_backbone.h"
#include "audio_dsp_pipeline.h"
#include <stdio.h>
#include <string.h>
#include "esp_log.h"
#include "esp_timer.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "host/ble_hs.h"
#include "host/ble_gap.h"
#include "host/ble_gatt.h"

static const char *TAG = "CAM_BLE_MASTER";
#define NVS_CAM_NAMESPACE "omb_cam"

// Official 16-bit BLE Service UUIDs for supported Action Cameras
static constexpr uint16_t UUID16_GOPRO    = 0xFEA6u;
static constexpr uint16_t UUID16_INSTA360 = 0xBE80u;
static constexpr uint16_t UUID16_DJI      = 0xFFF0u;

// GoPro Command Request Characteristic UUID: b5f90072-aa8d-11e3-9046-0002a5d5c51b
static const ble_uuid128_t UUID_GOPRO_CMD_REQ =
    BLE_UUID128_INIT(0x1b, 0xc5, 0xd5, 0xa5, 0x02, 0x00, 0x46, 0x90, 0xe3, 0x11, 0x8d, 0xaa, 0x72, 0x00, 0xf9, 0xb5);
// GoPro Query Response (Notify) Characteristic UUID: b5f90077-aa8d-11e3-9046-0002a5d5c51b
static const ble_uuid128_t UUID_GOPRO_QUERY_RSP =
    BLE_UUID128_INIT(0x1b, 0xc5, 0xd5, 0xa5, 0x02, 0x00, 0x46, 0x90, 0xe3, 0x11, 0x8d, 0xaa, 0x77, 0x00, 0xf9, 0xb5);
// GoPro Query Request (Write) Characteristic UUID: b5f90076-aa8d-11e3-9046-0002a5d5c51b
static const ble_uuid128_t UUID_GOPRO_QUERY_REQ =
    BLE_UUID128_INIT(0x1b, 0xc5, 0xd5, 0xa5, 0x02, 0x00, 0x46, 0x90, 0xe3, 0x11, 0x8d, 0xaa, 0x76, 0x00, 0xf9, 0xb5);

static CentralCamAndBeaconStatus_t s_cam_status = {
    .connected = false,
    .recording = false,
    .brand = CAM_BRAND_NONE,
    .battery_pct = 0,
    .remaining_min = 0,
    .hilight_tags_count = 0,
    .autoconnect_enabled = true,
    .fuel_stop_filter_enabled = true,
    .camera_name = "Unpaired",
    .camera_mac = {0},
    .find_my_beacon_active = false,
    .aux_light_mode = 2
};

static uint16_t s_cam_conn_handle       = BLE_HS_CONN_HANDLE_NONE;
static uint16_t s_cam_svc_start_hdl     = 0;
static uint16_t s_cam_svc_end_hdl       = 0;
static uint16_t s_cam_cmd_val_handle    = 0;
static uint16_t s_cam_query_val_handle  = 0;
static uint16_t s_cam_notify_val_handle = 0;
static uint8_t  s_cam_addr_type         = BLE_ADDR_PUBLIC;
static uint32_t s_last_auto_tag_ms      = 0;
static uint32_t s_kl15_off_since_ms     = 0;

static const char* brand_to_str(ActionCamBrand_t brand) {
    switch (brand) {
        case CAM_BRAND_GOPRO:    return "GoPro (0xFEA6)";
        case CAM_BRAND_INSTA360: return "Insta360 (0xBE80)";
        case CAM_BRAND_DJI:      return "DJI Osmo (0xFFF0)";
        default:                 return "None";
    }
}

static uint16_t brand_to_svc_uuid16(ActionCamBrand_t brand) {
    switch (brand) {
        case CAM_BRAND_GOPRO:    return UUID16_GOPRO;
        case CAM_BRAND_INSTA360: return UUID16_INSTA360;
        case CAM_BRAND_DJI:      return UUID16_DJI;
        default:                 return UUID16_GOPRO;
    }
}

// =============================================================================
// NimBLE GATT Client Discovery & Write Callbacks
// =============================================================================
static int cam_on_gatt_write(uint16_t conn_handle, const struct ble_gatt_error *error,
                             struct ble_gatt_attr *attr, void *arg) {
    (void)conn_handle; (void)attr; (void)arg;
    if (error && error->status != 0) {
        ESP_LOGW(TAG, "Action-Cam GATT write failed (status=%d)", error->status);
    }
    return 0;
}

static int cam_on_dsc_disc(uint16_t conn_handle, const struct ble_gatt_error *error,
                           uint16_t chr_val_handle, const struct ble_gatt_dsc *dsc, void *arg) {
    (void)chr_val_handle; (void)arg;
    if (error && error->status == 0 && dsc) {
        if (ble_uuid_u16(&dsc->uuid.u) == BLE_GATT_DSC_CLT_CFG_UUID16) {
            uint8_t cccd_enable[2] = { 0x01, 0x00 };
            ble_gattc_write_flat(conn_handle, dsc->handle, cccd_enable, sizeof(cccd_enable),
                                 cam_on_gatt_write, nullptr);
            // For GoPro: register for status notifications (0x0A=encoding, 0x46=battery%, 0x23=remaining_sec)
            if (s_cam_status.brand == CAM_BRAND_GOPRO && s_cam_query_val_handle != 0) {
                static const uint8_t gopro_reg_status[5] = { 0x04, 0x53, 0x0A, 0x46, 0x23 };
                ble_gattc_write_flat(conn_handle, s_cam_query_val_handle, gopro_reg_status,
                                     sizeof(gopro_reg_status), cam_on_gatt_write, nullptr);
            }
            ESP_LOGI(TAG, "Action-Cam GATT status notifications subscribed (cccd=0x%04X)", dsc->handle);
        }
    }
    return 0;
}

static int cam_on_chr_disc(uint16_t conn_handle, const struct ble_gatt_error *error,
                           const struct ble_gatt_chr *chr, void *arg) {
    (void)arg;
    if (error && error->status == 0 && chr) {
        if (s_cam_status.brand == CAM_BRAND_GOPRO) {
            if (ble_uuid_cmp(&chr->uuid.u, &UUID_GOPRO_CMD_REQ.u) == 0) {
                s_cam_cmd_val_handle = chr->val_handle;
            } else if (ble_uuid_cmp(&chr->uuid.u, &UUID_GOPRO_QUERY_REQ.u) == 0) {
                s_cam_query_val_handle = chr->val_handle;
            } else if (ble_uuid_cmp(&chr->uuid.u, &UUID_GOPRO_QUERY_RSP.u) == 0) {
                s_cam_notify_val_handle = chr->val_handle;
            }
        } else {
            if (s_cam_cmd_val_handle == 0 && (chr->properties & (BLE_GATT_CHR_PROP_WRITE | BLE_GATT_CHR_PROP_WRITE_NO_RSP))) {
                s_cam_cmd_val_handle = chr->val_handle;
            }
            if (s_cam_notify_val_handle == 0 && (chr->properties & BLE_GATT_CHR_PROP_NOTIFY)) {
                s_cam_notify_val_handle = chr->val_handle;
            }
        }
    } else if (error && error->status == BLE_HS_EDONE) {
        ESP_LOGI(TAG, "Action-Cam GATT discovery complete (cmd=0x%04X, notify=0x%04X)",
                 s_cam_cmd_val_handle, s_cam_notify_val_handle);
        if (s_cam_notify_val_handle != 0 && s_cam_svc_end_hdl >= s_cam_notify_val_handle) {
            ble_gattc_disc_all_dscs(conn_handle, s_cam_notify_val_handle, s_cam_svc_end_hdl,
                                    cam_on_dsc_disc, nullptr);
        }
    }
    return 0;
}

static int cam_on_svc_disc(uint16_t conn_handle, const struct ble_gatt_error *error,
                           const struct ble_gatt_svc *service, void *arg) {
    (void)arg;
    if (error && error->status == 0 && service) {
        s_cam_svc_start_hdl = service->start_handle;
        s_cam_svc_end_hdl   = service->end_handle;
    } else if (error && error->status == BLE_HS_EDONE && s_cam_svc_start_hdl != 0) {
        ble_gattc_disc_all_chrs(conn_handle, s_cam_svc_start_hdl, s_cam_svc_end_hdl, cam_on_chr_disc, nullptr);
    }
    return 0;
}

static int cam_gap_event_cb(struct ble_gap_event *event, void *arg);

static esp_err_t cam_connect_paired(void) {
    if (s_cam_status.brand == CAM_BRAND_NONE || s_cam_conn_handle != BLE_HS_CONN_HANDLE_NONE) {
        return ESP_ERR_INVALID_STATE;
    }
    ble_addr_t peer = {};
    peer.type = s_cam_addr_type;
    memcpy(peer.val, s_cam_status.camera_mac, 6);

    int rc = ble_gap_connect(BLE_OWN_ADDR_PUBLIC, &peer, 10000, nullptr, cam_gap_event_cb, nullptr);
    if (rc != 0) {
        ESP_LOGW(TAG, "ble_gap_connect to Action-Cam failed (rc=%d)", rc);
        return ESP_FAIL;
    }
    return ESP_OK;
}

static int cam_gap_event_cb(struct ble_gap_event *event, void *arg) {
    (void)arg;
    switch (event->type) {
        case BLE_GAP_EVENT_DISC: {
            struct ble_hs_adv_fields fields = {};
            if (ble_hs_adv_parse_fields(&fields, event->disc.data, event->disc.length_data) == 0) {
                ActionCamBrand_t detected = CAM_BRAND_NONE;
                for (int i = 0; i < fields.num_uuids16; i++) {
                    uint16_t u16 = fields.uuids16[i].value;
                    if (u16 == UUID16_GOPRO)         detected = CAM_BRAND_GOPRO;
                    else if (u16 == UUID16_INSTA360) detected = CAM_BRAND_INSTA360;
                    else if (u16 == UUID16_DJI)      detected = CAM_BRAND_DJI;
                }
                if (detected != CAM_BRAND_NONE) {
                    char name_buf[32] = "ActionCam-BLE";
                    if (fields.name && fields.name_len > 0) {
                        size_t n = (fields.name_len < sizeof(name_buf) - 1) ? fields.name_len : (sizeof(name_buf) - 1);
                        memcpy(name_buf, fields.name, n);
                        name_buf[n] = '\0';
                    }
                    s_cam_addr_type = event->disc.addr.type;
                    ble_gap_disc_cancel();
                    action_cam_pair(event->disc.addr.val, static_cast<uint8_t>(detected), name_buf);
                    cam_connect_paired();
                }
            }
            break;
        }
        case BLE_GAP_EVENT_CONNECT:
            if (event->connect.status == 0) {
                s_cam_conn_handle = event->connect.conn_handle;
                s_cam_status.connected = true;
                s_cam_svc_start_hdl     = 0;
                s_cam_svc_end_hdl       = 0;
                s_cam_cmd_val_handle    = 0;
                s_cam_query_val_handle  = 0;
                s_cam_notify_val_handle = 0;
                ble_uuid16_t svc_uuid = BLE_UUID16_INIT(brand_to_svc_uuid16(s_cam_status.brand));
                ble_gattc_disc_svc_by_uuid(s_cam_conn_handle, &svc_uuid.u, cam_on_svc_disc, nullptr);
                ESP_LOGI(TAG, "Action-Cam BLE connected (handle=%u, brand=%s)",
                         s_cam_conn_handle, brand_to_str(s_cam_status.brand));
            } else {
                s_cam_status.connected = false;
                s_cam_conn_handle = BLE_HS_CONN_HANDLE_NONE;
            }
            break;

        case BLE_GAP_EVENT_NOTIFY_RX: {
            if (event->notify_rx.conn_handle != s_cam_conn_handle || !event->notify_rx.om) break;
            uint8_t buf[64];
            uint16_t len = OS_MBUF_PKTLEN(event->notify_rx.om);
            if (len > sizeof(buf)) len = sizeof(buf);
            if (os_mbuf_copydata(event->notify_rx.om, 0, len, buf) == 0 && len >= 3) {
                // Parse Open GoPro Query Status Response TLVs (header: [len, query_id=0x53/0x93, status=0x00, TLVs...])
                if (s_cam_status.brand == CAM_BRAND_GOPRO && len >= 5 && (buf[1] == 0x53 || buf[1] == 0x93) && buf[2] == 0x00) {
                    size_t pos = 3;
                    while (pos + 2 <= len) {
                        uint8_t sid = buf[pos++];
                        uint8_t slen = buf[pos++];
                        if (pos + slen > len) break;
                        if (sid == 0x0A && slen >= 1) {
                            s_cam_status.recording = (buf[pos] != 0);
                        } else if (sid == 0x46 && slen >= 1) {
                            s_cam_status.battery_pct = buf[pos];
                        } else if (sid == 0x23 && slen >= 4) {
                            uint32_t rem_s = ((uint32_t)buf[pos] << 24) | ((uint32_t)buf[pos + 1] << 16) |
                                             ((uint32_t)buf[pos + 2] << 8) | buf[pos + 3];
                            s_cam_status.remaining_min = (uint16_t)(rem_s / 60u);
                        }
                        pos += slen;
                    }
                }
            }
            break;
        }

        case BLE_GAP_EVENT_DISCONNECT:
            s_cam_status.connected  = false;
            s_cam_status.recording  = false;
            s_cam_conn_handle       = BLE_HS_CONN_HANDLE_NONE;
            s_cam_cmd_val_handle    = 0;
            s_cam_query_val_handle  = 0;
            s_cam_notify_val_handle = 0;
            ESP_LOGW(TAG, "Action-Cam BLE disconnected (reason=%d)", event->disconnect.reason);
            break;

        default:
            break;
    }
    return 0;
}

static esp_err_t cam_write_gatt_cmd(const uint8_t *payload, size_t len) {
    if (!payload || len == 0) return ESP_ERR_INVALID_ARG;
    if (s_cam_conn_handle == BLE_HS_CONN_HANDLE_NONE || s_cam_cmd_val_handle == 0) {
        if (s_cam_status.brand != CAM_BRAND_NONE && s_cam_status.autoconnect_enabled) {
            cam_connect_paired();
        }
        return ESP_ERR_INVALID_STATE;
    }
    int rc = ble_gattc_write_flat(s_cam_conn_handle, s_cam_cmd_val_handle,
                                  payload, static_cast<uint16_t>(len),
                                  cam_on_gatt_write, nullptr);
    return (rc == 0) ? ESP_OK : ESP_FAIL;
}

// =============================================================================
// Public Action-Cam Manager API
// =============================================================================
esp_err_t action_cam_ble_manager_init(void) {
    ESP_LOGI(TAG, "Initializing Central Box NimBLE Action-Cam GATT Client...");

    nvs_handle_t nvs_h;
    if (nvs_open(NVS_CAM_NAMESPACE, NVS_READONLY, &nvs_h) == ESP_OK) {
        uint8_t brand = 0;
        if (nvs_get_u8(nvs_h, "brand", &brand) == ESP_OK && brand > 0) {
            s_cam_status.brand = (ActionCamBrand_t)brand;
            size_t mac_len = 6;
            nvs_get_blob(nvs_h, "mac", s_cam_status.camera_mac, &mac_len);
            size_t name_len = sizeof(s_cam_status.camera_name);
            nvs_get_str(nvs_h, "name", s_cam_status.camera_name, &name_len);
            // Honest link state: connected becomes true ONLY on real BLE_GAP_EVENT_CONNECT
            s_cam_status.connected = false;
            ESP_LOGI(TAG, "Restored paired Action-Cam from NVS: %s [%s]",
                     s_cam_status.camera_name, brand_to_str(s_cam_status.brand));
        }
        uint8_t auto_conn = 1, fuel_flt = 1;
        if (nvs_get_u8(nvs_h, "autoconn", &auto_conn) == ESP_OK) s_cam_status.autoconnect_enabled = (auto_conn != 0);
        if (nvs_get_u8(nvs_h, "fuelflt", &fuel_flt) == ESP_OK) s_cam_status.fuel_stop_filter_enabled = (fuel_flt != 0);
        nvs_close(nvs_h);
    }

    return ESP_OK;
}

esp_err_t action_cam_toggle_rec(void) {
    bool target_rec = !s_cam_status.recording;
    uint8_t cmd_gopro[4] = { 0x03, 0x01, 0x01, target_rec ? (uint8_t)0x01 : (uint8_t)0x00 };
    esp_err_t err = cam_write_gatt_cmd(cmd_gopro, sizeof(cmd_gopro));
    if (err == ESP_OK) {
        s_cam_status.recording = target_rec;
        ESP_LOGI(TAG, "Action-Cam (%s) GATT Shutter written: %s",
                 brand_to_str(s_cam_status.brand), target_rec ? "START" : "STOP");
    }
    return err;
}

esp_err_t action_cam_trigger_hilight_tag(const char *reason_tag) {
    if (!reason_tag) reason_tag = "MANUAL";
    static const uint8_t cmd_hilight[2] = { 0x01, 0x18 };
    esp_err_t err = cam_write_gatt_cmd(cmd_hilight, sizeof(cmd_hilight));
    if (err == ESP_OK) {
        s_cam_status.hilight_tags_count++;
        ESP_LOGI(TAG, "Action-Cam HiLight Tag #%lu written via BLE GATT [%s]",
                 (unsigned long)s_cam_status.hilight_tags_count, reason_tag);
    }
    return err;
}

esp_err_t action_cam_start_scan(void) {
    struct ble_gap_disc_params disc_params = {};
    disc_params.passive = 0;
    disc_params.filter_duplicates = 1;
    int rc = ble_gap_disc(BLE_OWN_ADDR_PUBLIC, 10000, &disc_params, cam_gap_event_cb, nullptr);
    if (rc != 0) {
        ESP_LOGW(TAG, "Action-Cam BLE scan start failed (rc=%d)", rc);
        return ESP_FAIL;
    }
    ESP_LOGI(TAG, "Started 10s NimBLE Central Scan for GoPro (0xFEA6) / Insta360 (0xBE80) / DJI (0xFFF0)");
    return ESP_OK;
}

esp_err_t action_cam_pair(const uint8_t *mac, uint8_t brand, const char *name) {
    if (!mac) return ESP_ERR_INVALID_ARG;
    memcpy(s_cam_status.camera_mac, mac, 6);
    s_cam_status.brand = (ActionCamBrand_t)brand;
    snprintf(s_cam_status.camera_name, sizeof(s_cam_status.camera_name), "%s",
             (name && name[0]) ? name : "ActionCam-BLE");

    nvs_handle_t nvs_h;
    if (nvs_open(NVS_CAM_NAMESPACE, NVS_READWRITE, &nvs_h) == ESP_OK) {
        nvs_set_u8(nvs_h, "brand", brand);
        nvs_set_blob(nvs_h, "mac", mac, 6);
        nvs_set_str(nvs_h, "name", s_cam_status.camera_name);
        nvs_commit(nvs_h);
        nvs_close(nvs_h);
    }

    ESP_LOGI(TAG, "Paired Action-Cam '%s' (%s) saved to NVS; connecting...",
             s_cam_status.camera_name, brand_to_str(s_cam_status.brand));
    cam_connect_paired();
    return ESP_OK;
}

esp_err_t action_cam_unpair(void) {
    if (s_cam_conn_handle != BLE_HS_CONN_HANDLE_NONE) {
        ble_gap_terminate(s_cam_conn_handle, BLE_ERR_REM_USER_CONN_TERM);
    }
    s_cam_status.connected = false;
    s_cam_status.recording = false;
    s_cam_status.brand = CAM_BRAND_NONE;
    s_cam_cmd_val_handle = 0;
    snprintf(s_cam_status.camera_name, sizeof(s_cam_status.camera_name), "Unpaired");

    nvs_handle_t nvs_h;
    if (nvs_open(NVS_CAM_NAMESPACE, NVS_READWRITE, &nvs_h) == ESP_OK) {
        nvs_erase_all(nvs_h);
        nvs_commit(nvs_h);
        nvs_close(nvs_h);
    }
    ESP_LOGI(TAG, "Action-Cam unpaired and removed from NVS.");
    return ESP_OK;
}

void action_cam_set_autoconnect(bool enable) {
    s_cam_status.autoconnect_enabled = enable;
    nvs_handle_t nvs_h;
    if (nvs_open(NVS_CAM_NAMESPACE, NVS_READWRITE, &nvs_h) == ESP_OK) {
        nvs_set_u8(nvs_h, "autoconn", enable ? 1 : 0);
        nvs_commit(nvs_h);
        nvs_close(nvs_h);
    }
}

void action_cam_set_fuel_filter(bool enable) {
    s_cam_status.fuel_stop_filter_enabled = enable;
    nvs_handle_t nvs_h;
    if (nvs_open(NVS_CAM_NAMESPACE, NVS_READWRITE, &nvs_h) == ESP_OK) {
        nvs_set_u8(nvs_h, "fuelflt", enable ? 1 : 0);
        nvs_commit(nvs_h);
        nvs_close(nvs_h);
    }
}

void action_cam_update_tick(float speed_kmh, bool kl15_active, bool radar_urgent, bool ess_braking) {
    uint32_t now_ms = (uint32_t)(esp_timer_get_time() / 1000);

    if (kl15_active) {
        s_kl15_off_since_ms = 0;
        if (s_cam_status.brand != CAM_BRAND_NONE && !s_cam_status.connected && s_cam_status.autoconnect_enabled) {
            cam_connect_paired();
        }
        if (s_cam_status.connected && s_cam_status.autoconnect_enabled && !s_cam_status.recording && speed_kmh > 10.0f) {
            action_cam_toggle_rec();
        }
    } else {
        if (s_cam_status.recording) {
            if (s_kl15_off_since_ms == 0) s_kl15_off_since_ms = now_ms;
            uint32_t hold_limit_ms = s_cam_status.fuel_stop_filter_enabled ? 600000 : 5000;
            if (now_ms - s_kl15_off_since_ms >= hold_limit_ms) {
                action_cam_toggle_rec();
                static const uint8_t cmd_sleep[2] = { 0x01, 0x05 };
                cam_write_gatt_cmd(cmd_sleep, sizeof(cmd_sleep));
            }
        }
    }

    if (s_cam_status.recording && (radar_urgent || ess_braking)) {
        if (now_ms - s_last_auto_tag_ms > 10000) {
            s_last_auto_tag_ms = now_ms;
            action_cam_trigger_hilight_tag(ess_braking ? "AUTO_ESS_BRAKE" : "AUTO_RADAR_TTC");
        }
    }
}

esp_err_t front_node_usb_reboot_cp2aa_dongle(void) {
    return UsbVehicleBackbone::instance().send_power_cycle_cmd(USB_NODE_FRONT_NODE, 0x01, 2500);
}

esp_err_t front_node_usb_set_aux_light(uint8_t mode) {
    s_cam_status.aux_light_mode = mode;
    uint8_t cfg_payload[4] = { 0x02, mode, 0, 0 };
    return UsbVehicleBackbone::instance().send_packet(USB_NODE_FRONT_NODE, USB_CMD_CONFIG, cfg_payload, sizeof(cfg_payload));
}

void find_my_set_dual_beacon(bool enable) {
    s_cam_status.find_my_beacon_active = enable;
}

CentralCamAndBeaconStatus_t action_cam_get_status(void) {
    return s_cam_status;
}
