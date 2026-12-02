#include "omb_ch04_engines.h"
#include "omb_lora_crypto.h"
#include <math.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// =============================================================================
// 1. OmbFrwBridgeArbiter (Ch 04 §3.1-3.3)
// =============================================================================
OmbFrwBridgeArbiter::OmbFrwBridgeArbiter() {
    memset(m_locks, 0, sizeof(m_locks));
}

uint16_t OmbFrwBridgeArbiter::compute_bridge_score(uint8_t hw_cap_mask, int8_t avg_rssi_dbm,
                                                   uint8_t batt_soc_pct, bool currently_primary) const {
    uint16_t s_hw = 0;
    for (int i = 0; i < 4; i++) {
        if (hw_cap_mask & (1u << i)) s_hw += 25u; // +25 per bridged network capability
    }
    int rssi_clamped = avg_rssi_dbm;
    if (rssi_clamped < -110) rssi_clamped = -110;
    if (rssi_clamped > -30)  rssi_clamped = -30;
    uint16_t s_rssi = static_cast<uint16_t>((rssi_clamped + 110) / 2); // 0..40
    uint16_t s_pwr  = static_cast<uint16_t>(batt_soc_pct / 5u);        // 0..20
    uint16_t s_hyst = currently_primary ? 15u : 0u;                    // Hysteresis against flapping
    return static_cast<uint16_t>(s_hw + s_rssi + s_pwr + s_hyst);
}

void OmbFrwBridgeArbiter::tick(uint64_t now_ms) {
    for (uint8_t s = 0; s < OMB_NET_COUNT; s++) {
        for (uint8_t d = 0; d < OMB_NET_COUNT; d++) {
            if (m_locks[s][d].active && now_ms >= m_locks[s][d].expires_at_ms) {
                m_locks[s][d].active = false;
                m_locks[s][d].owner_node_id = 0;
                m_locks[s][d].dnt_active = false;
            }
        }
    }
}

bool OmbFrwBridgeArbiter::is_suppressed_by_peer(uint8_t src_net, uint8_t dst_net, uint64_t now_ms) const {
    if (src_net >= OMB_NET_COUNT || dst_net >= OMB_NET_COUNT || src_net == dst_net) return true;

    // Check forward pair (another bike already translating src -> dst)
    const OmbFrwLockEntry_t& fwd = m_locks[src_net][dst_net];
    if (fwd.active && now_ms < fwd.expires_at_ms && fwd.owner_node_id != m_local_node_id) {
        return true;
    }
    // Check reverse pair (anti-loop: another bike is translating dst -> src with DNT!)
    const OmbFrwLockEntry_t& rev = m_locks[dst_net][src_net];
    if (rev.active && now_ms < rev.expires_at_ms && rev.owner_node_id != m_local_node_id) {
        return true;
    }
    return false;
}

bool OmbFrwBridgeArbiter::request_local_translation(uint8_t src_net, uint8_t dst_net,
                                                    bool incoming_has_dnt, uint64_t now_ms,
                                                    OmbFrwBridgeLockPayload_t* out_lock_pkt,
                                                    bool* out_should_tx_lock) {
    if (out_should_tx_lock) *out_should_tx_lock = false;
    if (src_net >= OMB_NET_COUNT || dst_net >= OMB_NET_COUNT || src_net == dst_net) return false;

    // §3.3 Hard Anti-Loop Guard: NEVER re-translate audio carrying FLAG_DO_NOT_TRANSLATE!
    if (incoming_has_dnt) {
        return false;
    }

    tick(now_ms);

    // §3.2 First-Receiver-Wins: Yield immediately if a peer already holds lock (+ 400 ms hangover)
    if (is_suppressed_by_peer(src_net, dst_net, now_ms)) {
        return false;
    }

    OmbFrwLockEntry_t& slot = m_locks[src_net][dst_net];
    bool newly_acquired = (!slot.active || slot.owner_node_id != m_local_node_id);
    bool needs_refresh  = (!newly_acquired && (slot.expires_at_ms - now_ms) < (OMB_FRW_HANGOVER_MS / 2u));

    slot.active        = true;
    slot.owner_node_id = m_local_node_id;
    slot.dnt_active    = true;
    slot.expires_at_ms = now_ms + OMB_FRW_HANGOVER_MS;
    if (newly_acquired) {
        slot.lock_seq = ++m_local_seq;
    }

    if ((newly_acquired || needs_refresh) && out_lock_pkt) {
        out_lock_pkt->source_net   = src_net;
        out_lock_pkt->target_net   = dst_net;
        out_lock_pkt->bridge_state = newly_acquired ? 1u /* ACQUIRE */ : 2u /* HOLD */;
        out_lock_pkt->dnt_flags    = OMB_DNT_FLAG_BIT;
        out_lock_pkt->lock_seq     = slot.lock_seq;
        if (out_should_tx_lock) *out_should_tx_lock = true;
    }
    return true;
}

bool OmbFrwBridgeArbiter::release_local_translation(uint8_t src_net, uint8_t dst_net,
                                                    OmbFrwBridgeLockPayload_t* out_lock_pkt) {
    if (src_net >= OMB_NET_COUNT || dst_net >= OMB_NET_COUNT) return false;
    OmbFrwLockEntry_t& slot = m_locks[src_net][dst_net];
    if (!slot.active || slot.owner_node_id != m_local_node_id) return false;

    slot.active = false;
    if (out_lock_pkt) {
        out_lock_pkt->source_net   = src_net;
        out_lock_pkt->target_net   = dst_net;
        out_lock_pkt->bridge_state = 0u; // RELEASE
        out_lock_pkt->dnt_flags    = 0u;
        out_lock_pkt->lock_seq     = slot.lock_seq;
    }
    return true;
}

