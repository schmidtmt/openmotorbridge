#include "ble_service_server.h"
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "host/ble_hs.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"
#include "audio_dsp_pipeline.h"
#include "uwb_cartridge_dispatcher.h"
#include "omm_flasher.h"
#include "action_cam_ble_manager.h"
#include "pairing_roaming_mgr.h"
#include "gnss_omm_bridge.h"
#include "tpms_ble_scanner.h"
#include "bluetooth_audio_manager.h"
#include "radar_processor.h"
#include "hardware_inventory.h"
#include "cJSON.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "group_split_rescue_engine.h"
#include "sx1262_lora_engine.h"
#include "can_bus_manager.h"
#include "power_sequencer.h"
#include "baro_weather_trend.h"
#include "gpx_sync_manager.h"
#include "adr_ekf_filter.h"
#include "ble_obd2_client.h"
#include "esp_timer.h"
#include "esp_mac.h"
#include "psa/crypto.h"

static const char *TAG = "BLE_SERVER";

// GATT Service & Characteristic UUIDs
// Main Service: 23d113ef-5f78-2315-deef-121200a00000
static const ble_uuid128_t gatt_svr_svc_omb_uuid =
    BLE_UUID128_INIT(0x00, 0x00, 0xA0, 0x00, 0x12, 0x12, 0xEF, 0xDE, 0x15, 0x23, 0x78, 0x5F, 0xEF, 0x13, 0xD1, 0x23);

// Telemetry Characteristic: 23d113ef-5f78-2315-deef-121200a00001
static const ble_uuid128_t gatt_svr_chr_telemetry_uuid =
    BLE_UUID128_INIT(0x01, 0x00, 0xA0, 0x00, 0x12, 0x12, 0xEF, 0xDE, 0x15, 0x23, 0x78, 0x5F, 0xEF, 0x13, 0xD1, 0x23);

// Control Characteristic: 23d113ef-5f78-2315-deef-121200a00002
static const ble_uuid128_t gatt_svr_chr_control_uuid =
    BLE_UUID128_INIT(0x02, 0x00, 0xA0, 0x00, 0x12, 0x12, 0xEF, 0xDE, 0x15, 0x23, 0x78, 0x5F, 0xEF, 0x13, 0xD1, 0x23);

// LoRa CH3 Home Key Provisioning Characteristic (18-Byte OmbHomeKeyProvision_t):
// 23d113ef-5f78-2315-deef-121200a00003 (Backend-agnostic Proxy-Peering / QR / PWA write)
static const ble_uuid128_t gatt_svr_chr_lora_provision_uuid =
    BLE_UUID128_INIT(0x03, 0x00, 0xA0, 0x00, 0x12, 0x12, 0xEF, 0xDE, 0x15, 0x23, 0x78, 0x5F, 0xEF, 0x13, 0xD1, 0x23);

// u-blox AssistNow Online UBX-MGA Ephemeris Injection Characteristic:
// 23d113ef-5f78-2315-deef-121200a00004 (Forwarded via USB Backbone 0x1E -> Front Node SAM-M10Q)
static const ble_uuid128_t gatt_svr_chr_agps_assist_uuid =
    BLE_UUID128_INIT(0x04, 0x00, 0xA0, 0x00, 0x12, 0x12, 0xEF, 0xDE, 0x15, 0x23, 0x78, 0x5F, 0xEF, 0x13, 0xD1, 0x23);

static uint16_t telemetry_val_handle = 0;
static uint16_t conn_handle_pwa = BLE_HS_CONN_HANDLE_NONE;

// =============================================================================
// Smart Docking Correlation & "Phone Left-Behind" State (Ch 01 §5.11 / REQ-35)
// =============================================================================
static SmartDockState_t s_dock = {
    .dock_power_active = false,
    .phone_ble_charging = false,
    .phone_battery_pct = 100,
    .phone_ble_rssi = -60,
    .device_tier = DOCK_DEV_NONE_OR_USB_STICK,
    .forget_phone_alert = false
};
static bool s_dock_ignition_on = false;

static void smart_dock_reevaluate(void) {
    if (!s_dock.dock_power_active) {
        s_dock.device_tier = DOCK_DEV_NONE_OR_USB_STICK;
        s_dock.forget_phone_alert = false;
        return;
    }
    if (s_dock.phone_ble_charging) {
        s_dock.device_tier = DOCK_DEV_RIDER_SMARTPHONE;
    } else {
        s_dock.device_tier = DOCK_DEV_GUEST_DEVICE;
    }

    // Ignition OFF + Rider Smartphone still docked + rider walking away (BLE drop or RSSI < -72 dBm)
    if (!s_dock_ignition_on && s_dock.device_tier == DOCK_DEV_RIDER_SMARTPHONE) {
        bool rider_walking_away = (conn_handle_pwa == BLE_HS_CONN_HANDLE_NONE) || (s_dock.phone_ble_rssi < -72);
        if (rider_walking_away && !s_dock.forget_phone_alert) {
            s_dock.forget_phone_alert = true;
            audio_trigger_local_chime(5u);
            smart_keyfob_send_test_alert();
            ESP_LOGW(TAG, "PHONE-FORGOTTEN ALERT: KL15=OFF, Rider phone still docked (RSSI=%d dBm)!",
                     (int)s_dock.phone_ble_rssi);
        }
    } else if (s_dock_ignition_on) {
        s_dock.forget_phone_alert = false;
    }
}

void ble_smart_dock_update_front_power(bool pd_or_qi_active, bool ignition_on) {
    s_dock.dock_power_active = pd_or_qi_active;
    s_dock_ignition_on = ignition_on;
    if (conn_handle_pwa != BLE_HS_CONN_HANDLE_NONE) {
        int8_t rssi = -60;
        if (ble_gap_conn_rssi(conn_handle_pwa, &rssi) == 0) {
            s_dock.phone_ble_rssi = rssi;
        }
    }
    smart_dock_reevaluate();
}

SmartDockState_t ble_smart_dock_get_state(void) {
    return s_dock;
}

// =============================================================================
// Apple Find My (FMNP) & Google Find My Device (FMDN) Dual-Beaconing (REQ-33)
// =============================================================================
#define NVS_NS_FINDMY "omb_findmy"
static uint8_t s_fmnp_pubkey[28] = {};
static uint8_t s_fmdn_idkey[32]  = {};
static bool    s_findmy_keys_loaded = false;
static bool    s_findmy_adv_active  = false;
static uint8_t s_findmy_slot_toggle = 0;

