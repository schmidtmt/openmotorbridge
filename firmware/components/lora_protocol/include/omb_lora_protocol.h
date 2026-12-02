#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "omb_lora_rf_plan.h"
#include "omb_lora_packets.h"
#include "omb_lora_crypto.h"

// =============================================================================
// Semtech SX1262 Official SPI Opcodes (Datasheet Rev 2.1)
// =============================================================================
namespace omb_sx1262 {
    constexpr uint8_t OP_SET_SLEEP              = 0x84u;
    constexpr uint8_t OP_SET_STANDBY            = 0x80u;
    constexpr uint8_t OP_SET_TX                 = 0x83u;
    constexpr uint8_t OP_SET_RX                 = 0x82u;
    constexpr uint8_t OP_SET_RX_DUTY_CYCLE      = 0x94u;
    constexpr uint8_t OP_SET_CAD                = 0xC5u;
    constexpr uint8_t OP_CALIBRATE              = 0x89u;
    constexpr uint8_t OP_CALIBRATE_IMAGE        = 0x98u;
    constexpr uint8_t OP_SET_REGULATOR_MODE     = 0x96u;
    constexpr uint8_t OP_SET_DIO3_AS_TCXO_CTRL  = 0x97u;
    constexpr uint8_t OP_SET_DIO2_AS_RF_SWITCH  = 0x9Du;
    constexpr uint8_t OP_SET_PA_CONFIG          = 0x95u;
    constexpr uint8_t OP_SET_TX_PARAMS          = 0x8Eu;
    constexpr uint8_t OP_SET_BUFFER_BASE_ADDR   = 0x8Fu;
    constexpr uint8_t OP_SET_PACKET_TYPE        = 0x8Au;
    constexpr uint8_t OP_SET_RF_FREQUENCY       = 0x86u;
    constexpr uint8_t OP_SET_MODULATION_PARAMS  = 0x8Bu;
    constexpr uint8_t OP_SET_PACKET_PARAMS      = 0x8Cu;
    constexpr uint8_t OP_SET_DIO_IRQ_PARAMS     = 0x08u;
    constexpr uint8_t OP_GET_IRQ_STATUS         = 0x12u;
    constexpr uint8_t OP_CLEAR_IRQ_STATUS       = 0x02u;
    constexpr uint8_t OP_GET_RX_BUFFER_STATUS   = 0x13u;
    constexpr uint8_t OP_GET_PACKET_STATUS      = 0x14u;
    constexpr uint8_t OP_WRITE_REGISTER         = 0x0Du;
    constexpr uint8_t OP_READ_REGISTER          = 0x1Du;
    constexpr uint8_t OP_WRITE_BUFFER           = 0x0Eu;
    constexpr uint8_t OP_READ_BUFFER            = 0x1Eu;

    constexpr uint16_t REG_LORA_SYNC_WORD_MSB   = 0x0740u;

    constexpr uint16_t IRQ_TX_DONE              = 0x0001u;
    constexpr uint16_t IRQ_RX_DONE              = 0x0002u;
    constexpr uint16_t IRQ_CRC_ERR              = 0x0040u;
    constexpr uint16_t IRQ_TIMEOUT              = 0x0200u;
    constexpr uint16_t IRQ_ALL                  = 0x03FFu;
}

// =============================================================================
// Logical TX Targets & RX Roles (Deterministic Key-Routing)
// =============================================================================
enum OmbLoraTxTarget : uint8_t {
    OMB_TARGET_OPEN_CH1   = 0,  // CH1 open broadcast (Discovery, ECDH, eCall 0xFF)
    OMB_TARGET_HOME       = 1,  // CH3 Dev->Home (K_dev_home, dir=0)
    OMB_TARGET_BIKE       = 2,  // CH3 Fob->Bike (K_omb_fob,  dir=0)
    OMB_TARGET_FOB_SLOT   = 3,  // CH3 Bike->Fob (K_omb_fob[slot], dir=1)
    OMB_TARGET_GROUP      = 4   // CH2/CH4 Group (K_group, dir=0)
};

enum OmbLoraRxRole : uint8_t {
    OMB_ROLE_BIKE_PCBA01      = 0,  // Accepts CH1 open, CH2/CH4 group, CH3 paired Fobs (dir=0)
    OMB_ROLE_KEYFOB_PCBA07    = 1,  // Accepts CH3 paired Bike (dir=1)
    OMB_ROLE_HOME_CONTAINER   = 2   // Accepts CH3 Dev->Home (dir=0) via HKDF(HOME_MASTER_KEY, key_id)
};