void OmbFrwBridgeArbiter::on_remote_frw_lock(uint8_t peer_src_id,
                                             const OmbFrwBridgeLockPayload_t& pkt,
                                             uint64_t now_ms) {
    if (peer_src_id == m_local_node_id) return;
    if (pkt.source_net >= OMB_NET_COUNT || pkt.target_net >= OMB_NET_COUNT) return;

    OmbFrwLockEntry_t& slot = m_locks[pkt.source_net][pkt.target_net];
    if (pkt.bridge_state == 0u) { // RELEASE -> keep brief 400 ms hangover to let tail drain
        if (slot.active && slot.owner_node_id == peer_src_id) {
            slot.expires_at_ms = now_ms + OMB_FRW_HANGOVER_MS;
        }
        return;
    }

    // Tie-breaker if two bikes acquire within the same ms: lower src_id wins deterministically
    if (slot.active && slot.owner_node_id == m_local_node_id && m_local_node_id < peer_src_id) {
        return;
    }

    slot.active        = true;
    slot.owner_node_id = peer_src_id;
    slot.lock_seq      = pkt.lock_seq;
    slot.dnt_active    = (pkt.dnt_flags & OMB_DNT_FLAG_BIT) != 0;
    slot.expires_at_ms = now_ms + OMB_FRW_HANGOVER_MS;
}

// =============================================================================
// 2. OmbLoraVoiceFallback (Ch 04 §3.4 & §4.3: 4-bit IMA-ADPCM Voice Burst)
// =============================================================================
static const int8_t kImaIndexTable[16] = {
    -1, -1, -1, -1, 2, 4, 6, 8,
    -1, -1, -1, -1, 2, 4, 6, 8
};

static const int16_t kImaStepTable[89] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45,
    50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230,
    253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963,
    1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327,
    3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487,
    12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767
};

static uint8_t ima_encode_sample(int16_t sample, int32_t& pred, int32_t& idx) {
    int32_t step = kImaStepTable[idx];
    int32_t diff = sample - pred;
    uint8_t nibble = 0;
    if (diff < 0) {
        nibble = 8;
        diff = -diff;
    }
    int32_t delta = step >> 3;
    if (diff >= step) { nibble |= 4; diff -= step; delta += step; }
    step >>= 1;
    if (diff >= step) { nibble |= 2; diff -= step; delta += step; }
    step >>= 1;
    if (diff >= step) { nibble |= 1; delta += step; }
    pred += (nibble & 8) ? -delta : delta;
    if (pred > 32767) pred = 32767;
    if (pred < -32768) pred = -32768;
    idx += kImaIndexTable[nibble & 0x0F];
    if (idx < 0) idx = 0;
    if (idx > 88) idx = 88;
    return nibble;
}

static int16_t ima_decode_nibble(uint8_t nibble, int32_t& pred, int32_t& idx) {
    int32_t step = kImaStepTable[idx];
    int32_t delta = step >> 3;
    if (nibble & 4) delta += step;
    if (nibble & 2) delta += (step >> 1);
    if (nibble & 1) delta += (step >> 2);
    pred += (nibble & 8) ? -delta : delta;
    if (pred > 32767) pred = 32767;
    if (pred < -32768) pred = -32768;
    idx += kImaIndexTable[nibble & 0x0F];
    if (idx < 0) idx = 0;
    if (idx > 88) idx = 88;
    return static_cast<int16_t>(pred);
}

OmbLoraVoiceFallback::OmbLoraVoiceFallback() {
    memset(m_rx_buf, 0, sizeof(m_rx_buf));
    memset(m_rx_frag_lens, 0, sizeof(m_rx_frag_lens));
    memset(m_decoded_pcm, 0, sizeof(m_decoded_pcm));
}

bool OmbLoraVoiceFallback::encode_ptt_voice_burst(OmbVoiceSourceId source,
                                                  const int16_t* pcm_samples, size_t sample_count,
                                                  OmbVoiceBurstTxPlan_t* out_plan) {
    // §3.4 Strict LoRa Voice One-Way Rule: ONLY local driver mic permitted!
    if (source != OMB_VOICE_SRC_LOCAL_DRIVER_MIC || !pcm_samples || sample_count == 0 || !out_plan) {
        return false;
    }

    uint8_t encoded[OMB_VOICE_MAX_BURST_BYTES];
    size_t max_samples = OMB_VOICE_MAX_BURST_BYTES * 2u;
    size_t stride = (sample_count > max_samples) ? ((sample_count + max_samples - 1u) / max_samples) : 1u;

    int32_t pred = 0;
    int32_t idx  = 0;
    size_t out_bytes = 0;
    bool high_nibble = false;
    uint8_t cur_byte = 0;

    for (size_t i = 0; i < sample_count && out_bytes < OMB_VOICE_MAX_BURST_BYTES; i += stride) {
        uint8_t nib = ima_encode_sample(pcm_samples[i], pred, idx);
        if (!high_nibble) {
            cur_byte = nib & 0x0Fu;
            high_nibble = true;
        } else {
            cur_byte |= static_cast<uint8_t>((nib & 0x0Fu) << 4);
            encoded[out_bytes++] = cur_byte;
            high_nibble = false;
        }
    }
    if (high_nibble && out_bytes < OMB_VOICE_MAX_BURST_BYTES) {
        encoded[out_bytes++] = cur_byte;
    }
    if (out_bytes == 0) return false;

    uint8_t frag_total = (out_bytes > OMB_LORA_MAX_VOICE_AUDIO) ? 2u : 1u;
    uint8_t burst_id   = ++m_tx_burst_id;
    memset(out_plan, 0, sizeof(*out_plan));
    out_plan->talk_burst_id = burst_id;
    out_plan->codec_id      = OMB_VOICE_CODEC_IMA_ADPCM_8K;
    out_plan->frag_count    = frag_total;

    size_t offset = 0;
    for (uint8_t f = 0; f < frag_total; f++) {
        size_t chunk = out_bytes - offset;
        if (chunk > OMB_LORA_MAX_VOICE_AUDIO) chunk = OMB_LORA_MAX_VOICE_AUDIO;
        OmbVoiceBurstHeader_t hdr = { OMB_VOICE_CODEC_IMA_ADPCM_8K, burst_id, f, frag_total };
        memcpy(out_plan->frag_payloads[f], &hdr, sizeof(hdr));
        memcpy(out_plan->frag_payloads[f] + sizeof(hdr), encoded + offset, chunk);
        out_plan->frag_lens[f] = sizeof(hdr) + chunk;
        offset += chunk;
    }
    return true;
}

