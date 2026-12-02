#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "omb_lora_packets.h"

// =============================================================================
// OpenMotorBridge Chapter 04 Core Engines (SSOT: docs/de/04_mesh_lora_navigation.md)
// 1. OmbFrwBridgeArbiter    - Ch 04 §3.1-3.3: Capability Score, FRW Lock (0x21, 400 ms Hangover), DNT Anti-Loop
// 2. OmbLoraVoiceFallback   - Ch 04 §3.4 & §4.3: Strict Local-Mic-Only Gate, IMA-ADPCM Voice Burst Frag/Reassembly
// 3. OmbGroupLifecycleEngine- Ch 04 §2.1-2.8 & §4.1: Micro-Cluster, Macro-Merge, Multi-Route, Coffee-Break 60m NVS,
//                             In-Flight Flyby, PRE_DISPERSE, Doubt-Timer A/B, Anti-TTS & Mode-Aware RX Scheduler
// Portable C++17: compiles identically on ESP-IDF v6.1.1 (ESP32-S31) and host multi-bike virtual-ether tests!
// =============================================================================

// -----------------------------------------------------------------------------
// 1. Link-State Audio Bridging Graph: Capability Score, FRW Lock & DNT Flag
// -----------------------------------------------------------------------------
enum OmbBridgeNetId : uint8_t {
    OMB_NET_SENA    = 0,
    OMB_NET_CARDO   = 1,
    OMB_NET_OMM_24G = 2,
    OMB_NET_PMR_DMR = 3,
    OMB_NET_COUNT   = 4
};

static constexpr uint8_t  OMB_DNT_FLAG_BIT       = 0x01u;
static constexpr uint32_t OMB_FRW_HANGOVER_MS    = 400u;

struct OmbFrwLockEntry_t {
    bool     active;
    uint8_t  owner_node_id;
    uint16_t lock_seq;
    uint64_t expires_at_ms;
    bool     dnt_active;
};

class OmbFrwBridgeArbiter {
public:
    OmbFrwBridgeArbiter();

    void set_local_node_id(uint8_t node_id) { m_local_node_id = node_id; }

    // Ch 04 §3.1: Score_Bridge = S_HW_Kombi + S_RSSI + S_PWR + S_HYST
    uint16_t compute_bridge_score(uint8_t hw_cap_mask, int8_t avg_rssi_dbm,
                                  uint8_t batt_soc_pct, bool currently_primary) const;

    // Ch 04 §3.2 + §3.3: Called when local audio pipeline detects voice on src_net destined for dst_net.
    // Returns true if THIS bike is allowed to translate (and populates out_lock_pkt when acquiring/renewing).
    // Returns false (HARD BLOCKED) if:
    //   - incoming audio already carries FLAG_DO_NOT_TRANSLATE (anti-loop, §3.3), OR
    //   - another bike holds an active FRW lock on (src_net, dst_net) or reverse pair within 400 ms hangover (§3.2).
    bool request_local_translation(uint8_t src_net, uint8_t dst_net,
                                   bool incoming_has_dnt, uint64_t now_ms,
                                   OmbFrwBridgeLockPayload_t* out_lock_pkt,
                                   bool* out_should_tx_lock);

    // Explicitly release a locally held lock (leaves 400 ms hangover on peers unless RELEASE received)
    bool release_local_translation(uint8_t src_net, uint8_t dst_net,
                                   OmbFrwBridgeLockPayload_t* out_lock_pkt);

    // Ch 04 §3.2: Process incoming CH2 OMB_PKT_FRW_BRIDGE_LOCK (0x21) from a peer bike
    void on_remote_frw_lock(uint8_t peer_src_id, const OmbFrwBridgeLockPayload_t& pkt, uint64_t now_ms);

    // Query whether translation src_net -> dst_net is currently suppressed by a remote peer
    bool is_suppressed_by_peer(uint8_t src_net, uint8_t dst_net, uint64_t now_ms) const;

