#include "sx1262_lora.h"
#include "keyfob_config.h"

#include <string.h>
#include "esp_log.h"
#include "esp_timer.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char* TAG = "SX1262_FOB";

// =============================================================================
// ESP32-C3 SPI2 Hardware Bus Adapter for Shared OmbSx1262Driver (PCBA 07)
// =============================================================================
class KeyfobSx1262Bus : public ISx1262Bus {
public:
    bool init_hw() {
        gpio_config_t out_cfg = {};
        out_cfg.pin_bit_mask = (1ULL << KEYFOB_PIN_LORA_NSS) | (1ULL << KEYFOB_PIN_LORA_RESET);
        out_cfg.mode = GPIO_MODE_OUTPUT;
        out_cfg.pull_up_en = GPIO_PULLUP_ENABLE;
        gpio_config(&out_cfg);
        gpio_set_level(KEYFOB_PIN_LORA_NSS, 1);
        gpio_set_level(KEYFOB_PIN_LORA_RESET, 1);

        gpio_config_t in_cfg = {};
        in_cfg.pin_bit_mask = (1ULL << KEYFOB_PIN_LORA_BUSY) | (1ULL << KEYFOB_PIN_LORA_DIO1);
        in_cfg.mode = GPIO_MODE_INPUT;
        in_cfg.pull_down_en = GPIO_PULLDOWN_ENABLE;
        gpio_config(&in_cfg);

        spi_bus_config_t buscfg = {};
        buscfg.miso_io_num = KEYFOB_PIN_LORA_MISO;
        buscfg.mosi_io_num = KEYFOB_PIN_LORA_MOSI;
        buscfg.sclk_io_num = KEYFOB_PIN_LORA_SCK;
        buscfg.quadwp_io_num = -1;
        buscfg.quadhd_io_num = -1;
        buscfg.max_transfer_sz = 264;

        esp_err_t ret = spi_bus_initialize(SPI2_HOST, &buscfg, SPI_DMA_CH_AUTO);
        if (ret != ESP_OK && ret != ESP_ERR_INVALID_STATE) {
            ESP_LOGE(TAG, "SPI2 bus init failed: %d", (int)ret);
            return false;
        }

        spi_device_interface_config_t devcfg = {};
        devcfg.clock_speed_hz = 8 * 1000 * 1000;
        devcfg.mode = 0;
        devcfg.spics_io_num = -1;
        devcfg.queue_size = 4;
        ret = spi_bus_add_device(SPI2_HOST, &devcfg, &m_spi);
        return (ret == ESP_OK && m_spi != nullptr);
    }

    void reset() override {
        gpio_set_level(KEYFOB_PIN_LORA_RESET, 0);
        vTaskDelay(pdMS_TO_TICKS(2));
        gpio_set_level(KEYFOB_PIN_LORA_RESET, 1);
        vTaskDelay(pdMS_TO_TICKS(10));
    }