bool OmbLoraVoiceFallback::on_rx_voice_fragment(const uint8_t* payload, size_t payload_len, uint64_t now_ms) {
    if (!payload || payload_len <= sizeof(OmbVoiceBurstHeader_t)) return false;
    OmbVoiceBurstHeader_t hdr = {};
    memcpy(&hdr, payload, sizeof(hdr));
    if (hdr.frag_total == 0 || hdr.frag_total > 2u || hdr.frag_idx >= hdr.frag_total) return false;

    size_t audio_len = payload_len - sizeof(OmbVoiceBurstHeader_t);
    if (audio_len > OMB_LORA_MAX_VOICE_AUDIO) return false;

    if (hdr.talk_burst_id != m_rx_burst_id || (now_ms - m_rx_started_ms) > 3000u) {
        m_rx_burst_id   = hdr.talk_burst_id;
        m_rx_frag_total = hdr.frag_total;
        m_rx_frag_mask  = 0;
        m_rx_started_ms = now_ms;
        m_rx_frag_lens[0] = 0;
        m_rx_frag_lens[1] = 0;
    }

    size_t dst_off = (hdr.frag_idx == 0) ? 0u : OMB_LORA_MAX_VOICE_AUDIO;
    memcpy(m_rx_buf + dst_off, payload + sizeof(OmbVoiceBurstHeader_t), audio_len);
    m_rx_frag_lens[hdr.frag_idx] = audio_len;
    m_rx_frag_mask |= static_cast<uint8_t>(1u << hdr.frag_idx);

    uint8_t full_mask = static_cast<uint8_t>((1u << m_rx_frag_total) - 1u);
    if (m_rx_frag_mask != full_mask) {
        return false;
    }

    // Reassemble contiguous bytes & IMA-ADPCM decode into PCM buffer
    uint8_t contig[OMB_VOICE_MAX_BURST_BYTES];
    size_t total_bytes = m_rx_frag_lens[0];
    memcpy(contig, m_rx_buf, m_rx_frag_lens[0]);
    if (m_rx_frag_total == 2u) {
        memcpy(contig + total_bytes, m_rx_buf + OMB_LORA_MAX_VOICE_AUDIO, m_rx_frag_lens[1]);
        total_bytes += m_rx_frag_lens[1];
    }

    int32_t pred = 0;
    int32_t idx  = 0;
    m_decoded_len = 0;
    m_decoded_read_pos = 0;
    for (size_t i = 0; i < total_bytes && (m_decoded_len + 2u) <= (OMB_VOICE_MAX_BURST_BYTES * 2u); i++) {
        m_decoded_pcm[m_decoded_len++] = ima_decode_nibble(contig[i] & 0x0Fu, pred, idx);
        m_decoded_pcm[m_decoded_len++] = ima_decode_nibble((contig[i] >> 4) & 0x0Fu, pred, idx);
    }
    m_rx_frag_mask = 0;
    return (m_decoded_len > 0);
}

size_t OmbLoraVoiceFallback::pop_decoded_pcm(int16_t* out_pcm, size_t max_samples) {
    if (!out_pcm || max_samples == 0 || m_decoded_read_pos >= m_decoded_len) return 0;
    size_t avail = m_decoded_len - m_decoded_read_pos;
    size_t n = (avail < max_samples) ? avail : max_samples;
    memcpy(out_pcm, m_decoded_pcm + m_decoded_read_pos, n * sizeof(int16_t));
    m_decoded_read_pos += n;
    return n;
}

// =============================================================================
// 3. OmbGroupLifecycleEngine (Ch 04 §2.1-2.8 & §4.1)
// =============================================================================
OmbGroupLifecycleEngine::OmbGroupLifecycleEngine() {
    memset(m_peers, 0, sizeof(m_peers));
}

void OmbGroupLifecycleEngine::init(uint8_t local_src_id, uint8_t local_cap_flags) {
    m_local_src_id    = local_src_id;
    m_local_cap_flags = local_cap_flags;
    m_state           = OMB_LC_STANDBY;
    memset(m_peers, 0, sizeof(m_peers));
}

void OmbGroupLifecycleEngine::set_doubt_timeout_ms(uint32_t ms) {
    if (ms < 5000u)   ms = 5000u;
    if (ms > 180000u) ms = 180000u;
    m_doubt_timeout_ms = ms;
}

void OmbGroupLifecycleEngine::configure_micro_cluster(uint16_t micro_group_id, const uint8_t micro_key[16]) {
    if (micro_group_id == 0 || !micro_key) return;
    m_has_micro_layer = true;
    m_micro_group_id  = micro_group_id;
    memcpy(m_micro_key, micro_key, 16);
    if (m_state == OMB_LC_STANDBY) {
        m_state           = OMB_LC_MICRO_CLUSTER;
        m_active_group_id = micro_group_id;
        memcpy(m_active_key, micro_key, 16);
    }
}

float OmbGroupLifecycleEngine::haversine_km(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0;
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;
    double a = sin(dLat / 2.0) * sin(dLat / 2.0) +
               cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) *
               sin(dLon / 2.0) * sin(dLon / 2.0);
    double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));
    return static_cast<float>(R * c);
}

float OmbGroupLifecycleEngine::bearing_deg(double lat1, double lon1, double lat2, double lon2) {
    double dLon = (lon2 - lon1) * M_PI / 180.0;
    double y = sin(dLon) * cos(lat2 * M_PI / 180.0);
    double x = cos(lat1 * M_PI / 180.0) * sin(lat2 * M_PI / 180.0) -
               sin(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) * cos(dLon);
    double b = atan2(y, x) * 180.0 / M_PI;
    if (b < 0.0) b += 360.0;
    return static_cast<float>(b);
}

float OmbGroupLifecycleEngine::angle_diff_deg(float a, float b) {
    float d = fabsf(a - b);
    while (d > 360.0f) d -= 360.0f;
    if (d > 180.0f) d = 360.0f - d;
    return d;
}

OmbPeerInfo_t* OmbGroupLifecycleEngine::find_or_alloc_peer(uint8_t src_id, uint64_t now_ms) {
    OmbPeerInfo_t* free_slot = nullptr;
    OmbPeerInfo_t* oldest    = &m_peers[0];
    for (size_t i = 0; i < MAX_PEERS; i++) {
        if (m_peers[i].valid && m_peers[i].src_id == src_id) {
            return &m_peers[i];
        }
        if (!m_peers[i].valid && !free_slot) {
            free_slot = &m_peers[i];
        }
        if (m_peers[i].last_seen_ms < oldest->last_seen_ms) {
            oldest = &m_peers[i];
        }
    }
    OmbPeerInfo_t* dst = free_slot ? free_slot : oldest;
    memset(dst, 0, sizeof(*dst));
    dst->valid         = true;
    dst->src_id        = src_id;
    dst->first_seen_ms = now_ms;
    dst->last_seen_ms  = now_ms;
    return dst;
}