    // Expire stale locks (> 400 ms hangover)
    void tick(uint64_t now_ms);

private:
    uint8_t           m_local_node_id = 0x10u;
    uint16_t          m_local_seq     = 0u;
    OmbFrwLockEntry_t m_locks[OMB_NET_COUNT][OMB_NET_COUNT];
};

// -----------------------------------------------------------------------------
// 2. LoRa CH4 Voice Fallback (Strict One-Way Mic Gate + ADPCM Frag/Reassembler)
// -----------------------------------------------------------------------------
enum OmbVoiceSourceId : uint8_t {
    OMB_VOICE_SRC_LOCAL_DRIVER_MIC = 0, // ONLY source permitted on LoRa CH4 (§3.4)
    OMB_VOICE_SRC_PILLION_WHISPER  = 1, // FORBIDDEN on LoRa (§3.1 Private Cabin Whisper)
    OMB_VOICE_SRC_REMOTE_MESH      = 2  // FORBIDDEN on LoRa (§3.4 One-Way Rule)
};

static constexpr uint8_t  OMB_VOICE_CODEC_IMA_ADPCM_8K = 0x04u;
static constexpr size_t   OMB_VOICE_MAX_BURST_BYTES    = 450u; // Fits cleanly in 2 x 225 B SX1262 fragments

struct OmbVoiceBurstTxPlan_t {
    uint8_t talk_burst_id;
    uint8_t codec_id;
    uint8_t frag_count;
    uint8_t frag_payloads[2][sizeof(OmbVoiceBurstHeader_t) + OMB_LORA_MAX_VOICE_AUDIO];
    size_t  frag_lens[2];
};

class OmbLoraVoiceFallback {
public:
    OmbLoraVoiceFallback();

    // Ch 04 §3.4: Enforces strict One-Way Rule (ONLY local driver mic allowed!)
    // Compresses 8 kHz 16-bit PCM (up to 900 samples / burst, or decimated 3s burst) into <= 450 B
    // and splits into <= 2 SX1262-FIFO-safe OMB_PKT_VOICE_BURST (0x40) payloads.
    bool encode_ptt_voice_burst(OmbVoiceSourceId source,
                                const int16_t* pcm_samples, size_t sample_count,
                                OmbVoiceBurstTxPlan_t* out_plan);

    // Process an incoming CH4 OMB_PKT_VOICE_BURST (0x40) fragment.
    // Returns true when all fragments of talk_burst_id have arrived and decoded PCM is ready!
    bool on_rx_voice_fragment(const uint8_t* payload, size_t payload_len, uint64_t now_ms);

    // Pop decoded 16-bit PCM samples for local helmet DSP playback
    size_t pop_decoded_pcm(int16_t* out_pcm, size_t max_samples);

    size_t available_pcm_samples() const { return m_decoded_len - m_decoded_read_pos; }

private:
    uint8_t m_tx_burst_id = 0;

    // RX fragment reassembly state
    uint8_t  m_rx_burst_id   = 0xFFu;
    uint8_t  m_rx_frag_total = 0;
    uint8_t  m_rx_frag_mask  = 0;
    uint64_t m_rx_started_ms = 0;
    uint8_t  m_rx_buf[OMB_VOICE_MAX_BURST_BYTES];
    size_t   m_rx_frag_lens[2];

    // Decoded PCM playback buffer
    int16_t  m_decoded_pcm[OMB_VOICE_MAX_BURST_BYTES * 2];
    size_t   m_decoded_len      = 0;
    size_t   m_decoded_read_pos = 0;
};

