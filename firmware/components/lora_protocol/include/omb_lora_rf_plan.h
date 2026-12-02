#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// =============================================================================
// OpenMotorBridge v10.0 - 4-Channel LoRa 868/869 MHz RF Plan (SSOT Mirror)
// Ground Truth: data/lora_rf_plan.json (OMB-LORA-SSOT-2026-V2)
// Regulatory:   EU / CH (ETSI EN 300 220 / CEPT ERC Rec 70-03 Annex 1 / BAKOM)
// =============================================================================

#define OMB_LORA_NUM_CHANNELS               4
#define OMB_LORA_SYNC_WORD                  0x1424u
#define OMB_LORA_SYNC_WORD_MSB              0x14u
#define OMB_LORA_SYNC_WORD_LSB              0x24u
#define OMB_LORA_MAX_FIFO_BYTES             255u
#define OMB_LORA_CALIB_IMG_EU868_F1         0xD7u
#define OMB_LORA_CALIB_IMG_EU868_F2         0xDBu
#define OMB_LORA_TCXO_VOLTAGE_1V8           0x02u  // SX1262 DIO3 = 1.8 V
#define OMB_LORA_CH3_MIN_MOVING_BEACON_S    31u    // >= 31 s @ 301 ms ToA -> 0.97% DC (< 1.0% ETSI limit)
#define OMB_LORA_CH3_PARKED_HEARTBEAT_S     900u   // 15 min parked heartbeat

// SX1262 Bandwidth Register Codes (Datasheet Rev 2.1 Section 13.4.5)
#define OMB_SX1262_BW_125KHZ                0x04u
#define OMB_SX1262_BW_250KHZ                0x05u

// SX1262 Coding Rate Register Codes
#define OMB_SX1262_CR_4_5                   0x01u
#define OMB_SX1262_CR_4_6                   0x02u
#define OMB_SX1262_CR_4_7                   0x03u
#define OMB_SX1262_CR_4_8                   0x04u

// Channel IDs (stored in OmbLoraHeader_t::chan_flags Bits 7..6)
enum OmbLoraChannelId : uint8_t {
    OMB_LORA_CH1_DISCOVERY   = 0,  // 868.200 MHz | SF7 / 125k / 4:5 | +14 dBm |  1% DC | Open
    OMB_LORA_CH2_GROUP       = 1,  // 868.450 MHz | SF8 / 250k / 4:5 | +14 dBm |  1% DC | AES-128-GCM
    OMB_LORA_CH3_HOME_FOB    = 2,  // 868.000 MHz | SF9 / 125k / 4:7 | +14 dBm |  1% DC | AES-128-GCM (Waveshare ch=18)
    OMB_LORA_CH4_VOICE_SPLIT = 3   // 869.525 MHz | SF7 / 250k / 4:5 | +22 dBm | 10% DC | AES-128-GCM (h1.6)
};

// ETSI Subband Duty-Cycle Buckets
enum OmbEtsiSubbandId : uint8_t {
    OMB_SUBBAND_H14_1PCT  = 0,     // 868.0-868.6 MHz (incl. 868.0 boundary): 1.0% = 36,000 ms/h
    OMB_SUBBAND_H16_10PCT = 1      // 869.400-869.650 MHz: 10.0% = 360,000 ms/h
};

struct OmbLoraChannelProfile_t {
    OmbLoraChannelId channel_id;
    const char*      label;
    uint32_t         freq_hz;
    uint32_t         sx1262_rf_freq_reg;   // round(freq_hz * 2^25 / 32e6)
    uint8_t          sf;
    uint16_t         bw_khz;
    uint8_t          sx1262_bw_code;
    uint8_t          cr_denom;             // 5 for 4/5, 7 for 4/7
    uint8_t          sx1262_cr_code;
    uint16_t         preamble_symbols;
    int8_t           tx_power_dbm;
    int8_t           max_erp_dbm;
    uint16_t         duty_cycle_per_mille; // 10 = 1.0%, 100 = 10.0%
    OmbEtsiSubbandId subband;
    bool             encrypted_required;
    bool             ldro;
};