size_t OmbGroupLifecycleEngine::active_peer_count(uint64_t now_ms) const {
    size_t count = 0;
    for (size_t i = 0; i < MAX_PEERS; i++) {
        if (m_peers[i].valid && (now_ms - m_peers[i].last_seen_ms) <= 60000u) {
            count++;
        }
    }
    return count;
}

void OmbGroupLifecycleEngine::generate_deterministic_session_key(uint16_t gid, uint64_t salt, uint8_t out_key[16]) const {
    uint8_t seed[32];
    memset(seed, 0xA5, sizeof(seed));
    seed[0] = static_cast<uint8_t>(gid & 0xFFu);
    seed[1] = static_cast<uint8_t>(gid >> 8);
    seed[2] = m_local_src_id;
    memcpy(seed + 4, &salt, 8);
    omb_hkdf_derive_home_device_key(seed, gid, out_key);
}

void OmbGroupLifecycleEngine::recompute_group_kinematics(uint64_t now_ms) {
    double sum_sin = 0.0, sum_cos = 0.0;
    double sum_lat = 0.0, sum_lon = 0.0;
    size_t n_heading = 0, n_pos = 0;

    for (size_t i = 0; i < MAX_PEERS; i++) {
        const OmbPeerInfo_t& p = m_peers[i];
        if (!p.valid || (now_ms - p.last_seen_ms) > 30000u) continue;
        if (m_active_group_id != 0 && p.group_id != m_active_group_id) continue;
        if (p.lat != 0.0 || p.lon != 0.0) {
            sum_lat += p.lat;
            sum_lon += p.lon;
            n_pos++;
        }
        if (p.speed_kmh >= 10.0f) {
            double rad = static_cast<double>(p.heading_deg) * M_PI / 180.0;
            sum_sin += sin(rad);
            sum_cos += cos(rad);
            n_heading++;
        }
    }

    if (n_pos > 0) {
        m_lead_lat = sum_lat / static_cast<double>(n_pos);
        m_lead_lon = sum_lon / static_cast<double>(n_pos);
        if (m_self_lat != 0.0 || m_self_lon != 0.0) {
            m_lead_distance_km = haversine_km(m_self_lat, m_self_lon, m_lead_lat, m_lead_lon);
            m_lead_bearing_deg = bearing_deg(m_self_lat, m_self_lon, m_lead_lat, m_lead_lon);
        }
    }
    if (n_heading > 0) {
        double mean = atan2(sum_sin, sum_cos) * 180.0 / M_PI;
        if (mean < 0.0) mean += 360.0;
        m_expected_heading_deg = static_cast<float>(mean);
        m_has_expected_heading = true;
    }
}

void OmbGroupLifecycleEngine::on_rx_group_announce(uint8_t peer_src_id,
                                                   const OmbGroupAnnouncePayload_t& pkt,
                                                   uint64_t now_ms) {
    if (peer_src_id == m_local_src_id) return;
    OmbPeerInfo_t* p = find_or_alloc_peer(peer_src_id, now_ms);
    p->group_id     = pkt.group_id;
    p->heading_deg  = static_cast<float>(pkt.heading_div2) * 2.0f;
    p->cap_flags    = pkt.leader_cap_flags;
    p->last_seen_ms = now_ms;

    // Estimate rough peer speed from speed_bucket for flyby pre-screening
    static const float kBucketSpeed[4] = { 0.0f, 40.0f, 80.0f, 120.0f };
    p->speed_kmh = kBucketSpeed[pkt.speed_bucket & 0x03u];

    // §2.2 Rally-Point Merge Detection: If we are stationary (< 3 km/h) and see another peer/group at rally point
    if (m_self_speed_kmh < 3.0f && pkt.speed_bucket == 0u) {
        if (m_state == OMB_LC_STANDBY || m_state == OMB_LC_MICRO_CLUSTER) {
            m_state = OMB_LC_PRE_MERGE;
        }
    }

    // §2.5 In-Flight Proximity-Flyby detection (while moving in STANDBY or MICRO_CLUSTER)
    if (m_self_speed_kmh > 20.0f && pkt.group_id != 0 && pkt.group_id != m_active_group_id &&
        (m_state == OMB_LC_STANDBY || m_state == OMB_LC_MICRO_CLUSTER)) {
        float hdiff = angle_diff_deg(m_self_heading_deg, p->heading_deg);
        float sdiff = fabsf(m_self_speed_kmh - p->speed_kmh);
        if (hdiff < 20.0f && sdiff < 25.0f) {
            if (p->flyby_match_since_ms == 0) p->flyby_match_since_ms = now_ms;
            if ((now_ms - p->flyby_match_since_ms) >= 30000u) {
                m_flyby_candidate_group = pkt.group_id;
            }
        } else {
            p->flyby_match_since_ms = 0;
        }
    }
}

void OmbGroupLifecycleEngine::on_rx_group_radar(uint8_t peer_src_id,
                                                const OmbGroupRadarPayload_t& pkt,
                                                uint64_t now_ms) {
    if (peer_src_id == m_local_src_id) return;
    OmbPeerInfo_t* p = find_or_alloc_peer(peer_src_id, now_ms);
    p->group_id     = m_active_group_id;
    p->lat          = static_cast<double>(pkt.lat_1e7) / 1e7;
    p->lon          = static_cast<double>(pkt.lon_1e7) / 1e7;
    p->speed_kmh    = static_cast<float>(pkt.speed_kmh);
    p->heading_deg  = static_cast<float>(pkt.heading_div2) * 2.0f;
    p->last_seen_ms = now_ms;

    // §2.1 Home-Start Micro-Cluster (< 500 m within 15 min)
    if (m_state == OMB_LC_STANDBY && (m_self_lat != 0.0 || m_self_lon != 0.0)) {
        float dist_m = haversine_km(m_self_lat, m_self_lon, p->lat, p->lon) * 1000.0f;
        if (dist_m < 500.0f) {
            p->is_micro_buddy = true;
            m_state = OMB_LC_MICRO_CLUSTER;
        }
    }
    recompute_group_kinematics(now_ms);
}

