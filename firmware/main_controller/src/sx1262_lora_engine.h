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
// OpenMotorBridge v10.1 - Onboard Semtech SX1262 4-Channel LoRa Engine (PCBA 01, U10)
// SSOT: data/lora_rf_plan.json (OMB-LORA-SSOT-2026-V2)
// Exact KiCad Pinout (openmotorbridge_main.kicad_pcb -> main_box_config.h):
//   SPI_SCK  = GPIO 2  (U2 Pad 4  -> U10 Pin 20)
//   SPI_MISO = GPIO 4  (U2 Pad 6  -> U10 Pin 18)
//   SPI_MOSI = GPIO 5  (U2 Pad 7  -> U10 Pin 19)
//   LORA_NSS = GPIO 39 (U2 Pad 24 -> U10 Pin 21)
//   LORA_RST = GPIO 38 (U2 Pad 23 -> U10 Pin 1)
//   LORA_BUSY= GPIO 25 (U2 Pad 20 -> U10 Pin 14)
//   LORA_DIO1= GPIO 24 (U2 Pad 19 -> U10 Pin 15)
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

#define LORA_FLAG_NONE                OMB_TRK_FLAG_NONE
#define LORA_FLAG_HAS_FIX             OMB_TRK_FLAG_GNSS_VALID
#define LORA_FLAG_MOVING              OMB_TRK_FLAG_MOVING
#define LORA_FLAG_PARKED_ARMED        OMB_TRK_FLAG_PARKED_ARMED
#define LORA_FLAG_LOW_BATT            OMB_TRK_FLAG_LOW_BATT
#define LORA_FLAG_KL15_CHARGING       OMB_TRK_FLAG_KL15_CHARGING

esp_err_t sx1262_lora_init(void);
bool      sx1262_lora_is_ready(void);

esp_err_t sx1262_lora_provision_home_key(const OmbHomeKeyProvision_t *prov);
esp_err_t sx1262_lora_add_paired_fob(uint16_t key_id, const uint8_t key_16b[16]);
esp_err_t sx1262_lora_revoke_fob(uint16_t key_id);
esp_err_t sx1262_lora_set_group_session(uint16_t group_id, const uint8_t key_16b[16]);

// CH1 (868.200 MHz, Open) - Group Announce (no GPS), X25519 ECDH Join & Emergency eCall (0xFF)
esp_err_t sx1262_lora_send_group_announce(const OmbGroupAnnouncePayload_t *announce);
esp_err_t sx1262_lora_request_group_join(uint16_t target_group_id);
esp_err_t sx1262_lora_send_emergency_ecall(uint8_t alert_subtype, double lat, double lon, uint16_t valid_ms);

// CH2 (868.450 MHz, AES-128-GCM K_group) - Group Radar, FRW Bridge Lock & Lifecycle Control
esp_err_t sx1262_lora_send_group_radar(const OmbGroupRadarPayload_t *radar);
esp_err_t sx1262_lora_send_frw_lock(const OmbFrwBridgeLockPayload_t *frw);
esp_err_t sx1262_lora_send_group_control(const OmbGroupControlPayload_t *ctrl);

// CH3 (868.000 MHz, AES-128-GCM) - Smart Home Tracker, Bike Alarm & Battery Health
esp_err_t sx1262_lora_send_smarthome_beacon(LoRaNodeId_t node_id, double lat, double lon,
                                            float speed_kmh, uint16_t vehicle_batt_mv,
                                            bool is_moving, uint8_t flags);
esp_err_t sx1262_lora_send_bike_alarm(uint8_t alarm_source, uint8_t severity,
                                      double lat, double lon,
                                      uint16_t v_kl30_mv, uint8_t ups_soc_pct);
esp_err_t sx1262_lora_send_battery_warning(uint16_t vehicle_batt_mv, uint8_t ups_soc_pct);

// CH4 (869.525 MHz, +22 dBm / 10% DC, AES-128-GCM K_group) - Split Rescue & PTT Voice Bursts
esp_err_t sx1262_lora_send_split_rescue(const OmbSplitRescuePayload_t *split);
esp_err_t sx1262_lora_send_convoy_status(LoRaHumanLoopStatus_t status, double lat, double lon,
                                         float speed_kmh, float heading_deg);
esp_err_t sx1262_lora_send_voice_burst(uint8_t codec_id, uint8_t talk_burst_id,
                                       const uint8_t *codec_data, size_t total_len);
// Strict Ch 04 §3.4 One-Way Rule: compresses & transmits ONLY local driver mic PCM over CH4!
esp_err_t sx1262_lora_tx_local_voice_burst(const int16_t *pcm_8k, size_t sample_count);

// Ch 04 §3.2+3.3 FRW + DNT Bridge Arbiter API (called by audio_dsp_pipeline.cpp)
bool sx1262_lora_frw_request_translation(uint8_t src_net, uint8_t dst_net, bool incoming_has_dnt);
void sx1262_lora_frw_release_translation(uint8_t src_net, uint8_t dst_net);

// Mode-Aware RX Channel Scheduler + Full RX Dispatch (all 9 Bike/Fob packet types)
void      sx1262_lora_poll_rx(void);
void      sx1262_lora_set_ignition_state(bool ignition_on);
bool      sx1262_lora_is_bike_armed(void);
esp_err_t sx1262_lora_enter_sentry_mode(void);

#ifdef __cplusplus
}
#endif