// -----------------------------------------------------------------------------
// 3. Zero-Touch Hierarchical Group Lifecycle Engine (Ch 04 §2.1-2.8 & §4.1)
// -----------------------------------------------------------------------------
enum OmbLifecycleState : uint8_t {
    OMB_LC_STANDBY           = 0,
    OMB_LC_MICRO_CLUSTER     = 1, // §2.1: Home buddy cluster (< 500 m / 15 min)
    OMB_LC_PRE_MERGE         = 2, // §2.2: Standstill rally point (< 40 m)
    OMB_LC_MACRO_ACTIVE      = 3, // §2.2: Convoy active (Dual-Layer: Macro + preserved Micro)
    OMB_LC_DOUBT_SPLIT       = 4, // §2.7: Course deviation Doubt-Timer (15..30 s)
    OMB_LC_RESCUE_ESCALATION = 5, // §4.1: Direct CH4 Split-Rescue + Voice Bursts (Anti-TTS)
    OMB_LC_GROUP_PAUSED      = 6, // §2.4: Coffee break (60-min NVS/RTC resume)
    OMB_LC_PRE_DISPERSE      = 7, // §2.6: End-of-trip standstill before silent dispersion
    OMB_LC_GRACEFUL_LEFT     = 8  // §2.7B: Deliberate fast divergence -> silent leave
};

struct OmbPeerInfo_t {
    bool     valid;
    uint8_t  src_id;
    uint16_t group_id;
    double   lat;
    double   lon;
    float    speed_kmh;
    float    heading_deg;
    uint8_t  cap_flags;
    bool     is_micro_buddy;
    uint64_t first_seen_ms;
    uint64_t last_seen_ms;
    uint64_t flyby_match_since_ms;
};

struct __attribute__((packed)) OmbGroupNvsSnapshot_t {
    uint32_t magic;               // 0x4F4D4247 ("OMBG")
    uint8_t  lifecycle_state;
    uint8_t  has_micro_layer;
    uint16_t macro_group_id;
    uint16_t micro_group_id;
    uint8_t  macro_key[16];
    uint8_t  micro_key[16];
    float    expected_heading_deg;
    uint32_t saved_uptime_s;
    uint16_t doubt_timeout_s;
};

struct OmbLifecycleActions_t {
    bool     tx_ch1_announce;
    OmbGroupAnnouncePayload_t announce_pkt;

    bool     tx_ch1_join_req;
    uint16_t join_target_group_id;

    bool     tx_ch2_radar;
    OmbGroupRadarPayload_t radar_pkt;

    bool     tx_ch2_control;
    OmbGroupControlPayload_t control_pkt;

    bool     tx_ch4_split_beacon;
    OmbSplitRescuePayload_t split_pkt;

    bool     install_new_group_key;
    uint16_t new_group_id;
    uint8_t  new_group_key[16];

    bool     trigger_local_chime;     // Strict Anti-TTS: discrete local dual-tone chime ONLY!
    uint8_t  chime_pattern;           // 1=Flyby-Candidate, 2=Doubt-Warn, 3=Split-Rescue
    bool     request_nvs_persist;
};

class OmbGroupLifecycleEngine {
public:
    static constexpr size_t MAX_PEERS = 32;

    OmbGroupLifecycleEngine();

    void init(uint8_t local_src_id, uint8_t local_cap_flags);
    void set_doubt_timeout_ms(uint32_t ms);
    uint32_t doubt_timeout_ms() const { return m_doubt_timeout_ms; }

    // Pre-configure home micro-cluster buddy key (or auto-formed on < 500 m home start)
    void configure_micro_cluster(uint16_t micro_group_id, const uint8_t micro_key[16]);

    // Periodic tick (e.g. 100 ms..1000 ms) with own GNSS & ignition state
    void update(uint64_t now_ms, double lat, double lon, float speed_kmh, float heading_deg,
                bool ignition_on, bool intercom_los_ok, OmbLifecycleActions_t* out_actions);

    // Incoming LoRa packet handlers
    void on_rx_group_announce(uint8_t peer_src_id, const OmbGroupAnnouncePayload_t& pkt, uint64_t now_ms);
    void on_rx_group_radar(uint8_t peer_src_id, const OmbGroupRadarPayload_t& pkt, uint64_t now_ms);
    void on_rx_group_control(uint8_t peer_src_id, const OmbGroupControlPayload_t& pkt, uint64_t now_ms);
    void on_rx_split_rescue(uint8_t peer_src_id, const OmbSplitRescuePayload_t& pkt, uint64_t now_ms);
    void on_ecdh_group_joined(uint16_t group_id, const uint8_t group_key[16], uint64_t now_ms);