static void findmy_load_keys(void) {
    if (s_findmy_keys_loaded) return;
    // Deterministic device-unique default derived from factory MAC (overridable via GATT 0x3E)
    uint8_t mac[6] = {};
    esp_read_mac(mac, ESP_MAC_BT);
    for (size_t i = 0; i < sizeof(s_fmnp_pubkey); i++) s_fmnp_pubkey[i] = (uint8_t)(mac[i % 6] ^ (0x5A + i * 7));
    for (size_t i = 0; i < sizeof(s_fmdn_idkey); i++)  s_fmdn_idkey[i]  = (uint8_t)(mac[i % 6] ^ (0xA5 + i * 11));

    nvs_handle_t nvs;
    if (nvs_open(NVS_NS_FINDMY, NVS_READONLY, &nvs) == ESP_OK) {
        size_t l1 = sizeof(s_fmnp_pubkey);
        nvs_get_blob(nvs, "fmnp_pub", s_fmnp_pubkey, &l1);
        size_t l2 = sizeof(s_fmdn_idkey);
        nvs_get_blob(nvs, "fmdn_key", s_fmdn_idkey, &l2);
        nvs_close(nvs);
    }
    s_findmy_keys_loaded = true;
}

static void findmy_emit_next_slot(void) {
    findmy_load_keys();
    ble_gap_adv_stop();

    uint8_t raw_adv[31] = {};
    uint8_t raw_len = 0;

    if ((s_findmy_slot_toggle & 1u) == 0u) {
        // Slot A: Apple Find My (FMNP) Offline Finding 31-byte AD payload (Company ID 0x004C, Type 0x12, Len 0x19)
        raw_adv[0] = 0x1E; // Length = 30 bytes
        raw_adv[1] = 0xFF; // AD Type: Manufacturer Specific Data
        raw_adv[2] = 0x4C; // Apple Inc. LSB
        raw_adv[3] = 0x00; // Apple Inc. MSB
        raw_adv[4] = 0x12; // Offline Finding Type
        raw_adv[5] = 0x19; // Offline Finding Payload Length (25 bytes)
        raw_adv[6] = 0x00; // Status byte
        memcpy(&raw_adv[7], &s_fmnp_pubkey[6], 22); // Bytes 6..27 of 28-byte P-224 public key
        raw_adv[29] = (uint8_t)(s_fmnp_pubkey[0] >> 6); // First two bits hint
        raw_adv[30] = 0x00; // Hint byte
        raw_len = 31;
    } else {
        // Slot B: Google Find My Device Network (FMDN) Service Data 0xFEAA, Frame Type 0x40 + 20-byte rotating EID
        uint32_t epoch_slot = (uint32_t)((esp_timer_get_time() / 1000000ULL) / 1024ULL);
        uint8_t msg[8] = { 'F', 'M', 'D', 'N',
                           (uint8_t)(epoch_slot >> 24), (uint8_t)(epoch_slot >> 16),
                           (uint8_t)(epoch_slot >> 8),  (uint8_t)(epoch_slot) };
        uint8_t hmac_out[32] = {};
        size_t hmac_len = 0;

        psa_crypto_init();
        psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;
        psa_key_id_t kid = 0;
        psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_SIGN_MESSAGE);
        psa_set_key_algorithm(&attr, PSA_ALG_HMAC(PSA_ALG_SHA_256));
        psa_set_key_type(&attr, PSA_KEY_TYPE_HMAC);
        psa_set_key_bits(&attr, 256);
        if (psa_import_key(&attr, s_fmdn_idkey, sizeof(s_fmdn_idkey), &kid) == PSA_SUCCESS) {
            psa_mac_compute(kid, PSA_ALG_HMAC(PSA_ALG_SHA_256), msg, sizeof(msg), hmac_out, sizeof(hmac_out), &hmac_len);
            psa_destroy_key(kid);
        }

        raw_adv[0] = 0x02; raw_adv[1] = 0x01; raw_adv[2] = 0x06; // Flags: General Disc + BR/EDR Unsupported
        raw_adv[3] = 0x18; // Length = 24 bytes (UUID16 + FrameType + 20B EID + HashedFlags)
        raw_adv[4] = 0x16; // AD Type: Service Data - 16-bit UUID
        raw_adv[5] = 0xAA; // 0xFEAA LSB (Google FMDN)
        raw_adv[6] = 0xFE; // 0xFEAA MSB
        raw_adv[7] = 0x40; // FMDN Frame Type (20-byte EID)
        memcpy(&raw_adv[8], hmac_out, 20);
        raw_adv[28] = 0x00; // Hashed flags
        raw_len = 29;
    }

    s_findmy_slot_toggle++;
    if (ble_gap_adv_set_data(raw_adv, raw_len) == 0) {
        struct ble_gap_adv_params adv_params = {};
        adv_params.conn_mode = BLE_GAP_CONN_MODE_NON;
        adv_params.disc_mode = BLE_GAP_DISC_MODE_NON;
        adv_params.itvl_min = BLE_GAP_ADV_ITVL_MS(1000);
        adv_params.itvl_max = BLE_GAP_ADV_ITVL_MS(1500);
        ble_gap_adv_start(BLE_OWN_ADDR_PUBLIC, NULL, 1800, &adv_params, NULL, NULL);
        s_findmy_adv_active = true;
    }
}

static int gatt_svr_chr_access_lora_provision(uint16_t conn_handle, uint16_t attr_handle,
                                              struct ble_gatt_access_ctxt *ctxt, void *arg) {
    (void)conn_handle; (void)attr_handle; (void)arg;
    if (ctxt->op != BLE_GATT_ACCESS_OP_WRITE_CHR) {
        return BLE_ATT_ERR_REQ_NOT_SUPPORTED;
    }
    uint16_t len = OS_MBUF_PKTLEN(ctxt->om);
    if (len != sizeof(OmbHomeKeyProvision_t)) {
        ESP_LOGW(TAG, "LORA_HOME_KEY_PROVISION rejected: expected %u bytes, got %u",
                 (unsigned)sizeof(OmbHomeKeyProvision_t), (unsigned)len);
        return BLE_ATT_ERR_INVALID_ATTR_VALUE_LEN;
    }
    OmbHomeKeyProvision_t prov = {};
    os_mbuf_copydata(ctxt->om, 0, sizeof(prov), &prov);
    esp_err_t err = sx1262_lora_provision_home_key(&prov);
    memset(&prov, 0, sizeof(prov));
    return (err == ESP_OK) ? 0 : BLE_ATT_ERR_UNLIKELY;
}

