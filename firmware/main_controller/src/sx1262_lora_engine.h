#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "esp_err.h"
#include "omb_lora_rf_plan.h"
#include "omb_lora_packets.h"

#ifdef __cplusplus
extern "C" {
#endif

// =============================================================================
// OpenMotorBridge v10.0 - Onboard Semtech SX1262 4-Channel LoRa Engine (PCBA 01, U10)
// SSOT: data/lora_rf_plan.json (OMB-LORA-SSOT-2026-V2)
// Exact KiCad Pinout (openmotorbridge_main.kicad_pcb):
//   SPI_SCK  = GPIO 12 (U2 Pad 4  -> U10 Pin 20)
//   SPI_MISO = GPIO 13 (U2 Pad 6  -> U10 Pin 18)
//   SPI_MOSI = GPIO 11 (U2 Pad 7  -> U10 Pin 19)
//   LORA_NSS = GPIO 10 (U2 Pad 24 -> U10 Pin 21)
//   LORA_RST = GPIO 7  (U2 Pad 23 -> U10 Pin 1)
//   LORA_BUSY= GPIO 21 (U2 Pad 20 -> U10 Pin 14)
//   LORA_DIO1= GPIO 14 (U2 Pad 19 -> U10 Pin 15)
// =============================================================================

typedef enum : uint8_t {
    LORA_STATUS_NORMAL_TELEMETRY      = 0x00,
    LORA_STATUS_LEFT_INTENTIONALLY    = 0x01,
    LORA_STATUS_TECH_STOP_WAIT        = 0x02,
    LORA_STATUS_UNCONFIRMED_EMERGENCY = 0x03
} LoRaHumanLoopStatus_t;

typedef enum : uint8_t {
    LORA_NODE_TAG_0                   = 0x00,
    LORA_NODE_TAG_1                   = 0x01,
    LORA_NODE_TAG_2                   = 0x02,
    LORA_NODE_TAG_3                   = 0x03,
    LORA_NODE_VEHICLE_MOTORCYCLE      = 0x04,
    LORA_NODE_VEHICLE_SUPPORT_VAN     = 0x05,
    LORA_NODE_VEHICLE_3               = 0x06,
    LORA_NODE_VEHICLE_4               = 0x07,
    LORA_NODE_KEYFOB_PAGER            = 0x08,
    LORA_NODE_SMARTHOME_GATEWAY       = 0x09
} LoRaNodeId_t;

// Compatibility bitmask aliases mapped onto OmbTrackerStateFlags
#define LORA_FLAG_NONE                OMB_TRK_FLAG_NONE
#define LORA_FLAG_HAS_FIX             OMB_TRK_FLAG_GNSS_VALID
#define LORA_FLAG_MOVING              OMB_TRK_FLAG_MOVING
#define LORA_FLAG_PARKED_ARMED        OMB_TRK_FLAG_PARKED_ARMED
#define LORA_FLAG_LOW_BATT            OMB_TRK_FLAG_LOW_BATT
#define LORA_FLAG_KL15_CHARGING       OMB_TRK_FLAG_KL15_CHARGING

/**
 * @brief Initializes SX1262 (U10) over SPI2 with TCXO 1.8V, EU868 Image Cal, SyncWord 0x1424
 *        and enters RX on CH3 (868.000 MHz).
 */
esp_err_t sx1262_lora_init(void);
bool      sx1262_lora_is_ready(void);

/**
 * @brief Backend-agnostic 18-byte BLE-GATT Home Key Provisioning (OmbHomeKeyProvision_t)
 */
esp_err_t sx1262_lora_provision_home_key(const OmbHomeKeyProvision_t *prov);

/**
 * @brief Manage paired Smart-Keyfob BLE-ECDH direct links (up to 4 Fobs, individual revocation)
 */
esp_err_t sx1262_lora_add_paired_fob(uint16_t key_id, const uint8_t key_16b[16]);
esp_err_t sx1262_lora_revoke_fob(uint16_t key_id);

/**
 * @brief Set ephemeral Convoy Group Session Key (CH2 & CH4)
 */
esp_err_t sx1262_lora_set_group_session(uint16_t group_id, const uint8_t key_16b[16]);

/**
 * @brief CH1 (868.200 MHz, Open) - Group Announce (no GPS), X25519 ECDH Join & Emergency eCall (0xFF)
 */
esp_err_t sx1262_lora_send_group_announce(const OmbGroupAnnouncePayload_t *announce);
esp_err_t sx1262_lora_request_group_join(uint16_t target_group_id);
esp_err_t sx1262_lora_send_emergency_ecall(uint8_t alert_subtype, double lat, double lon, uint16_t valid_ms);

/**
 * @brief CH2 (868.450 MHz, AES-128-GCM K_group) - Group Radar & FRW Bridge Lock
 */
esp_err_t sx1262_lora_send_group_radar(const OmbGroupRadarPayload_t *radar);
esp_err_t sx1262_lora_send_frw_lock(const OmbFrwBridgeLockPayload_t *frw);

/**
 * @brief CH3 (868.000 MHz, AES-128-GCM) - Smart Home Tracker, Bike Alarm & Battery Health
 */
esp_err_t sx1262_lora_send_smarthome_beacon(LoRaNodeId_t node_id, double lat, double lon,
                                            float speed_kmh, uint16_t vehicle_batt_mv,
                                            bool is_moving, uint8_t flags);
esp_err_t sx1262_lora_send_bike_alarm(uint8_t alarm_source, uint8_t severity,
                                      double lat, double lon,
                                      uint16_t v_kl30_mv, uint8_t ups_soc_pct);
esp_err_t sx1262_lora_send_battery_warning(uint16_t vehicle_batt_mv, uint8_t ups_soc_pct);

/**
 * @brief CH4 (869.525 MHz, +22 dBm / 10% DC, AES-128-GCM K_group) - Split Rescue & Codec2 PTT Voice
 */
esp_err_t sx1262_lora_send_convoy_status(LoRaHumanLoopStatus_t status, double lat, double lon,
                                         float speed_kmh, float heading_deg);
esp_err_t sx1262_lora_send_voice_burst(uint8_t codec_id, uint8_t talk_burst_id,
                                       const uint8_t *codec_data, size_t total_len);

/**
 * @brief Poll SX1262 RX FIFO, authenticate/decrypt and dispatch Keyfob commands (ARM/DISARM/ACK)
 */
void      sx1262_lora_poll_rx(void);
bool      sx1262_lora_is_bike_armed(void);

/**
 * @brief Enter low-power RX duty-cycle sentry mode on CH3 (< 1.2 mA)
 */
esp_err_t sx1262_lora_enter_sentry_mode(void);

#ifdef __cplusplus
}
#endif
