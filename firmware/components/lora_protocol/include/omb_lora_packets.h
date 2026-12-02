#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "omb_lora_rf_plan.h"

// =============================================================================
// OpenMotorBridge v10.0 - Unified LoRa v2 Binary Wire Format (magic = 0xAB)
// Ground Truth: data/lora_rf_plan.json (OMB-LORA-SSOT-2026-V2)
//   - Zero redundant software CRC (SX1262 hardware 16-bit CRC enabled everywhere)
//   - CH2/CH3/CH4 mandatory AES-128-GCM + 4-byte truncated auth tag
//   - CH1 open plaintext permitted ONLY for Discovery, X25519 ECDH & eCall (0xFF)
// =============================================================================

#define OMB_LORA_MAGIC_VER          0xABu
#define OMB_LORA_HEADER_BYTES       8u
#define OMB_LORA_INNER_PREFIX_BYTES 2u
#define OMB_LORA_AUTH_TAG_BYTES     4u
#define OMB_LORA_MAX_VOICE_AUDIO    225u  // 8 + 2 + 4 + 225 + 4 = 243 B (< 255 B SX1262 FIFO)

// chan_flags bit layout
#define OMB_LORA_CHAN_SHIFT         6u
#define OMB_LORA_CHAN_MASK          0xC0u
#define OMB_LORA_FLAG_DIR_REPLY     0x20u // Bit 5: 0 = Dev->Home / Fob->Bike / Tx, 1 = Bike->Fob / Reply
#define OMB_LORA_FLAG_ENCRYPTED     0x10u // Bit 4: 1 = AES-128-GCM + 4B tag, 0 = Open (CH1 ONLY)

static inline uint8_t omb_lora_make_chan_flags(OmbLoraChannelId ch, bool dir_reply, bool encrypted) {
    return static_cast<uint8_t>(((static_cast<uint8_t>(ch) & 0x03u) << OMB_LORA_CHAN_SHIFT) |
                                (dir_reply ? OMB_LORA_FLAG_DIR_REPLY : 0u) |
                                (encrypted ? OMB_LORA_FLAG_ENCRYPTED : 0u));
}

static inline OmbLoraChannelId omb_lora_get_channel(uint8_t chan_flags) {
    return static_cast<OmbLoraChannelId>((chan_flags & OMB_LORA_CHAN_MASK) >> OMB_LORA_CHAN_SHIFT);
}

static inline bool omb_lora_is_dir_reply(uint8_t chan_flags) {
    return (chan_flags & OMB_LORA_FLAG_DIR_REPLY) != 0u;
}

static inline bool omb_lora_is_encrypted(uint8_t chan_flags) {
    return (chan_flags & OMB_LORA_FLAG_ENCRYPTED) != 0u;
}

// Unified Packet Type IDs (grouped by channel nibble)
enum OmbLoraPktType : uint8_t {
    // CH1 - Open Discovery, X25519 ECDH & Emergency Exception
    OMB_PKT_GROUP_ANNOUNCE      = 0x10,
    OMB_PKT_ECDH_HANDSHAKE      = 0x11,
    OMB_PKT_EMERGENCY_ECALL     = 0xFF,

    // CH2 - Private Group Data & Link-State FRW (K_group)
    OMB_PKT_GROUP_RADAR         = 0x20,
    OMB_PKT_FRW_BRIDGE_LOCK     = 0x21,
    OMB_PKT_GROUP_CONTROL       = 0x22,

    // CH3 - Private Smart Home, Smart-Keyfob & Bike-Sentry (K_dev_home / K_omb_fob)
    OMB_PKT_TRACKER_BEACON      = 0x30,
    OMB_PKT_KEYFOB_CMD          = 0x31,
    OMB_PKT_BIKE_ALARM          = 0x32,
    OMB_PKT_BATTERY_HEALTH      = 0x33,

    // CH4 - Private Voice Fallback & Long-Range Split Rescue (K_group, +22 dBm)
    OMB_PKT_VOICE_BURST         = 0x40,
    OMB_PKT_SPLIT_RESCUE_BEACON = 0x41
};

enum OmbDeviceClass : uint8_t {
    OMB_DEV_CLASS_WISHMESH_TAG  = 0x00,
    OMB_DEV_CLASS_OMB_BIKE      = 0x01,
    OMB_DEV_CLASS_SMART_KEYFOB  = 0x02
};