    // Human-in-the-Loop Handlebar PTT:
    // click_type: 1=Short (Accept Flyby Join), 2=Double (Alles OK / Graceful Leave), 3=Long (Tech Stop / Wait)
    bool handle_human_ptt(uint8_t click_type, uint64_t now_ms, OmbLifecycleActions_t* out_actions);

    // 60-Minute Coffee Break NVS/RTC Snapshot (< 50 ms restore)
    bool export_nvs_snapshot(uint32_t current_uptime_s, OmbGroupNvsSnapshot_t* out_snap) const;
    bool restore_nvs_snapshot(const OmbGroupNvsSnapshot_t& snap, uint32_t current_uptime_s);

    // Mode-Aware LoRa RX Channel Scheduler (eliminates permanent CH3 parking!)
    OmbLoraChannelId select_rx_channel(uint64_t now_ms, bool ignition_on) const;

    // Inspection getters
    OmbLifecycleState state() const { return m_state; }
    uint16_t active_group_id() const { return m_active_group_id; }
    bool     has_micro_layer() const { return m_has_micro_layer; }
    uint16_t micro_group_id() const { return m_micro_group_id; }
    size_t   active_peer_count(uint64_t now_ms) const;
    float    expected_group_heading() const { return m_expected_heading_deg; }
    float    lead_distance_km() const { return m_lead_distance_km; }
    float    lead_bearing_deg() const { return m_lead_bearing_deg; }
    bool     flyby_candidate_ready() const { return m_flyby_candidate_group != 0; }
    uint16_t flyby_candidate_group_id() const { return m_flyby_candidate_group; }
    bool     doubt_timer_active() const { return m_state == OMB_LC_DOUBT_SPLIT; }

    static float haversine_km(double lat1, double lon1, double lat2, double lon2);
    static float bearing_deg(double lat1, double lon1, double lat2, double lon2);
    static float angle_diff_deg(float a, float b);

private:
    OmbPeerInfo_t* find_or_alloc_peer(uint8_t src_id, uint64_t now_ms);
    void recompute_group_kinematics(uint64_t now_ms);
    void generate_deterministic_session_key(uint16_t gid, uint64_t salt, uint8_t out_key[16]) const;

    uint8_t           m_local_src_id       = 0x10u;
    uint8_t           m_local_cap_flags    = 0x0Fu;
    OmbLifecycleState m_state              = OMB_LC_STANDBY;

    uint16_t          m_active_group_id    = 0u;
    uint8_t           m_active_key[16]     = {};
    bool              m_has_micro_layer    = false;
    uint16_t          m_micro_group_id     = 0u;
    uint8_t           m_micro_key[16]      = {};

    double            m_self_lat           = 0.0;
    double            m_self_lon           = 0.0;
    float             m_self_speed_kmh     = 0.0f;
    float             m_self_heading_deg   = 0.0f;

    double            m_lead_lat           = 0.0;
    double            m_lead_lon           = 0.0;
    float             m_lead_distance_km   = 0.0f;
    float             m_lead_bearing_deg   = 0.0f;
    float             m_expected_heading_deg = 0.0f;
    bool              m_has_expected_heading = false;

    uint32_t          m_doubt_timeout_ms   = 20000u; // Default 20 s (15..30 s per Ch 04)
    uint64_t          m_doubt_start_ms     = 0u;
    uint64_t          m_standstill_since_ms = 0u;
    uint64_t          m_macro_started_ms   = 0u;
    uint64_t          m_last_announce_ms   = 0u;
    uint64_t          m_last_radar_tx_ms   = 0u;
    uint64_t          m_last_intercom_ok_ms = 0u;
    uint64_t          m_split_since_ms     = 0u;
    uint16_t          m_flyby_candidate_group = 0u;
    uint64_t          m_diverge_learn_since_ms = 0u;

    OmbPeerInfo_t     m_peers[MAX_PEERS];
};