static constexpr OmbLoraChannelProfile_t OMB_LORA_CHANNELS[OMB_LORA_NUM_CHANNELS] = {
    // CH1: Open Discovery, X25519 ECDH & Emergency eCall (0xFF)
    {
        OMB_LORA_CH1_DISCOVERY, "CH1",
        868200000u, 0x36433333u,
        7u, 125u, OMB_SX1262_BW_125KHZ,
        5u, OMB_SX1262_CR_4_5,
        8u, 14, 14, 10u, OMB_SUBBAND_H14_1PCT,
        false, false
    },
    // CH2: Private Group Data & Link-State FRW
    {
        OMB_LORA_CH2_GROUP, "CH2",
        868450000u, 0x36473333u,
        8u, 250u, OMB_SX1262_BW_250KHZ,
        5u, OMB_SX1262_CR_4_5,
        8u, 14, 14, 10u, OMB_SUBBAND_H14_1PCT,
        true, false
    },
    // CH3: Private Smart Home, Smart-Keyfob (PCBA 07) & Bike-Sentry (Waveshare AT+TXCH=18)
    {
        OMB_LORA_CH3_HOME_FOB, "CH3",
        868000000u, 0x36400000u,
        9u, 125u, OMB_SX1262_BW_125KHZ,
        7u, OMB_SX1262_CR_4_7,
        12u, 14, 14, 10u, OMB_SUBBAND_H14_1PCT,
        true, false
    },
    // CH4: Private Voice Fallback (Codec2) & Long-Range Split Rescue (h1.6 / g3)
    {
        OMB_LORA_CH4_VOICE_SPLIT, "CH4",
        869525000u, 0x36586666u,
        7u, 250u, OMB_SX1262_BW_250KHZ,
        5u, OMB_SX1262_CR_4_5,
        8u, 22, 27, 100u, OMB_SUBBAND_H16_10PCT,
        true, false
    }
};

// Exact Semtech LoRa Time-on-Air calculation in milliseconds (rounded up)
static inline uint32_t omb_lora_calc_airtime_ms(OmbLoraChannelId ch, size_t payload_bytes) {
    if (static_cast<uint8_t>(ch) >= OMB_LORA_NUM_CHANNELS) return 0;
    const OmbLoraChannelProfile_t& p = OMB_LORA_CHANNELS[ch];

    // Symbol duration in microseconds: T_sym_us = (2^SF * 1000) / bw_khz
    const uint32_t t_sym_us = ((1u << p.sf) * 1000u) / p.bw_khz;

    // Preamble duration: (N_preamble + 4.25) * T_sym = (4*N_preamble + 17) * T_sym / 4
    const uint32_t t_preamble_us = ((4u * p.preamble_symbols + 17u) * t_sym_us) / 4u;

    // Payload symbols (Explicit Header H=0, Hardware CRC=1, DE=ldro?1:0)
    // num = 8*PL - 4*SF + 28 + 16 - 20*0 = 8*PL - 4*SF + 44
    const int32_t num = static_cast<int32_t>(8u * payload_bytes) - static_cast<int32_t>(4u * p.sf) + 44;
    const int32_t den = 4 * static_cast<int32_t>(p.sf - (p.ldro ? 2u : 0u));
    int32_t blocks = 0;
    if (num > 0) {
        blocks = (num + den - 1) / den;
    }
    const uint32_t n_payload_sym = 8u + static_cast<uint32_t>(blocks) * static_cast<uint32_t>(p.cr_denom);
    const uint32_t t_payload_us  = n_payload_sym * t_sym_us;
    const uint32_t total_us      = t_preamble_us + t_payload_us;
    return (total_us + 999u) / 1000u;
}