enum OmbTrackerStateFlags : uint8_t {
    OMB_TRK_FLAG_NONE           = 0x00,
    OMB_TRK_FLAG_GNSS_VALID     = (1u << 0),
    OMB_TRK_FLAG_MOVING         = (1u << 1),
    OMB_TRK_FLAG_PARKED_ARMED   = (1u << 2),
    OMB_TRK_FLAG_LOW_BATT       = (1u << 3),
    OMB_TRK_FLAG_KL15_CHARGING  = (1u << 4)
};

enum OmbKeyfobCmdCode : uint8_t {
    OMB_FOB_CMD_ARM             = 0x01,
    OMB_FOB_CMD_DISARM          = 0x02,
    OMB_FOB_CMD_ALARM_ACK       = 0x03,
    OMB_FOB_CMD_FIND_BIKE       = 0x04,
    OMB_FOB_CMD_STATUS_REQ      = 0x05,
    OMB_FOB_CMD_ACK_REPLY       = 0x80
};

enum OmbAlarmSource : uint8_t {
    OMB_ALARM_SRC_BCM           = 0x01,
    OMB_ALARM_SRC_IMU_MOVE      = 0x02,
    OMB_ALARM_SRC_CASSETTE      = 0x03,
    OMB_ALARM_SRC_BATT_CUT      = 0x04
};

enum OmbSplitReason : uint8_t {
    OMB_SPLIT_DOUBT_EXPIRED     = 0x00,
    OMB_SPLIT_MANUAL_PTT        = 0x01,
    OMB_SPLIT_STALLED           = 0x02,
    OMB_SPLIT_CRASH_FOLLOWUP    = 0x03,
    OMB_SPLIT_LEFT_INTENTIONAL  = 0x04,
    OMB_SPLIT_TECH_STOP_WAIT    = 0x05
};

enum OmbGroupCtrlCmd : uint8_t {
    OMB_GCTRL_PAUSED            = 0x01,
    OMB_GCTRL_RESUME            = 0x02,
    OMB_GCTRL_PRE_DISPERSE      = 0x03,
    OMB_GCTRL_SPLIT_ALERT       = 0x04,
    OMB_GCTRL_KEY_ROTATE        = 0x05
};

#pragma pack(push, 1)

// Unified 8-Byte Header across ALL 4 Channels
struct OmbLoraHeader_t {
    uint8_t  magic_ver;    // 0xAB
    uint8_t  chan_flags;   // [7..6] ch | [5] dir | [4] encrypted | [3..0] 0
    uint16_t key_id;       // CH3 per-device/link ID | CH2/4 group_id | CH1 0/target
    uint32_t frame_cnt;    // Monotonic 32-bit anti-replay counter
};

// Backend-agnostic 18-Byte BLE-GATT Provisioning Payload (LORA_HOME_KEY_PROVISION)
struct OmbHomeKeyProvision_t {
    uint16_t key_id;          // Assigned by Smart-Home gateway/container
    uint8_t  aes128_key[16];  // Derived K_dev_home (HOME_MASTER_KEY never leaves server)
};

// --- CH1 Payloads (Open) ---
struct OmbGroupAnnouncePayload_t {
    uint16_t group_id;
    uint8_t  lifecycle_state;
    uint8_t  member_count;
    uint8_t  data_chan_idx;
    uint8_t  voice_chan_idx;
    uint8_t  heading_div2;
    uint8_t  speed_bucket;
    uint8_t  leader_cap_flags;
    uint8_t  join_policy;
    uint64_t group_nonce_hash;
};

struct OmbEcdhHandshakePayload_t {
    uint8_t  step;              // 0 = JOIN_REQ (36 B used), 1 = JOIN_ACK (56 B used)
    uint8_t  target_src_id;
    uint16_t group_id;
    uint8_t  ephem_pubkey[32];  // X25519 public key
    uint8_t  wrapped_key[16];   // step=1 only
    uint8_t  wrap_tag[4];       // step=1 only
};

struct OmbEmergencyEcallPayload_t {
    uint8_t  alert_subtype;     // 1=Siren, 2=Crash eCall, 3=SOS
    uint64_t sender_uid;
    int32_t  lat_1e7;
    int32_t  lon_1e7;
    uint16_t valid_duration_ms;
};

