#include "sx1262_lora_engine.h"
#include "main_box_config.h"
#include "omb_lora_protocol.h"
#include "omb_ch04_engines.h"
#include "group_split_rescue_engine.h"
#include "audio_dsp_pipeline.h"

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
        dev_cfg.clock_speed_hz = 8 * 1000 * 1000;
        dev_cfg.mode = 0;
        dev_cfg.spics_io_num = -1;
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

static MainBoxSx1262Bus     s_bus;
static OmbSx1262Driver      s_radio(&s_bus);
static OmbLoraKeyStore      s_keys;
static OmbFrwBridgeArbiter  s_frw;
static OmbLoraVoiceFallback s_voice;
static bool                 s_bike_armed = false;
static bool                 s_ignition_on = false;
static uint8_t              s_local_src_id = LORA_NODE_VEHICLE_MOTORCYCLE;
static size_t               s_paired_fob_count = 0;

static void load_persisted_keys_from_nvs() {
    nvs_handle_t nvs;
    if (nvs_open("omb_lora", NVS_READWRITE, &nvs) != ESP_OK) return;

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

static void resume_scheduled_rx() {
    OmbLoraChannelId target_rx = group_split_select_lora_rx_channel(s_ignition_on);
    s_radio.start_rx(target_rx);
}

esp_err_t sx1262_lora_init(void) {
    ESP_LOGI(TAG, "Initializing SX1262IMLTRT (U10, 4-Channel ETSI/BAKOM SSOT v2) on PCBA 01...");
    if (!s_bus.init_hw()) return ESP_FAIL;

    load_persisted_keys_from_nvs();
    s_frw.set_local_node_id(s_local_src_id);

    if (!s_radio.init(OMB_LORA_CH3_HOME_FOB)) {
        ESP_LOGE(TAG, "SX1262 SPI register initialization failed!");
        return ESP_FAIL;
    }

    resume_scheduled_rx();
    ESP_LOGI(TAG, "SX1262 ready (CH1=868.200, CH2=868.450, CH3=868.000, CH4=869.525 +22dBm, HW-CRC16, Sync=0x%04X)",
             OMB_LORA_SYNC_WORD);
    return ESP_OK;
}

bool sx1262_lora_is_ready(void) {
    return s_radio.is_initialized();
}

void sx1262_lora_set_ignition_state(bool ignition_on) {
    s_ignition_on = ignition_on;
}

esp_err_t sx1262_lora_provision_home_key(const OmbHomeKeyProvision_t *prov) {
    if (!prov || !s_keys.provision_home_key(*prov)) return ESP_ERR_INVALID_ARG;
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
    resume_scheduled_rx();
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
    if (!s_keys.build_ecdh_join_request(target_group_id, &req)) return ESP_ERR_INVALID_ARG;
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

    esp_err_t err = encode_and_tx(OMB_TARGET_OPEN_CH1, OMB_LORA_CH1_DISCOVERY,
                                  OMB_PKT_EMERGENCY_ECALL,
                                  reinterpret_cast<const uint8_t*>(&pkt), sizeof(pkt), 0, true);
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

esp_err_t sx1262_lora_send_group_control(const OmbGroupControlPayload_t *ctrl) {
    if (!ctrl) return ESP_ERR_INVALID_ARG;
    return encode_and_tx(OMB_TARGET_GROUP, OMB_LORA_CH2_GROUP,
                         OMB_PKT_GROUP_CONTROL,
                         reinterpret_cast<const uint8_t*>(ctrl), sizeof(*ctrl));
}

bool sx1262_lora_frw_request_translation(uint8_t src_net, uint8_t dst_net, bool incoming_has_dnt) {
    OmbFrwBridgeLockPayload_t lock_pkt = {};
    bool should_tx = false;
    bool allowed = s_frw.request_local_translation(src_net, dst_net, incoming_has_dnt,
                                                   s_bus.now_ms(), &lock_pkt, &should_tx);
    if (allowed && should_tx && s_keys.has_group_session()) {
        sx1262_lora_send_frw_lock(&lock_pkt);
    }
    return allowed;
}

void sx1262_lora_frw_release_translation(uint8_t src_net, uint8_t dst_net) {
    OmbFrwBridgeLockPayload_t lock_pkt = {};
    if (s_frw.release_local_translation(src_net, dst_net, &lock_pkt) && s_keys.has_group_session()) {
        sx1262_lora_send_frw_lock(&lock_pkt);
    }
}

esp_err_t sx1262_lora_send_smarthome_beacon(LoRaNodeId_t node_id, double lat, double lon,
                                            float speed_kmh, uint16_t vehicle_batt_mv,
                                            bool is_moving, uint8_t flags) {
    s_local_src_id = static_cast<uint8_t>(node_id);
    s_frw.set_local_node_id(s_local_src_id);

    OmbTrackerBeaconPayload_t pkt = {};
    pkt.lat_1e5         = (int32_t)(lat * 1e5);
    pkt.lon_1e5         = (int32_t)(lon * 1e5);
    pkt.speed_kmh       = (speed_kmh >= 255.0f) ? 255u : (uint8_t)(speed_kmh > 0.0f ? speed_kmh : 0.0f);
    pkt.batt_mv         = vehicle_batt_mv;
    pkt.device_class    = OMB_DEV_CLASS_OMB_BIKE;
    pkt.temp_c_offset40 = 60u;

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
    pkt.flags        = 0x02u;

    esp_err_t last_err = ESP_ERR_INVALID_STATE;
    for (size_t i = 0; i < s_paired_fob_count && i < OmbLoraKeyStore::MAX_PAIRED_FOBS; i++) {
        esp_err_t e = encode_and_tx(OMB_TARGET_FOB_SLOT, OMB_LORA_CH3_HOME_FOB,
                                    OMB_PKT_BIKE_ALARM,
                                    reinterpret_cast<const uint8_t*>(&pkt), sizeof(pkt), i);
        if (e == ESP_OK) last_err = ESP_OK;
    }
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
    pkt.alert_flags        = (vehicle_batt_mv < 11800u) ? 0x03u : 0x01u;
    pkt.sleep_interval_min = 360u; // 6-hour Long-Term Storage wakeup

    return encode_and_tx(OMB_TARGET_HOME, OMB_LORA_CH3_HOME_FOB,
                         OMB_PKT_BATTERY_HEALTH,
                         reinterpret_cast<const uint8_t*>(&pkt), sizeof(pkt));
}

esp_err_t sx1262_lora_send_split_rescue(const OmbSplitRescuePayload_t *split) {
    if (!split) return ESP_ERR_INVALID_ARG;
    return encode_and_tx(OMB_TARGET_GROUP, OMB_LORA_CH4_VOICE_SPLIT,
                         OMB_PKT_SPLIT_RESCUE_BEACON,
                         reinterpret_cast<const uint8_t*>(split), sizeof(*split));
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

    if (status == LORA_STATUS_LEFT_INTENTIONALLY)         pkt.split_reason = OMB_SPLIT_LEFT_INTENTIONAL;
    else if (status == LORA_STATUS_TECH_STOP_WAIT)        pkt.split_reason = OMB_SPLIT_TECH_STOP_WAIT;
    else if (status == LORA_STATUS_UNCONFIRMED_EMERGENCY) pkt.split_reason = OMB_SPLIT_DOUBT_EXPIRED;
    else                                                  pkt.split_reason = OMB_SPLIT_MANUAL_PTT;

    return sx1262_lora_send_split_rescue(&pkt);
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

esp_err_t sx1262_lora_tx_local_voice_burst(const int16_t *pcm_8k, size_t sample_count) {
    OmbVoiceBurstTxPlan_t plan = {};
    if (!s_voice.encode_ptt_voice_burst(OMB_VOICE_SRC_LOCAL_DRIVER_MIC, pcm_8k, sample_count, &plan)) {
        return ESP_ERR_INVALID_ARG;
    }
    for (uint8_t f = 0; f < plan.frag_count; f++) {
        esp_err_t err = encode_and_tx(OMB_TARGET_GROUP, OMB_LORA_CH4_VOICE_SPLIT,
                                      OMB_PKT_VOICE_BURST,
                                      plan.frag_payloads[f], plan.frag_lens[f]);
        if (err != ESP_OK) return err;
    }
    return ESP_OK;
}

void sx1262_lora_poll_rx(void) {
    if (!s_radio.is_initialized()) return;
    uint64_t now = s_bus.now_ms();
    s_frw.tick(now);

    // Mode-Aware RX Channel Scheduler: hop to scheduled channel if idle
    OmbLoraChannelId desired_rx = group_split_select_lora_rx_channel(s_ignition_on);
    if (s_radio.active_channel() != desired_rx) {
        s_radio.start_rx(desired_rx);
    }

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

    switch (frame.pkt_type) {
        case OMB_PKT_GROUP_ANNOUNCE:
            if (frame.payload_len >= sizeof(OmbGroupAnnouncePayload_t)) {
                OmbGroupAnnouncePayload_t ann = {};
                memcpy(&ann, frame.payload, sizeof(ann));
                group_split_on_lora_announce(frame.src_id, &ann);
            }
            break;

        case OMB_PKT_ECDH_HANDSHAKE:
            if (frame.payload_len >= 36u) {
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
                        uint8_t dummy_k[16] = {};
                        group_split_on_ecdh_joined(hs.group_id, dummy_k);
                        ESP_LOGI(TAG, "CH1 X25519 Group Join COMPLETE (group=0x%04X)", (unsigned)hs.group_id);
                    }
                }
            }
            break;

        case OMB_PKT_EMERGENCY_ECALL:
            if (frame.payload_len >= sizeof(OmbEmergencyEcallPayload_t)) {
                OmbEmergencyEcallPayload_t ec = {};
                memcpy(&ec, frame.payload, sizeof(ec));
                ESP_LOGE(TAG, "OPEN ECALL RX (subtype=0x%02X, lat=%.5f, lon=%.5f, RSSI=%d)",
                         ec.alert_subtype, ec.lat_1e7 / 1e7, ec.lon_1e7 / 1e7, (int)rssi);
                audio_trigger_radar_alert(2);
            }
            break;

        case OMB_PKT_GROUP_RADAR:
            if (frame.payload_len >= sizeof(OmbGroupRadarPayload_t)) {
                OmbGroupRadarPayload_t rdr = {};
                memcpy(&rdr, frame.payload, sizeof(rdr));
                group_split_on_lora_radar(frame.src_id, &rdr);
            }
            break;

        case OMB_PKT_FRW_BRIDGE_LOCK:
            if (frame.payload_len >= sizeof(OmbFrwBridgeLockPayload_t)) {
                OmbFrwBridgeLockPayload_t frw = {};
                memcpy(&frw, frame.payload, sizeof(frw));
                s_frw.on_remote_frw_lock(frame.src_id, frw, now);
            }
            break;

        case OMB_PKT_GROUP_CONTROL:
            if (frame.payload_len >= sizeof(OmbGroupControlPayload_t)) {
                OmbGroupControlPayload_t ctrl = {};
                memcpy(&ctrl, frame.payload, sizeof(ctrl));
                group_split_on_lora_control(frame.src_id, &ctrl);
            }
            break;

        case OMB_PKT_KEYFOB_CMD:
            if (frame.payload_len >= sizeof(OmbKeyfobCmdPayload_t)) {
                OmbKeyfobCmdPayload_t cmd = {};
                memcpy(&cmd, frame.payload, sizeof(cmd));
                if (cmd.cmd == OMB_FOB_CMD_ARM)         s_bike_armed = true;
                else if (cmd.cmd == OMB_FOB_CMD_DISARM) s_bike_armed = false;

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
            break;

        case OMB_PKT_VOICE_BURST:
            if (s_voice.on_rx_voice_fragment(frame.payload, frame.payload_len, now)) {
                int16_t pcm[256];
                size_t n = 0;
                while ((n = s_voice.pop_decoded_pcm(pcm, 256)) > 0) {
                    audio_dsp_inject_lora_voice(pcm, n);
                }
            }
            break;

        case OMB_PKT_SPLIT_RESCUE_BEACON:
            if (frame.payload_len >= sizeof(OmbSplitRescuePayload_t)) {
                OmbSplitRescuePayload_t sp = {};
                memcpy(&sp, frame.payload, sizeof(sp));
                group_split_on_lora_split_rescue(frame.src_id, &sp);
            }
            break;

        default:
            break;
    }
}

bool sx1262_lora_is_bike_armed(void) {
    return s_bike_armed;
}

esp_err_t sx1262_lora_enter_sentry_mode(void) {
    s_ignition_on = false;
    ESP_LOGI(TAG, "SX1262 entering hardware RxDutyCycle Sentry Mode on CH3 (868.000 MHz, < 1.2 mA)");
    return s_radio.enter_rx_duty_cycle_sentry(OMB_LORA_CH3_HOME_FOB) ? ESP_OK : ESP_FAIL;
}