static int gatt_svr_chr_access_agps_assist(uint16_t conn_handle, uint16_t attr_handle,
                                           struct ble_gatt_access_ctxt *ctxt, void *arg) {
    (void)conn_handle; (void)attr_handle; (void)arg;
    if (ctxt->op != BLE_GATT_ACCESS_OP_WRITE_CHR) {
        return BLE_ATT_ERR_REQ_NOT_SUPPORTED;
    }
    uint8_t ubx_buf[256] = {};
    uint16_t len = OS_MBUF_PKTLEN(ctxt->om);
    if (len == 0) return BLE_ATT_ERR_INVALID_ATTR_VALUE_LEN;
    if (len > sizeof(ubx_buf)) len = sizeof(ubx_buf);
    os_mbuf_copydata(ctxt->om, 0, len, ubx_buf);

    bool ok = UsbVehicleBackbone::instance().send_packet(
        USB_NODE_FRONT_NODE, USB_PKT_AGPS_MGA_CHUNK, ubx_buf, len);
    ESP_LOGD(TAG, "GATT AssistNow UBX-MGA chunk (%u B) forwarded to Front Node (ok=%d)",
             (unsigned)len, ok ? 1 : 0);
    return ok ? 0 : BLE_ATT_ERR_UNLIKELY;
}

