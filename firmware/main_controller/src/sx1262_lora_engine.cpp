#include "sx1262_lora_engine.h"
#include "main_box_config.h"
#include "omb_lora_protocol.h"

#include <string.h>
#include "esp_log.h"
#include "esp_mac.h"
#include "esp_timer.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "SX1262_LORA";

// =============================================================================
// ESP-IDF SPI2 Hardware Bus Adapter for Shared OmbSx1262Driver (PCBA 01, U10)
// =============================================================================
class MainBoxSx1262Bus : public ISx1262Bus {
public:
    bool init_hw() {
        gpio_config_t out_cfg = {};
        out_cfg.pin_bit_mask = (1ULL << PIN_MAIN_LORA_RST) | (1ULL << PIN_MAIN_LORA_NSS);
        out_cfg.mode = GPIO_MODE_OUTPUT;
        out_cfg.pull_up_en = GPIO_PULLUP_ENABLE;
        gpio_config(&out_cfg);
        gpio_set_level(PIN_MAIN_LORA_NSS, 1);
        gpio_set_level(PIN_MAIN_LORA_RST, 1);

        gpio_config_t in_cfg = {};
        in_cfg.pin_bit_mask = (1ULL << PIN_MAIN_LORA_BUSY) | (1ULL << PIN_MAIN_LORA_DIO1);
        in_cfg.mode = GPIO_MODE_INPUT;
        in_cfg.pull_down_en = GPIO_PULLDOWN_ENABLE;
        gpio_config(&in_cfg);

        spi_bus_config_t bus_cfg = {};
        bus_cfg.mosi_io_num = PIN_MAIN_LORA_MOSI;
        bus_cfg.miso_io_num = PIN_MAIN_LORA_MISO;
        bus_cfg.sclk_io_num = PIN_MAIN_LORA_SCK;
        bus_cfg.quadwp_io_num = -1;
        bus_cfg.quadhd_io_num = -1;
        bus_cfg.max_transfer_sz = 264;

        esp_err_t err = spi_bus_initialize(MAIN_LORA_SPI_HOST, &bus_cfg, SPI_DMA_CH_AUTO);
        if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
            ESP_LOGE(TAG, "SPI2 init failed: %d", (int)err);
            return false;
        }

        spi_device_interface_config_t dev_cfg = {};
        dev_cfg.clock_speed_hz = 8 * 1000 * 1000; // 8 MHz SPI Mode 0
        dev_cfg.mode = 0;
        dev_cfg.spics_io_num = -1; // Manual CS on PIN_MAIN_LORA_NSS
        dev_cfg.queue_size = 4;
        err = spi_bus_add_device(MAIN_LORA_SPI_HOST, &dev_cfg, &m_spi);
        return (err == ESP_OK && m_spi != nullptr);
    }

    void reset() override {
        gpio_set_level(PIN_MAIN_LORA_RST, 0);
        vTaskDelay(pdMS_TO_TICKS(2));
        gpio_set_level(PIN_MAIN_LORA_RST, 1);
        vTaskDelay(pdMS_TO_TICKS(5));
    }

    bool wait_busy(uint32_t timeout_ms) override {
        uint64_t start = now_ms();
        while (gpio_get_level(PIN_MAIN_LORA_BUSY) != 0) {
            if ((now_ms() - start) > timeout_ms) return false;
            vTaskDelay(1);
        }
        return true;
    }

    bool spi_transfer(const uint8_t* tx, uint8_t* rx, size_t len) override {
        if (!m_spi || len == 0) return false;
        spi_transaction_t t = {};
        t.length = len * 8;
        t.tx_buffer = tx;
        t.rx_buffer = rx;

        gpio_set_level(PIN_MAIN_LORA_NSS, 0);
        esp_err_t err = spi_device_transmit(m_spi, &t);
        gpio_set_level(PIN_MAIN_LORA_NSS, 1);
        return (err == ESP_OK);
    }

    void delay_ms(uint32_t ms) override {
        vTaskDelay(pdMS_TO_TICKS(ms));
    }

    uint64_t now_ms() override {
        return static_cast<uint64_t>(esp_timer_get_time() / 1000ULL);
    }

private:
    spi_device_handle_t m_spi = nullptr;
};

