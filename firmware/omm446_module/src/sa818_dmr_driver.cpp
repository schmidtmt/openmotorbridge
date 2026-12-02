#include "sa818_dmr_driver.h"
#include <stdio.h>
#include <string.h>
#include "esp_log.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "DMR818S";

static void IRAM_ATTR dmr818s_spken_isr_handler(void *arg) {
    Sa818DmrDriver *driver = static_cast<Sa818DmrDriver*>(arg);
    int level = gpio_get_level(OMM446_PIN_SA818_SQL);
    // NiceRF DMR818S Pin 18 SPKEN: HIGH = Voice/Audio active, LOW = Standby/Muted
    driver->handleSquelchIsr(level == 1);
}

uint16_t Sa818DmrDriver::computeChecksum(const uint8_t *buf, size_t len) {
    uint32_t sum = 0;
    while (len > 1) {
        sum += static_cast<uint32_t>((static_cast<uint16_t>(buf[0]) << 8) | buf[1]);
        buf += 2;
        len -= 2;
    }
    if (len == 1) {
        sum += static_cast<uint32_t>(buf[0]) << 8;
    }
    while (sum >> 16) {
        sum = (sum & 0xFFFFU) + (sum >> 16);
    }
    return static_cast<uint16_t>(sum ^ 0xFFFFU);
}

Sa818DmrDriver::Sa818DmrDriver()
    : m_squelch_cb(nullptr),
      m_squelch_user_ctx(nullptr),
      m_ptt_start_tick(0),
      m_spken_dirty(false),
      m_spken_pending_state(false),
      m_initialized(false)
{
    // Default: Analog PMR446 Channel 8 (446.09375 MHz)
    m_state.mode = SA818_MODE_ANALOG_FM;
    m_state.channel = 8;
    m_state.tx_freq_mhz = OMM446_CHANNEL_FREQS[7];
    m_state.rx_freq_mhz = OMM446_CHANNEL_FREQS[7];
    m_state.ctcss_index = 16;          // 114.8 Hz
    m_state.dmr_color_code = 1;        // Color Code 1
    m_state.dmr_slot = 1;              // Time Slot 1
    m_state.squelch_level = 3;         // Squelch 3 of 9
    m_state.volume_level = 6;          // Volume 6 of 9
    m_state.power = DMR818_PWR_LOW_0_5W;
    m_state.is_sleeping = false;
    m_state.is_transmitting = false;
    m_state.is_receiving = false;
    m_state.last_rssi_dbm = -105;
    memset(m_state.fw_version, 0, sizeof(m_state.fw_version));
}