// --- CH2 Payloads (Encrypted with K_group) ---
struct OmbGroupRadarPayload_t {
    int32_t  lat_1e7;
    int32_t  lon_1e7;
    int16_t  altitude_m;
    uint8_t  speed_kmh;
    uint8_t  heading_div2;
    int8_t   lean_angle_deg;
    uint8_t  status_flags;
    uint8_t  batt_soc_pct;
};

struct OmbFrwBridgeLockPayload_t {
    uint8_t  source_net;
    uint8_t  target_net;
    uint8_t  bridge_state;
    uint8_t  dnt_flags;
    uint16_t lock_seq;
};

struct OmbGroupControlPayload_t {
    uint8_t  ctrl_cmd;
    uint8_t  target_node;
    uint16_t param_u16;
    uint16_t distance_m;
};

// --- CH3 Payloads (Encrypted with K_dev_home or K_omb_fob) ---
struct OmbTrackerBeaconPayload_t {
    int32_t  lat_1e5;
    int32_t  lon_1e5;
    uint8_t  speed_kmh;
    uint16_t batt_mv;
    uint8_t  device_class;
    uint8_t  state_flags;
    uint8_t  temp_c_offset40;
};

struct OmbKeyfobCmdPayload_t {
    uint8_t  cmd;
    uint8_t  armed_state;
    uint16_t ref_frame_cnt_lo;
    uint8_t  bike_soc_pct;
    uint8_t  fob_soc_pct;
};

struct OmbBikeAlarmPayload_t {
    uint8_t  alarm_source;
    uint8_t  severity;
    int32_t  lat_1e5;
    int32_t  lon_1e5;
    uint16_t v_kl30_mv;
    uint8_t  ups_soc_pct;
    uint8_t  flags;
};

struct OmbBatteryHealthPayload_t {
    uint16_t v_kl30_mv;
    uint16_t v_ups_mv;
    uint8_t  soc_ups_pct;
    uint8_t  soc_fob_pct;
    int8_t   temp_celsius;
    uint8_t  alert_flags;
    uint16_t sleep_interval_min;
};

// --- CH4 Payloads (Encrypted with K_group, +22 dBm / 10% DC) ---
struct OmbVoiceBurstHeader_t {
    uint8_t  codec_id;          // 1=Codec2_1200, 2=Codec2_700C, 3=Opus_6k
    uint8_t  talk_burst_id;
    uint8_t  frag_idx;
    uint8_t  frag_total;
};

struct OmbSplitRescuePayload_t {
    int32_t  lat_1e7;
    int32_t  lon_1e7;
    uint8_t  speed_kmh;
    uint8_t  heading_div2;
    uint16_t v_kl30_mv;
    uint8_t  split_reason;
    uint8_t  batt_soc_pct;
    uint16_t split_age_s;
};

#pragma pack(pop)

// Compile-time exact wire-size assertions against data/lora_rf_plan.json
static_assert(sizeof(OmbLoraHeader_t)            == 8,  "OmbLoraHeader_t must be 8 B");
static_assert(sizeof(OmbHomeKeyProvision_t)      == 18, "OmbHomeKeyProvision_t must be 18 B");
static_assert(sizeof(OmbGroupAnnouncePayload_t)  == 18, "0x10 payload must be 18 B");
static_assert(sizeof(OmbEcdhHandshakePayload_t)  == 56, "0x11 full payload must be 56 B");
static_assert(sizeof(OmbEmergencyEcallPayload_t) == 19, "0xFF payload must be 19 B");
static_assert(sizeof(OmbGroupRadarPayload_t)     == 15, "0x20 payload must be 15 B");
static_assert(sizeof(OmbFrwBridgeLockPayload_t)  == 6,  "0x21 payload must be 6 B");
static_assert(sizeof(OmbGroupControlPayload_t)   == 6,  "0x22 payload must be 6 B");
static_assert(sizeof(OmbTrackerBeaconPayload_t)  == 14, "0x30 payload must be 14 B");
static_assert(sizeof(OmbKeyfobCmdPayload_t)      == 6,  "0x31 payload must be 6 B");
static_assert(sizeof(OmbBikeAlarmPayload_t)      == 14, "0x32 payload must be 14 B");
static_assert(sizeof(OmbBatteryHealthPayload_t)  == 10, "0x33 payload must be 10 B");
static_assert(sizeof(OmbVoiceBurstHeader_t)      == 4,  "0x40 subheader must be 4 B");
static_assert(sizeof(OmbSplitRescuePayload_t)    == 16, "0x41 payload must be 16 B");