static MainBoxSx1262Bus s_bus;
static OmbSx1262Driver  s_radio(&s_bus);
static OmbLoraKeyStore  s_keys;
static bool             s_bike_armed = false;
static uint8_t          s_local_src_id = LORA_NODE_VEHICLE_MOTORCYCLE;
static size_t           s_paired_fob_count = 0;

static void load_persisted_keys_from_nvs() {
    nvs_handle_t nvs;
    if (nvs_open("omb_lora", NVS_READWRITE, &nvs) != ESP_OK) return;

    // Increment boot epoch so GCM nonces never repeat across reboots
    uint32_t epoch = 0;
    nvs_get_u32(nvs, "tx_epoch", &epoch);
    epoch++;
    nvs_set_u32(nvs, "tx_epoch", epoch);
    nvs_commit(nvs);
    s_keys.set_tx_epoch(epoch);

    OmbHomeKeyProvision_t home_prov = {};
    size_t len = sizeof(home_prov);
    if (nvs_get_blob(nvs, "home_key", &home_prov, &len) == ESP_OK && len == sizeof(home_prov)) {
        if (s_keys.provision_home_key(home_prov)) {
            ESP_LOGI(TAG, "Loaded provisioned Home Key (key_id=0x%04X, epoch=%u)",
                     (unsigned)home_prov.key_id, (unsigned)epoch);
        }
    }
    nvs_close(nvs);
}

esp_err_t sx1262_lora_init(void) {
    ESP_LOGI(TAG, "Initializing SX1262IMLTRT (U10, 4-Channel ETSI/BAKOM SSOT v2) on PCBA 01...");
    ESP_LOGI(TAG, "  Pins: SCK=%d, MISO=%d, MOSI=%d, NSS=%d, RST=%d, BUSY=%d, DIO1=%d",
             PIN_MAIN_LORA_SCK, PIN_MAIN_LORA_MISO, PIN_MAIN_LORA_MOSI,
             PIN_MAIN_LORA_NSS, PIN_MAIN_LORA_RST, PIN_MAIN_LORA_BUSY, PIN_MAIN_LORA_DIO1);

    if (!s_bus.init_hw()) {
        return ESP_FAIL;
    }

    load_persisted_keys_from_nvs();

    if (!s_radio.init(OMB_LORA_CH3_HOME_FOB)) {
        ESP_LOGE(TAG, "SX1262 SPI register initialization failed!");
        return ESP_FAIL;
    }

    s_radio.start_rx(OMB_LORA_CH3_HOME_FOB);
    ESP_LOGI(TAG, "SX1262 ready (CH1=868.200, CH2=868.450, CH3=868.000, CH4=869.525 +22dBm, HW-CRC16, Sync=0x%04X)",
             OMB_LORA_SYNC_WORD);
    return ESP_OK;
}

bool sx1262_lora_is_ready(void) {
    return s_radio.is_initialized();
}

esp_err_t sx1262_lora_provision_home_key(const OmbHomeKeyProvision_t *prov) {
    if (!prov || !s_keys.provision_home_key(*prov)) {
        return ESP_ERR_INVALID_ARG;
    }
    nvs_handle_t nvs;
    if (nvs_open("omb_lora", NVS_READWRITE, &nvs) == ESP_OK) {
        nvs_set_blob(nvs, "home_key", prov, sizeof(*prov));
        nvs_commit(nvs);
        nvs_close(nvs);
    }
    ESP_LOGI(TAG, "Provisioned CH3 Home Key via 18-byte BLE-GATT (key_id=0x%04X)", (unsigned)prov->key_id);
    return ESP_OK;
}

esp_err_t sx1262_lora_add_paired_fob(uint16_t key_id, const uint8_t key_16b[16]) {
    int slot = s_keys.add_or_update_peer_link(key_id, key_16b);
    if (slot < 0) return ESP_ERR_NO_MEM;
    if ((size_t)(slot + 1) > s_paired_fob_count) s_paired_fob_count = (size_t)(slot + 1);
    ESP_LOGI(TAG, "Paired Smart-Keyfob slot %d (key_id=0x%04X)", slot, (unsigned)key_id);
    return ESP_OK;
}

