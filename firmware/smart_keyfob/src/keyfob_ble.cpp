#include "keyfob_ble.h"
#include "keyfob_config.h"
#include "sx1262_lora.h"

#include <stdio.h>
#include <string.h>
#include "esp_log.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "host/ble_hs.h"
#include "host/util/util.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"

static const char* TAG = "KeyfobBle";

// =============================================================================
// GATT Service & Characteristic UUIDs (Aligned with PCBA 01 Central Box)
//   Battery Service:       0x180F / Battery Level 0x2A19 (Read + Notify)
//   OMB Security Service:  23d113ef-5f78-2315-deef-121200a00000
//     Chr ...0001 (R/N):   Keyfob Status & Button Events [armed, btn, long, batt%]
//     Chr ...0002 (W/WNR): Remote Control [cmd, param] (0x20 Arm/Disarm, 0x21 Pager, 0x22 Ack)
//     Chr ...0003 (W):     18-Byte LoRa CH3 Home Key Provision (OmbHomeKeyProvision_t)
//     Chr ...0004 (W):     18-Byte LoRa CH3 Paired Bike Key [key_id_le16, key_16b]
// =============================================================================
static const ble_uuid16_t gatt_svc_battery_uuid = BLE_UUID16_INIT(0x180F);
static const ble_uuid16_t gatt_chr_battery_level_uuid = BLE_UUID16_INIT(0x2A19);

static const ble_uuid128_t gatt_svc_omb_keyfob_uuid =
    BLE_UUID128_INIT(0x00, 0x00, 0xA0, 0x00, 0x12, 0x12, 0xEF, 0xDE,
                     0x15, 0x23, 0x78, 0x5F, 0xEF, 0x13, 0xD1, 0x23);

static const ble_uuid128_t gatt_chr_status_uuid =
    BLE_UUID128_INIT(0x01, 0x00, 0xA0, 0x00, 0x12, 0x12, 0xEF, 0xDE,
                     0x15, 0x23, 0x78, 0x5F, 0xEF, 0x13, 0xD1, 0x23);

static const ble_uuid128_t gatt_chr_control_uuid =
    BLE_UUID128_INIT(0x02, 0x00, 0xA0, 0x00, 0x12, 0x12, 0xEF, 0xDE,
                     0x15, 0x23, 0x78, 0x5F, 0xEF, 0x13, 0xD1, 0x23);

static const ble_uuid128_t gatt_chr_lora_home_prov_uuid =
    BLE_UUID128_INIT(0x03, 0x00, 0xA0, 0x00, 0x12, 0x12, 0xEF, 0xDE,
                     0x15, 0x23, 0x78, 0x5F, 0xEF, 0x13, 0xD1, 0x23);

static const ble_uuid128_t gatt_chr_lora_bike_key_uuid =
    BLE_UUID128_INIT(0x04, 0x00, 0xA0, 0x00, 0x12, 0x12, 0xEF, 0xDE,
                     0x15, 0x23, 0x78, 0x5F, 0xEF, 0x13, 0xD1, 0x23);

static uint16_t s_chr_batt_handle = 0;
static uint16_t s_chr_status_handle = 0;

static int gatt_chr_access_batt_level(uint16_t conn_handle, uint16_t attr_handle,
                                      struct ble_gatt_access_ctxt* ctxt, void* arg) {
    (void)conn_handle;
    (void)attr_handle;
    (void)arg;
    if (ctxt->op == BLE_GATT_ACCESS_OP_READ_CHR) {
        uint8_t pct = KeyfobBle::instance().get_battery_level();
        int rc = os_mbuf_append(ctxt->om, &pct, sizeof(pct));
        return (rc == 0) ? 0 : BLE_ATT_ERR_INSUFFICIENT_RES;
    }
    return BLE_ATT_ERR_UNLIKELY;
}