enum OmbLoraDecodeStatus : uint8_t {
    OMB_DECODE_OK                 = 0,
    OMB_DECODE_ERR_TOO_SHORT      = 1,
    OMB_DECODE_ERR_BAD_MAGIC      = 2,
    OMB_DECODE_ERR_CHANNEL_MISMATCH = 3,
    OMB_DECODE_ERR_UNENCRYPTED_REJECTED = 4,
    OMB_DECODE_ERR_WRONG_DIRECTION = 5,
    OMB_DECODE_ERR_REVOKED        = 6,
    OMB_DECODE_ERR_UNKNOWN_KEY    = 7,
    OMB_DECODE_ERR_REPLAY         = 8,
    OMB_DECODE_ERR_AUTH_FAILED    = 9,
    OMB_DECODE_ERR_PKT_FORBIDDEN_ON_CHANNEL = 10
};

struct OmbLoraDecodedFrame_t {
    OmbLoraHeader_t  header;
    OmbLoraChannelId channel;
    OmbLoraPktType   pkt_type;
    uint8_t          src_id;
    bool             encrypted;
    bool             dir_reply;
    uint8_t          payload[OMB_LORA_MAX_FIFO_BYTES];
    size_t           payload_len;
    int8_t           rssi_dbm;
    int8_t           snr_db;
};

// =============================================================================
// Per-Device HKDF + BLE-ECDH + Group Key Store with Anti-Replay & Revocation
// =============================================================================
class OmbLoraKeyStore {
public:
    static constexpr size_t MAX_PAIRED_FOBS    = 4;
    static constexpr size_t MAX_REVOKED_KEYS   = 16;
    static constexpr size_t MAX_HOME_TRACKED   = 16;

    OmbLoraKeyStore();

    // Device-side Home Key Provisioning (from 18-byte BLE-GATT OmbHomeKeyProvision_t)
    bool provision_home_key(const OmbHomeKeyProvision_t& prov);
    bool has_home_key() const { return m_has_home_key; }
    uint16_t home_key_id() const { return m_home_key_id; }

    // Container-side Master Key (Waveshare host derives K_dev_home on-the-fly)
    void set_home_master_key(const uint8_t master_32b[32]);

    // Pairwise Bike <-> Keyfob Link (BLE-ECDH)
    // On PCBA 01: up to 4 paired fobs; on PCBA 07: slot 0 holds paired bike
    int  add_or_update_peer_link(uint16_t key_id, const uint8_t key_16b[16]);
    bool revoke_key_id(uint16_t key_id);
    bool is_revoked(uint16_t key_id) const;

    // Ephemeral Convoy Group Session Key (CH2 & CH4)
    void set_group_session_key(uint16_t group_id, const uint8_t key_16b[16]);
    void clear_group_session_key();
    bool has_group_session() const { return m_has_group_key; }
    uint16_t group_id() const { return m_group_id; }

    // CH1 Zero-Touch 2-Step X25519 ECDH Group Key Exchange (0x11)
    bool build_ecdh_join_request(uint16_t target_group_id, OmbEcdhHandshakePayload_t* out_req);
    bool handle_ecdh_join_request(const OmbEcdhHandshakePayload_t& req, uint8_t joiner_src_id,
                                  OmbEcdhHandshakePayload_t* out_ack);
    bool complete_ecdh_join_ack(const OmbEcdhHandshakePayload_t& ack);

    // Persistence helpers for monotonic frame counters (NVS checkpoints)
    void set_tx_epoch(uint32_t epoch) { m_tx_epoch = epoch; }
    uint32_t home_tx_counter() const { return m_home_tx_cnt; }

    // Encode unified 0xAB frame (deterministically picks key_id, dir, encrypted, frame_cnt)
    bool encode_frame(OmbLoraTxTarget target,
                      OmbLoraChannelId channel,
                      OmbLoraPktType pkt_type,
                      uint8_t src_id,
                      const uint8_t* payload,
                      size_t payload_len,
                      uint8_t* out_wire,
                      size_t out_capacity,
                      size_t* out_wire_len,
                      size_t fob_slot = 0);

    // Decode unified 0xAB frame with strict channel, dir, revocation, replay & GCM tag checks
    OmbLoraDecodeStatus decode_frame(OmbLoraChannelId rx_channel,
                                     OmbLoraRxRole role,
                                     const uint8_t* wire,
                                     size_t wire_len,
                                     OmbLoraDecodedFrame_t* out_frame);

    static bool is_pkt_allowed_on_channel(OmbLoraChannelId ch, OmbLoraPktType pkt_type, bool encrypted);

private:
    struct PeerLink {
        bool     active;
        bool     revoked;
        uint16_t key_id;
        uint8_t  key[16];
        uint32_t tx_cnt;
        uint32_t last_rx_cnt;
    };

    struct HomeReplayEntry {
        bool     active;
        uint16_t key_id;
        uint32_t last_rx_cnt;
    };

    bool     m_has_home_key;
    uint16_t m_home_key_id;
    uint8_t  m_home_key[16];
    uint32_t m_home_tx_cnt;

    bool     m_has_home_master;
    uint8_t  m_home_master[32];

    PeerLink m_peers[MAX_PAIRED_FOBS];