static int gatt_svr_chr_access_omb(uint16_t conn_handle, uint16_t attr_handle,
                                   struct ble_gatt_access_ctxt *ctxt, void *arg) {
    if (ctxt->op == BLE_GATT_ACCESS_OP_WRITE_CHR) {
        static uint8_t cmd[512];
        memset(cmd, 0, sizeof(cmd));
        uint16_t len = OS_MBUF_PKTLEN(ctxt->om);
        if (len > sizeof(cmd)) len = sizeof(cmd);
        os_mbuf_copydata(ctxt->om, 0, len, cmd);

        ESP_LOGI(TAG, "GATT Control Command received: 0x%02X 0x%02X", cmd[0], cmd[1]);
        if (cmd[0] == 0x01) { // Change Audio Mode
            audio_set_operation_mode((AudioOperationMode)cmd[1]);
        } else if (cmd[0] == 0x02) { // Trigger Bay 1 Mesh Toggle
            uwb_cartridge_toggle_mesh(UWB_NODE_CARTRIDGE_BAY1);
        } else if (cmd[0] == 0x03) { // Trigger Bay 1 Channel Next
            uwb_cartridge_send_opcode(UWB_NODE_CARTRIDGE_BAY1, CARTRIDGE_OPCODE_CHANNEL_NEXT, 0);
        } else if (cmd[0] == 0x04) { // Trigger Bay 2 Channel Next
            uwb_cartridge_send_opcode(UWB_NODE_CARTRIDGE_BAY2, CARTRIDGE_OPCODE_CHANNEL_NEXT, 0);
        } else if (cmd[0] == 0x05) { // Trigger OEM Hands-Free Pairing (5s Hold via CARTRIDGE_OPCODE_PAIRING_BOOT 0x0B)
            uwb_cartridge_send_opcode(cmd[1] == 1 ? UWB_NODE_CARTRIDGE_BAY1 : UWB_NODE_CARTRIDGE_BAY2, CARTRIDGE_OPCODE_PAIRING_BOOT, 5000);
        } else if (cmd[0] == 0x06) { // Trigger Central USB-Bus DFU Firmware Push (cmd[1] = UsbNodeType, default OMM_MODULE_1)
            UsbNodeType dfu_target = (len >= 2 && cmd[1] > 0) ? (UsbNodeType)cmd[1] : USB_NODE_OMM_MODULE_1;
            usb_bus_dfu_flash_node_file(dfu_target, "/spiffs/node_update.bin");
        } else if (cmd[0] == 0x07) { // Trigger Bay Power Cycle / Boot
            uwb_cartridge_send_opcode(cmd[1] == 1 ? UWB_NODE_CARTRIDGE_BAY1 : UWB_NODE_CARTRIDGE_BAY2, CARTRIDGE_OPCODE_POWER_BOOT, 0);
        } else if (cmd[0] == 0x08) { // Trigger Bay 1 Group Mesh Toggle (3s Hold)
            uwb_cartridge_send_opcode(UWB_NODE_CARTRIDGE_BAY1, CARTRIDGE_OPCODE_OPEN_GROUP_SW, 3000);
        } else if (cmd[0] == 0x09) { // Smart Cartridge Opcode Dispatch (cmd[1] = port, cmd[2] = opcode)
            uwb_cartridge_send_opcode(cmd[1] == 1 ? UWB_NODE_CARTRIDGE_BAY1 : UWB_NODE_CARTRIDGE_BAY2, (UwbCartridgeOpcode)cmd[2], 0);
        } else if (cmd[0] == 0x0A) { // Set Pod Audio Routing Mode (cmd[1] = pod_id: 1/2/0xFF, cmd[2] = 0: Hi-Fi Wireless, 1: Zero-Delay Wired)
            UsbPodAudioRoutingCmdPkt audio_cmd = {};
            audio_cmd.pod_id = cmd[1];
            audio_cmd.audio_mode = cmd[2];
            UsbVehicleBackbone::instance().send_pod_audio_routing(audio_cmd);
            ESP_LOGI(TAG, "🎧 Set Pod %d Audio Routing Mode: %s -> Dispatched to Pod (PCBA 03)",
                     cmd[1], cmd[2] == 0 ? "Hi-Fi Wireless (FSC-BT802)" : "Zero-Delay Wired (ES8388)");
        } else if (cmd[0] == 0x0B) { // Hardware-Unbrick / Enter ROM DFU Bootloader (cmd[1] = UsbNodeType)
            UsbNodeType dfu_target = (len >= 2 && cmd[1] > 0) ? (UsbNodeType)cmd[1] : USB_NODE_FRONT_NODE;
            if (dfu_target == USB_NODE_REAR_RADAR) {
                radar_trigger_submcu_bootloader();
            }
            usb_bus_dfu_enter_rom_bootloader(dfu_target);
        } else if (cmd[0] == 0x10) { // Action-Cam (Central BLE Master): REC Start/Stop Toggle
            action_cam_toggle_rec();
        } else if (cmd[0] == 0x11) { // Action-Cam (Central BLE Master): HiLight Bookmark Tag
            action_cam_trigger_hilight_tag("PWA_MANUAL");
        } else if (cmd[0] == 0x12) { // Action-Cam: Start BLE Camera Scan
            action_cam_start_scan();
        } else if (cmd[0] == 0x13) { // Action-Cam: Pair Specific Camera
            if (len >= 8) {
                action_cam_pair(&cmd[1], cmd[7], (len > 8) ? reinterpret_cast<const char*>(&cmd[8]) : nullptr);
            }
        } else if (cmd[0] == 0x14) { // Action-Cam: Unpair Camera
            action_cam_unpair();
        } else if (cmd[0] == 0x15) { // Action-Cam: Set Autoconnect
            action_cam_set_autoconnect(cmd[1] != 0);
        } else if (cmd[0] == 0x16) { // Action-Cam: Set KL15 Fuel-Stop Filter
            action_cam_set_fuel_filter(cmd[1] != 0);
        } else if (cmd[0] == 0x17) { // Front Node (USB 2.0): 1-Click Ottocast / CarPlay Dongle Cold Reboot (TPS2051B)
            front_node_usb_reboot_cp2aa_dongle();
        } else if (cmd[0] == 0x18) { // Start 60s Pairing Window / Find-My Dual Beaconing
            pairing_mgr_start_pairing_window(60);
            find_my_set_dual_beacon(true);
        } else if (cmd[0] == 0x19) { // Clear Roaming / Pairing Slot
            ESP_LOGI(TAG, "USB Node / Roaming slot unbind requested.");
        } else if (cmd[0] == 0x20) { // Bike Alarm: Arm / Disarm
            bool arm = (cmd[1] != 0);
            sx1262_lora_set_bike_armed(arm);
            ESP_LOGI(TAG, "Bike Alarm Guard set: %s", arm ? "ARMED" : "DISARMED");
        } else if (cmd[0] == 0x21) { // Bike Alarm: Manual Trigger Test Alert
            omm_broadcast_bike_alarm(0x02, 0.0f, 0.0f); // 0x02 = IMU shock
        } else if (cmd[0] == 0x22) { // Front Node Aux Light Mode (Q2 TPS1H100 via USB)
            front_node_usb_set_aux_light(cmd[1]);
        } else if (cmd[0] == 0x23) { // Front Node Config Mode
            front_node_usb_set_aux_light(cmd[1]);
        } else if (cmd[0] == 0x24) { // Privacy Mute Enable/Disable
            audio_set_privacy_mute_config(cmd[1] != 0);
        } else if (cmd[0] == 0x25) { // Headset Scan Start
            ESP_LOGI(TAG, "GATT: Headset Scan requested (Role: %d)", cmd[1]);
            bt_audio_start_scan(cmd[1], 10);
        } else if (cmd[0] == 0x26) { // Headset Pair
            ESP_LOGI(TAG, "GATT: Headset Pair MAC requested");
            if (len > 7) {
                bt_audio_pair_device(cmd[1], &cmd[2]);
            }
        } else if (cmd[0] == 0x27) { // Headset Disconnect
            ESP_LOGI(TAG, "GATT: Headset Disconnect requested (Role: %d)", cmd[1]);
            bt_audio_disconnect(cmd[1]);
        } else if (cmd[0] == 0x28) { // TPMS Learn Sensor
            tpms_wheel_pos_t pos = (cmd[1] == 1) ? TPMS_WHEEL_REAR : TPMS_WHEEL_FRONT;
            tpms_ble_scanner_start_learn(pos);
        } else if (cmd[0] == 0x29) { // Radar Power Toggle (U12 TPS4H160-Q1 CH4)
            power_sequencer_set_radar_power(cmd[1] != 0);
            ESP_LOGI(TAG, "GATT: Radar Power set to %s", (cmd[1] != 0) ? "ACTIVE" : "STANDBY");
        } else if (cmd[0] == 0x2A) { // Radar Audio Alert & Test Flash
            radar_set_sound_alert_enabled(cmd[1] != 0);
            if (len >= 3 && cmd[2] > 0) {
                radar_trigger_test_alert((RadarThreatLevel_t)cmd[2]);
            }
            ESP_LOGI(TAG, "GATT: Radar Audio Alerts set to %s (Test: %d)", (cmd[1] != 0) ? "ENABLED" : "DISABLED", cmd[2]);
        } else if (cmd[0] == 0x2B) { // Smart-Keyfob: Pair & Key Exchange
            ESP_LOGI(TAG, "GATT: Smart-Keyfob Pair command received");
            if (len >= 7) {
                smart_keyfob_pair(&cmd[1], (len >= 23) ? &cmd[7] : nullptr);
            }
        } else if (cmd[0] == 0x2C) { // Smart-Keyfob: Trigger Test Alert (Haptic/Chime)
            ESP_LOGI(TAG, "GATT: Smart-Keyfob Test Alert requested");
            smart_keyfob_send_test_alert();
        } else if (cmd[0] == 0x2D) { // Smart-Keyfob: Set Buddy Mesh Relay
            ESP_LOGI(TAG, "GATT: Smart-Keyfob Buddy Relay set to %d", cmd[1]);
            smart_keyfob_set_buddy_relay(cmd[1] != 0);
        } else if (cmd[0] == 0x2E) { // Safety Lighting: ESS Emergency Stop Signal Config
            bool ess_enable = (cmd[1] != 0);
            float threshold_g = ((int8_t)cmd[2] < 0) ? ((int8_t)cmd[2] / 100.0f) : -0.60f;
            radar_set_ess_config(ess_enable, threshold_g);
            if (cmd[3] != 0) { // Bit/byte 3 = Test Strobe Trigger
                radar_trigger_ess_test();
            }
        } else if (cmd[0] == 0x2F) { // Safety Lighting: Front Aux Light Mode (Q2 TPS1H100 via USB)
            ESP_LOGI(TAG, "GATT: Front Aux Light Mode set to %d", cmd[1]);
            front_node_usb_set_aux_light(cmd[1]);
        } else if (cmd[0] == 0x30) { // Audio Studio: Port 1/2 Gains (signed dB)
            audio_set_port_gains((float)(int8_t)cmd[1], (float)(int8_t)cmd[2]);
        } else if (cmd[0] == 0x31) { // Audio Studio: Nav Ducking Override
            audio_set_nav_ducking(cmd[1] != 0);
        } else if (cmd[0] == 0x32) { // Audio Studio: Helmet Acoustic EQ Preset
            audio_set_helmet_eq_preset((HelmetEqPreset)cmd[1]);
        } else if (cmd[0] == 0x33) { // Audio Studio: Cross-Intercom Bridge (enable, attenuation dB)
            audio_set_cross_intercom_bridge(cmd[1] != 0, -(float)cmd[2]);
        } else if (cmd[0] == 0x34) { // Audio Studio: Pillion Private Cabin Whisper Mode
            audio_set_pillion_whisper_mode(cmd[1] != 0);
        } else if (cmd[0] == 0x35) { // Bluetooth Audio: AVRCP Headset Volume (role, pct)
            bt_audio_set_volume(cmd[1], cmd[2]);
        } else if (cmd[0] == 0x36) { // Bluetooth Audio: aptX Low-Latency vs HD Mode
            bt_audio_set_aptx_mode(cmd[1], cmd[2] != 0);
        } else if (cmd[0] == 0x37) { // Front-Node FSC-BT802 Speaker Mode & Radar Cruise Mode
            FscBt802OperatingMode mode = (cmd[1] == 1) ? BT802_MODE_BIKE_SPEAKER_SOURCE : BT802_MODE_HEADSET_SINK;
            bt_audio_request_front_speaker_mode(mode);
            radar_set_cruise_mode(mode == BT802_MODE_BIKE_SPEAKER_SOURCE);
        } else if (cmd[0] == 0x38) { // Manual TPS4H160-Q1 eFuse Branch Control (cmd[1]=branch 1..4, cmd[2]=on/off)
            bool en = (cmd[2] != 0);
            if (cmd[1] == 1)      power_sequencer_set_front_power(en);
            else if (cmd[1] == 2) power_sequencer_set_bay1_power(en);
            else if (cmd[1] == 3) power_sequencer_set_bay2_power(en);
            else if (cmd[1] == 4) power_sequencer_set_radar_power(en);
        } else if (cmd[0] == 0x3B) { // LoRa Keyfob Revocation (cmd[1..2] = little-endian key_id)
            if (len >= 3) {
                uint16_t kid = (uint16_t)cmd[1] | ((uint16_t)cmd[2] << 8);
                sx1262_lora_revoke_fob(kid);
            }
        } else if (cmd[0] == 0x3C) { // Emergency eCall Broadcast on CH1 (0xFF)
            GnssData_t g = gnss_bridge_get_latest_data();
            sx1262_lora_send_emergency_ecall(cmd[1], g.latitude, g.longitude, 30000);
        } else if (cmd[0] == 0x3D) { // Emergency Vehicle Siren Relay Broadcast
            omm_broadcast_siren_alert();
        } else if (cmd[0] == 0x3E) { // Provision Apple Find My (FMNP 28B) / Google FMDN (32B) Beacon Keys
            if (len >= 30 && cmd[1] == 0x01) {
                memcpy(s_fmnp_pubkey, &cmd[2], 28);
                s_findmy_keys_loaded = true;
                nvs_handle_t nvs;
                if (nvs_open(NVS_NS_FINDMY, NVS_READWRITE, &nvs) == ESP_OK) {
                    nvs_set_blob(nvs, "fmnp_pub", s_fmnp_pubkey, 28);
                    nvs_commit(nvs);
                    nvs_close(nvs);
                }
                ESP_LOGI(TAG, "GATT: Apple Find My (FMNP) 28-byte key saved to NVS.");
            } else if (len >= 34 && cmd[1] == 0x02) {
                memcpy(s_fmdn_idkey, &cmd[2], 32);
                s_findmy_keys_loaded = true;
                nvs_handle_t nvs;
                if (nvs_open(NVS_NS_FINDMY, NVS_READWRITE, &nvs) == ESP_OK) {
                    nvs_set_blob(nvs, "fmdn_key", s_fmdn_idkey, 32);
                    nvs_commit(nvs);
                    nvs_close(nvs);
                }
                ESP_LOGI(TAG, "GATT: Google FMDN 32-byte identity key saved to NVS.");
            }
        } else if (cmd[0] == 0x3F) { // Smart Docking: Smartphone OS chargingchange telemetry ([0x3F, charging, batt_pct])
            if (len >= 2) {
                s_dock.phone_ble_charging = (cmd[1] != 0);
                if (len >= 3) s_dock.phone_battery_pct = cmd[2];
                smart_dock_reevaluate();
                ESP_LOGI(TAG, "GATT: Smart Dock chargingchange=%d, batt=%u%% -> Tier=%d",
                         s_dock.phone_ble_charging ? 1 : 0, (unsigned)s_dock.phone_battery_pct, (int)s_dock.device_tier);
            }
        } else if (cmd[0] == 0x50) { // CAN-Bus Vehicle Profile Load (null-terminated ASCII ID)
            if (len >= 2) {
                char prof[32] = {};
                size_t n = (len - 1 < sizeof(prof) - 1) ? (len - 1) : (sizeof(prof) - 1);
                memcpy(prof, &cmd[1], n);
                can_bus_load_profile(prof);
            }
        } else if (cmd[0] == 0x51) { // CAN-Bus 500 ms Passive Fingerprint Scan
            can_bus_start_fingerprint_scan();
        } else if (cmd[0] == 0x52) { // Support-Van Optional BLE OBD2 Client Enable/Disable (vGate / OBDLink)
            ble_obd2_set_enabled(cmd[1] != 0);
        } else if (cmd[0] == 0x40) { // Safety Lighting: Radar 2.0 Macro Configuration (Persistent in NVS)
            if (len >= 3) {
                uint16_t mask = (uint16_t)cmd[1] | ((uint16_t)cmd[2] << 8);
                radar_set_macro_config(mask);
                ESP_LOGI(TAG, "GATT: Radar 2.0 Macro Config updated & saved to NVS: 0x%04X", mask);
            }
        } else if (cmd[0] == 0x41) { // Hardware Inventory Management (Baseline & Loss Acknowledgment)
            if (len >= 2) {
                uint8_t sub_cmd = cmd[1];
                if (sub_cmd == 0x01) { // Adopt current state as new baseline
                    hw_inventory_adopt_current_as_baseline();
                    ESP_LOGI(TAG, "GATT: Adopted current hardware state as new baseline");
                } else if (sub_cmd == 0x02 && len >= 4) { // Confirm removal of specific mask
                    uint16_t mask = (uint16_t)cmd[2] | ((uint16_t)cmd[3] << 8);
                    hw_inventory_confirm_removal(mask);
                    ESP_LOGI(TAG, "GATT: Confirmed removal of hardware mask 0x%04X", mask);
                } else if (sub_cmd == 0x03) { // Trigger manual re-scan
                    hw_inventory_scan_and_evaluate();
                    ESP_LOGI(TAG, "GATT: Re-scan of hardware inventory requested");
                }
            }
        } else if (cmd[0] == 0x42) { // Vehicle & Crew Identity Hub Sync (Opcode 0x42)
            // Packet format: [0x42, len_hi, len_lo, ...utf8 json...]
            if (len >= 3) {
                uint16_t json_len = ((uint16_t)cmd[1] << 8) | (uint16_t)cmd[2];
                if (len >= 3 + json_len) {
                    char *json_buf = (char *)malloc(json_len + 1);
                    if (json_buf) {
                        memcpy(json_buf, &cmd[3], json_len);
                        json_buf[json_len] = '\0';
                        ESP_LOGI(TAG, "GATT: Identity Sync (Opcode 0x42): %s", json_buf);

                        cJSON *root = cJSON_Parse(json_buf);
                        if (root) {
                            cJSON *j_bike = cJSON_GetObjectItem(root, "bike_name");
                            cJSON *j_pacing = cJSON_GetObjectItem(root, "pacing_profile");
                            cJSON *j_timer = cJSON_GetObjectItem(root, "doubt_timer_sec");
                            cJSON *j_rider = cJSON_GetObjectItem(root, "rider_name");
                            cJSON *j_pillion = cJSON_GetObjectItem(root, "pillion_name");
                            cJSON *j_present = cJSON_GetObjectItem(root, "pillion_present");

                            uint16_t doubt_sec = (j_timer && cJSON_IsNumber(j_timer)) ? (uint16_t)j_timer->valueint : 15;
                            group_split_set_doubt_timer_sec(doubt_sec);

                            // Persist to NVS under "omb_ident"
                            nvs_handle_t nvs_h;
                            if (nvs_open("omb_ident", NVS_READWRITE, &nvs_h) == ESP_OK) {
                                if (j_bike && cJSON_IsString(j_bike)) nvs_set_str(nvs_h, "bike_name", j_bike->valuestring);
                                if (j_pacing && cJSON_IsString(j_pacing)) nvs_set_str(nvs_h, "pacing", j_pacing->valuestring);
                                nvs_set_u16(nvs_h, "doubt_sec", doubt_sec);
                                if (j_rider && cJSON_IsString(j_rider)) nvs_set_str(nvs_h, "rider_name", j_rider->valuestring);
                                if (j_pillion && cJSON_IsString(j_pillion)) nvs_set_str(nvs_h, "pillion_name", j_pillion->valuestring);
                                if (j_present && cJSON_IsBool(j_present)) nvs_set_u8(nvs_h, "pillion_on", cJSON_IsTrue(j_present) ? 1 : 0);
                                nvs_commit(nvs_h);
                                nvs_close(nvs_h);
                                ESP_LOGI(TAG, "✓ Identity Hub & Doubt-Timer (%u s) saved to Central Box NVS (SSOT).", doubt_sec);
                            }
                            cJSON_Delete(root);
                        }
                        free(json_buf);
                    }
                }
            }
        } else if (cmd[0] == 0x43) { // OMM Intercom & Radio Config Hub Sync (Opcode 0x43)
            // Packet format: [0x43, len_hi, len_lo, ...utf8 json...]
            if (len >= 3) {
                uint16_t json_len = ((uint16_t)cmd[1] << 8) | (uint16_t)cmd[2];
                if (len >= 3 + json_len) {
                    char *json_buf = (char *)malloc(json_len + 1);
                    if (json_buf) {
                        memcpy(json_buf, &cmd[3], json_len);
                        json_buf[json_len] = '\0';
                        ESP_LOGI(TAG, "GATT: OMM Config Sync (Opcode 0x43): %s", json_buf);

                        cJSON *root = cJSON_Parse(json_buf);
                        if (root) {
                            cJSON *j_mode = cJSON_GetObjectItem(root, "omm446_mode");
                            cJSON *j_ch = cJSON_GetObjectItem(root, "omm446_ch");
                            cJSON *j_ctcss = cJSON_GetObjectItem(root, "omm446_ctcss");
                            cJSON *j_cc = cJSON_GetObjectItem(root, "omm446_color_code");
                            cJSON *j_sq = cJSON_GetObjectItem(root, "omm446_sq");
                            cJSON *j_pwr = cJSON_GetObjectItem(root, "omm446_power");
                            cJSON *j_m24_mode = cJSON_GetObjectItem(root, "omm24_mode");
                            cJSON *j_m24_ch = cJSON_GetObjectItem(root, "omm24_ch");
                            cJSON *j_m24_vol = cJSON_GetObjectItem(root, "omm24_vol");

                            // Persist to NVS under "omb_omm"
                            nvs_handle_t nvs_h;
                            if (nvs_open("omb_omm", NVS_READWRITE, &nvs_h) == ESP_OK) {
                                if (j_mode && cJSON_IsString(j_mode)) nvs_set_str(nvs_h, "omm446_mode", j_mode->valuestring);
                                if (j_ch && cJSON_IsNumber(j_ch)) nvs_set_u8(nvs_h, "omm446_ch", (uint8_t)j_ch->valueint);
                                if (j_ctcss && cJSON_IsNumber(j_ctcss)) nvs_set_u8(nvs_h, "omm446_ctcss", (uint8_t)j_ctcss->valueint);
                                if (j_cc && cJSON_IsNumber(j_cc)) nvs_set_u8(nvs_h, "omm446_cc", (uint8_t)j_cc->valueint);
                                if (j_sq && cJSON_IsNumber(j_sq)) nvs_set_u8(nvs_h, "omm446_sq", (uint8_t)j_sq->valueint);
                                if (j_pwr && cJSON_IsString(j_pwr)) nvs_set_str(nvs_h, "omm446_pwr", j_pwr->valuestring);
                                if (j_m24_mode && cJSON_IsString(j_m24_mode)) nvs_set_str(nvs_h, "omm24_mode", j_m24_mode->valuestring);
                                if (j_m24_ch && cJSON_IsNumber(j_m24_ch)) nvs_set_u8(nvs_h, "omm24_ch", (uint8_t)j_m24_ch->valueint);
                                if (j_m24_vol && cJSON_IsNumber(j_m24_vol)) nvs_set_u8(nvs_h, "omm24_vol", (uint8_t)j_m24_vol->valueint);
                                nvs_commit(nvs_h);
                                nvs_close(nvs_h);
                                ESP_LOGI(TAG, "✓ OMM Intercom (PMR446 CH%d, 2.4G CH%d) settings saved to Central NVS.",
                                         j_ch ? j_ch->valueint : 8, j_m24_ch ? j_m24_ch->valueint : 1);
                            }
                            cJSON_Delete(root);
                        }
                        free(json_buf);
                    }
                }
            }
        } else if (cmd[0] == 0x44) { // OMM PTT Transmit Trigger (Opcode 0x44)
            if (len >= 2) {
                bool ptt_active = (cmd[1] == 0x01);
                audio_trigger_driver_ptt(ptt_active, true);
                ESP_LOGI(TAG, "GATT: OMM PTT Command (Opcode 0x44): %s", ptt_active ? "TRANSMIT (TX ACTIVE)" : "STANDBY (RX)");
            }
        } else if (cmd[0] == 0x45) { // Phone Hotspot Announcement (COMM_69 -> USB_PKT_PHONE_HOTSPOT_ANNOUNCE 0x1D)
            // Binary format: [0x45, flags(bit0=active, bit1=has_cellular), ssid_len, ...ssid..., pass_len, ...pass...]
            if (len >= 4) {
                uint8_t flags = cmd[1];
                uint8_t ssid_len = cmd[2];
                size_t pass_len_idx = (size_t)3 + ssid_len;
                if (ssid_len <= 32 && pass_len_idx < len) {
                    uint8_t pass_len = cmd[pass_len_idx];
                    if (pass_len <= 64 && pass_len_idx + 1 + pass_len <= len) {
                        UsbPhoneHotspotAnnouncePkt hp = {};
                        memcpy(hp.ssid, &cmd[3], ssid_len);
                        hp.ssid[ssid_len] = '\0';
                        memcpy(hp.pass, &cmd[pass_len_idx + 1], pass_len);
                        hp.pass[pass_len] = '\0';
                        hp.hotspot_active = (flags & 0x01) ? 1 : 0;
                        hp.has_cellular_data = (flags & 0x02) ? 1 : 0;
                        UsbVehicleBackbone::instance().send_packet(
                            USB_NODE_FRONT_NODE, USB_PKT_PHONE_HOTSPOT_ANNOUNCE, &hp, sizeof(hp));
                        ESP_LOGI(TAG, "GATT: Phone Hotspot Announcement (0x45 -> USB 0x1D): SSID='%s', active=%u, cell=%u",
                                 hp.ssid, (unsigned)hp.hotspot_active, (unsigned)hp.has_cellular_data);
                    }
                }
            }
        } else if (cmd[0] == 0x53) { // BLE Firmware Image Chunk Staging (/spiffs/node_update.bin)
            // Format: [0x53, off_hi, off_mid, off_lo, ...chunk...]
            if (len > 4) {
                uint32_t offset = ((uint32_t)cmd[1] << 16) | ((uint32_t)cmd[2] << 8) | (uint32_t)cmd[3];
                const char *mode = (offset == 0) ? "wb" : "r+b";
                FILE *fp = fopen("/spiffs/node_update.bin", mode);
                if (!fp && offset > 0) fp = fopen("/spiffs/node_update.bin", "ab");
                if (fp) {
                    fseek(fp, (long)offset, SEEK_SET);
                    fwrite(&cmd[4], 1, len - 4, fp);
                    fclose(fp);
                }
            }
        }
        return 0;
    } else if (ctxt->op == BLE_GATT_ACCESS_OP_READ_CHR) {
        // Live System Diagnostics Snapshot for PWA Read Requests
        BtHeadsetInfo_t rider_bt = {}, pax_bt = {};
        bt_audio_get_headset_info(BT_ROLE_RIDER, &rider_bt);
        bt_audio_get_headset_info(BT_ROLE_PAX, &pax_bt);
        OmmFlashStatus_t dfu_st = omm_flasher_get_status();
        GpxSyncStats_t gpx_st = {};
        gpx_sync_manager_get_stats(&gpx_st);
        TpmsData_t tpms = ble_tpms_get_data();
        BaroWeatherStatus_t wx = baro_weather_get_status();
        BleObd2State_t obd = ble_obd2_get_state();

        char diag_json[448];
        int n = snprintf(diag_json, sizeof(diag_json),
            "{\"vox\":%d,\"st\":%.1f,\"xb\":%d,\"pm\":%d,\"wh\":%d,"
            "\"bt\":[%d,%d,%d,%d],\"can\":[%.1f,%lu,%d,%d,%d],"
            "\"pwr\":[%d,%d],\"dfu\":[%d,%u],\"gpx\":[%lu,%lu],"
            "\"tpms\":[%.2f,%.2f],\"wx\":[%d,%d,%d],\"lora\":[%d,%u],"
            "\"rad\":%u,\"dt\":%u,\"pair\":%u,\"dock\":[%d,%d],\"obd\":[%d,%lu]}",
            audio_get_vox_active() ? 1 : 0,
            audio_get_sidetone_gain(),
            audio_get_cross_intercom_bridge() ? 1 : 0,
            audio_get_privacy_mute_active() ? 1 : 0,
            audio_get_pillion_whisper_mode() ? 1 : 0,
            bt_audio_is_connected(BT_ROLE_RIDER) ? 1 : 0,
            (int)rider_bt.battery_pct,
            bt_audio_is_connected(BT_ROLE_PAX) ? 1 : 0,
            (int)bt_audio_hfp_get_state(),
            can_bus_get_fps(),
            (unsigned long)can_bus_get_rx_count(),
            can_bus_is_listen_only() ? 1 : 0,
            (int)can_bus_get_active_source(),
            can_bus_is_fingerprint_scan_running() ? 1 : 0,
            (int)power_sequencer_get_stage(),
            power_sequencer_is_fully_powered() ? 1 : 0,
            (int)dfu_st.state,
            (unsigned)dfu_st.progress_percent,
            (unsigned long)gpx_st.pending_tracks_count,
            (unsigned long)gpx_st.uploaded_tracks_count,
            tpms.front_bar, tpms.rear_bar,
            (int)wx.trend, wx.storm_warning_active ? 1 : 0, wx.black_ice_warning_active ? 1 : 0,
            sx1262_lora_is_bike_armed() ? 1 : 0,
            (unsigned)omm_get_capabilities_vector(),
            (unsigned)radar_get_macro_config(),
            (unsigned)group_split_get_doubt_timer_sec(),
            (unsigned)pairing_mgr_get_window_remaining_sec(),
            (int)s_dock.device_tier, s_dock.forget_phone_alert ? 1 : 0,
            obd.connected ? 1 : 0, (unsigned long)obd.rx_pid_count);
        if (n > 0) {
            size_t out_len = ((size_t)n < sizeof(diag_json)) ? (size_t)n : (sizeof(diag_json) - 1);
            int rc = os_mbuf_append(ctxt->om, diag_json, (uint16_t)out_len);
            return (rc == 0) ? 0 : BLE_ATT_ERR_INSUFFICIENT_RES;
        }
        return 0;
    }
    return 0;
}