void OmbGroupLifecycleEngine::on_rx_group_control(uint8_t peer_src_id,
                                                  const OmbGroupControlPayload_t& pkt,
                                                  uint64_t now_ms) {
    (void)peer_src_id;
    if (pkt.target_node != 0xFFu && pkt.target_node != m_local_src_id) return;
    switch (pkt.ctrl_cmd) {
        case 1u: // PAUSED (Coffee Break)
            if (m_state == OMB_LC_MACRO_ACTIVE) m_state = OMB_LC_GROUP_PAUSED;
            break;
        case 2u: // RESUME
            if (m_state == OMB_LC_GROUP_PAUSED) m_state = OMB_LC_MACRO_ACTIVE;
            break;
        case 3u: // PRE_DISPERSE
            if (m_state == OMB_LC_MACRO_ACTIVE || m_state == OMB_LC_GROUP_PAUSED) {
                m_state = OMB_LC_PRE_DISPERSE;
                m_standstill_since_ms = now_ms;
            }
            break;
        default:
            break;
    }
}

void OmbGroupLifecycleEngine::on_rx_split_rescue(uint8_t peer_src_id,
                                                 const OmbSplitRescuePayload_t& pkt,
                                                 uint64_t now_ms) {
    OmbPeerInfo_t* p = find_or_alloc_peer(peer_src_id, now_ms);
    p->lat          = static_cast<double>(pkt.lat_1e7) / 1e7;
    p->lon          = static_cast<double>(pkt.lon_1e7) / 1e7;
    p->speed_kmh    = static_cast<float>(pkt.speed_kmh);
    p->heading_deg  = static_cast<float>(pkt.heading_div2) * 2.0f;
    p->last_seen_ms = now_ms;
    recompute_group_kinematics(now_ms);
}

void OmbGroupLifecycleEngine::on_ecdh_group_joined(uint16_t group_id, const uint8_t group_key[16], uint64_t now_ms) {
    if (group_id == 0 || !group_key) return;
    // Preserve existing Micro-Cluster as Dual-Layer sub-layer when merging into a Macro group (§2.2)
    if (m_state == OMB_LC_MICRO_CLUSTER && m_active_group_id != 0 && !m_has_micro_layer) {
        m_has_micro_layer = true;
        m_micro_group_id  = m_active_group_id;
        memcpy(m_micro_key, m_active_key, 16);
    }
    m_active_group_id       = group_id;
    memcpy(m_active_key, group_key, 16);
    m_state                 = OMB_LC_MACRO_ACTIVE;
    m_macro_started_ms      = now_ms;
    m_flyby_candidate_group = 0u;
    m_doubt_start_ms        = 0u;
    m_split_since_ms        = 0u;
}

bool OmbGroupLifecycleEngine::handle_human_ptt(uint8_t click_type, uint64_t now_ms,
                                               OmbLifecycleActions_t* out_actions) {
    if (!out_actions) return false;
    memset(out_actions, 0, sizeof(*out_actions));

    // §2.5 Single-Click PTT confirms In-Flight Flyby Join!
    if (click_type == 1u && m_flyby_candidate_group != 0u) {
        out_actions->tx_ch1_join_req      = true;
        out_actions->join_target_group_id = m_flyby_candidate_group;
        m_flyby_candidate_group           = 0u;
        return true;
    }

    if (m_state != OMB_LC_DOUBT_SPLIT && m_state != OMB_LC_RESCUE_ESCALATION) {
        return false;
    }

    // §2.7 Human-in-the-Loop Double-Click: "Alles OK / Absichtlich verlassen"
    if (click_type == 2u) {
        out_actions->tx_ch4_split_beacon = true;
        out_actions->split_pkt.lat_1e7      = static_cast<int32_t>(m_self_lat * 1e7);
        out_actions->split_pkt.lon_1e7      = static_cast<int32_t>(m_self_lon * 1e7);
        out_actions->split_pkt.speed_kmh    = static_cast<uint8_t>(m_self_speed_kmh > 255.0f ? 255.0f : m_self_speed_kmh);
        out_actions->split_pkt.heading_div2 = static_cast<uint8_t>((static_cast<int>(m_self_heading_deg) % 360) / 2);
        out_actions->split_pkt.split_reason = OMB_SPLIT_LEFT_INTENTIONAL;
        out_actions->split_pkt.split_age_s  = static_cast<uint16_t>((now_ms - m_split_since_ms) / 1000u);

        // Fall back to Micro-Cluster if Dual-Layer active (§2.6)
        if (m_has_micro_layer) {
            m_state           = OMB_LC_MICRO_CLUSTER;
            m_active_group_id = m_micro_group_id;
            memcpy(m_active_key, m_micro_key, 16);
            out_actions->install_new_group_key = true;
            out_actions->new_group_id          = m_micro_group_id;
            memcpy(out_actions->new_group_key, m_micro_key, 16);
        } else {
            m_state = OMB_LC_GRACEFUL_LEFT;
        }
        return true;
    }

    // §2.7 Human-in-the-Loop Long-Press: "Technischer Stopp / Bitte warten"
    if (click_type == 3u) {
        out_actions->tx_ch4_split_beacon    = true;
        out_actions->split_pkt.lat_1e7      = static_cast<int32_t>(m_self_lat * 1e7);
        out_actions->split_pkt.lon_1e7      = static_cast<int32_t>(m_self_lon * 1e7);
        out_actions->split_pkt.speed_kmh    = static_cast<uint8_t>(m_self_speed_kmh > 255.0f ? 255.0f : m_self_speed_kmh);
        out_actions->split_pkt.heading_div2 = static_cast<uint8_t>((static_cast<int>(m_self_heading_deg) % 360) / 2);
        out_actions->split_pkt.split_reason = OMB_SPLIT_TECH_STOP_WAIT;
        out_actions->split_pkt.split_age_s  = static_cast<uint16_t>((now_ms - m_split_since_ms) / 1000u);
        m_state = OMB_LC_RESCUE_ESCALATION;
        return true;
    }

    return false;
}