esp_err_t sx1262_lora_revoke_fob(uint16_t key_id) {
    return s_keys.revoke_key_id(key_id) ? ESP_OK : ESP_ERR_NOT_FOUND;
}

esp_err_t sx1262_lora_set_group_session(uint16_t group_id, const uint8_t key_16b[16]) {
    if (!key_16b) return ESP_ERR_INVALID_ARG;
    s_keys.set_group_session_key(group_id, key_16b);
    return ESP_OK;
}

static esp_err_t encode_and_tx(OmbLoraTxTarget target,
                               OmbLoraChannelId ch,
                               OmbLoraPktType pkt_type,
                               const uint8_t* payload,
                               size_t payload_len,
                               size_t fob_slot = 0,
                               bool bypass_dc = false) {
    if (!s_radio.is_initialized()) return ESP_ERR_INVALID_STATE;
    uint8_t wire[OMB_LORA_MAX_FIFO_BYTES];
    size_t wire_len = 0;
    if (!s_keys.encode_frame(target, ch, pkt_type, s_local_src_id,
                             payload, payload_len, wire, sizeof(wire), &wire_len, fob_slot)) {
        return ESP_ERR_INVALID_STATE;
    }
    bool ok = s_radio.transmit(ch, wire, wire_len, bypass_dc);
    s_radio.start_rx(OMB_LORA_CH3_HOME_FOB);
    return ok ? ESP_OK : ESP_ERR_TIMEOUT;
}

esp_err_t sx1262_lora_send_group_announce(const OmbGroupAnnouncePayload_t *announce) {
    if (!announce) return ESP_ERR_INVALID_ARG;
    return encode_and_tx(OMB_TARGET_OPEN_CH1, OMB_LORA_CH1_DISCOVERY,
                         OMB_PKT_GROUP_ANNOUNCE,
                         reinterpret_cast<const uint8_t*>(announce), sizeof(*announce));
}

esp_err_t sx1262_lora_request_group_join(uint16_t target_group_id) {
    OmbEcdhHandshakePayload_t req = {};
    if (!s_keys.build_ecdh_join_request(target_group_id, &req)) {
        return ESP_ERR_INVALID_ARG;
    }
    // Step 0 JOIN_REQ transmits first 36 B (step + target + group_id + ephem_pubkey[32])
    return encode_and_tx(OMB_TARGET_OPEN_CH1, OMB_LORA_CH1_DISCOVERY,
                         OMB_PKT_ECDH_HANDSHAKE,
                         reinterpret_cast<const uint8_t*>(&req), 36);
}

esp_err_t sx1262_lora_send_emergency_ecall(uint8_t alert_subtype, double lat, double lon, uint16_t valid_ms) {
    uint8_t mac[6] = {};
    esp_read_mac(mac, ESP_MAC_WIFI_STA);
    uint64_t uid = 0;
    for (int i = 0; i < 6; i++) uid = (uid << 8) | mac[i];

    OmbEmergencyEcallPayload_t pkt = {};
    pkt.alert_subtype     = alert_subtype;
    pkt.sender_uid        = uid;
    pkt.lat_1e7           = (int32_t)(lat * 1e7);
    pkt.lon_1e7           = (int32_t)(lon * 1e7);
    pkt.valid_duration_ms = valid_ms;

    // 1. Deliberate open emergency broadcast on CH1 (868.200 MHz)
    esp_err_t err = encode_and_tx(OMB_TARGET_OPEN_CH1, OMB_LORA_CH1_DISCOVERY,
                                  OMB_PKT_EMERGENCY_ECALL,
                                  reinterpret_cast<const uint8_t*>(&pkt), sizeof(pkt), 0, true);
    // 2. Also send encrypted copy to active group on CH4 (869.525 MHz, +22 dBm)
    if (s_keys.has_group_session()) {
        encode_and_tx(OMB_TARGET_GROUP, OMB_LORA_CH4_VOICE_SPLIT,
                      OMB_PKT_EMERGENCY_ECALL,
                      reinterpret_cast<const uint8_t*>(&pkt), sizeof(pkt), 0, true);
    }
    return err;
}