static int gatt_chr_access_status(uint16_t conn_handle, uint16_t attr_handle,
                                  struct ble_gatt_access_ctxt* ctxt, void* arg) {
    (void)conn_handle;
    (void)attr_handle;
    (void)arg;
    if (ctxt->op == BLE_GATT_ACCESS_OP_READ_CHR) {
        uint8_t status[4] = {};
        KeyfobBle::instance().get_status_snapshot(status);
        int rc = os_mbuf_append(ctxt->om, status, sizeof(status));
        return (rc == 0) ? 0 : BLE_ATT_ERR_INSUFFICIENT_RES;
    }
    return BLE_ATT_ERR_UNLIKELY;
}

static int gatt_chr_access_control(uint16_t conn_handle, uint16_t attr_handle,
                                   struct ble_gatt_access_ctxt* ctxt, void* arg) {
    (void)conn_handle;
    (void)attr_handle;
    (void)arg;
    if (ctxt->op != BLE_GATT_ACCESS_OP_WRITE_CHR) {
        return BLE_ATT_ERR_UNLIKELY;
    }

    uint8_t buf[16] = {};
    uint16_t rx_len = 0;
    int rc = ble_hs_mbuf_to_flat(ctxt->om, buf, sizeof(buf), &rx_len);
    if (rc != 0 || rx_len < 1) {
        return BLE_ATT_ERR_INVALID_ATTR_VALUE_LEN;
    }

    uint8_t cmd = buf[0];
    uint8_t param = (rx_len >= 2) ? buf[1] : 0;
    ESP_LOGI(TAG, "BLE Control Write: cmd=0x%02X param=0x%02X (len=%u)", cmd, param, (unsigned)rx_len);
    KeyfobBle::instance().handle_remote_command(cmd, param);
    return 0;
}

static int gatt_chr_access_lora_home_provision(uint16_t conn_handle, uint16_t attr_handle,
                                               struct ble_gatt_access_ctxt* ctxt, void* arg) {
    (void)conn_handle;
    (void)attr_handle;
    (void)arg;
    if (ctxt->op != BLE_GATT_ACCESS_OP_WRITE_CHR) {
        return BLE_ATT_ERR_UNLIKELY;
    }

    OmbHomeKeyProvision_t prov = {};
    uint16_t rx_len = 0;
    int rc = ble_hs_mbuf_to_flat(ctxt->om, &prov, sizeof(prov), &rx_len);
    if (rc != 0 || rx_len != sizeof(OmbHomeKeyProvision_t)) {
        ESP_LOGW(TAG, "LORA_HOME_KEY_PROVISION invalid len=%u (expected %u)",
                 (unsigned)rx_len, (unsigned)sizeof(OmbHomeKeyProvision_t));
        return BLE_ATT_ERR_INVALID_ATTR_VALUE_LEN;
    }

    bool ok = Sx1262LoRa::instance().provision_home_key(prov);
    ESP_LOGI(TAG, "BLE GATT 18-Byte LoRa CH3 Home Key provisioned: key_id=0x%04X ok=%d",
             (unsigned)prov.key_id, ok ? 1 : 0);
    return ok ? 0 : BLE_ATT_ERR_UNLIKELY;
}

static int gatt_chr_access_lora_bike_key(uint16_t conn_handle, uint16_t attr_handle,
                                         struct ble_gatt_access_ctxt* ctxt, void* arg) {
    (void)conn_handle;
    (void)attr_handle;
    (void)arg;
    if (ctxt->op != BLE_GATT_ACCESS_OP_WRITE_CHR) {
        return BLE_ATT_ERR_UNLIKELY;
    }

    uint8_t buf[18] = {};
    uint16_t rx_len = 0;
    int rc = ble_hs_mbuf_to_flat(ctxt->om, buf, sizeof(buf), &rx_len);
    if (rc != 0 || rx_len != sizeof(buf)) {
        ESP_LOGW(TAG, "LORA_BIKE_KEY invalid len=%u (expected 18)", (unsigned)rx_len);
        return BLE_ATT_ERR_INVALID_ATTR_VALUE_LEN;
    }

    uint16_t key_id = static_cast<uint16_t>(buf[0]) | (static_cast<uint16_t>(buf[1]) << 8);
    bool ok = Sx1262LoRa::instance().set_paired_bike_key(key_id, &buf[2]);
    ESP_LOGI(TAG, "BLE GATT 18-Byte LoRa CH3 Paired Bike Key stored: key_id=0x%04X ok=%d",
             (unsigned)key_id, ok ? 1 : 0);
    return ok ? 0 : BLE_ATT_ERR_UNLIKELY;
}