static TpmsData_t s_tpms_data = {
    .front_bar = 2.45f,
    .rear_bar = 2.80f,
    .front_temp_c = 24,
    .rear_temp_c = 26,
    .front_valid = true,
    .rear_valid = true,
    .is_ble_source = false
};

void ble_tpms_update(float front_bar, float rear_bar, int8_t front_temp_c, int8_t rear_temp_c) {
    s_tpms_data.front_bar = front_bar;
    s_tpms_data.rear_bar = rear_bar;
    s_tpms_data.front_temp_c = front_temp_c;
    s_tpms_data.rear_temp_c = rear_temp_c;
    s_tpms_data.front_valid = true;
    s_tpms_data.rear_valid = true;
    s_tpms_data.is_ble_source = true;
}

TpmsData_t ble_tpms_get_data(void) {
    return s_tpms_data;
}

static const struct ble_gatt_svc_def gatt_svr_svcs[] = {
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = &gatt_svr_svc_omb_uuid.u,
        .characteristics = (struct ble_gatt_chr_def[]) {
            {
                .uuid = &gatt_svr_chr_telemetry_uuid.u,
                .access_cb = gatt_svr_chr_access_omb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &telemetry_val_handle,
            },
            {
                .uuid = &gatt_svr_chr_control_uuid.u,
                .access_cb = gatt_svr_chr_access_omb,
                .flags = BLE_GATT_CHR_F_WRITE,
            },
            {
                .uuid = &gatt_svr_chr_lora_provision_uuid.u,
                .access_cb = gatt_svr_chr_access_lora_provision,
                .flags = BLE_GATT_CHR_F_WRITE,
            },
            {
                .uuid = &gatt_svr_chr_agps_assist_uuid.u,
                .access_cb = gatt_svr_chr_access_agps_assist,
                .flags = BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_WRITE_NO_RSP,
            },
            { 0 }
        },
    },
    { 0 }
};