esp_err_t sx1262_lora_send_group_radar(const OmbGroupRadarPayload_t *radar) {
    if (!radar) return ESP_ERR_INVALID_ARG;
    return encode_and_tx(OMB_TARGET_GROUP, OMB_LORA_CH2_GROUP,
                         OMB_PKT_GROUP_RADAR,
                         reinterpret_cast<const uint8_t*>(radar), sizeof(*radar));
}

esp_err_t sx1262_lora_send_frw_lock(const OmbFrwBridgeLockPayload_t *frw) {
    if (!frw) return ESP_ERR_INVALID_ARG;
    return encode_and_tx(OMB_TARGET_GROUP, OMB_LORA_CH2_GROUP,
                         OMB_PKT_FRW_BRIDGE_LOCK,
                         reinterpret_cast<const uint8_t*>(frw), sizeof(*frw));
}

esp_err_t sx1262_lora_send_smarthome_beacon(LoRaNodeId_t node_id, double lat, double lon,
                                            float speed_kmh, uint16_t vehicle_batt_mv,
                                            bool is_moving, uint8_t flags) {
    s_local_src_id = static_cast<uint8_t>(node_id);

    OmbTrackerBeaconPayload_t pkt = {};
    pkt.lat_1e5         = (int32_t)(lat * 1e5);
    pkt.lon_1e5         = (int32_t)(lon * 1e5);
    pkt.speed_kmh       = (speed_kmh >= 255.0f) ? 255u : (uint8_t)(speed_kmh > 0.0f ? speed_kmh : 0.0f);
    pkt.batt_mv         = vehicle_batt_mv;
    pkt.device_class    = OMB_DEV_CLASS_OMB_BIKE;
    pkt.temp_c_offset40 = 60u; // Default 20 C until sensor updated

    uint8_t st = flags;
    if (lat != 0.0 || lon != 0.0) st |= OMB_TRK_FLAG_GNSS_VALID;
    if (is_moving) st |= OMB_TRK_FLAG_MOVING;
    if (s_bike_armed) st |= OMB_TRK_FLAG_PARKED_ARMED;
    if (vehicle_batt_mv > 0 && vehicle_batt_mv < 11900) st |= OMB_TRK_FLAG_LOW_BATT;
    pkt.state_flags = st;

    return encode_and_tx(OMB_TARGET_HOME, OMB_LORA_CH3_HOME_FOB,
                         OMB_PKT_TRACKER_BEACON,
                         reinterpret_cast<const uint8_t*>(&pkt), sizeof(pkt));
}

esp_err_t sx1262_lora_send_bike_alarm(uint8_t alarm_source, uint8_t severity,
                                      double lat, double lon,
                                      uint16_t v_kl30_mv, uint8_t ups_soc_pct) {
    OmbBikeAlarmPayload_t pkt = {};
    pkt.alarm_source = alarm_source;
    pkt.severity     = severity;
    pkt.lat_1e5      = (int32_t)(lat * 1e5);
    pkt.lon_1e5      = (int32_t)(lon * 1e5);
    pkt.v_kl30_mv    = v_kl30_mv;
    pkt.ups_soc_pct  = ups_soc_pct;
    pkt.flags        = 0x02u; // Siren active

    esp_err_t last_err = ESP_ERR_INVALID_STATE;
    // 1. Direct encrypted alert to every paired Smart-Keyfob (K_omb_fob[i], dir=1)
    for (size_t i = 0; i < s_paired_fob_count && i < OmbLoraKeyStore::MAX_PAIRED_FOBS; i++) {
        esp_err_t e = encode_and_tx(OMB_TARGET_FOB_SLOT, OMB_LORA_CH3_HOME_FOB,
                                    OMB_PKT_BIKE_ALARM,
                                    reinterpret_cast<const uint8_t*>(&pkt), sizeof(pkt), i);
        if (e == ESP_OK) last_err = ESP_OK;
    }
    // 2. Parallel encrypted copy to Smart-Home Gateway (K_omb_home, dir=0)
    if (s_keys.has_home_key()) {
        esp_err_t e = encode_and_tx(OMB_TARGET_HOME, OMB_LORA_CH3_HOME_FOB,
                                    OMB_PKT_BIKE_ALARM,
                                    reinterpret_cast<const uint8_t*>(&pkt), sizeof(pkt));
        if (e == ESP_OK) last_err = ESP_OK;
    }
    return last_err;
}

