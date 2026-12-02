#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "omb_lora_packets.h"

#ifdef __cplusplus
extern "C" {
#endif

// =============================================================================
// OpenMotorBridge - Chapter 04 Zero-Touch Group Lifecycle & Split Fallback Engine
// SSOT: docs/de/04_mesh_lora_navigation.md (Anti-TTS + Direct CH4 Split Rescue)
// =============================================================================

typedef enum {
    GROUP_LIFECYCLE_STANDBY = 0,         // Solo / No active group
    GROUP_LIFECYCLE_MICRO_CLUSTER,       // §2.1: Home buddy cluster (< 500 m / 15 min)
    GROUP_LIFECYCLE_PRE_MERGE,           // §2.2: Rally point standstill (< 40 m, CH1 discovery)
    GROUP_LIFECYCLE_MACRO_ACTIVE,        // §2.2: Active convoy (Dual-Layer: Macro + preserved Micro)
    GROUP_LIFECYCLE_DOUBT_SPLIT,         // §2.7: Doubt-Timer active (15..30 s)
    GROUP_LIFECYCLE_RESCUE_ESCALATION,   // §4.1: CH4 Split-Rescue Beacon + discrete PTT Voice Bursts
    GROUP_LIFECYCLE_GROUP_PAUSED,        // §2.4: Coffee break (60-min NVS/RTC resume < 50 ms)
    GROUP_LIFECYCLE_PRE_DISPERSE,        // §2.6: End-of-trip standstill before silent dispersion
    GROUP_LIFECYCLE_GROUP_LEFT           // §2.7B: Graceful leave (deliberate route divergence)
} GroupLifecycleState_t;

typedef enum {
    RESCUE_LEVEL_NONE = 0,               // Normal intercom / convoy link active
    RESCUE_LEVEL_1_OMM_2G4 = 1,          // Optional 2.4 GHz OMM TX boost while Doubt-Timer ticks
    RESCUE_LEVEL_2_LORA_CH4 = 2          // CH4 (869.525 MHz, +22 dBm) Split-Rescue + Codec2 PTT Bursts
} GroupRescueLevel_t;

typedef struct {
    GroupLifecycleState_t lifecycle_state;
    GroupRescueLevel_t    rescue_level;
    uint32_t              connected_members_count;
    uint32_t              time_since_last_contact_ms;
    float                 lead_distance_km;
    float                 lead_bearing_deg;
    char                  lead_guidance_text[64];
    bool                  hfp_call_active;
    bool                  doubt_timer_active;
    bool                  flyby_candidate_ready;
    uint16_t              active_group_id;
} GroupStatus_t;

esp_err_t group_split_rescue_engine_init(void);
void      group_split_update(float speed_kmh, double lat, double lon, float heading_deg);
void      group_split_report_intercom_contact(bool is_contact_ok);
void      group_split_set_hfp_call_state(bool is_call_active);
esp_err_t group_split_persist_to_nvs(void);
esp_err_t group_split_restore_from_nvs(void);
GroupStatus_t group_split_get_status(void);
void      group_split_set_doubt_timer_sec(uint16_t seconds);
uint16_t  group_split_get_doubt_timer_sec(void);
void      group_split_update_lead_position(double lat, double lon);
bool      group_split_handle_human_loop_ptt(uint8_t click_type);

// LoRa RX hooks wired from sx1262_lora_poll_rx()
void group_split_on_lora_announce(uint8_t peer_src_id, const OmbGroupAnnouncePayload_t *pkt);
void group_split_on_lora_radar(uint8_t peer_src_id, const OmbGroupRadarPayload_t *pkt);
void group_split_on_lora_control(uint8_t peer_src_id, const OmbGroupControlPayload_t *pkt);
void group_split_on_lora_split_rescue(uint8_t peer_src_id, const OmbSplitRescuePayload_t *pkt);
void group_split_on_ecdh_joined(uint16_t group_id, const uint8_t group_key[16]);

// Mode-Aware LoRa RX Channel Scheduler hook
OmbLoraChannelId group_split_select_lora_rx_channel(bool ignition_on);

#ifdef __cplusplus
}
#endif