static int ble_gap_event(struct ble_gap_event *event, void *arg);

static void omb_ble_start_advertising(void) {
    struct ble_hs_adv_fields fields = {};
    fields.flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP;
    const char *name = ble_svc_gap_device_name();
    fields.name = reinterpret_cast<const uint8_t *>(name);
    fields.name_len = static_cast<uint8_t>(strlen(name));
    fields.name_is_complete = 1;
    ble_gap_adv_set_fields(&fields);

    struct ble_gap_adv_params adv_params = {};
    adv_params.conn_mode = BLE_GAP_CONN_MODE_UND;
    adv_params.disc_mode = BLE_GAP_DISC_MODE_GEN;
    int rc = ble_gap_adv_start(BLE_OWN_ADDR_PUBLIC, NULL, BLE_HS_FOREVER, &adv_params, ble_gap_event, NULL);
    if (rc != 0 && rc != BLE_HS_EALREADY) {
        ESP_LOGW(TAG, "ble_gap_adv_start failed (rc=%d)", rc);
    }
}

static void omb_ble_on_sync(void) {
    ESP_LOGI(TAG, "NimBLE Host synced -> starting PWA advertising & TPMS passive scan.");
    omb_ble_start_advertising();
    tpms_ble_scanner_set_active(true);
}

