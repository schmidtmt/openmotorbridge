#include "omb_lora_protocol.h"
#include <string.h>

// =============================================================================
// OmbLoraKeyStore
// =============================================================================
OmbLoraKeyStore::OmbLoraKeyStore()
    : m_has_home_key(false),
      m_home_key_id(0),
      m_home_tx_cnt(0),
      m_has_home_master(false),
      m_has_group_key(false),
      m_group_id(0),
      m_group_tx_cnt(0),
      m_group_last_rx_cnt(0),
      m_open_tx_cnt(0),
      m_tx_epoch(0),
      m_ecdh_pending(false),
      m_ecdh_target_group_id(0),
      m_revoked_count(0) {
    memset(m_ecdh_ephem_priv, 0, sizeof(m_ecdh_ephem_priv));
    memset(m_home_key, 0, sizeof(m_home_key));
    memset(m_home_master, 0, sizeof(m_home_master));
    memset(m_peers, 0, sizeof(m_peers));
    memset(m_group_key, 0, sizeof(m_group_key));
    memset(m_revoked_ids, 0, sizeof(m_revoked_ids));
    memset(m_home_replay, 0, sizeof(m_home_replay));
}

bool OmbLoraKeyStore::provision_home_key(const OmbHomeKeyProvision_t& prov) {
    if (prov.key_id == 0) return false;
    m_home_key_id = prov.key_id;
    memcpy(m_home_key, prov.aes128_key, 16);
    m_has_home_key = true;
    m_home_tx_cnt = 0;
    return true;
}

void OmbLoraKeyStore::set_home_master_key(const uint8_t master_32b[32]) {
    if (!master_32b) return;
    memcpy(m_home_master, master_32b, 32);
    m_has_home_master = true;
}