    bool     m_has_group_key;
    uint16_t m_group_id;
    uint8_t  m_group_key[16];
    uint32_t m_group_tx_cnt;
    uint32_t m_group_last_rx_cnt;

    uint32_t m_open_tx_cnt;
    uint32_t m_tx_epoch;

    bool     m_ecdh_pending;
    uint16_t m_ecdh_target_group_id;
    uint8_t  m_ecdh_ephem_priv[32];

    uint16_t m_revoked_ids[MAX_REVOKED_KEYS];
    size_t   m_revoked_count;

    HomeReplayEntry m_home_replay[MAX_HOME_TRACKED];

    bool check_and_update_home_replay(uint16_t key_id, uint32_t frame_cnt);
};

// =============================================================================
// ETSI EN 300 220 / BAKOM Sliding-Window Subband Duty-Cycle Limiter
// =============================================================================
class OmbDutyCycleLimiter {
public:
    static constexpr uint32_t WINDOW_MS          = 3600000u; // 1 hour
    static constexpr uint32_t H14_BUDGET_MS      = 36000u;   // 1.0% of 3,600,000 ms
    static constexpr uint32_t H16_BUDGET_MS      = 360000u;  // 10.0% of 3,600,000 ms
    static constexpr size_t   MAX_HISTORY_EVENTS = 64;

    OmbDutyCycleLimiter();

    bool can_transmit(OmbLoraChannelId ch, size_t wire_bytes, uint64_t now_ms) const;
    bool record_transmit(OmbLoraChannelId ch, size_t wire_bytes, uint64_t now_ms);
    uint32_t used_airtime_ms(OmbEtsiSubbandId subband, uint64_t now_ms) const;

private:
    struct TxEvent {
        uint64_t         ts_ms;
        uint32_t         airtime_ms;
        OmbEtsiSubbandId subband;
        bool             valid;
    };
    TxEvent m_events[MAX_HISTORY_EVENTS];
    size_t  m_write_idx;
};

// =============================================================================
// Hardware-Agnostic Semtech SX1262 SPI Bus HAL & Driver
// Shared by PCBA 01 (ESP32-S3), PCBA 07 (ESP32-C3) & Host Virtual-Ether Tests
// =============================================================================
class ISx1262Bus {
public:
    virtual ~ISx1262Bus() = default;
    virtual void reset() = 0;
    virtual bool wait_busy(uint32_t timeout_ms) = 0;
    virtual bool spi_transfer(const uint8_t* tx, uint8_t* rx, size_t len) = 0;
    virtual void delay_ms(uint32_t ms) = 0;
    virtual uint64_t now_ms() = 0;
};

class OmbSx1262Driver {
public:
    explicit OmbSx1262Driver(ISx1262Bus* bus);

    // Full SX1262 initialization (TCXO 1.8V, DC-DC, RF Switch, CalibrateImage EU868, SyncWord 0x1424)
    bool init(OmbLoraChannelId initial_channel = OMB_LORA_CH3_HOME_FOB);

    // Reconfigure frequency, SF/BW/CR, TX power (clamped to ETSI max_erp_dbm) & packet params
    bool configure_channel(OmbLoraChannelId ch, size_t expected_payload_len = 32);

    // Transmit raw LoRa frame on specified channel (enforces ETSI duty cycle & SX1262 FIFO <= 255 B)
    bool transmit(OmbLoraChannelId ch, const uint8_t* data, size_t len, bool bypass_dc_for_ecall = false);

    // Start continuous RX on specified channel
    bool start_rx(OmbLoraChannelId ch);

    // Enter low-power RX duty-cycle sentry mode on CH3 (< 1.2 mA average)
    bool enter_rx_duty_cycle_sentry(OmbLoraChannelId ch = OMB_LORA_CH3_HOME_FOB);

    // Poll IRQ status and read received packet if RX_DONE (without CRC error)
    bool poll_rx(uint8_t* out_buf, size_t out_cap, size_t* out_len, int8_t* out_rssi_dbm, int8_t* out_snr_db);

    bool is_initialized() const { return m_initialized; }
    OmbLoraChannelId active_channel() const { return m_active_channel; }
    const OmbDutyCycleLimiter& duty_cycle() const { return m_dc_limiter; }

private:
    bool write_cmd(uint8_t opcode, const uint8_t* params, size_t len);
    bool read_cmd(uint8_t opcode, uint8_t* out_data, size_t len);
    bool write_reg(uint16_t addr, const uint8_t* data, size_t len);
    bool write_buf(uint8_t offset, const uint8_t* data, size_t len);
    bool read_buf(uint8_t offset, uint8_t* data, size_t len);
    bool set_packet_params(uint16_t preamble, size_t payload_len);

    ISx1262Bus*         m_bus;
    bool                m_initialized;
    OmbLoraChannelId    m_active_channel;
    OmbDutyCycleLimiter m_dc_limiter;
};
