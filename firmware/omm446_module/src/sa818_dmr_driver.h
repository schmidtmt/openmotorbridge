#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "esp_err.h"
#include "omm446_config.h"

typedef enum {
    SA818_MODE_ANALOG_FM = 0,  // Standard PMR446 Analog FM (12.5 kHz)
    SA818_MODE_DIGITAL_DMR = 1 // Digital DMR Tier I/II Direct Mode (DMO TDMA)
} Sa818RadioMode_t;

typedef enum {
    SA818_PWR_LOW_0_2W  = 0,   // Legacy alias: 0.5W Low (PMR446 legal limit / Helmet SAR-Safe via CMD 0x17=0)
    SA818_PWR_HIGH_0_5W = 1,   // Legacy alias: 2.0W High (Pod / Export Mode via CMD 0x17=1)
    DMR818_PWR_LOW_0_5W = 0,
    DMR818_PWR_HIGH_2_0W = 1
} Sa818PowerLevel_t;

// NiceRF DMR818S-U Binary Protocol (0x68 ... 0x10) Command IDs (FCC 2AD66-DMR818S-U)
static constexpr uint8_t DMR818_FRAME_HEAD       = 0x68;
static constexpr uint8_t DMR818_FRAME_TAIL       = 0x10;
static constexpr uint8_t DMR818_RW_READ          = 0x00;
static constexpr uint8_t DMR818_RW_WRITE         = 0x01;
static constexpr uint8_t DMR818_SR_START         = 0x01;
static constexpr uint8_t DMR818_SR_DONE          = 0x00;
static constexpr uint8_t DMR818_SR_BUSY_FAIL     = 0x01;
static constexpr uint8_t DMR818_SR_CHAN_ERROR    = 0x02;
static constexpr uint8_t DMR818_SR_CHECKSUM_ERR  = 0x09;

static constexpr uint8_t DMR818_CMD_CHANNEL      = 0x01;
static constexpr uint8_t DMR818_CMD_VOLUME       = 0x02;
static constexpr uint8_t DMR818_CMD_STATUS       = 0x04;
static constexpr uint8_t DMR818_CMD_RSSI         = 0x05;
static constexpr uint8_t DMR818_CMD_MIC_GAIN     = 0x0B;
static constexpr uint8_t DMR818_CMD_FREQUENCY    = 0x0D;
static constexpr uint8_t DMR818_CMD_SQUELCH      = 0x12;
static constexpr uint8_t DMR818_CMD_CTCSS_MODE   = 0x13;
static constexpr uint8_t DMR818_CMD_CTCSS_CODE   = 0x14;
static constexpr uint8_t DMR818_CMD_RF_POWER     = 0x17;
static constexpr uint8_t DMR818_CMD_FW_VERSION   = 0x25;
static constexpr uint8_t DMR818_CMD_COLOR_CODE   = 0x31;
static constexpr uint8_t DMR818_CMD_ANALOG_BW    = 0x32;
static constexpr uint8_t DMR818_CMD_TIME_SLOT    = 0x33;

typedef struct {
    Sa818RadioMode_t mode;
    uint8_t channel;           // 1 .. 16
    double tx_freq_mhz;
    double rx_freq_mhz;
    uint8_t ctcss_index;       // 0 = Off, 1..38 for Analog FM
    uint8_t dmr_color_code;    // 0 .. 15 (1..16 mapped) for Digital DMR Tier I/II
    uint8_t dmr_slot;          // 1 or 2
    uint8_t squelch_level;     // 0 .. 9 (Default: 3)
    uint8_t volume_level;      // 1 .. 9 (Default: 6)
    Sa818PowerLevel_t power;
    bool is_sleeping;          // CS Pin 13 LOW = Sleep (< 55 uA)
    bool is_transmitting;      // PTT Pin 14 active-LOW state
    bool is_receiving;         // SPKEN Pin 18 active-HIGH voice detect
    int8_t last_rssi_dbm;      // S-Meter telemetry
    char fw_version[32];       // Queried via CMD 0x25
} Sa818State_t;

// Voice/Squelch state change callback signature (invoked safely in task context)
typedef void (*sa818_squelch_cb_t)(bool carrier_active, void *user_ctx);

class Sa818DmrDriver {
public:
    static Sa818DmrDriver& getInstance() {
        static Sa818DmrDriver instance;
        return instance;
    }

    esp_err_t init();
    esp_err_t connectHandshake();

    // Hardware Sleep Control via Pin 13 CS (OMM446_PIN_SA818_PWR_HL)
    esp_err_t setSleep(bool sleep_enable);

    // Mode & Channel Selection
    esp_err_t setRadioMode(Sa818RadioMode_t mode);
    esp_err_t setChannel(uint8_t channel); // 1 .. 16
    esp_err_t nextChannel();
    esp_err_t prevChannel();

    // CTCSS / Color Code configuration
    esp_err_t setCtcss(uint8_t ctcss_index);
    esp_err_t setDmrColorCode(uint8_t color_code);

    // Audio & Filter
    esp_err_t setVolume(uint8_t volume_1_to_9);
    esp_err_t setSquelch(uint8_t sq_level_0_to_9);
    esp_err_t setMicGain(uint8_t gain_1_to_8);
    esp_err_t setAudioFilters(bool pre_emphasis, bool high_pass, bool low_pass);

    // TX Keying (Hardware PTT Pin 14) & RF Power Select (CMD 0x17)
    esp_err_t setPtt(bool active);
    esp_err_t setPowerLevel(Sa818PowerLevel_t level);

    // Telemetry
    const Sa818State_t& getState() const { return m_state; }
    int8_t pollRssi();

    // Callback registration & task-context polling for SPKEN (Pin 18)
    void registerSquelchCallback(sa818_squelch_cb_t cb, void *user_ctx);
    void pollSquelchState();

    // ISR-safe flag setter (never invokes I2C/blocking callbacks directly from ISR)
    void handleSquelchIsr(bool carrier_active);

    // NiceRF official 16-bit checksum helper (public for unit testing)
    static uint16_t computeChecksum(const uint8_t *buf, size_t len);

private:
    Sa818DmrDriver();
    ~Sa818DmrDriver() = default;

    esp_err_t sendBinaryFrame(uint8_t cmd, uint8_t rw,
                              const uint8_t *payload, uint16_t payload_len,
                              uint8_t *resp_data, size_t resp_max, size_t *resp_len,
                              uint32_t timeout_ms = 400);
    esp_err_t applyChannelConfig();

    Sa818State_t m_state;
    sa818_squelch_cb_t m_squelch_cb;
    void *m_squelch_user_ctx;
    uint32_t m_ptt_start_tick;
    volatile bool m_spken_dirty;
    volatile bool m_spken_pending_state;
    bool m_initialized;
};
