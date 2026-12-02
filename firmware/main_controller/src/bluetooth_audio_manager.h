#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

// =============================================================================
// OpenMotorBridge - Feasycom FSC-BT802 (CSR8670) Bluetooth 5.1 Audio Hub (Central Box)
// =============================================================================
// Manages 3x dedicated Feasycom FSC-BT802 (Qualcomm CSR8670) Bluetooth 5.1 Audio Modules on PCBA 01:
//   - U9:  Smartphone Link (A2DP Sink, HFP 1.8 voice return < 20 ms, AVRCP 1.6)
//   - U13: Rider Helmet (A2DP Source, aptX/AAC/SBC, HFP 1.8 voice mic)
//   - U14: Pillion Helmet (A2DP Source, aptX/AAC/SBC, HFP 1.8 voice mic)
// Direct synchronous I2S DMA links to ESP32-S31 DSP.

#include "main_box_config.h"
#include "usb_backbone_types.h"

#define BT802_PHONE_UART_NUM    BT802_PHONE_UART_PORT
#define BT802_PHONE_PIN_TX      PIN_MAIN_BT_UART_TX  // U2 Pad 11 -> U9 Pin 17 (GPIO 7)
#define BT802_PHONE_PIN_RX      PIN_MAIN_BT_UART_RX  // U2 Pad 10 -> U9 Pin 18 (GPIO 6)
#define BT802_PHONE_PIN_EN      PIN_MAIN_BT_EN       // U2 Pad 9  -> U9 Pin 3  (GPIO 1)

// Backward compatibility defines
#define QCC3086_UART_NUM        BT802_PHONE_UART_NUM
#define QCC3086_PIN_TX          BT802_PHONE_PIN_TX
#define QCC3086_PIN_RX          BT802_PHONE_PIN_RX
#define QCC3086_PIN_EN          BT802_PHONE_PIN_EN
#define QCC3084_UART_NUM        BT802_PHONE_UART_NUM
#define QCC3084_PIN_TX          BT802_PHONE_PIN_TX
#define QCC3084_PIN_RX          BT802_PHONE_PIN_RX
#define QCC3084_PIN_EN          BT802_PHONE_PIN_EN

typedef enum {
    BT_ROLE_RIDER = 1,   // Primary Rider Helmet (Stream 1 / HFP Telephony)
    BT_ROLE_PAX   = 2    // Passenger / Sozius Helmet (Stream 2 / Synchronous A2DP)
} BtHeadsetRole_t;

typedef enum {
    BT_STATE_DISCONNECTED = 0,
    BT_STATE_SCANNING,
    BT_STATE_CONNECTING,
    BT_STATE_CONNECTED,
    BT_STATE_STREAMING
} BtHeadsetState_t;

typedef enum {
    BT_CODEC_SBC = 0,
    BT_CODEC_AAC,
    BT_CODEC_APTX,
    BT_CODEC_APTX_HD,
    BT_CODEC_APTX_ADAPTIVE,
    BT_CODEC_APTX_LL,
    BT_CODEC_LC3
} BtAudioCodec_t;

typedef enum {
    HFP_STATE_IDLE = 0,
    HFP_STATE_RINGING,
    HFP_STATE_CALL_ACTIVE,
    HFP_STATE_CALL_HELD
} HfpCallState_t;

typedef struct {
    BtHeadsetRole_t role;
    BtHeadsetState_t state;
    uint8_t mac[6];
    char name[32];
    uint8_t battery_pct;
    int8_t rssi_dbm;
    uint16_t latency_ms;
    BtAudioCodec_t codec;
    uint8_t volume_pct;
    bool is_mic_active;
} BtHeadsetInfo_t;

/**
 * @brief Initialize Qualcomm QCC3086 UART driver, hardware enable pin, and NVS pairings
 * @return ESP_OK on success
 */
esp_err_t bluetooth_audio_manager_init(void);

/**
 * @brief Start scanning for discoverable Bluetooth headsets
 * @param role 1 = Rider, 2 = Passenger
 * @param duration_s Scan duration in seconds
 */
void bt_audio_start_scan(uint8_t role, uint32_t duration_s);

/**
 * @brief Pair and connect to a specific headset MAC address
 * @param role 1 = Rider, 2 = Passenger
 * @param mac 6-byte target MAC address
 * @return true if connection initiation succeeded
 */
bool bt_audio_pair_device(uint8_t role, const uint8_t *mac);

/**
 * @brief Disconnect active headset connection
 * @param role 1 = Rider, 2 = Passenger
 */
void bt_audio_disconnect(uint8_t role);

/**
 * @brief Check if a headset role is actively connected
 */