esp_err_t sx1262_lora_send_battery_warning(uint16_t vehicle_batt_mv, uint8_t ups_soc_pct) {
    OmbBatteryHealthPayload_t pkt = {};
    pkt.v_kl30_mv          = vehicle_batt_mv;
    pkt.v_ups_mv           = 3850u;
    pkt.soc_ups_pct        = ups_soc_pct;
    pkt.soc_fob_pct        = 0xFFu;
    pkt.temp_celsius       = 15;
    pkt.alert_flags        = (vehicle_batt_mv < 11600u) ? 0x03u : 0x01u;
    pkt.sleep_interval_min = 60u;

    return encode_and_tx(OMB_TARGET_HOME, OMB_LORA_CH3_HOME_FOB,
                         OMB_PKT_BATTERY_HEALTH,
                         reinterpret_cast<const uint8_t*>(&pkt), sizeof(pkt));
}

esp_err_t sx1262_lora_send_convoy_status(LoRaHumanLoopStatus_t status, double lat, double lon,
                                         float speed_kmh, float heading_deg) {
    OmbSplitRescuePayload_t pkt = {};
    pkt.lat_1e7      = (int32_t)(lat * 1e7);
    pkt.lon_1e7      = (int32_t)(lon * 1e7);
    pkt.speed_kmh    = (speed_kmh >= 255.0f) ? 255u : (uint8_t)(speed_kmh > 0.0f ? speed_kmh : 0.0f);
    pkt.heading_div2 = (uint8_t)(((int)heading_deg % 360) / 2);
    pkt.v_kl30_mv    = 13800u;
    pkt.batt_soc_pct = 96u;
    pkt.split_age_s  = 25u;

    if (status == LORA_STATUS_LEFT_INTENTIONALLY)      pkt.split_reason = OMB_SPLIT_LEFT_INTENTIONAL;
    else if (status == LORA_STATUS_TECH_STOP_WAIT)     pkt.split_reason = OMB_SPLIT_TECH_STOP_WAIT;
    else if (status == LORA_STATUS_UNCONFIRMED_EMERGENCY) pkt.split_reason = OMB_SPLIT_DOUBT_EXPIRED;
    else                                               pkt.split_reason = OMB_SPLIT_MANUAL_PTT;

    // Transmitted on CH4 (869.525 MHz, +22 dBm / 10% DC, AES-128-GCM K_group)
    return encode_and_tx(OMB_TARGET_GROUP, OMB_LORA_CH4_VOICE_SPLIT,
                         OMB_PKT_SPLIT_RESCUE_BEACON,
                         reinterpret_cast<const uint8_t*>(&pkt), sizeof(pkt));
}

esp_err_t sx1262_lora_send_voice_burst(uint8_t codec_id, uint8_t talk_burst_id,
                                       const uint8_t *codec_data, size_t total_len) {
    if (!codec_data || total_len == 0) return ESP_ERR_INVALID_ARG;
    const uint8_t frag_total = (uint8_t)((total_len + OMB_LORA_MAX_VOICE_AUDIO - 1u) / OMB_LORA_MAX_VOICE_AUDIO);
    size_t offset = 0;

    for (uint8_t idx = 0; idx < frag_total; idx++) {
        size_t chunk = total_len - offset;
        if (chunk > OMB_LORA_MAX_VOICE_AUDIO) chunk = OMB_LORA_MAX_VOICE_AUDIO;

        uint8_t payload[sizeof(OmbVoiceBurstHeader_t) + OMB_LORA_MAX_VOICE_AUDIO];
        OmbVoiceBurstHeader_t vhdr = { codec_id, talk_burst_id, idx, frag_total };
        memcpy(payload, &vhdr, sizeof(vhdr));
        memcpy(payload + sizeof(vhdr), codec_data + offset, chunk);

        esp_err_t err = encode_and_tx(OMB_TARGET_GROUP, OMB_LORA_CH4_VOICE_SPLIT,
                                      OMB_PKT_VOICE_BURST,
                                      payload, sizeof(vhdr) + chunk);
        if (err != ESP_OK) return err;
        offset += chunk;
    }
    return ESP_OK;
}