    bool wait_busy(uint32_t timeout_ms) override {
        uint64_t start = now_ms();
        while (gpio_get_level(KEYFOB_PIN_LORA_BUSY) != 0) {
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

        gpio_set_level(KEYFOB_PIN_LORA_NSS, 0);
        esp_err_t err = spi_device_transmit(m_spi, &t);
        gpio_set_level(KEYFOB_PIN_LORA_NSS, 1);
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

static KeyfobSx1262Bus s_fob_bus;
static OmbSx1262Driver s_fob_radio(&s_fob_bus);

Sx1262LoRa& Sx1262LoRa::instance() {
    static Sx1262LoRa inst;
    return inst;
}

Sx1262LoRa::Sx1262LoRa()
    : m_alarm_cb(nullptr),
      m_initialized(false) {}

uint8_t Sx1262LoRa::batt_mv_to_soc_pct(uint16_t batt_mv) {
    if (batt_mv <= 3300u) return 0u;
    if (batt_mv >= 4200u) return 100u;
    return static_cast<uint8_t>(((batt_mv - 3300u) * 100u) / 900u);
}

bool Sx1262LoRa::init() {
    if (m_initialized) return true;
    ESP_LOGI(TAG, "Initializing SX1262 on PCBA 07 (Shared lora_protocol, CH3=868.000 MHz, AES-128-GCM)...");

    if (!s_fob_bus.init_hw()) return false;

    // Load NVS boot epoch + provisioned keys (K_fob_home & K_omb_fob)
    nvs_handle_t nvs;
    if (nvs_open("fob_lora", NVS_READWRITE, &nvs) == ESP_OK) {
        uint32_t epoch = 0;
        nvs_get_u32(nvs, "tx_epoch", &epoch);
        epoch++;
        nvs_set_u32(nvs, "tx_epoch", epoch);
        nvs_commit(nvs);
        m_keys.set_tx_epoch(epoch);

        OmbHomeKeyProvision_t home_prov = {};
        size_t len = sizeof(home_prov);
        if (nvs_get_blob(nvs, "home_key", &home_prov, &len) == ESP_OK && len == sizeof(home_prov)) {
            m_keys.provision_home_key(home_prov);
        }
        OmbHomeKeyProvision_t bike_prov = {};
        len = sizeof(bike_prov);
        if (nvs_get_blob(nvs, "bike_key", &bike_prov, &len) == ESP_OK && len == sizeof(bike_prov)) {
            m_keys.add_or_update_peer_link(bike_prov.key_id, bike_prov.aes128_key);
        }
        nvs_close(nvs);
    }

    if (!s_fob_radio.init(OMB_LORA_CH3_HOME_FOB)) {
        ESP_LOGE(TAG, "SX1262 init failed on PCBA 07!");
        return false;
    }

    m_initialized = true;
    start_rx();
    ESP_LOGI(TAG, "PCBA 07 SX1262 ready on CH3 (868.000 MHz, SF9/BW125/CR4:7, +14 dBm, HW-CRC16, Sync=0x%04X)",
             OMB_LORA_SYNC_WORD);
    return true;
}

void Sx1262LoRa::set_alarm_callback(lora_alarm_cb_t cb) {
    m_alarm_cb = cb;
}

bool Sx1262LoRa::provision_home_key(const OmbHomeKeyProvision_t& prov) {
    if (!m_keys.provision_home_key(prov)) return false;
    nvs_handle_t nvs;
    if (nvs_open("fob_lora", NVS_READWRITE, &nvs) == ESP_OK) {
        nvs_set_blob(nvs, "home_key", &prov, sizeof(prov));
        nvs_commit(nvs);
        nvs_close(nvs);
    }
    return true;
}

bool Sx1262LoRa::set_paired_bike_key(uint16_t key_id, const uint8_t key_16b[16]) {
    if (m_keys.add_or_update_peer_link(key_id, key_16b) < 0) return false;
    OmbHomeKeyProvision_t bike_prov = {};
    bike_prov.key_id = key_id;
    memcpy(bike_prov.aes128_key, key_16b, 16);
    nvs_handle_t nvs;
    if (nvs_open("fob_lora", NVS_READWRITE, &nvs) == ESP_OK) {
        nvs_set_blob(nvs, "bike_key", &bike_prov, sizeof(bike_prov));
        nvs_commit(nvs);
        nvs_close(nvs);
    }
    return true;
}

bool Sx1262LoRa::start_rx() {
    if (!m_initialized) return false;
    return s_fob_radio.start_rx(OMB_LORA_CH3_HOME_FOB);
}

bool Sx1262LoRa::send_bike_command(OmbKeyfobCmdCode cmd_code, uint16_t batt_mv) {
    if (!m_initialized) return false;
    OmbKeyfobCmdPayload_t pkt = {};
    pkt.cmd              = static_cast<uint8_t>(cmd_code);
    pkt.armed_state      = (cmd_code == OMB_FOB_CMD_ARM) ? 1u : 0u;
    pkt.ref_frame_cnt_lo = 0u;
    pkt.bike_soc_pct     = 0xFFu;
    pkt.fob_soc_pct      = batt_mv_to_soc_pct(batt_mv);

    uint8_t wire[OMB_LORA_MAX_FIFO_BYTES];
    size_t wire_len = 0;
    if (!m_keys.encode_frame(OMB_TARGET_BIKE, OMB_LORA_CH3_HOME_FOB,
                             OMB_PKT_KEYFOB_CMD, 0x08u,
                             reinterpret_cast<const uint8_t*>(&pkt), sizeof(pkt),
                             wire, sizeof(wire), &wire_len, 0)) {
        ESP_LOGW(TAG, "Cannot send Fob->Bike cmd 0x%02X: bike link key not paired", (unsigned)cmd_code);
        return false;
    }

    bool ok = s_fob_radio.transmit(OMB_LORA_CH3_HOME_FOB, wire, wire_len);
    start_rx();
    return ok;
}

bool Sx1262LoRa::send_sos_panic(uint16_t batt_mv) {
    if (!m_initialized) return false;
    bool any_ok = false;

    // 1. Encrypted status/SOS beacon to Smart Home Gateway (K_fob_home, dir=0)
    OmbTrackerBeaconPayload_t trk = {};
    trk.batt_mv         = batt_mv;
    trk.device_class    = OMB_DEV_CLASS_SMART_KEYFOB;
    trk.state_flags     = OMB_TRK_FLAG_MOVING | OMB_TRK_FLAG_PARKED_ARMED;
    trk.temp_c_offset40 = 60u;

    uint8_t wire[OMB_LORA_MAX_FIFO_BYTES];
    size_t wire_len = 0;
    if (m_keys.encode_frame(OMB_TARGET_HOME, OMB_LORA_CH3_HOME_FOB,
                            OMB_PKT_TRACKER_BEACON, 0x08u,
                            reinterpret_cast<const uint8_t*>(&trk), sizeof(trk),
                            wire, sizeof(wire), &wire_len)) {
        any_ok |= s_fob_radio.transmit(OMB_LORA_CH3_HOME_FOB, wire, wire_len, true);
    }

    // 2. Also notify paired bike (K_omb_fob, dir=0)
    any_ok |= send_bike_command(OMB_FOB_CMD_FIND_BIKE, batt_mv);
    start_rx();
    return any_ok;
}

bool Sx1262LoRa::send_low_battery_shutdown(uint16_t batt_mv) {
    if (!m_initialized) return false;
    OmbTrackerBeaconPayload_t trk = {};
    trk.batt_mv         = batt_mv;
    trk.device_class    = OMB_DEV_CLASS_SMART_KEYFOB;
    trk.state_flags     = OMB_TRK_FLAG_LOW_BATT;
    trk.temp_c_offset40 = 60u;

    uint8_t wire[OMB_LORA_MAX_FIFO_BYTES];
    size_t wire_len = 0;
    if (!m_keys.encode_frame(OMB_TARGET_HOME, OMB_LORA_CH3_HOME_FOB,
                             OMB_PKT_TRACKER_BEACON, 0x08u,
                             reinterpret_cast<const uint8_t*>(&trk), sizeof(trk),
                             wire, sizeof(wire), &wire_len)) {
        return false;
    }

    bool ok = s_fob_radio.transmit(OMB_LORA_CH3_HOME_FOB, wire, wire_len);
    start_rx();
    return ok;
}

void Sx1262LoRa::update() {
    if (!m_initialized) return;
    if (gpio_get_level(KEYFOB_PIN_LORA_DIO1) == 0) return;

    uint8_t raw[OMB_LORA_MAX_FIFO_BYTES];
    size_t raw_len = 0;
    int8_t rssi = 0;
    int8_t snr = 0;
    if (!s_fob_radio.poll_rx(raw, sizeof(raw), &raw_len, &rssi, &snr)) {
        return;
    }

    OmbLoraDecodedFrame_t frame = {};
    OmbLoraDecodeStatus st = m_keys.decode_frame(OMB_LORA_CH3_HOME_FOB,
                                                 OMB_ROLE_KEYFOB_PCBA07,
                                                 raw, raw_len, &frame);
    if (st != OMB_DECODE_OK) {
        ESP_LOGW(TAG, "Dropped CH3 RX frame (status=%u, len=%u, RSSI=%d)",
                 (unsigned)st, (unsigned)raw_len, (int)rssi);
        return;
    }

    frame.rssi_dbm = rssi;
    frame.snr_db   = snr;
    if (m_alarm_cb) {
        m_alarm_cb(frame, rssi);
    }
}