int OmbLoraKeyStore::add_or_update_peer_link(uint16_t key_id, const uint8_t key_16b[16]) {
    if (key_id == 0 || !key_16b) return -1;
    // Update existing slot if key_id already present
    for (size_t i = 0; i < MAX_PAIRED_FOBS; i++) {
        if (m_peers[i].active && m_peers[i].key_id == key_id) {
            memcpy(m_peers[i].key, key_16b, 16);
            m_peers[i].revoked = false;
            return static_cast<int>(i);
        }
    }
    // Find first free or revoked slot
    for (size_t i = 0; i < MAX_PAIRED_FOBS; i++) {
        if (!m_peers[i].active || m_peers[i].revoked) {
            m_peers[i].active = true;
            m_peers[i].revoked = false;
            m_peers[i].key_id = key_id;
            memcpy(m_peers[i].key, key_16b, 16);
            m_peers[i].tx_cnt = 0;
            m_peers[i].last_rx_cnt = 0;
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool OmbLoraKeyStore::revoke_key_id(uint16_t key_id) {
    if (key_id == 0) return false;
    for (size_t i = 0; i < MAX_PAIRED_FOBS; i++) {
        if (m_peers[i].active && m_peers[i].key_id == key_id) {
            m_peers[i].revoked = true;
            memset(m_peers[i].key, 0, 16);
        }
    }
    if (is_revoked(key_id)) return true;
    if (m_revoked_count < MAX_REVOKED_KEYS) {
        m_revoked_ids[m_revoked_count++] = key_id;
        return true;
    }
    return false;
}

bool OmbLoraKeyStore::is_revoked(uint16_t key_id) const {
    for (size_t i = 0; i < m_revoked_count; i++) {
        if (m_revoked_ids[i] == key_id) return true;
    }
    return false;
}

void OmbLoraKeyStore::set_group_session_key(uint16_t group_id, const uint8_t key_16b[16]) {
    if (!key_16b) return;
    m_group_id = group_id;
    memcpy(m_group_key, key_16b, 16);
    m_has_group_key = true;
    m_group_tx_cnt = 0;
    m_group_last_rx_cnt = 0;
}

void OmbLoraKeyStore::clear_group_session_key() {
    m_has_group_key = false;
    m_group_id = 0;
    memset(m_group_key, 0, sizeof(m_group_key));
    m_group_tx_cnt = 0;
    m_group_last_rx_cnt = 0;
}

bool OmbLoraKeyStore::build_ecdh_join_request(uint16_t target_group_id, OmbEcdhHandshakePayload_t* out_req) {
    if (!out_req || target_group_id == 0) return false;
    memset(out_req, 0, sizeof(*out_req));
    uint8_t pub[32] = {};
    if (!omb_x25519_keygen(m_ecdh_ephem_priv, pub)) return false;

    m_ecdh_pending = true;
    m_ecdh_target_group_id = target_group_id;
    out_req->step          = 0u; // JOIN_REQ
    out_req->target_src_id = 0xFFu;
    out_req->group_id      = target_group_id;
    memcpy(out_req->ephem_pubkey, pub, 32);
    return true;
}

bool OmbLoraKeyStore::handle_ecdh_join_request(const OmbEcdhHandshakePayload_t& req, uint8_t joiner_src_id,
                                               OmbEcdhHandshakePayload_t* out_ack) {
    if (!out_ack || req.step != 0u || !m_has_group_key || req.group_id != m_group_id) return false;
    memset(out_ack, 0, sizeof(*out_ack));

    uint8_t l_priv[32] = {}, l_pub[32] = {}, shared[32] = {}, wrap_key[16] = {};
    if (!omb_x25519_keygen(l_priv, l_pub)) return false;
    bool ok = omb_x25519_shared_secret(l_priv, req.ephem_pubkey, shared);
    memset(l_priv, 0, sizeof(l_priv));
    if (!ok) return false;

    ok = omb_hkdf_derive_ecdh_wrap_key(shared, m_group_id, wrap_key);
    memset(shared, 0, sizeof(shared));
    if (!ok) return false;

    uint8_t iv[12];
    omb_lora_build_gcm_iv(m_group_id, 0x11u, 0u, 1u, iv);
    uint8_t aad[3] = {
        static_cast<uint8_t>(m_group_id & 0xFFu),
        static_cast<uint8_t>((m_group_id >> 8) & 0xFFu),
        joiner_src_id
    };
    ok = omb_aes128_gcm_encrypt(wrap_key, iv, aad, sizeof(aad),
                                m_group_key, 16,
                                out_ack->wrapped_key, out_ack->wrap_tag, 4);
    memset(wrap_key, 0, sizeof(wrap_key));
    if (!ok) return false;

    out_ack->step          = 1u; // JOIN_ACK
    out_ack->target_src_id = joiner_src_id;
    out_ack->group_id      = m_group_id;
    memcpy(out_ack->ephem_pubkey, l_pub, 32);
    return true;
}

bool OmbLoraKeyStore::complete_ecdh_join_ack(const OmbEcdhHandshakePayload_t& ack) {
    if (!m_ecdh_pending || ack.step != 1u || ack.group_id != m_ecdh_target_group_id) return false;

    uint8_t shared[32] = {}, wrap_key[16] = {}, unwrapped_group_key[16] = {};
    bool ok = omb_x25519_shared_secret(m_ecdh_ephem_priv, ack.ephem_pubkey, shared);
    if (ok) ok = omb_hkdf_derive_ecdh_wrap_key(shared, ack.group_id, wrap_key);
    memset(shared, 0, sizeof(shared));
    if (!ok) return false;

    uint8_t iv[12];
    omb_lora_build_gcm_iv(ack.group_id, 0x11u, 0u, 1u, iv);
    uint8_t aad[3] = {
        static_cast<uint8_t>(ack.group_id & 0xFFu),
        static_cast<uint8_t>((ack.group_id >> 8) & 0xFFu),
        ack.target_src_id
    };
    ok = omb_aes128_gcm_decrypt(wrap_key, iv, aad, sizeof(aad),
                                ack.wrapped_key, 16,
                                ack.wrap_tag, 4, unwrapped_group_key);
    memset(wrap_key, 0, sizeof(wrap_key));
    if (!ok) return false;

    set_group_session_key(ack.group_id, unwrapped_group_key);
    memset(unwrapped_group_key, 0, sizeof(unwrapped_group_key));
    memset(m_ecdh_ephem_priv, 0, sizeof(m_ecdh_ephem_priv));
    m_ecdh_pending = false;
    return true;
}

bool OmbLoraKeyStore::is_pkt_allowed_on_channel(OmbLoraChannelId ch, OmbLoraPktType pkt_type, bool encrypted) {
    switch (ch) {
        case OMB_LORA_CH1_DISCOVERY:
            if (encrypted) return false;
            return (pkt_type == OMB_PKT_GROUP_ANNOUNCE ||
                    pkt_type == OMB_PKT_ECDH_HANDSHAKE ||
                    pkt_type == OMB_PKT_EMERGENCY_ECALL);
        case OMB_LORA_CH2_GROUP:
            if (!encrypted) return false;
            return (pkt_type == OMB_PKT_GROUP_RADAR ||
                    pkt_type == OMB_PKT_FRW_BRIDGE_LOCK ||
                    pkt_type == OMB_PKT_GROUP_CONTROL);
        case OMB_LORA_CH3_HOME_FOB:
            if (!encrypted) return false;
            return (pkt_type == OMB_PKT_TRACKER_BEACON ||
                    pkt_type == OMB_PKT_KEYFOB_CMD ||
                    pkt_type == OMB_PKT_BIKE_ALARM ||
                    pkt_type == OMB_PKT_BATTERY_HEALTH);
        case OMB_LORA_CH4_VOICE_SPLIT:
            if (!encrypted) return false;
            return (pkt_type == OMB_PKT_VOICE_BURST ||
                    pkt_type == OMB_PKT_SPLIT_RESCUE_BEACON ||
                    pkt_type == OMB_PKT_EMERGENCY_ECALL);
        default:
            return false;
    }
}

bool OmbLoraKeyStore::encode_frame(OmbLoraTxTarget target,
                                   OmbLoraChannelId channel,
                                   OmbLoraPktType pkt_type,
                                   uint8_t src_id,
                                   const uint8_t* payload,
                                   size_t payload_len,
                                   uint8_t* out_wire,
                                   size_t out_capacity,
                                   size_t* out_wire_len,
                                   size_t fob_slot) {
    if (!out_wire || !out_wire_len) return false;
    if (payload_len > 0 && !payload) return false;

    bool encrypted = (target != OMB_TARGET_OPEN_CH1);
    bool dir_reply = (target == OMB_TARGET_FOB_SLOT);
    uint16_t key_id = 0;
    const uint8_t* key_ptr = nullptr;
    uint32_t frame_cnt = 0;

    if (!is_pkt_allowed_on_channel(channel, pkt_type, encrypted)) {
        return false;
    }

    switch (target) {
        case OMB_TARGET_OPEN_CH1:
            if (channel != OMB_LORA_CH1_DISCOVERY) return false;
            key_id = 0x0000u;
            frame_cnt = ++m_open_tx_cnt;
            break;

        case OMB_TARGET_HOME:
            if (channel != OMB_LORA_CH3_HOME_FOB || !m_has_home_key) return false;
            key_id = m_home_key_id;
            key_ptr = m_home_key;
            frame_cnt = ++m_home_tx_cnt;
            break;

        case OMB_TARGET_BIKE:
            if (channel != OMB_LORA_CH3_HOME_FOB) return false;
            if (fob_slot >= MAX_PAIRED_FOBS || !m_peers[fob_slot].active || m_peers[fob_slot].revoked) return false;
            key_id = m_peers[fob_slot].key_id;
            key_ptr = m_peers[fob_slot].key;
            frame_cnt = ++m_peers[fob_slot].tx_cnt;
            break;

        case OMB_TARGET_FOB_SLOT:
            if (channel != OMB_LORA_CH3_HOME_FOB) return false;
            if (fob_slot >= MAX_PAIRED_FOBS || !m_peers[fob_slot].active || m_peers[fob_slot].revoked) return false;
            key_id = m_peers[fob_slot].key_id;
            key_ptr = m_peers[fob_slot].key;
            frame_cnt = ++m_peers[fob_slot].tx_cnt;
            break;

        case OMB_TARGET_GROUP:
            if ((channel != OMB_LORA_CH2_GROUP && channel != OMB_LORA_CH4_VOICE_SPLIT) || !m_has_group_key) return false;
            key_id = m_group_id;
            key_ptr = m_group_key;
            frame_cnt = ++m_group_tx_cnt;
            break;

        default:
            return false;
    }

    const size_t inner_len = OMB_LORA_INNER_PREFIX_BYTES + payload_len;
    const size_t total_len = OMB_LORA_HEADER_BYTES + inner_len + (encrypted ? OMB_LORA_AUTH_TAG_BYTES : 0u);
    if (total_len > OMB_LORA_MAX_FIFO_BYTES || total_len > out_capacity) {
        return false;
    }

    OmbLoraHeader_t hdr = {};
    hdr.magic_ver  = OMB_LORA_MAGIC_VER;
    hdr.chan_flags = omb_lora_make_chan_flags(channel, dir_reply, encrypted);
    hdr.key_id     = key_id;
    hdr.frame_cnt  = frame_cnt;
    memcpy(out_wire, &hdr, sizeof(hdr));

    uint8_t plain[OMB_LORA_MAX_FIFO_BYTES];
    plain[0] = static_cast<uint8_t>(pkt_type);
    plain[1] = src_id;
    if (payload_len > 0) {
        memcpy(plain + OMB_LORA_INNER_PREFIX_BYTES, payload, payload_len);
    }

    if (!encrypted) {
        memcpy(out_wire + OMB_LORA_HEADER_BYTES, plain, inner_len);
    } else {
        uint8_t iv[12];
        omb_lora_build_gcm_iv(hdr.key_id, hdr.chan_flags, m_tx_epoch, hdr.frame_cnt, iv);
        uint8_t* ct_out  = out_wire + OMB_LORA_HEADER_BYTES;
        uint8_t* tag_out = ct_out + inner_len;
        if (!omb_aes128_gcm_encrypt(key_ptr, iv,
                                    out_wire, OMB_LORA_HEADER_BYTES,
                                    plain, inner_len,
                                    ct_out, tag_out, OMB_LORA_AUTH_TAG_BYTES)) {
            return false;
        }
    }

    *out_wire_len = total_len;
    return true;
}

bool OmbLoraKeyStore::check_and_update_home_replay(uint16_t key_id, uint32_t frame_cnt) {
    for (size_t i = 0; i < MAX_HOME_TRACKED; i++) {
        if (m_home_replay[i].active && m_home_replay[i].key_id == key_id) {
            if (frame_cnt <= m_home_replay[i].last_rx_cnt) return false;
            m_home_replay[i].last_rx_cnt = frame_cnt;
            return true;
        }
    }
    for (size_t i = 0; i < MAX_HOME_TRACKED; i++) {
        if (!m_home_replay[i].active) {
            m_home_replay[i].active = true;
            m_home_replay[i].key_id = key_id;
            m_home_replay[i].last_rx_cnt = frame_cnt;
            return true;
        }
    }
    return false;
}

OmbLoraDecodeStatus OmbLoraKeyStore::decode_frame(OmbLoraChannelId rx_channel,
                                                  OmbLoraRxRole role,
                                                  const uint8_t* wire,
                                                  size_t wire_len,
                                                  OmbLoraDecodedFrame_t* out_frame) {
    if (!wire || !out_frame) return OMB_DECODE_ERR_TOO_SHORT;
    if (wire_len < OMB_LORA_HEADER_BYTES + OMB_LORA_INNER_PREFIX_BYTES) {
        return OMB_DECODE_ERR_TOO_SHORT;
    }

    OmbLoraHeader_t hdr = {};
    memcpy(&hdr, wire, sizeof(hdr));
    if (hdr.magic_ver != OMB_LORA_MAGIC_VER) {
        return OMB_DECODE_ERR_BAD_MAGIC;
    }

    const OmbLoraChannelId hdr_ch = omb_lora_get_channel(hdr.chan_flags);
    const bool dir_reply = omb_lora_is_dir_reply(hdr.chan_flags);
    const bool encrypted = omb_lora_is_encrypted(hdr.chan_flags);

    if (hdr_ch != rx_channel) {
        return OMB_DECODE_ERR_CHANNEL_MISMATCH;
    }

    // Hard security gate: CH2/CH3/CH4 MUST be encrypted!
    if (OMB_LORA_CHANNELS[rx_channel].encrypted_required && !encrypted) {
        return OMB_DECODE_ERR_UNENCRYPTED_REJECTED;
    }

    uint8_t plain[OMB_LORA_MAX_FIFO_BYTES];
    size_t inner_len = 0;

    if (!encrypted) {
        // CH1 Open Discovery / ECDH / eCall
        inner_len = wire_len - OMB_LORA_HEADER_BYTES;
        memcpy(plain, wire + OMB_LORA_HEADER_BYTES, inner_len);
    } else {
        if (wire_len < OMB_LORA_HEADER_BYTES + OMB_LORA_INNER_PREFIX_BYTES + OMB_LORA_AUTH_TAG_BYTES) {
            return OMB_DECODE_ERR_TOO_SHORT;
        }
        inner_len = wire_len - OMB_LORA_HEADER_BYTES - OMB_LORA_AUTH_TAG_BYTES;
        const uint8_t* ct_ptr  = wire + OMB_LORA_HEADER_BYTES;
        const uint8_t* tag_ptr = ct_ptr + inner_len;

        if (is_revoked(hdr.key_id)) {
            return OMB_DECODE_ERR_REVOKED;
        }

        uint8_t derived_key[16] = {};
        const uint8_t* key_ptr = nullptr;
        uint32_t* replay_counter_ptr = nullptr;
        bool use_home_replay_table = false;

        if (rx_channel == OMB_LORA_CH2_GROUP || rx_channel == OMB_LORA_CH4_VOICE_SPLIT) {
            if (!m_has_group_key || hdr.key_id != m_group_id) {
                return OMB_DECODE_ERR_UNKNOWN_KEY;
            }
            if (dir_reply) return OMB_DECODE_ERR_WRONG_DIRECTION;
            key_ptr = m_group_key;
            replay_counter_ptr = &m_group_last_rx_cnt;
        } else if (rx_channel == OMB_LORA_CH3_HOME_FOB) {
            if (role == OMB_ROLE_HOME_CONTAINER) {
                // Container accepts ONLY Dev->Home (dir == 0) via HKDF
                if (dir_reply) return OMB_DECODE_ERR_WRONG_DIRECTION;
                if (!m_has_home_master) return OMB_DECODE_ERR_UNKNOWN_KEY;
                if (!omb_hkdf_derive_home_device_key(m_home_master, hdr.key_id, derived_key)) {
                    return OMB_DECODE_ERR_UNKNOWN_KEY;
                }
                key_ptr = derived_key;
                use_home_replay_table = true;
            } else if (role == OMB_ROLE_BIKE_PCBA01) {
                // Bike accepts ONLY Fob->Bike (dir == 0) from paired_fobs table
                if (dir_reply) return OMB_DECODE_ERR_WRONG_DIRECTION;
                for (size_t i = 0; i < MAX_PAIRED_FOBS; i++) {
                    if (m_peers[i].active && m_peers[i].key_id == hdr.key_id) {
                        if (m_peers[i].revoked) return OMB_DECODE_ERR_REVOKED;
                        key_ptr = m_peers[i].key;
                        replay_counter_ptr = &m_peers[i].last_rx_cnt;
                        break;
                    }
                }
                if (!key_ptr) return OMB_DECODE_ERR_UNKNOWN_KEY;
            } else if (role == OMB_ROLE_KEYFOB_PCBA07) {
                // Keyfob accepts ONLY Bike->Fob (dir == 1) from paired bike link
                if (!dir_reply) return OMB_DECODE_ERR_WRONG_DIRECTION;
                for (size_t i = 0; i < MAX_PAIRED_FOBS; i++) {
                    if (m_peers[i].active && m_peers[i].key_id == hdr.key_id) {
                        if (m_peers[i].revoked) return OMB_DECODE_ERR_REVOKED;
                        key_ptr = m_peers[i].key;
                        replay_counter_ptr = &m_peers[i].last_rx_cnt;
                        break;
                    }
                }
                if (!key_ptr) return OMB_DECODE_ERR_UNKNOWN_KEY;
            }
        }

        // Authenticate & decrypt BEFORE mutating replay counter (prevents DoS counter-advancement!)
        uint8_t iv[12];
        omb_lora_build_gcm_iv(hdr.key_id, hdr.chan_flags, m_tx_epoch, hdr.frame_cnt, iv);
        bool ok = omb_aes128_gcm_decrypt(key_ptr, iv,
                                         wire, OMB_LORA_HEADER_BYTES,
                                         ct_ptr, inner_len,
                                         tag_ptr, OMB_LORA_AUTH_TAG_BYTES,
                                         plain);
        memset(derived_key, 0, sizeof(derived_key));
        if (!ok) {
            return OMB_DECODE_ERR_AUTH_FAILED;
        }

        // Anti-replay check after cryptographic verification succeeded
        if (use_home_replay_table) {
            if (!check_and_update_home_replay(hdr.key_id, hdr.frame_cnt)) {
                return OMB_DECODE_ERR_REPLAY;
            }
        } else if (replay_counter_ptr) {
            if (hdr.frame_cnt <= *replay_counter_ptr) {
                return OMB_DECODE_ERR_REPLAY;
            }
            *replay_counter_ptr = hdr.frame_cnt;
        }
    }

    const OmbLoraPktType pkt_type = static_cast<OmbLoraPktType>(plain[0]);
    if (!is_pkt_allowed_on_channel(rx_channel, pkt_type, encrypted)) {
        return OMB_DECODE_ERR_PKT_FORBIDDEN_ON_CHANNEL;
    }

    memset(out_frame, 0, sizeof(*out_frame));
    out_frame->header      = hdr;
    out_frame->channel     = rx_channel;
    out_frame->pkt_type    = pkt_type;
    out_frame->src_id      = plain[1];
    out_frame->encrypted   = encrypted;
    out_frame->dir_reply   = dir_reply;
    out_frame->payload_len = inner_len - OMB_LORA_INNER_PREFIX_BYTES;
    if (out_frame->payload_len > 0) {
        memcpy(out_frame->payload, plain + OMB_LORA_INNER_PREFIX_BYTES, out_frame->payload_len);
    }
    return OMB_DECODE_OK;
}

// =============================================================================
// OmbDutyCycleLimiter
// =============================================================================
OmbDutyCycleLimiter::OmbDutyCycleLimiter() : m_write_idx(0) {
    memset(m_events, 0, sizeof(m_events));
}

uint32_t OmbDutyCycleLimiter::used_airtime_ms(OmbEtsiSubbandId subband, uint64_t now_ms) const {
    uint32_t sum = 0;
    for (size_t i = 0; i < MAX_HISTORY_EVENTS; i++) {
        if (!m_events[i].valid || m_events[i].subband != subband) continue;
        if (now_ms >= m_events[i].ts_ms && (now_ms - m_events[i].ts_ms) < WINDOW_MS) {
            sum += m_events[i].airtime_ms;
        }
    }
    return sum;
}

bool OmbDutyCycleLimiter::can_transmit(OmbLoraChannelId ch, size_t wire_bytes, uint64_t now_ms) const {
    if (static_cast<uint8_t>(ch) >= OMB_LORA_NUM_CHANNELS) return false;
    const OmbLoraChannelProfile_t& p = OMB_LORA_CHANNELS[ch];
    const uint32_t needed = omb_lora_calc_airtime_ms(ch, wire_bytes);
    const uint32_t budget = (p.subband == OMB_SUBBAND_H16_10PCT) ? H16_BUDGET_MS : H14_BUDGET_MS;
    return (used_airtime_ms(p.subband, now_ms) + needed) <= budget;
}

bool OmbDutyCycleLimiter::record_transmit(OmbLoraChannelId ch, size_t wire_bytes, uint64_t now_ms) {
    if (!can_transmit(ch, wire_bytes, now_ms)) return false;
    const OmbLoraChannelProfile_t& p = OMB_LORA_CHANNELS[ch];
    m_events[m_write_idx].ts_ms      = now_ms;
    m_events[m_write_idx].airtime_ms = omb_lora_calc_airtime_ms(ch, wire_bytes);
    m_events[m_write_idx].subband    = p.subband;
    m_events[m_write_idx].valid      = true;
    m_write_idx = (m_write_idx + 1u) % MAX_HISTORY_EVENTS;
    return true;
}

// =============================================================================
// OmbSx1262Driver (Real Semtech SX1262 SPI Command Sequence)
// =============================================================================
OmbSx1262Driver::OmbSx1262Driver(ISx1262Bus* bus)
    : m_bus(bus),
      m_initialized(false),
      m_active_channel(OMB_LORA_CH3_HOME_FOB) {}

bool OmbSx1262Driver::write_cmd(uint8_t opcode, const uint8_t* params, size_t len) {
    if (!m_bus || len > 32) return false;
    if (!m_bus->wait_busy(50)) return false;
    uint8_t tx[33];
    tx[0] = opcode;
    if (len > 0 && params) memcpy(tx + 1, params, len);
    return m_bus->spi_transfer(tx, nullptr, len + 1);
}

bool OmbSx1262Driver::read_cmd(uint8_t opcode, uint8_t* out_data, size_t len) {
    if (!m_bus || !out_data || len > 32) return false;
    if (!m_bus->wait_busy(50)) return false;
    uint8_t tx[34] = {};
    uint8_t rx[34] = {};
    tx[0] = opcode;
    tx[1] = 0x00u; // SX1262 NOP status byte
    if (!m_bus->spi_transfer(tx, rx, len + 2)) return false;
    memcpy(out_data, rx + 2, len);
    return true;
}

bool OmbSx1262Driver::write_reg(uint16_t addr, const uint8_t* data, size_t len) {
    if (!m_bus || !data || len > 16) return false;
    if (!m_bus->wait_busy(50)) return false;
    uint8_t tx[19];
    tx[0] = omb_sx1262::OP_WRITE_REGISTER;
    tx[1] = static_cast<uint8_t>((addr >> 8) & 0xFFu);
    tx[2] = static_cast<uint8_t>(addr & 0xFFu);
    memcpy(tx + 3, data, len);
    return m_bus->spi_transfer(tx, nullptr, len + 3);
}

bool OmbSx1262Driver::write_buf(uint8_t offset, const uint8_t* data, size_t len) {
    if (!m_bus || !data || len == 0 || len > OMB_LORA_MAX_FIFO_BYTES) return false;
    if (!m_bus->wait_busy(50)) return false;
    uint8_t tx[2 + OMB_LORA_MAX_FIFO_BYTES];
    tx[0] = omb_sx1262::OP_WRITE_BUFFER;
    tx[1] = offset;
    memcpy(tx + 2, data, len);
    return m_bus->spi_transfer(tx, nullptr, len + 2);
}

bool OmbSx1262Driver::read_buf(uint8_t offset, uint8_t* data, size_t len) {
    if (!m_bus || !data || len == 0 || len > OMB_LORA_MAX_FIFO_BYTES) return false;
    if (!m_bus->wait_busy(50)) return false;
    uint8_t tx[3 + OMB_LORA_MAX_FIFO_BYTES] = {};
    uint8_t rx[3 + OMB_LORA_MAX_FIFO_BYTES] = {};
    tx[0] = omb_sx1262::OP_READ_BUFFER;
    tx[1] = offset;
    tx[2] = 0x00u; // NOP
    if (!m_bus->spi_transfer(tx, rx, len + 3)) return false;
    memcpy(data, rx + 3, len);
    return true;
}

bool OmbSx1262Driver::set_packet_params(uint16_t preamble, size_t payload_len) {
    uint8_t pkt_params[6] = {
        static_cast<uint8_t>((preamble >> 8) & 0xFFu),
        static_cast<uint8_t>(preamble & 0xFFu),
        0x00u,                                 // Explicit Header
        static_cast<uint8_t>(payload_len),     // Payload length
        0x01u,                                 // Hardware 16-bit LoRa CRC ON (no software CRC!)
        0x00u                                  // Standard IQ
    };
    return write_cmd(omb_sx1262::OP_SET_PACKET_PARAMS, pkt_params, sizeof(pkt_params));
}

bool OmbSx1262Driver::init(OmbLoraChannelId initial_channel) {
    if (!m_bus) return false;
    m_bus->reset();

    // 1. Standby RC
    uint8_t stdby_rc = 0x00u;
    if (!write_cmd(omb_sx1262::OP_SET_STANDBY, &stdby_rc, 1)) return false;

    // 2. DIO3 as 1.8V TCXO Control (timeout = 320 * 15.625 us = 5 ms)
    uint8_t tcxo[4] = { OMB_LORA_TCXO_VOLTAGE_1V8, 0x00u, 0x01u, 0x40u };
    if (!write_cmd(omb_sx1262::OP_SET_DIO3_AS_TCXO_CTRL, tcxo, sizeof(tcxo))) return false;
    m_bus->delay_ms(5);

    // 3. Full block calibration + EU868 Image Calibration (863-870 MHz: 0xD7, 0xDB)
    uint8_t cal_all = 0x7Fu;
    if (!write_cmd(omb_sx1262::OP_CALIBRATE, &cal_all, 1)) return false;
    uint8_t cal_img[2] = { OMB_LORA_CALIB_IMG_EU868_F1, OMB_LORA_CALIB_IMG_EU868_F2 };
    if (!write_cmd(omb_sx1262::OP_CALIBRATE_IMAGE, cal_img, sizeof(cal_img))) return false;

    // 4. Enable DC-DC Regulator & DIO2 Automatic RF Switch
    uint8_t dcdc = 0x01u;
    if (!write_cmd(omb_sx1262::OP_SET_REGULATOR_MODE, &dcdc, 1)) return false;
    uint8_t rf_sw = 0x01u;
    if (!write_cmd(omb_sx1262::OP_SET_DIO2_AS_RF_SWITCH, &rf_sw, 1)) return false;

    // 5. Switch to LoRa Packet Engine & write Private SyncWord 0x1424
    uint8_t pkt_lora = 0x01u;
    if (!write_cmd(omb_sx1262::OP_SET_PACKET_TYPE, &pkt_lora, 1)) return false;
    uint8_t sync[2] = { OMB_LORA_SYNC_WORD_MSB, OMB_LORA_SYNC_WORD_LSB };
    if (!write_reg(omb_sx1262::REG_LORA_SYNC_WORD_MSB, sync, sizeof(sync))) return false;

    // 6. Buffer base addresses TX=0x00, RX=0x00
    uint8_t buf_base[2] = { 0x00u, 0x00u };
    if (!write_cmd(omb_sx1262::OP_SET_BUFFER_BASE_ADDR, buf_base, sizeof(buf_base))) return false;

    // 7. Route TX_DONE | RX_DONE | CRC_ERR | TIMEOUT to DIO1
    uint16_t irq_mask = omb_sx1262::IRQ_TX_DONE | omb_sx1262::IRQ_RX_DONE |
                        omb_sx1262::IRQ_CRC_ERR | omb_sx1262::IRQ_TIMEOUT;
    uint8_t irq_cfg[8] = {
        static_cast<uint8_t>(irq_mask >> 8), static_cast<uint8_t>(irq_mask & 0xFFu),
        static_cast<uint8_t>(irq_mask >> 8), static_cast<uint8_t>(irq_mask & 0xFFu),
        0x00u, 0x00u, 0x00u, 0x00u
    };
    if (!write_cmd(omb_sx1262::OP_SET_DIO_IRQ_PARAMS, irq_cfg, sizeof(irq_cfg))) return false;

    m_initialized = true;
    return configure_channel(initial_channel, 32);
}

bool OmbSx1262Driver::configure_channel(OmbLoraChannelId ch, size_t expected_payload_len) {
    if (!m_initialized || static_cast<uint8_t>(ch) >= OMB_LORA_NUM_CHANNELS) return false;
    const OmbLoraChannelProfile_t& p = OMB_LORA_CHANNELS[ch];

    // Put in Standby XOSC before re-tuning
    uint8_t stdby_xosc = 0x01u;
    if (!write_cmd(omb_sx1262::OP_SET_STANDBY, &stdby_xosc, 1)) return false;

    // SetRfFrequency
    uint32_t rf = p.sx1262_rf_freq_reg;
    uint8_t freq_buf[4] = {
        static_cast<uint8_t>((rf >> 24) & 0xFFu),
        static_cast<uint8_t>((rf >> 16) & 0xFFu),
        static_cast<uint8_t>((rf >> 8) & 0xFFu),
        static_cast<uint8_t>(rf & 0xFFu)
    };
    if (!write_cmd(omb_sx1262::OP_SET_RF_FREQUENCY, freq_buf, sizeof(freq_buf))) return false;

    // SetPaConfig + SetTxParams (legally clamped to ETSI channel max_erp_dbm)
    int8_t tx_pwr = (p.tx_power_dbm <= p.max_erp_dbm) ? p.tx_power_dbm : p.max_erp_dbm;
    uint8_t pa_cfg[4] = { 0x04u, 0x07u, 0x00u, 0x01u }; // SX1262 HP PA up to +22 dBm
    if (tx_pwr <= 14) {
        pa_cfg[0] = 0x02u;
        pa_cfg[1] = 0x02u; // Optimal PA setting for +14 dBm
    }
    if (!write_cmd(omb_sx1262::OP_SET_PA_CONFIG, pa_cfg, sizeof(pa_cfg))) return false;

    uint8_t tx_params[2] = { static_cast<uint8_t>(tx_pwr), 0x04u }; // 200 us ramp
    if (!write_cmd(omb_sx1262::OP_SET_TX_PARAMS, tx_params, sizeof(tx_params))) return false;

    // SetModulationParams: SF, BW, CR, LDRO
    uint8_t mod[4] = {
        p.sf,
        p.sx1262_bw_code,
        p.sx1262_cr_code,
        static_cast<uint8_t>(p.ldro ? 0x01u : 0x00u)
    };
    if (!write_cmd(omb_sx1262::OP_SET_MODULATION_PARAMS, mod, sizeof(mod))) return false;

    // SetPacketParams (Hardware CRC16 ON)
    if (!set_packet_params(p.preamble_symbols, expected_payload_len)) return false;

    m_active_channel = ch;
    return true;
}

bool OmbSx1262Driver::transmit(OmbLoraChannelId ch, const uint8_t* data, size_t len, bool bypass_dc_for_ecall) {
    if (!m_initialized || !data || len == 0 || len > OMB_LORA_MAX_FIFO_BYTES) return false;
    const uint64_t now = m_bus->now_ms();
    if (!bypass_dc_for_ecall) {
        if (!m_dc_limiter.record_transmit(ch, len, now)) {
            return false; // ETSI/BAKOM Duty-Cycle limit reached!
        }
    }

    if (!configure_channel(ch, len)) return false;
    if (!write_buf(0x00u, data, len)) return false;

    uint8_t clr[2] = { 0x03u, 0xFFu };
    if (!write_cmd(omb_sx1262::OP_CLEAR_IRQ_STATUS, clr, sizeof(clr))) return false;

    // SetTx (timeout = 0x04E200 ~ 5 s safety guard)
    uint8_t tx_timeout[3] = { 0x04u, 0xE2u, 0x00u };
    if (!write_cmd(omb_sx1262::OP_SET_TX, tx_timeout, sizeof(tx_timeout))) return false;

    // Wait briefly for TX_DONE IRQ (capped to airtime + margin)
    const uint32_t deadline_ms = omb_lora_calc_airtime_ms(ch, len) + 150u;
    uint32_t waited = 0;
    while (waited < deadline_ms) {
        uint8_t irq[2] = {};
        if (read_cmd(omb_sx1262::OP_GET_IRQ_STATUS, irq, sizeof(irq))) {
            uint16_t flags = (static_cast<uint16_t>(irq[0]) << 8) | irq[1];
            if (flags & omb_sx1262::IRQ_TX_DONE) {
                write_cmd(omb_sx1262::OP_CLEAR_IRQ_STATUS, clr, sizeof(clr));
                return true;
            }
            if (flags & omb_sx1262::IRQ_TIMEOUT) {
                write_cmd(omb_sx1262::OP_CLEAR_IRQ_STATUS, clr, sizeof(clr));
                return false;
            }
        }
        m_bus->delay_ms(2);
        waited += 2;
    }
    return false;
}

bool OmbSx1262Driver::start_rx(OmbLoraChannelId ch) {
    if (!m_initialized) return false;
    if (!configure_channel(ch, OMB_LORA_MAX_FIFO_BYTES)) return false;
    uint8_t clr[2] = { 0x03u, 0xFFu };
    write_cmd(omb_sx1262::OP_CLEAR_IRQ_STATUS, clr, sizeof(clr));
    uint8_t rx_cont[3] = { 0xFFu, 0xFFu, 0xFFu }; // Continuous RX
    return write_cmd(omb_sx1262::OP_SET_RX, rx_cont, sizeof(rx_cont));
}

bool OmbSx1262Driver::enter_rx_duty_cycle_sentry(OmbLoraChannelId ch) {
    if (!m_initialized) return false;
    if (!configure_channel(ch, OMB_LORA_MAX_FIFO_BYTES)) return false;
    uint8_t clr[2] = { 0x03u, 0xFFu };
    write_cmd(omb_sx1262::OP_CLEAR_IRQ_STATUS, clr, sizeof(clr));
    // RX window = 32 ms (2048 * 15.625 us), Sleep = 512 ms (32768 * 15.625 us) -> < 1.2 mA avg
    uint8_t dc_params[6] = { 0x00u, 0x08u, 0x00u, 0x00u, 0x80u, 0x00u };
    return write_cmd(omb_sx1262::OP_SET_RX_DUTY_CYCLE, dc_params, sizeof(dc_params));
}

bool OmbSx1262Driver::poll_rx(uint8_t* out_buf, size_t out_cap, size_t* out_len,
                              int8_t* out_rssi_dbm, int8_t* out_snr_db) {
    if (!m_initialized || !out_buf || !out_len) return false;
    uint8_t irq[2] = {};
    if (!read_cmd(omb_sx1262::OP_GET_IRQ_STATUS, irq, sizeof(irq))) return false;
    uint16_t flags = (static_cast<uint16_t>(irq[0]) << 8) | irq[1];
    if (!(flags & omb_sx1262::IRQ_RX_DONE)) return false;

    uint8_t clr[2] = { 0x03u, 0xFFu };
    write_cmd(omb_sx1262::OP_CLEAR_IRQ_STATUS, clr, sizeof(clr));

    if (flags & omb_sx1262::IRQ_CRC_ERR) {
        return false; // Hardware 16-bit LoRa CRC failed!
    }

    uint8_t rx_stat[2] = {};
    if (!read_cmd(omb_sx1262::OP_GET_RX_BUFFER_STATUS, rx_stat, sizeof(rx_stat))) return false;
    const size_t payload_len = rx_stat[0];
    const uint8_t start_ptr  = rx_stat[1];
    if (payload_len == 0 || payload_len > out_cap) return false;

    if (!read_buf(start_ptr, out_buf, payload_len)) return false;
    *out_len = payload_len;

    uint8_t pkt_stat[3] = {};
    if (read_cmd(omb_sx1262::OP_GET_PACKET_STATUS, pkt_stat, sizeof(pkt_stat))) {
        if (out_rssi_dbm) *out_rssi_dbm = static_cast<int8_t>(-(static_cast<int>(pkt_stat[0]) / 2));
        if (out_snr_db)   *out_snr_db   = static_cast<int8_t>(static_cast<int8_t>(pkt_stat[1]) / 4);
    }
    return true;
}