void OmbGroupLifecycleEngine::update(uint64_t now_ms, double lat, double lon,
                                     float speed_kmh, float heading_deg,
                                     bool ignition_on, bool intercom_los_ok,
                                     OmbLifecycleActions_t* out_actions) {
    if (!out_actions) return;
    memset(out_actions, 0, sizeof(*out_actions));

    m_self_lat         = lat;
    m_self_lon         = lon;
    m_self_speed_kmh   = speed_kmh;
    m_self_heading_deg = heading_deg;

    if (intercom_los_ok) {
        m_last_intercom_ok_ms = now_ms;
        if (m_state == OMB_LC_RESCUE_ESCALATION) {
            m_state = OMB_LC_MACRO_ACTIVE;
            m_split_since_ms = 0u;
        }
    }

    recompute_group_kinematics(now_ms);

    // 1. Periodic CH1 Group Announce (strictly NO GPS!) when in PRE_MERGE or ACTIVE
    if ((m_state == OMB_LC_PRE_MERGE || m_state == OMB_LC_MICRO_CLUSTER || m_state == OMB_LC_MACRO_ACTIVE) &&
        (now_ms - m_last_announce_ms) >= 5000u) {
        m_last_announce_ms = now_ms;
        out_actions->tx_ch1_announce             = true;
        out_actions->announce_pkt.group_id       = m_active_group_id;
        out_actions->announce_pkt.lifecycle_state = static_cast<uint8_t>(m_state);
        out_actions->announce_pkt.member_count   = static_cast<uint8_t>(1u + active_peer_count(now_ms));
        out_actions->announce_pkt.data_chan_idx  = 0u;
        out_actions->announce_pkt.voice_chan_idx = 0u;
        out_actions->announce_pkt.heading_div2   = static_cast<uint8_t>((static_cast<int>(heading_deg) % 360) / 2);
        out_actions->announce_pkt.speed_bucket   = (speed_kmh < 3.0f) ? 0u : (speed_kmh < 55.0f ? 1u : (speed_kmh < 105.0f ? 2u : 3u));
        out_actions->announce_pkt.leader_cap_flags = m_local_cap_flags;
        out_actions->announce_pkt.join_policy    = 1u; // LEADER_CONFIRM (PTT)
        out_actions->announce_pkt.group_nonce_hash = static_cast<uint64_t>(m_active_group_id) * 0x9E3779B97F4A7C15ULL;
    }

    // 2. §2.2 Macro-Merge at Rally Point: when rolling out in PRE_MERGE -> elect leader or join
    if (m_state == OMB_LC_PRE_MERGE) {
        uint8_t best_leader = m_local_src_id;
        uint16_t best_gid   = m_active_group_id;
        for (size_t i = 0; i < MAX_PEERS; i++) {
            if (!m_peers[i].valid || (now_ms - m_peers[i].last_seen_ms) > 30000u) continue;
            if (m_peers[i].src_id < best_leader) {
                best_leader = m_peers[i].src_id;
                best_gid    = m_peers[i].group_id;
            }
        }
        if (speed_kmh > 15.0f || active_peer_count(now_ms) >= 1u) {
            if (best_leader == m_local_src_id) {
                // We are the elected Macro Leader -> mint AES-128-GCM K_group!
                if (m_active_group_id != 0 && !m_has_micro_layer) {
                    m_has_micro_layer = true;
                    m_micro_group_id  = m_active_group_id;
                    memcpy(m_micro_key, m_active_key, 16);
                }
                uint16_t new_gid = static_cast<uint16_t>(0xA000u | m_local_src_id);
                generate_deterministic_session_key(new_gid, now_ms ^ 0x5A5AA5A5ULL, m_active_key);
                m_active_group_id  = new_gid;
                m_state            = OMB_LC_MACRO_ACTIVE;
                m_macro_started_ms = now_ms;
                out_actions->install_new_group_key = true;
                out_actions->new_group_id          = new_gid;
                memcpy(out_actions->new_group_key, m_active_key, 16);
            } else if (best_gid != 0 && best_gid != m_active_group_id) {
                // Join elected Leader via CH1 X25519 ECDH!
                out_actions->tx_ch1_join_req      = true;
                out_actions->join_target_group_id = best_gid;
            }
        }
    }

    // 3. §2.4 Coffee Break (GROUP_PAUSED) & §2.6 End-of-Trip PRE_DISPERSE
    if (m_state == OMB_LC_MACRO_ACTIVE || m_state == OMB_LC_GROUP_PAUSED || m_state == OMB_LC_PRE_DISPERSE) {
        if (speed_kmh < 2.0f) {
            if (m_standstill_since_ms == 0u) m_standstill_since_ms = now_ms;
            uint64_t stopped_ms = now_ms - m_standstill_since_ms;
            if (!ignition_on && stopped_ms >= 300000u && m_state != OMB_LC_PRE_DISPERSE) {
                // §2.6: KL15 OFF + 5 min standstill -> PRE_DISPERSE
                m_state = OMB_LC_PRE_DISPERSE;
                out_actions->tx_ch2_control         = true;
                out_actions->control_pkt.ctrl_cmd   = 3u; // PRE_DISPERSE
                out_actions->control_pkt.target_node = 0xFFu;
                out_actions->request_nvs_persist    = true;
            } else if (ignition_on && stopped_ms >= 300000u && m_state == OMB_LC_MACRO_ACTIVE) {
                // §2.4: Coffee break standstill -> GROUP_PAUSED + persist 60-min NVS snapshot
                m_state = OMB_LC_GROUP_PAUSED;
                out_actions->tx_ch2_control         = true;
                out_actions->control_pkt.ctrl_cmd   = 1u; // PAUSED
                out_actions->control_pkt.target_node = 0xFFu;
                out_actions->request_nvs_persist    = true;
            }
        } else {
            // Reset standstill timer cleanly on movement!
            m_standstill_since_ms = 0u;
            if (m_state == OMB_LC_GROUP_PAUSED && speed_kmh > 10.0f) {
                m_state = OMB_LC_MACRO_ACTIVE;
                out_actions->tx_ch2_control         = true;
                out_actions->control_pkt.ctrl_cmd   = 2u; // RESUME
                out_actions->control_pkt.target_node = 0xFFu;
            } else if (m_state == OMB_LC_PRE_DISPERSE && speed_kmh > 20.0f && m_has_expected_heading) {
                // §2.6 Silent End-of-Trip Dispersion if fanning out (> 40 deg) -> restore Micro-Cluster!
                if (angle_diff_deg(heading_deg, m_expected_heading_deg) > 40.0f) {
                    if (m_has_micro_layer) {
                        m_state           = OMB_LC_MICRO_CLUSTER;
                        m_active_group_id = m_micro_group_id;
                        memcpy(m_active_key, m_micro_key, 16);
                        out_actions->install_new_group_key = true;
                        out_actions->new_group_id          = m_micro_group_id;
                        memcpy(out_actions->new_group_key, m_micro_key, 16);
                    } else {
                        m_state = OMB_LC_STANDBY;
                        m_active_group_id = 0u;
                    }
                    return;
                } else {
                    m_state = OMB_LC_MACRO_ACTIVE;
                }
            }
        }
    }

    // 4. §2.3 Multi-Route 3-Min Heading Learn vs §2.7 Doubt-Timer (Scenario A vs B)
    if (m_state == OMB_LC_MACRO_ACTIVE && m_has_expected_heading && speed_kmh > 25.0f) {
        float hdiff = angle_diff_deg(heading_deg, m_expected_heading_deg);
        bool in_learning_phase = ((now_ms - m_macro_started_ms) <= 180000u);

        if (hdiff > 45.0f) {
            if (in_learning_phase) {
                // §2.3 Multi-Route Start: split cleanly into an autonomous sub-group (0 false alarms!)
                if (m_diverge_learn_since_ms == 0u) m_diverge_learn_since_ms = now_ms;
                if ((now_ms - m_diverge_learn_since_ms) >= 15000u) {
                    uint16_t sub_gid = static_cast<uint16_t>(0xB000u | m_local_src_id);
                    generate_deterministic_session_key(sub_gid, now_ms ^ 0xCAFEBABEULL, m_active_key);
                    m_active_group_id        = sub_gid;
                    m_diverge_learn_since_ms = 0u;
                    m_has_expected_heading   = false;
                    out_actions->install_new_group_key = true;
                    out_actions->new_group_id          = sub_gid;
                    memcpy(out_actions->new_group_key, m_active_key, 16);
                }
            } else {
                // §2.7 Start Doubt-Timer (15..30 s) + discrete local chime
                m_state          = OMB_LC_DOUBT_SPLIT;
                m_doubt_start_ms = now_ms;
                m_split_since_ms = now_ms;
                out_actions->trigger_local_chime = true;
                out_actions->chime_pattern       = 2u; // Doubt-Warn local dual-tone
            }
        } else {
            m_diverge_learn_since_ms = 0u;
        }
    } else if (m_state == OMB_LC_DOUBT_SPLIT) {
        float hdiff = m_has_expected_heading ? angle_diff_deg(heading_deg, m_expected_heading_deg) : 0.0f;
        if (m_has_expected_heading && hdiff < 25.0f && speed_kmh > 15.0f) {
            // Rejoined course!
            m_state = OMB_LC_MACRO_ACTIVE;
            m_doubt_start_ms = 0u;
        } else if ((now_ms - m_doubt_start_ms) >= m_doubt_timeout_ms) {
            if (speed_kmh < 15.0f) {
                // §2.7 Scenario A (Missed turn / stopped / stalled) -> Direct CH4 Split-Rescue Beacon (0x41)!
                m_state = OMB_LC_RESCUE_ESCALATION;
                out_actions->tx_ch4_split_beacon    = true;
                out_actions->split_pkt.lat_1e7      = static_cast<int32_t>(lat * 1e7);
                out_actions->split_pkt.lon_1e7      = static_cast<int32_t>(lon * 1e7);
                out_actions->split_pkt.speed_kmh    = static_cast<uint8_t>(speed_kmh);
                out_actions->split_pkt.heading_div2 = static_cast<uint8_t>((static_cast<int>(heading_deg) % 360) / 2);
                out_actions->split_pkt.v_kl30_mv    = 13400u;
                out_actions->split_pkt.split_reason = (speed_kmh < 2.0f) ? OMB_SPLIT_STALLED : OMB_SPLIT_DOUBT_EXPIRED;
                out_actions->split_pkt.batt_soc_pct = 95u;
                out_actions->split_pkt.split_age_s  = static_cast<uint16_t>((now_ms - m_split_since_ms) / 1000u);
                out_actions->trigger_local_chime    = true;
                out_actions->chime_pattern          = 3u; // Split-Rescue local chime (Anti-TTS!)
            } else {
                // §2.7 Scenario B (Fast deliberate cruise on divergent route) -> GRACEFUL_LEAVE (no emergency!)
                if (m_has_micro_layer) {
                    m_state           = OMB_LC_MICRO_CLUSTER;
                    m_active_group_id = m_micro_group_id;
                    memcpy(m_active_key, m_micro_key, 16);
                    out_actions->install_new_group_key = true;
                    out_actions->new_group_id          = m_micro_group_id;
                    memcpy(out_actions->new_group_key, m_micro_key, 16);
                } else {
                    m_state = OMB_LC_GRACEFUL_LEFT;
                }
            }
        }
    }

    // 5. Direct Intercom LOS Loss > Doubt-Timer -> CH4 Split-Rescue Beacon (Option A SSOT: NO 120s PMR-TTS!)
    if (m_state == OMB_LC_MACRO_ACTIVE && !intercom_los_ok && m_last_intercom_ok_ms != 0u &&
        (now_ms - m_last_intercom_ok_ms) >= m_doubt_timeout_ms) {
        m_state          = OMB_LC_RESCUE_ESCALATION;
        m_split_since_ms = m_last_intercom_ok_ms;
        out_actions->tx_ch4_split_beacon    = true;
        out_actions->split_pkt.lat_1e7      = static_cast<int32_t>(lat * 1e7);
        out_actions->split_pkt.lon_1e7      = static_cast<int32_t>(lon * 1e7);
        out_actions->split_pkt.speed_kmh    = static_cast<uint8_t>(speed_kmh > 255.0f ? 255.0f : speed_kmh);
        out_actions->split_pkt.heading_div2 = static_cast<uint8_t>((static_cast<int>(heading_deg) % 360) / 2);
        out_actions->split_pkt.v_kl30_mv    = 13400u;
        out_actions->split_pkt.split_reason = OMB_SPLIT_DOUBT_EXPIRED;
        out_actions->split_pkt.batt_soc_pct = 95u;
        out_actions->split_pkt.split_age_s  = static_cast<uint16_t>((now_ms - m_split_since_ms) / 1000u);
        out_actions->trigger_local_chime    = true;
        out_actions->chime_pattern          = 3u;
    }

    // 6. Periodic Encrypted CH2 Group Radar Beacon (every 5 s when active & moving -> <= 0.9% DC)
    if ((m_state == OMB_LC_MICRO_CLUSTER || m_state == OMB_LC_MACRO_ACTIVE) &&
        m_active_group_id != 0 && (now_ms - m_last_radar_tx_ms) >= 5000u) {
        m_last_radar_tx_ms = now_ms;
        out_actions->tx_ch2_radar            = true;
        out_actions->radar_pkt.lat_1e7       = static_cast<int32_t>(lat * 1e7);
        out_actions->radar_pkt.lon_1e7       = static_cast<int32_t>(lon * 1e7);
        out_actions->radar_pkt.altitude_m    = 0;
        out_actions->radar_pkt.speed_kmh     = static_cast<uint8_t>(speed_kmh > 255.0f ? 255.0f : speed_kmh);
        out_actions->radar_pkt.heading_div2  = static_cast<uint8_t>((static_cast<int>(heading_deg) % 360) / 2);
        out_actions->radar_pkt.lean_angle_deg = 0;
        out_actions->radar_pkt.status_flags  = static_cast<uint8_t>((ignition_on ? 0x02u : 0x00u) | 0x01u);
        out_actions->radar_pkt.batt_soc_pct  = 95u;
    }

    // 7. Notify Flyby Candidate ready (discrete local chime #1)
    if (m_flyby_candidate_group != 0u && !out_actions->trigger_local_chime) {
        out_actions->trigger_local_chime = true;
        out_actions->chime_pattern       = 1u;
    }
}