bool bt_audio_is_connected(uint8_t role);

/**
 * @brief Retrieve real-time telemetry and status for a headset role
 */
void bt_audio_get_headset_info(uint8_t role, BtHeadsetInfo_t *out_info);

/**
 * @brief Set independent volume level for a headset role (0..100 %) via AVRCP
 */
void bt_audio_set_volume(uint8_t role, uint8_t volume_pct);

/**
 * @brief Configure aptX mode (High-Quality 24-bit/48kHz vs. Ultra Low-Latency < 20 ms)
 */
void bt_audio_set_aptx_mode(uint8_t role, bool low_latency);

/**
 * @brief Enable or disable LE Audio Auracast broadcast to unlimited headsets
 */
void bt_audio_enable_auracast(bool enable, const char *broadcast_name);

/**
 * @brief Query if Auracast broadcast is active
 */
bool bt_audio_is_auracast_active(void);

/**
 * @brief Answer an incoming telephone call via QCC3086 HFP 1.8 engine (ATA)
 */
void bt_audio_hfp_answer(void);

/**
 * @brief Reject or terminate an active telephone call via QCC3086 HFP 1.8 engine (ATH)
 */
void bt_audio_hfp_hangup(void);

/**
 * @brief Query current HFP telephony state
 */
HfpCallState_t bt_audio_hfp_get_state(void);

/**
 * @brief Request Front-Node FSC-BT802 Mode Switch (Mode A Headset vs. Mode B Speaker Output)
 * @param mode Target mode for Infotainment bridge
 */
void bt_audio_request_front_speaker_mode(FscBt802OperatingMode mode);

/**
 * @brief Modal Lenker-PTT event interceptor during phone calls
 * @param click_type 1=Single click, 2=Double click, 3=Long press
 * @return true if event was consumed modally by phone call logic, false if normal PTT
 */
bool bt_audio_handle_ptt_event(uint8_t click_type);

/**
 * @brief Push stereo PCM audio samples to the headset transmit ringbuffer
 * @return Number of samples written
 */
size_t bt_audio_write_stream_samples(uint8_t role, const int16_t *samples, size_t count);

/**
 * @brief Periodic driver maintenance task called from FreeRTOS supervisor
 * @param delta_ms Time elapsed in milliseconds
 */
void bt_audio_update(uint32_t delta_ms);

/**
 * @brief FreeRTOS background task handling UART telemetry from Qualcomm QCC3086
 */
void task_qcc3086_hub(void *pvParameters);
#define task_qcc3084_hub task_qcc3086_hub

// =============================================================================
// Phone 1 Cryptographic Identity & CTKD Link-Key Bridge (Cardo & Sena BLE GATT)
// =============================================================================
typedef struct {
    uint8_t mac[6];         // Intercom BD_ADDR
    uint8_t link_key[16];   // Raw 128-bit Link Key (LK) from QCC3086 UART
    uint8_t ble_ltk[16];    // Derived BLE LTK = h6(LK, "tmp1")
    bool    valid;          // True if valid keys are present
} PodBondingSecrets_t;

/**
 * @brief Derive BLE Long Term Key from Classic Link Key using Bluetooth CTKD h6()
 * @param link_key 16-byte raw Link Key (LK)
 * @param out_ble_ltk Output buffer for 16-byte BLE LTK
 */
void bt_audio_derive_ctkd_ltk(const uint8_t *link_key, uint8_t *out_ble_ltk);

/**
 * @brief Set or update raw Link Key for a Koffer-Pod (from QCC3086 UART or CAN/USB)
 * @param pod_id 1 = Left Pod, 2 = Right Pod
 * @param mac 6-byte Intercom BD_ADDR
 * @param link_key 16-byte raw Classic Link Key
 */
void bt_audio_set_pod_link_key(uint8_t pod_id, const uint8_t *mac, const uint8_t *link_key);

/**
 * @brief Retrieve Phone 1 bonding credentials for a Koffer-Pod to authenticate via BLE
 * @param pod_id 1 = Left Pod, 2 = Right Pod
 * @param out_secrets Destination buffer
 * @return true if valid Phone 1 credentials exist
 */
bool bt_audio_get_pod_secrets(uint8_t pod_id, PodBondingSecrets_t *out_secrets);

/**
 * @brief Inject derived CTKD Phone 1 BLE LTK into NimBLE Security Store for Cardo/Sena GATT authentication
 * @param pod_id 1 = Left Pod, 2 = Right Pod
 * @return ESP_OK on success
 */
esp_err_t bt_audio_inject_ble_bonding_key(uint8_t pod_id);

#ifdef __cplusplus
}
#endif