static const struct ble_gatt_svc_def s_gatt_svr_svcs[] = {
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = &gatt_svc_battery_uuid.u,
        .characteristics = (struct ble_gatt_chr_def[]) {
            {
                .uuid = &gatt_chr_battery_level_uuid.u,
                .access_cb = gatt_chr_access_batt_level,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &s_chr_batt_handle,
            },
            { 0 }
        },
    },
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = &gatt_svc_omb_keyfob_uuid.u,
        .characteristics = (struct ble_gatt_chr_def[]) {
            {
                .uuid = &gatt_chr_status_uuid.u,
                .access_cb = gatt_chr_access_status,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &s_chr_status_handle,
            },
            {
                .uuid = &gatt_chr_control_uuid.u,
                .access_cb = gatt_chr_access_control,
                .flags = BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_WRITE_NO_RSP,
            },
            {
                .uuid = &gatt_chr_lora_home_prov_uuid.u,
                .access_cb = gatt_chr_access_lora_home_provision,
                .flags = BLE_GATT_CHR_F_WRITE,
            },
            {
                .uuid = &gatt_chr_lora_bike_key_uuid.u,
                .access_cb = gatt_chr_access_lora_bike_key,
                .flags = BLE_GATT_CHR_F_WRITE,
            },
            { 0 }
        },
    },
    { 0 }
};

static int keyfob_gap_event(struct ble_gap_event* event, void* arg) {
    (void)arg;
    switch (event->type) {
        case BLE_GAP_EVENT_CONNECT:
            if (event->connect.status == 0) {
                KeyfobBle::instance().handle_connect(event->connect.conn_handle);
            } else {
                ESP_LOGW(TAG, "BLE Connect failed (status=%d) -> restarting advertising",
                         event->connect.status);
                KeyfobBle::instance().handle_disconnect();
            }
            break;

        case BLE_GAP_EVENT_DISCONNECT:
            ESP_LOGI(TAG, "BLE Client disconnected (reason=%d)", event->disconnect.reason);
            KeyfobBle::instance().handle_disconnect();
            break;

        case BLE_GAP_EVENT_ADV_COMPLETE:
            if (!KeyfobBle::instance().is_connected()) {
                KeyfobBle::instance().start_advertising();
            }
            break;

        default:
            break;
    }
    return 0;
}

static void keyfob_ble_on_reset(int reason) {
    ESP_LOGW(TAG, "NimBLE host reset (reason=%d)", reason);
}

static void keyfob_ble_on_sync(void) {
    int rc = ble_hs_util_ensure_addr(0);
    if (rc != 0) {
        ESP_LOGW(TAG, "ble_hs_util_ensure_addr rc=%d", rc);
    }
    uint8_t own_addr_type = BLE_OWN_ADDR_PUBLIC;
    rc = ble_hs_id_infer_auto(0, &own_addr_type);
    if (rc != 0) {
        own_addr_type = BLE_OWN_ADDR_PUBLIC;
    }
    KeyfobBle::instance().handle_host_sync(own_addr_type);
}

static void keyfob_ble_host_task(void* param) {
    (void)param;
    ESP_LOGI(TAG, "NimBLE Host Task running on ESP32-C3FH4");
    nimble_port_run();
    nimble_port_freertos_deinit();
}