bool OmbGroupLifecycleEngine::export_nvs_snapshot(uint32_t current_uptime_s,
                                                  OmbGroupNvsSnapshot_t* out_snap) const {
    if (!out_snap) return false;
    memset(out_snap, 0, sizeof(*out_snap));
    out_snap->magic                = 0x4F4D4247u; // "OMBG"
    out_snap->lifecycle_state      = static_cast<uint8_t>(m_state);
    out_snap->has_micro_layer      = m_has_micro_layer ? 1u : 0u;
    out_snap->macro_group_id       = m_active_group_id;
    out_snap->micro_group_id       = m_micro_group_id;
    memcpy(out_snap->macro_key, m_active_key, 16);
    memcpy(out_snap->micro_key, m_micro_key, 16);
    out_snap->expected_heading_deg = m_expected_heading_deg;
    out_snap->saved_uptime_s       = current_uptime_s;
    out_snap->doubt_timeout_s      = static_cast<uint16_t>(m_doubt_timeout_ms / 1000u);
    return true;
}

bool OmbGroupLifecycleEngine::restore_nvs_snapshot(const OmbGroupNvsSnapshot_t& snap, uint32_t current_uptime_s) {
    if (snap.magic != 0x4F4D4247u) return false;
    if (snap.doubt_timeout_s >= 5u && snap.doubt_timeout_s <= 180u) {
        m_doubt_timeout_ms = static_cast<uint32_t>(snap.doubt_timeout_s) * 1000u;
    }
    // 60-minute (3600 s) Coffee-Break resume window!
    if (current_uptime_s >= snap.saved_uptime_s && (current_uptime_s - snap.saved_uptime_s) > 3600u) {
        // Expired > 60 min: keep Micro-Cluster only if present
        if (snap.has_micro_layer && snap.micro_group_id != 0) {
            configure_micro_cluster(snap.micro_group_id, snap.micro_key);
        }
        return false;
    }
    m_has_micro_layer = (snap.has_micro_layer != 0);
    m_micro_group_id  = snap.micro_group_id;
    memcpy(m_micro_key, snap.micro_key, 16);
    m_active_group_id = snap.macro_group_id;
    memcpy(m_active_key, snap.macro_key, 16);
    m_expected_heading_deg = snap.expected_heading_deg;
    m_has_expected_heading = (m_active_group_id != 0);
    if (snap.lifecycle_state == OMB_LC_GROUP_PAUSED || snap.lifecycle_state == OMB_LC_MACRO_ACTIVE) {
        m_state = OMB_LC_MACRO_ACTIVE;
    } else if (m_has_micro_layer) {
        m_state = OMB_LC_MICRO_CLUSTER;
    }
    return true;
}