void sx1262_lora_poll_rx(void) {
    if (!s_radio.is_initialized()) return;
    uint8_t raw[OMB_LORA_MAX_FIFO_BYTES];
    size_t raw_len = 0;
    int8_t rssi = 0;
    int8_t snr = 0;
    if (!s_radio.poll_rx(raw, sizeof(raw), &raw_len, &rssi, &snr)) {
        return;
    }

    OmbLoraDecodedFrame_t frame = {};
    OmbLoraDecodeStatus st = s_keys.decode_frame(s_radio.active_channel(),
                                                 OMB_ROLE_BIKE_PCBA01,
                                                 raw, raw_len, &frame);
    if (st != OMB_DECODE_OK) {
        ESP_LOGW(TAG, "Dropped LoRa RX frame (status=%u, len=%u, RSSI=%d)",
                 (unsigned)st, (unsigned)raw_len, (int)rssi);
        return;
    }

    if (frame.pkt_type == OMB_PKT_ECDH_HANDSHAKE && frame.payload_len >= 36) {
        OmbEcdhHandshakePayload_t hs = {};
        size_t copy_len = (frame.payload_len > sizeof(hs)) ? sizeof(hs) : frame.payload_len;
        memcpy(&hs, frame.payload, copy_len);
        if (hs.step == 0u) {
            OmbEcdhHandshakePayload_t ack = {};
            if (s_keys.handle_ecdh_join_request(hs, frame.src_id, &ack)) {
                encode_and_tx(OMB_TARGET_OPEN_CH1, OMB_LORA_CH1_DISCOVERY,
                              OMB_PKT_ECDH_HANDSHAKE,
                              reinterpret_cast<const uint8_t*>(&ack), sizeof(ack));
                ESP_LOGI(TAG, "CH1 X25519 JOIN_ACK sent to node 0x%02X for group 0x%04X",
                         frame.src_id, (unsigned)ack.group_id);
            }
        } else if (hs.step == 1u && frame.payload_len >= sizeof(OmbEcdhHandshakePayload_t) &&
                   hs.target_src_id == s_local_src_id) {
            if (s_keys.complete_ecdh_join_ack(hs)) {
                ESP_LOGI(TAG, "CH1 X25519 Group Join COMPLETE (group=0x%04X -> K_group installed!)",
                         (unsigned)hs.group_id);
            }
        }
        return;
    }

    if (frame.pkt_type == OMB_PKT_KEYFOB_CMD && frame.payload_len >= sizeof(OmbKeyfobCmdPayload_t)) {
        OmbKeyfobCmdPayload_t cmd = {};
        memcpy(&cmd, frame.payload, sizeof(cmd));
        if (cmd.cmd == OMB_FOB_CMD_ARM) {
            s_bike_armed = true;
        } else if (cmd.cmd == OMB_FOB_CMD_DISARM) {
            s_bike_armed = false;
        }

        // Send authenticated ACK reply (dir=1) back to Keyfob slot 0
        OmbKeyfobCmdPayload_t reply = {};
        reply.cmd              = OMB_FOB_CMD_ACK_REPLY;
        reply.armed_state      = s_bike_armed ? 1u : 0u;
        reply.ref_frame_cnt_lo = (uint16_t)(frame.header.frame_cnt & 0xFFFFu);
        reply.bike_soc_pct     = 95u;
        reply.fob_soc_pct      = cmd.fob_soc_pct;
        encode_and_tx(OMB_TARGET_FOB_SLOT, OMB_LORA_CH3_HOME_FOB,
                      OMB_PKT_KEYFOB_CMD,
                      reinterpret_cast<const uint8_t*>(&reply), sizeof(reply), 0);
    }
}

bool sx1262_lora_is_bike_armed(void) {
    return s_bike_armed;
}

esp_err_t sx1262_lora_enter_sentry_mode(void) {
    ESP_LOGI(TAG, "SX1262 entering hardware RxDutyCycle Sentry Mode on CH3 (868.000 MHz, < 1.2 mA)");
    return s_radio.enter_rx_duty_cycle_sentry(OMB_LORA_CH3_HOME_FOB) ? ESP_OK : ESP_FAIL;
}