KeyfobBle& KeyfobBle::instance() {
    static KeyfobBle s_instance;
    return s_instance;
}

KeyfobBle::KeyfobBle()
    : m_initialized(false),
      m_synced(false),
      m_adv_wanted(false),
      m_connected(false),
      m_is_armed(false),
      m_battery_pct(100),
      m_last_btn_id(0),
      m_last_btn_long(false),
      m_own_addr_type(BLE_OWN_ADDR_PUBLIC),
      m_conn_handle(BLE_HS_CONN_HANDLE_NONE),
      m_cmd_cb(nullptr) {}

bool KeyfobBle::init() {
    if (m_initialized) return true;

    ESP_LOGI(TAG, "Initializing NimBLE GATT Server for ESP32-C3FH4 Smart Keyfob...");
    esp_err_t ret = nimble_port_init();
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "nimble_port_init failed: %s", esp_err_to_name(ret));
        return false;
    }

    ble_hs_cfg.reset_cb = keyfob_ble_on_reset;
    ble_hs_cfg.sync_cb = keyfob_ble_on_sync;

    ble_svc_gap_init();
    ble_svc_gatt_init();

    ble_svc_gap_device_name_set("OMB-KEYFOB");

    int rc = ble_gatts_count_cfg(s_gatt_svr_svcs);
    if (rc != 0) {
        ESP_LOGE(TAG, "ble_gatts_count_cfg failed (rc=%d)", rc);
        return false;
    }
    rc = ble_gatts_add_svcs(s_gatt_svr_svcs);
    if (rc != 0) {
        ESP_LOGE(TAG, "ble_gatts_add_svcs failed (rc=%d)", rc);
        return false;
    }

    m_initialized = true;
    m_adv_wanted = true;
    nimble_port_freertos_init(keyfob_ble_host_task);
    ESP_LOGI(TAG, "NimBLE GATT services registered (Battery 0x180F + OMB Security & LoRa Provisioning)");
    return true;
}

void KeyfobBle::handle_host_sync(uint8_t own_addr_type) {
    m_own_addr_type = own_addr_type;
    m_synced = true;
    ESP_LOGI(TAG, "NimBLE synced (addr_type=%u) -> starting advertising 'OMB-KEYFOB'", (unsigned)own_addr_type);
    if (m_adv_wanted && !m_connected) {
        start_advertising_internal();
    }
}

void KeyfobBle::handle_connect(uint16_t conn_handle) {
    m_conn_handle = conn_handle;
    m_connected = true;
    ESP_LOGI(TAG, "BLE Client connected (conn_handle=%u)", (unsigned)conn_handle);
}

void KeyfobBle::handle_disconnect() {
    m_conn_handle = BLE_HS_CONN_HANDLE_NONE;
    m_connected = false;
    if (m_adv_wanted && m_synced) {
        start_advertising_internal();
    }
}

void KeyfobBle::handle_remote_command(uint8_t cmd, uint8_t param) {
    if (m_cmd_cb != nullptr) {
        m_cmd_cb(cmd, param);
    }
}

void KeyfobBle::get_status_snapshot(uint8_t out_4b[4]) const {
    out_4b[0] = m_is_armed ? 1 : 0;
    out_4b[1] = m_last_btn_id;
    out_4b[2] = m_last_btn_long ? 1 : 0;
    out_4b[3] = m_battery_pct;
}