OmbLoraChannelId OmbGroupLifecycleEngine::select_rx_channel(uint64_t now_ms, bool ignition_on) const {
    // Parked / Sentry: listen exclusively on CH3 (868.000 MHz Keyfob + Smart Home)
    if (!ignition_on) {
        return OMB_LORA_CH3_HOME_FOB;
    }
    // 10-slot repeating 1-second superframe (100 ms slots)
    uint32_t slot = static_cast<uint32_t>((now_ms / 100u) % 10u);

    if (m_state == OMB_LC_DOUBT_SPLIT || m_state == OMB_LC_RESCUE_ESCALATION) {
        // Split Rescue: 70% CH4 (Split/Voice), 20% CH2 (Radar), 10% CH1 (eCall)
        if (slot < 7u) return OMB_LORA_CH4_VOICE_SPLIT;
        if (slot < 9u) return OMB_LORA_CH2_GROUP;
        return OMB_LORA_CH1_DISCOVERY;
    }
    if (m_state == OMB_LC_MICRO_CLUSTER || m_state == OMB_LC_MACRO_ACTIVE || m_state == OMB_LC_GROUP_PAUSED) {
        // Active Convoy: 70% CH2 (Radar/FRW/Control), 20% CH1 (Flyby/ECDH/eCall), 10% CH3 (Keyfob)
        if (slot < 7u) return OMB_LORA_CH2_GROUP;
        if (slot < 9u) return OMB_LORA_CH1_DISCOVERY;
        return OMB_LORA_CH3_HOME_FOB;
    }
    // Solo / PRE_MERGE: 70% CH1 (Discovery/ECDH/eCall), 30% CH3 (Keyfob/Home)
    return (slot < 7u) ? OMB_LORA_CH1_DISCOVERY : OMB_LORA_CH3_HOME_FOB;
}