static int ble_gap_event(struct ble_gap_event *event, void *arg) {
    switch (event->type) {
        case BLE_GAP_EVENT_CONNECT:
            if (event->connect.status == 0) {
                conn_handle_pwa = event->connect.conn_handle;
                ESP_LOGI(TAG, "PWA Client connected (conn_handle=%d)", conn_handle_pwa);
            } else {
                omb_ble_start_advertising();
            }
            break;

        case BLE_GAP_EVENT_DISCONNECT:
            ESP_LOGI(TAG, "PWA Client disconnected -> restarting BLE advertising.");
            conn_handle_pwa = BLE_HS_CONN_HANDLE_NONE;
            omb_ble_start_advertising();
            break;

        default:
            break;
    }
    return 0;
}

esp_err_t ble_server_init(void) {
    ESP_LOGI(TAG, "Initializing NimBLE GATT Server for WebBLE PWA...");

    nimble_port_init();
    ble_hs_cfg.sync_cb = omb_ble_on_sync;
    ble_svc_gap_init();
    ble_svc_gatt_init();

    ble_svc_gap_device_name_set("OpenMotorBridge-v10");
    ble_gatts_count_cfg(gatt_svr_svcs);
    ble_gatts_add_svcs(gatt_svr_svcs);

    // Restore Identity Hub Doubt-Timer configuration from NVS
    nvs_handle_t nvs_h;
    if (nvs_open("omb_ident", NVS_READONLY, &nvs_h) == ESP_OK) {
        uint16_t doubt_sec = 0;
        if (nvs_get_u16(nvs_h, "doubt_sec", &doubt_sec) == ESP_OK && doubt_sec >= 5 && doubt_sec <= 180) {
            group_split_set_doubt_timer_sec(doubt_sec);
            ESP_LOGI(TAG, "Restored Doubt-Timer from omb_ident NVS: %u s", doubt_sec);
        }
        nvs_close(nvs_h);
    }

    return ESP_OK;
}