void KeyfobBle::start_advertising_internal() {
    if (!m_initialized || !m_synced || m_connected) return;

    struct ble_hs_adv_fields fields = {};
    fields.flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP;
    const char* name = ble_svc_gap_device_name();
    fields.name = reinterpret_cast<const uint8_t*>(name);
    fields.name_len = static_cast<uint8_t>(strlen(name));
    fields.name_is_complete = 1;
    int rc = ble_gap_adv_set_fields(&fields);
    if (rc != 0) {
        ESP_LOGW(TAG, "ble_gap_adv_set_fields failed (rc=%d)", rc);
        return;
    }

    // Put 128-bit OMB Security Service UUID in scan response to stay well under 31-byte ADV limit
    struct ble_hs_adv_fields rsp_fields = {};
    rsp_fields.uuids128 = &gatt_svc_omb_keyfob_uuid;
    rsp_fields.num_uuids128 = 1;
    rsp_fields.uuids128_is_complete = 1;
    ble_gap_adv_rsp_set_fields(&rsp_fields);

    struct ble_gap_adv_params adv_params = {};
    adv_params.conn_mode = BLE_GAP_CONN_MODE_UND;
    adv_params.disc_mode = BLE_GAP_DISC_MODE_GEN;
    adv_params.itvl_min = 160; // 100 ms (battery-conscious keyfob advertising)
    adv_params.itvl_max = 240; // 150 ms

    rc = ble_gap_adv_start(m_own_addr_type, nullptr, BLE_HS_FOREVER,
                           &adv_params, keyfob_gap_event, nullptr);
    if (rc != 0 && rc != BLE_HS_EALREADY) {
        ESP_LOGW(TAG, "ble_gap_adv_start failed (rc=%d)", rc);
    }
}

void KeyfobBle::start_advertising() {
    m_adv_wanted = true;
    start_advertising_internal();
}

void KeyfobBle::stop_advertising() {
    m_adv_wanted = false;
    if (!m_initialized || !m_synced) return;
    ble_gap_adv_stop();
}

bool KeyfobBle::is_connected() const {
    return m_connected;
}

void KeyfobBle::set_remote_command_callback(keyfob_remote_cmd_cb_t cb) {
    m_cmd_cb = cb;
}

void KeyfobBle::push_status_notification() {
    if (!m_connected || m_conn_handle == BLE_HS_CONN_HANDLE_NONE || s_chr_status_handle == 0) {
        return;
    }
    uint8_t status[4] = {};
    get_status_snapshot(status);
    struct os_mbuf* om = ble_hs_mbuf_from_flat(status, sizeof(status));
    if (om != nullptr) {
        ble_gatts_notify_custom(m_conn_handle, s_chr_status_handle, om);
    }
}

void KeyfobBle::notify_button_event(uint8_t button_id, bool long_press) {
    m_last_btn_id = button_id;
    m_last_btn_long = long_press;
    if (!m_connected) return;
    ESP_LOGI(TAG, "BLE Notify Button Event: ID=%u LongPress=%s",
             (unsigned)button_id, long_press ? "YES" : "NO");
    push_status_notification();
}

void KeyfobBle::notify_battery_level(uint8_t battery_pct) {
    if (battery_pct > 100) battery_pct = 100;
    m_battery_pct = battery_pct;
    if (!m_connected || m_conn_handle == BLE_HS_CONN_HANDLE_NONE || s_chr_batt_handle == 0) {
        return;
    }
    struct os_mbuf* om = ble_hs_mbuf_from_flat(&m_battery_pct, sizeof(m_battery_pct));
    if (om != nullptr) {
        ble_gatts_notify_custom(m_conn_handle, s_chr_batt_handle, om);
    }
}

void KeyfobBle::notify_alarm_state(bool is_armed) {
    m_is_armed = is_armed;
    if (!m_connected) return;
    ESP_LOGI(TAG, "BLE Notify Alarm State: %s", is_armed ? "ARMED" : "DISARMED");
    push_status_notification();
}

void KeyfobBle::update() {
    // NimBLE host executes asynchronously in its dedicated FreeRTOS task;
    // ensure advertising recovers cleanly if disconnected while wanted.
    if (m_initialized && m_synced && m_adv_wanted && !m_connected && !ble_gap_adv_active()) {
        start_advertising_internal();
    }
}