esp_err_t Sa818DmrDriver::init() {
    ESP_LOGI(TAG, "Initializing NiceRF DMR818S-U on UART%d @ %d Bd (TX=%d, RX=%d, CS=%d, PTT=%d, SPKEN=%d)...",
             OMM446_UART_PORT, OMM446_UART_BAUDRATE,
             OMM446_PIN_SA818_TXD, OMM446_PIN_SA818_RXD,
             OMM446_PIN_SA818_PWR_HL, OMM446_PIN_SA818_PTT, OMM446_PIN_SA818_SQL);

    // 1. Configure Hardware GPIOs
    gpio_config_t io_conf = {};
    io_conf.intr_type = GPIO_INTR_DISABLE;
    io_conf.mode = GPIO_MODE_OUTPUT;
    io_conf.pin_bit_mask = (1ULL << OMM446_PIN_SA818_PTT) | (1ULL << OMM446_PIN_SA818_PWR_HL);
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    gpio_config(&io_conf);

    // PTT Pin 14: HIGH = RX Idle (Active-LOW = TX)
    gpio_set_level(OMM446_PIN_SA818_PTT, 1);
    // CS Pin 13 (OMM446_PIN_SA818_PWR_HL): HIGH = Active Working Mode (LOW = Sleep < 55 uA)
    gpio_set_level(OMM446_PIN_SA818_PWR_HL, 1);
    m_state.is_sleeping = false;

    // SPKEN Pin 18 (OMM446_PIN_SA818_SQL): HIGH = Voice Active, LOW = Muted
    io_conf.intr_type = GPIO_INTR_ANYEDGE;
    io_conf.mode = GPIO_MODE_INPUT;
    io_conf.pin_bit_mask = (1ULL << OMM446_PIN_SA818_SQL);
    io_conf.pull_down_en = GPIO_PULLDOWN_ENABLE;
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    gpio_config(&io_conf);

    esp_err_t isr_ret = gpio_install_isr_service(0);
    if (isr_ret != ESP_OK && isr_ret != ESP_ERR_INVALID_STATE) {
        ESP_LOGW(TAG, "gpio_install_isr_service returned %s", esp_err_to_name(isr_ret));
    }
    gpio_isr_handler_add(OMM446_PIN_SA818_SQL, dmr818s_spken_isr_handler, this);

    // 2. Configure UART (57600 Bd, 8N1)
    uart_config_t uart_config = {};
    uart_config.baud_rate  = OMM446_UART_BAUDRATE;
    uart_config.data_bits  = UART_DATA_8_BITS;
    uart_config.parity     = UART_PARITY_DISABLE;
    uart_config.stop_bits  = UART_STOP_BITS_1;
    uart_config.flow_ctrl  = UART_HW_FLOWCTRL_DISABLE;
    uart_config.source_clk = UART_SCLK_DEFAULT;

    ESP_ERROR_CHECK(uart_param_config(OMM446_UART_PORT, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(OMM446_UART_PORT, OMM446_PIN_SA818_TXD, OMM446_PIN_SA818_RXD,
                                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
    esp_err_t uart_ret = uart_driver_install(OMM446_UART_PORT, 1024, 512, 0, NULL, 0);
    if (uart_ret != ESP_OK && uart_ret != ESP_ERR_INVALID_STATE) {
        return uart_ret;
    }

    // 3. Wait for DMR818S boot after CS=HIGH (datasheet typical start time ~2000 ms; poll early)
    esp_err_t ret = ESP_FAIL;
    for (int attempt = 0; attempt < 5; ++attempt) {
        vTaskDelay(pdMS_TO_TICKS(attempt == 0 ? 500 : 500));
        ret = connectHandshake();
        if (ret == ESP_OK) {
            break;
        }
        ESP_LOGW(TAG, "DMR818S handshake attempt %d/5 waiting for module ready...", attempt + 1);
    }

    if (ret == ESP_OK) {
        setMicGain(5);
        setVolume(m_state.volume_level);
        setPowerLevel(m_state.power);
        applyChannelConfig();
        m_initialized = true;
        ESP_LOGI(TAG, "✓ NiceRF DMR818S-U ready (FW='%s')", m_state.fw_version);
    } else {
        ESP_LOGE(TAG, "Failed to communicate with NiceRF DMR818S-U on UART%d @ 57600 Bd", OMM446_UART_PORT);
    }

    return ret;
}

esp_err_t Sa818DmrDriver::setSleep(bool sleep_enable) {
    if (sleep_enable) {
        setPtt(false);
        gpio_set_level(OMM446_PIN_SA818_PWR_HL, 0); // CS LOW -> Sleep (< 55 uA after ~3s)
        m_state.is_sleeping = true;
        ESP_LOGI(TAG, "DMR818S entering hardware sleep (CS=LOW)");
        return ESP_OK;
    }

    gpio_set_level(OMM446_PIN_SA818_PWR_HL, 1); // CS HIGH -> Active
    m_state.is_sleeping = false;
    ESP_LOGI(TAG, "DMR818S waking from sleep (CS=HIGH)");
    return ESP_OK;
}

esp_err_t Sa818DmrDriver::connectHandshake() {
    uint8_t resp[32] = {0};
    size_t resp_len = 0;
    esp_err_t ret = sendBinaryFrame(DMR818_CMD_FW_VERSION, DMR818_RW_READ,
                                    nullptr, 0, resp, sizeof(resp) - 1, &resp_len, 400);
    if (ret == ESP_OK) {
        memset(m_state.fw_version, 0, sizeof(m_state.fw_version));
        size_t copy_len = resp_len < (sizeof(m_state.fw_version) - 1) ? resp_len : (sizeof(m_state.fw_version) - 1);
        memcpy(m_state.fw_version, resp, copy_len);
        ESP_LOGI(TAG, "DMR818S handshake OK (CMD 0x25 FW='%s', %u bytes)", m_state.fw_version, (unsigned)resp_len);
        return ESP_OK;
    }
    return ret;
}

esp_err_t Sa818DmrDriver::setRadioMode(Sa818RadioMode_t mode) {
    if (m_state.mode == mode) return ESP_OK;
    m_state.mode = mode;
    ESP_LOGI(TAG, "Switching Radio Mode -> %s",
             mode == SA818_MODE_DIGITAL_DMR ? "DIGITAL DMR TIER I/II" : "ANALOG PMR446 FM");
    return applyChannelConfig();
}

esp_err_t Sa818DmrDriver::setChannel(uint8_t channel) {
    if (channel < 1 || channel > OMM446_NUM_CHANNELS) {
        return ESP_ERR_INVALID_ARG;
    }
    m_state.channel = channel;
    m_state.tx_freq_mhz = OMM446_CHANNEL_FREQS[channel - 1];
    m_state.rx_freq_mhz = OMM446_CHANNEL_FREQS[channel - 1];
    ESP_LOGI(TAG, "Setting PMR446 Channel %u (%.5f MHz)", m_state.channel, m_state.tx_freq_mhz);
    return applyChannelConfig();
}

esp_err_t Sa818DmrDriver::nextChannel() {
    uint8_t next = (m_state.channel >= OMM446_NUM_CHANNELS) ? 1 : (m_state.channel + 1);
    return setChannel(next);
}

esp_err_t Sa818DmrDriver::prevChannel() {
    uint8_t prev = (m_state.channel <= 1) ? OMM446_NUM_CHANNELS : (m_state.channel - 1);
    return setChannel(prev);
}

esp_err_t Sa818DmrDriver::setCtcss(uint8_t ctcss_index) {
    if (ctcss_index > 51) return ESP_ERR_INVALID_ARG;
    m_state.ctcss_index = ctcss_index;
    return applyChannelConfig();
}

esp_err_t Sa818DmrDriver::setDmrColorCode(uint8_t color_code) {
    if (color_code > 15) {
        // Accept 1..16 UI range and wrap 16 -> 0..15 hardware Color Code
        if (color_code == 16) {
            color_code = 0;
        } else {
            return ESP_ERR_INVALID_ARG;
        }
    }
    m_state.dmr_color_code = color_code;
    return applyChannelConfig();
}

esp_err_t Sa818DmrDriver::setVolume(uint8_t volume_1_to_9) {
    if (volume_1_to_9 < 1) volume_1_to_9 = 1;
    if (volume_1_to_9 > 9) volume_1_to_9 = 9;
    m_state.volume_level = volume_1_to_9;

    uint8_t payload[1] = { volume_1_to_9 };
    return sendBinaryFrame(DMR818_CMD_VOLUME, DMR818_RW_WRITE, payload, sizeof(payload), nullptr, 0, nullptr);
}

esp_err_t Sa818DmrDriver::setSquelch(uint8_t sq_level_0_to_9) {
    if (sq_level_0_to_9 > 9) sq_level_0_to_9 = 9;
    m_state.squelch_level = sq_level_0_to_9;
    if (m_state.mode == SA818_MODE_ANALOG_FM) {
        uint8_t payload[1] = { sq_level_0_to_9 };
        return sendBinaryFrame(DMR818_CMD_SQUELCH, DMR818_RW_WRITE, payload, sizeof(payload), nullptr, 0, nullptr);
    }
    return ESP_OK;
}

esp_err_t Sa818DmrDriver::setMicGain(uint8_t gain_1_to_8) {
    if (gain_1_to_8 < 1) gain_1_to_8 = 1;
    if (gain_1_to_8 > 8) gain_1_to_8 = 8;
    uint8_t payload[1] = { gain_1_to_8 };
    return sendBinaryFrame(DMR818_CMD_MIC_GAIN, DMR818_RW_WRITE, payload, sizeof(payload), nullptr, 0, nullptr);
}

esp_err_t Sa818DmrDriver::setAudioFilters(bool pre_emphasis, bool high_pass, bool low_pass) {
    // DMR818S performs digital baseband filtering internally; retained for API compatibility.
    (void)pre_emphasis;
    (void)high_pass;
    (void)low_pass;
    return ESP_OK;
}

esp_err_t Sa818DmrDriver::setPtt(bool active) {
    if (active) {
        if (m_state.is_sleeping) {
            setSleep(false);
        }
        gpio_set_level(OMM446_PIN_SA818_PTT, 0); // Active-LOW = TX
        m_state.is_transmitting = true;
        m_ptt_start_tick = xTaskGetTickCount();
        ESP_LOGI(TAG, "TX PTT ACTIVE [CH%u, %.5f MHz, %s, %s]",
                 m_state.channel, m_state.tx_freq_mhz,
                 m_state.mode == SA818_MODE_DIGITAL_DMR ? "DMR" : "Analog FM",
                 m_state.power == DMR818_PWR_HIGH_2_0W ? "2.0W" : "0.5W");
    } else {
        gpio_set_level(OMM446_PIN_SA818_PTT, 1); // HIGH = RX Idle
        m_state.is_transmitting = false;
        m_ptt_start_tick = 0;
        ESP_LOGI(TAG, "TX PTT RELEASED (RX Standby)");
    }
    return ESP_OK;
}

esp_err_t Sa818DmrDriver::setPowerLevel(Sa818PowerLevel_t level) {
    m_state.power = level;
    // NiceRF DMR818S RF power is set via CMD 0x17: 0x00 = Low (0.5 W), 0x01 = High (1-2 W)
    uint8_t payload[1] = { static_cast<uint8_t>(level == DMR818_PWR_HIGH_2_0W ? 0x01 : 0x00) };
    esp_err_t ret = sendBinaryFrame(DMR818_CMD_RF_POWER, DMR818_RW_WRITE,
                                    payload, sizeof(payload), nullptr, 0, nullptr);
    ESP_LOGI(TAG, "RF Output Power CMD 0x17 -> %s (%s)",
             level == DMR818_PWR_HIGH_2_0W ? "HIGH (2.0W Pod/Export)" : "LOW (0.5W PMR446/Helmet)",
             esp_err_to_name(ret));
    return ret;
}

int8_t Sa818DmrDriver::pollRssi() {
    if (m_state.is_sleeping || m_state.is_transmitting) {
        return m_state.last_rssi_dbm;
    }
    uint8_t resp[4] = {0};
    size_t resp_len = 0;
    esp_err_t ret = sendBinaryFrame(DMR818_CMD_RSSI, DMR818_RW_READ,
                                    nullptr, 0, resp, sizeof(resp), &resp_len, 200);
    if (ret == ESP_OK && resp_len >= 1) {
        // DMR818S CMD 0x05 returns unsigned RSSI magnitude (typical dBm = -130 + raw or negative byte)
        int16_t raw = resp[0];
        if (raw > 127) {
            m_state.last_rssi_dbm = static_cast<int8_t>(raw - 256);
        } else {
            m_state.last_rssi_dbm = static_cast<int8_t>(-124 + (raw * 80 / 127));
        }
    }
    return m_state.last_rssi_dbm;
}

void Sa818DmrDriver::registerSquelchCallback(sa818_squelch_cb_t cb, void *user_ctx) {
    m_squelch_cb = cb;
    m_squelch_user_ctx = user_ctx;
}

void IRAM_ATTR Sa818DmrDriver::handleSquelchIsr(bool carrier_active) {
    // Only record state in ISR; never invoke I2C/SPI/logging callbacks from interrupt context
    m_spken_pending_state = carrier_active;
    m_spken_dirty = true;
}

void Sa818DmrDriver::pollSquelchState() {
    if (!m_spken_dirty) return;
    m_spken_dirty = false;
    bool active = m_spken_pending_state;
    if (m_state.is_receiving != active) {
        m_state.is_receiving = active;
        if (m_squelch_cb) {
            m_squelch_cb(active, m_squelch_user_ctx);
        }
    }
}

esp_err_t Sa818DmrDriver::sendBinaryFrame(uint8_t cmd, uint8_t rw,
                                          const uint8_t *payload, uint16_t payload_len,
                                          uint8_t *resp_data, size_t resp_max, size_t *resp_len,
                                          uint32_t timeout_ms) {
    if (m_state.is_sleeping) {
        return ESP_ERR_INVALID_STATE;
    }
    if (payload_len > 64) {
        return ESP_ERR_INVALID_SIZE;
    }

    // Frame: [0x68][CMD][R/W][S/R][CK_HI][CK_LO][LEN_HI][LEN_LO][DATA...][0x10]
    uint8_t frame[80];
    frame[0] = DMR818_FRAME_HEAD;
    frame[1] = cmd;
    frame[2] = rw;
    frame[3] = DMR818_SR_START;
    frame[4] = 0x00;
    frame[5] = 0x00;
    frame[6] = static_cast<uint8_t>((payload_len >> 8) & 0xFF);
    frame[7] = static_cast<uint8_t>(payload_len & 0xFF);
    if (payload && payload_len > 0) {
        memcpy(&frame[8], payload, payload_len);
    }
    frame[8 + payload_len] = DMR818_FRAME_TAIL;

    // NiceRF PcCheckSum covers CMD..end of DATA with CKSUM field zeroed (offsets 1 .. 7+payload_len)
    uint16_t cksum = computeChecksum(&frame[1], 7 + payload_len);
    frame[4] = static_cast<uint8_t>((cksum >> 8) & 0xFF);
    frame[5] = static_cast<uint8_t>(cksum & 0xFF);

    uart_flush_input(OMM446_UART_PORT);
    int written = uart_write_bytes(OMM446_UART_PORT, frame, 9 + payload_len);
    if (written != static_cast<int>(9 + payload_len)) {
        return ESP_FAIL;
    }

    // Read response frame: wait for 0x68 header + 7-byte meta + data + 0x10 tail
    uint8_t rx_buf[96];
    int rx_total = uart_read_bytes(OMM446_UART_PORT, rx_buf, sizeof(rx_buf), pdMS_TO_TICKS(timeout_ms));
    if (rx_total < 9) {
        return ESP_ERR_TIMEOUT;
    }

    // Find 0x68 header
    int start = -1;
    for (int i = 0; i <= rx_total - 9; ++i) {
        if (rx_buf[i] == DMR818_FRAME_HEAD && rx_buf[i + 1] == cmd) {
            start = i;
            break;
        }
    }
    if (start < 0) {
        return ESP_ERR_INVALID_RESPONSE;
    }

    const uint8_t *p = &rx_buf[start];
    uint16_t dlen = static_cast<uint16_t>((static_cast<uint16_t>(p[6]) << 8) | p[7]);
    if (start + 9 + dlen > rx_total || p[8 + dlen] != DMR818_FRAME_TAIL) {
        return ESP_ERR_INVALID_RESPONSE;
    }

    // Verify response checksum if non-zero (0x0000 bypass per NiceRF protocol)
    uint16_t rx_ck = static_cast<uint16_t>((static_cast<uint16_t>(p[4]) << 8) | p[5]);
    if (rx_ck != 0x0000) {
        uint8_t tmp[96];
        memcpy(tmp, &p[1], 7 + dlen);
        tmp[3] = 0x00; // zero CKSUM_HI
        tmp[4] = 0x00; // zero CKSUM_LO
        uint16_t calc_ck = computeChecksum(tmp, 7 + dlen);
        if (calc_ck != rx_ck) {
            ESP_LOGW(TAG, "CMD 0x%02X RX checksum mismatch (got 0x%04X, expected 0x%04X)", cmd, rx_ck, calc_ck);
            return ESP_ERR_INVALID_CRC;
        }
    }

    uint8_t sr = p[3];
    if (sr != DMR818_SR_DONE) {
        ESP_LOGW(TAG, "CMD 0x%02X returned status S/R=0x%02X", cmd, sr);
        return (sr == DMR818_SR_CHECKSUM_ERR) ? ESP_ERR_INVALID_CRC : ESP_FAIL;
    }

    if (resp_len) {
        *resp_len = dlen;
    }
    if (resp_data && resp_max > 0 && dlen > 0) {
        size_t n = dlen < resp_max ? dlen : resp_max;
        memcpy(resp_data, &p[8], n);
    }
    return ESP_OK;
}

esp_err_t Sa818DmrDriver::applyChannelConfig() {
    // 1. Select Analog vs Digital EEPROM channel bank via CMD 0x01 (FCC Note 3)
    uint8_t slot_idx = (m_state.mode == SA818_MODE_DIGITAL_DMR)
                           ? OMM446_DMR818_DIGITAL_SLOT
                           : OMM446_DMR818_ANALOG_SLOT;
    esp_err_t ret = sendBinaryFrame(DMR818_CMD_CHANNEL, DMR818_RW_WRITE, &slot_idx, 1, nullptr, 0, nullptr);
    if (ret != ESP_OK) {
        ESP_LOGW(TAG, "CMD 0x01 channel bank select (%u) failed: %s", slot_idx, esp_err_to_name(ret));
    }

    // 2. Program RX & TX frequencies in Hz (4-byte Little-Endian each) via CMD 0x0D
    uint32_t rx_hz = static_cast<uint32_t>(m_state.rx_freq_mhz * 1000000.0 + 0.5);
    uint32_t tx_hz = static_cast<uint32_t>(m_state.tx_freq_mhz * 1000000.0 + 0.5);
    uint8_t freq_payload[8] = {
        static_cast<uint8_t>(rx_hz & 0xFF),
        static_cast<uint8_t>((rx_hz >> 8) & 0xFF),
        static_cast<uint8_t>((rx_hz >> 16) & 0xFF),
        static_cast<uint8_t>((rx_hz >> 24) & 0xFF),
        static_cast<uint8_t>(tx_hz & 0xFF),
        static_cast<uint8_t>((tx_hz >> 8) & 0xFF),
        static_cast<uint8_t>((tx_hz >> 16) & 0xFF),
        static_cast<uint8_t>((tx_hz >> 24) & 0xFF),
    };
    ret = sendBinaryFrame(DMR818_CMD_FREQUENCY, DMR818_RW_WRITE, freq_payload, sizeof(freq_payload), nullptr, 0, nullptr);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "CMD 0x0D frequency write (%.5f MHz) failed: %s", m_state.tx_freq_mhz, esp_err_to_name(ret));
        return ret;
    }

    // 3. Apply mode-specific parameters
    if (m_state.mode == SA818_MODE_ANALOG_FM) {
        // 12.5 kHz narrowband PMR446 (CMD 0x32: 0x00 = 12.5 kHz, 0x01 = 25 kHz)
        uint8_t bw = 0x00;
        sendBinaryFrame(DMR818_CMD_ANALOG_BW, DMR818_RW_WRITE, &bw, 1, nullptr, 0, nullptr);

        // Squelch level (CMD 0x12)
        uint8_t sq = m_state.squelch_level;
        sendBinaryFrame(DMR818_CMD_SQUELCH, DMR818_RW_WRITE, &sq, 1, nullptr, 0, nullptr);

        // CTCSS mode & code (CMD 0x13: 0x00=Off, 0x01=CTCSS; CMD 0x14: [RX, TX])
        uint8_t ctcss_mode = (m_state.ctcss_index > 0) ? 0x01 : 0x00;
        sendBinaryFrame(DMR818_CMD_CTCSS_MODE, DMR818_RW_WRITE, &ctcss_mode, 1, nullptr, 0, nullptr);
        if (m_state.ctcss_index > 0) {
            uint8_t ctcss_pair[2] = { m_state.ctcss_index, m_state.ctcss_index };
            sendBinaryFrame(DMR818_CMD_CTCSS_CODE, DMR818_RW_WRITE, ctcss_pair, sizeof(ctcss_pair), nullptr, 0, nullptr);
        }

        ESP_LOGI(TAG, "Analog PMR446 tuned: CH%u (%.5f MHz, 12.5kHz, CTCSS %u, SQ %u)",
                 m_state.channel, m_state.tx_freq_mhz, m_state.ctcss_index, m_state.squelch_level);
    } else {
        // DMR Color Code (CMD 0x31: 0..15) & Time Slot (CMD 0x33: 0=Slot1, 1=Slot2)
        uint8_t cc = m_state.dmr_color_code & 0x0F;
        sendBinaryFrame(DMR818_CMD_COLOR_CODE, DMR818_RW_WRITE, &cc, 1, nullptr, 0, nullptr);

        uint8_t ts = (m_state.dmr_slot >= 2) ? 0x01 : 0x00;
        sendBinaryFrame(DMR818_CMD_TIME_SLOT, DMR818_RW_WRITE, &ts, 1, nullptr, 0, nullptr);

        ESP_LOGI(TAG, "Digital DMR tuned: CH%u (%.5f MHz, CC %u, Slot %u)",
                 m_state.channel, m_state.tx_freq_mhz, m_state.dmr_color_code, m_state.dmr_slot);
    }

    return ESP_OK;
}