void ble_server_notify_telemetry(const SystemTelemetry_t *telemetry) {
    if (conn_handle_pwa != BLE_HS_CONN_HANDLE_NONE && telemetry_val_handle != 0) {
        struct os_mbuf *om = ble_hs_mbuf_from_flat(telemetry, sizeof(SystemTelemetry_t));
        if (om) {
            ble_gatts_notify_custom(conn_handle_pwa, telemetry_val_handle, om);
        }
    }
}

static void ble_host_task(void *param) {
    ESP_LOGI(TAG, "NimBLE Host Task running on Core 0.");
    nimble_port_run();
    nimble_port_freertos_deinit();
}

void task_ble_services(void *pvParameters) {
    nimble_port_freertos_init(ble_host_task);
    uint32_t findmy_sec_cnt = 0;

    while (true) {
        bt_audio_update(1000);
        ble_obd2_client_tick_1s();

        // Time-multiplexed Apple Find My (FMNP) & Google FMDN Dual-Beaconing every 2 s in standby
        bool want_findmy = action_cam_get_status().find_my_beacon_active && (conn_handle_pwa == BLE_HS_CONN_HANDLE_NONE);
        if (want_findmy) {
            if ((++findmy_sec_cnt % 2u) == 0u) {
                findmy_emit_next_slot();
            }
        } else if (s_findmy_adv_active) {
            s_findmy_adv_active = false;
            ble_gap_adv_stop();
            if (conn_handle_pwa == BLE_HS_CONN_HANDLE_NONE) {
                omb_ble_start_advertising();
            }
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}