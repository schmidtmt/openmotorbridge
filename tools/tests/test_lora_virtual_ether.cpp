#include "omb_lora_rf_plan.h"
#include "omb_lora_packets.h"
#include "omb_lora_crypto.h"
#include "omb_lora_protocol.h"
#include "omb_ch04_engines.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <cassert>

// =============================================================================
// Virtual SX1262 Hardware Register State Machine & RF Ether Simulator
// Only delivers a packet if TX & RX SX1262 registers match byte-for-byte!
// =============================================================================
class VirtualSx1262Chip;

struct VirtualRfEther {
    uint64_t now_ms = 1000;
    std::vector<VirtualSx1262Chip*> chips;
    size_t delivered_count = 0;
    size_t rejected_rf_mismatch = 0;

    void broadcast(VirtualSx1262Chip* sender, const uint8_t* data, size_t len);
};

class VirtualSx1262Chip : public ISx1262Bus {
public:
    explicit VirtualSx1262Chip(VirtualRfEther* ether, const char* name)
        : m_ether(ether), m_name(name) {
        m_ether->chips.push_back(this);
    }

    // Verified SX1262 hardware registers
    bool     reset_done    = false;
    uint8_t  tcxo_voltage  = 0;
    uint8_t  cal_img[2]    = {0, 0};
    uint8_t  regulator     = 0;
    uint8_t  rf_switch     = 0;
    uint8_t  pkt_type      = 0;
    uint16_t sync_word     = 0;
    uint32_t rf_freq_reg   = 0;
    uint8_t  sf            = 0;
    uint8_t  bw_code       = 0;
    uint8_t  cr_code       = 0;
    uint8_t  ldro          = 0;
    uint16_t preamble      = 0;
    bool     explicit_hdr  = false;
    bool     hw_crc_on     = false;
    int8_t   tx_power_dbm  = 0;
    bool     in_rx         = false;
    bool     in_rx_dc      = false;

    uint16_t irq_status    = 0;
    uint8_t  fifo[256]     = {};
    uint8_t  rx_len        = 0;
    uint8_t  rx_start      = 0;

    void reset() override {
        reset_done = true;
        irq_status = 0;
        in_rx = false;
        in_rx_dc = false;
    }

    bool wait_busy(uint32_t) override { return true; }
    void delay_ms(uint32_t ms) override { m_ether->now_ms += ms; }
    uint64_t now_ms() override { return m_ether->now_ms; }

    bool spi_transfer(const uint8_t* tx, uint8_t* rx, size_t len) override {
        if (!tx || len == 0) return false;
        if (rx) memset(rx, 0, len);
        const uint8_t op = tx[0];

        switch (op) {
            case omb_sx1262::OP_SET_STANDBY:
                in_rx = false;
                in_rx_dc = false;
                break;
            case omb_sx1262::OP_SET_DIO3_AS_TCXO_CTRL:
                if (len >= 5) tcxo_voltage = tx[1];
                break;
            case omb_sx1262::OP_CALIBRATE:
                break;
            case omb_sx1262::OP_CALIBRATE_IMAGE:
                if (len >= 3) { cal_img[0] = tx[1]; cal_img[1] = tx[2]; }
                break;
            case omb_sx1262::OP_SET_REGULATOR_MODE:
                if (len >= 2) regulator = tx[1];
                break;
            case omb_sx1262::OP_SET_DIO2_AS_RF_SWITCH:
                if (len >= 2) rf_switch = tx[1];
                break;
            case omb_sx1262::OP_SET_PACKET_TYPE:
                if (len >= 2) pkt_type = tx[1];
                break;
            case omb_sx1262::OP_WRITE_REGISTER:
                if (len >= 5) {
                    uint16_t addr = (static_cast<uint16_t>(tx[1]) << 8) | tx[2];
                    if (addr == omb_sx1262::REG_LORA_SYNC_WORD_MSB) {
                        sync_word = (static_cast<uint16_t>(tx[3]) << 8) | tx[4];
                    }
                }
                break;
            case omb_sx1262::OP_SET_RF_FREQUENCY:
                if (len >= 5) {
                    rf_freq_reg = (static_cast<uint32_t>(tx[1]) << 24) |
                                  (static_cast<uint32_t>(tx[2]) << 16) |
                                  (static_cast<uint32_t>(tx[3]) << 8)  |
                                  static_cast<uint32_t>(tx[4]);
                }
                break;
            case omb_sx1262::OP_SET_TX_PARAMS:
                if (len >= 3) tx_power_dbm = static_cast<int8_t>(tx[1]);
                break;
            case omb_sx1262::OP_SET_MODULATION_PARAMS:
                if (len >= 5) {
                    sf = tx[1]; bw_code = tx[2]; cr_code = tx[3]; ldro = tx[4];
                }
                break;
            case omb_sx1262::OP_SET_PACKET_PARAMS:
                if (len >= 7) {
                    preamble     = (static_cast<uint16_t>(tx[1]) << 8) | tx[2];
                    explicit_hdr = (tx[3] == 0x00u);
                    m_tx_len     = tx[4];
                    hw_crc_on    = (tx[5] == 0x01u);
                }
                break;
            case omb_sx1262::OP_WRITE_BUFFER:
                if (len >= 3) {
                    uint8_t off = tx[1];
                    size_t n = len - 2;
                    if (off + n <= sizeof(fifo)) memcpy(fifo + off, tx + 2, n);
                }
                break;
            case omb_sx1262::OP_SET_TX:
                in_rx = false;
                m_ether->broadcast(this, fifo, m_tx_len);
                irq_status |= omb_sx1262::IRQ_TX_DONE;
                break;
            case omb_sx1262::OP_SET_RX:
                in_rx = true;
                break;
            case omb_sx1262::OP_SET_RX_DUTY_CYCLE:
                in_rx = true;
                in_rx_dc = true;
                break;
            case omb_sx1262::OP_GET_IRQ_STATUS:
                if (rx && len >= 4) {
                    rx[2] = static_cast<uint8_t>((irq_status >> 8) & 0xFFu);
                    rx[3] = static_cast<uint8_t>(irq_status & 0xFFu);
                }
                break;
            case omb_sx1262::OP_CLEAR_IRQ_STATUS:
                if (len >= 3) {
                    uint16_t clr = (static_cast<uint16_t>(tx[1]) << 8) | tx[2];
                    irq_status &= static_cast<uint16_t>(~clr);
                }
                break;
            case omb_sx1262::OP_GET_RX_BUFFER_STATUS:
                if (rx && len >= 4) {
                    rx[2] = rx_len;
                    rx[3] = rx_start;
                }
                break;
            case omb_sx1262::OP_GET_PACKET_STATUS:
                if (rx && len >= 5) {
                    rx[2] = 130; // -65 dBm
                    rx[3] = 36;  // +9 dB SNR
                    rx[4] = 130;
                }
                break;
            case omb_sx1262::OP_READ_BUFFER:
                if (rx && len >= 4) {
                    uint8_t off = tx[1];
                    size_t n = len - 3;
                    if (off + n <= sizeof(fifo)) memcpy(rx + 3, fifo + off, n);
                }
                break;
            default:
                break;
        }
        return true;
    }

    void receive_over_air(const uint8_t* data, size_t len) {
        memcpy(fifo, data, len);
        rx_start = 0;
        rx_len = static_cast<uint8_t>(len);
        irq_status |= omb_sx1262::IRQ_RX_DONE;
    }

    const char* name() const { return m_name; }

private:
    VirtualRfEther* m_ether;
    const char*     m_name;
    uint8_t         m_tx_len = 0;
};

void VirtualRfEther::broadcast(VirtualSx1262Chip* s, const uint8_t* data, size_t len) {
    assert(s->pkt_type == 0x01u && "TX must be LoRa mode");
    assert(s->hw_crc_on && "SX1262 HW CRC16 must be ON");
    assert(s->cal_img[0] == 0xD7u && s->cal_img[1] == 0xDBu && "EU868 image cal required");
    assert(s->tcxo_voltage == OMB_LORA_TCXO_VOLTAGE_1V8 && "1.8V TCXO required");

    for (VirtualSx1262Chip* r : chips) {
        if (r == s || !r->in_rx) continue;
        bool rf_match = (r->pkt_type    == s->pkt_type)    &&
                        (r->rf_freq_reg == s->rf_freq_reg) &&
                        (r->sf          == s->sf)          &&
                        (r->bw_code     == s->bw_code)     &&
                        (r->cr_code     == s->cr_code)     &&
                        (r->ldro        == s->ldro)        &&
                        (r->sync_word   == s->sync_word)   &&
                        (r->explicit_hdr == s->explicit_hdr) &&
                        (r->hw_crc_on   == s->hw_crc_on);
        if (rf_match) {
            r->receive_over_air(data, len);
            delivered_count++;
        } else {
            rejected_rf_mismatch++;
        }
    }
}

// =============================================================================
// Test 1: NIST SP 800-38D AES-128-GCM Official Test Vector (Test Case 4)
// =============================================================================
static void test_nist_aes128_gcm_and_hkdf() {
    // NIST GCM Test Case 4: 128-bit key, 96-bit IV, 20-byte AAD, 60-byte PT
    const uint8_t key[16] = {
        0xfe,0xff,0xe9,0x92,0x86,0x65,0x73,0x1c,0x6d,0x6a,0x8f,0x94,0x67,0x30,0x83,0x08
    };
    const uint8_t iv[12] = {
        0xca,0xfe,0xba,0xbe,0xfa,0xce,0xdb,0xad,0xde,0xca,0xf8,0x88
    };
    const uint8_t aad[20] = {
        0xfe,0xed,0xfa,0xce,0xde,0xad,0xbe,0xef,0xfe,0xed,0xfa,0xce,0xde,0xad,0xbe,0xef,
        0xab,0xad,0xda,0xd2
    };
    const uint8_t pt[60] = {
        0xd9,0x31,0x32,0x25,0xf8,0x84,0x06,0xe5,0xa5,0x59,0x09,0xc5,0xaf,0xf5,0x26,0x9a,
        0x86,0xa7,0xa9,0x53,0x15,0x34,0xf7,0xda,0x2e,0x4c,0x30,0x3d,0x8a,0x31,0x8a,0x72,
        0x1c,0x3c,0x0c,0x95,0x95,0x68,0x09,0x53,0x2f,0xcf,0x0e,0x24,0x49,0xa6,0xb5,0x25,
        0xb1,0x6a,0xed,0xf5,0xaa,0x0d,0xe6,0x57,0xba,0x63,0x7b,0x39
    };
    const uint8_t exp_ct[60] = {
        0x42,0x83,0x1e,0xc2,0x21,0x77,0x74,0x24,0x4b,0x72,0x21,0xb7,0x84,0xd0,0xd4,0x9c,
        0xe3,0xaa,0x21,0x2f,0x2c,0x02,0xa4,0xe0,0x35,0xc1,0x7e,0x23,0x29,0xac,0xa1,0x2e,
        0x21,0xd5,0x14,0xb2,0x54,0x66,0x93,0x1c,0x7d,0x8f,0x6a,0x5a,0xac,0x84,0xaa,0x05,
        0x1b,0xa3,0x0b,0x39,0x6a,0x0a,0xac,0x97,0x3d,0x58,0xe0,0x91
    };
    const uint8_t exp_tag[16] = {
        0x5b,0xc9,0x4f,0xbc,0x32,0x21,0xa5,0xdb,0x94,0xfa,0xe9,0x5a,0xe7,0x12,0x1a,0x47
    };

    uint8_t ct[60] = {};
    uint8_t tag[16] = {};
    assert(omb_aes128_gcm_encrypt(key, iv, aad, sizeof(aad), pt, sizeof(pt), ct, tag, 16));
    assert(memcmp(ct, exp_ct, sizeof(ct)) == 0);
    assert(memcmp(tag, exp_tag, sizeof(tag)) == 0);

    uint8_t dec[60] = {};
    assert(omb_aes128_gcm_decrypt(key, iv, aad, sizeof(aad), ct, sizeof(ct), tag, 16, dec));
    assert(memcmp(dec, pt, sizeof(pt)) == 0);

    // Verify 1-bit tamper fails constant-time tag verification
    uint8_t bad_aad[20];
    memcpy(bad_aad, aad, sizeof(aad));
    bad_aad[3] ^= 0x01u;
    assert(!omb_aes128_gcm_decrypt(key, iv, bad_aad, sizeof(bad_aad), ct, sizeof(ct), tag, 4, dec));

    // Verify HKDF produces distinct per-device keys for different key_ids
    uint8_t master[32];
    for (int i = 0; i < 32; i++) master[i] = static_cast<uint8_t>(0xA0 + i);
    uint8_t k_bike[16], k_fob[16], k_tag[16];
    assert(omb_hkdf_derive_home_device_key(master, 0x1001u, k_bike));
    assert(omb_hkdf_derive_home_device_key(master, 0x1002u, k_fob));
    assert(omb_hkdf_derive_home_device_key(master, 0x1003u, k_tag));
    assert(memcmp(k_bike, k_fob, 16) != 0);
    assert(memcmp(k_bike, k_tag, 16) != 0);
    assert(memcmp(k_fob,  k_tag, 16) != 0);

    printf("  [PASS] Test 1: NIST SP 800-38D AES-128-GCM vector + HKDF-SHA256 per-device isolation\n");
}

// =============================================================================
// Test 2: Full 4-Channel Virtual-SX1262-Ether, HKDF Container, Fob Isolation,
//         Reflection Protection, Anti-Replay, Revocation & 2-Fragment Voice
// =============================================================================
static void test_virtual_sx1262_ether_all_4_channels() {
    VirtualRfEther ether;

    VirtualSx1262Chip chip_bike1(&ether, "PCBA01_Bike1");
    VirtualSx1262Chip chip_bike2(&ether, "PCBA01_Bike2");
    VirtualSx1262Chip chip_fob1(&ether,  "PCBA07_Keyfob1");
    VirtualSx1262Chip chip_tag0(&ether,  "Wishmesh_Tag0");
    VirtualSx1262Chip chip_home(&ether,  "Waveshare_Home");

    OmbSx1262Driver drv_bike1(&chip_bike1);
    OmbSx1262Driver drv_bike2(&chip_bike2);
    OmbSx1262Driver drv_fob1(&chip_fob1);
    OmbSx1262Driver drv_tag0(&chip_tag0);
    OmbSx1262Driver drv_home(&chip_home);

    assert(drv_bike1.init(OMB_LORA_CH3_HOME_FOB));
    assert(drv_bike2.init(OMB_LORA_CH1_DISCOVERY));
    assert(drv_fob1.init(OMB_LORA_CH3_HOME_FOB));
    assert(drv_tag0.init(OMB_LORA_CH3_HOME_FOB));
    assert(drv_home.init(OMB_LORA_CH3_HOME_FOB));

    // Verify SX1262 TX power legal clamping (+14 dBm on CH3, +22 dBm on CH4)
    assert(chip_bike1.tx_power_dbm == 14);
    assert(chip_fob1.tx_power_dbm  == 14);
    assert(chip_bike1.rf_freq_reg  == 0x36400000u); // 868.000 MHz
    assert(chip_bike1.sync_word    == OMB_LORA_SYNC_WORD);

    // Setup Key Stores:
    // 1. Waveshare Home Container holds ONLY HOME_MASTER_KEY (zero per-device key list!)
    uint8_t home_master[32];
    for (int i = 0; i < 32; i++) home_master[i] = static_cast<uint8_t>(0x42 + i * 3);
    OmbLoraKeyStore ks_home, ks_bike1, ks_bike2, ks_fob1, ks_tag0;
    ks_home.set_home_master_key(home_master);

    // 2. Provision individual HKDF keys via 18-byte OmbHomeKeyProvision_t (BLE-GATT)
    OmbHomeKeyProvision_t prov_bike1 = { 0x2001u, {} };
    OmbHomeKeyProvision_t prov_fob1  = { 0x2002u, {} };
    OmbHomeKeyProvision_t prov_tag0  = { 0x2003u, {} };
    assert(omb_hkdf_derive_home_device_key(home_master, prov_bike1.key_id, prov_bike1.aes128_key));
    assert(omb_hkdf_derive_home_device_key(home_master, prov_fob1.key_id,  prov_fob1.aes128_key));
    assert(omb_hkdf_derive_home_device_key(home_master, prov_tag0.key_id,  prov_tag0.aes128_key));
    assert(ks_bike1.provision_home_key(prov_bike1));
    assert(ks_fob1.provision_home_key(prov_fob1));
    assert(ks_tag0.provision_home_key(prov_tag0));

    // 3. Pairwise BLE-ECDH direct link between Bike 1 and Keyfob 1 (independent of Smart Home!)
    const uint16_t kid_bike1_fob1 = 0x55A1u;
    const uint8_t  k_bike1_fob1[16] = {
        0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88,0x99,0xAA,0xBB,0xCC,0xDD,0xEE,0xFF,0x01
    };
    assert(ks_bike1.add_or_update_peer_link(kid_bike1_fob1, k_bike1_fob1) == 0);
    assert(ks_fob1.add_or_update_peer_link(kid_bike1_fob1, k_bike1_fob1) == 0);

    // 4. Ephemeral Group Session Key for CH2 & CH4
    const uint16_t group_id = 0x7788u;
    const uint8_t  k_group[16] = {
        0xDE,0xAD,0xBE,0xEF,0x01,0x23,0x45,0x67,0x89,0xAB,0xCD,0xEF,0x10,0x20,0x30,0x40
    };
    ks_bike1.set_group_session_key(group_id, k_group);
    ks_bike2.set_group_session_key(group_id, k_group);

    uint8_t wire[255], rx_buf[255];
    size_t wire_len = 0, rx_len = 0;
    int8_t rssi = 0, snr = 0;
    OmbLoraDecodedFrame_t dec = {};

    // --- A) CH3: Bike 1 -> Waveshare Home Container (28 B, ~300 ms ToA) ---
    assert(drv_home.start_rx(OMB_LORA_CH3_HOME_FOB));
    assert(drv_fob1.start_rx(OMB_LORA_CH3_HOME_FOB));
    OmbTrackerBeaconPayload_t trk = {};
    trk.lat_1e5 = 4737690; trk.lon_1e5 = 854170; trk.speed_kmh = 72;
    trk.batt_mv = 13900; trk.device_class = OMB_DEV_CLASS_OMB_BIKE;
    trk.state_flags = OMB_TRK_FLAG_GNSS_VALID | OMB_TRK_FLAG_MOVING;
    trk.temp_c_offset40 = 62;

    assert(ks_bike1.encode_frame(OMB_TARGET_HOME, OMB_LORA_CH3_HOME_FOB, OMB_PKT_TRACKER_BEACON,
                                 0x04, reinterpret_cast<const uint8_t*>(&trk), sizeof(trk),
                                 wire, sizeof(wire), &wire_len));
    assert(wire_len == 28);
    assert(omb_lora_calc_airtime_ms(OMB_LORA_CH3_HOME_FOB, wire_len) == 301); // ceil(300.032 ms)
    assert(drv_bike1.transmit(OMB_LORA_CH3_HOME_FOB, wire, wire_len));

    // Home Container decrypts on-the-fly via HKDF!
    assert(drv_home.poll_rx(rx_buf, sizeof(rx_buf), &rx_len, &rssi, &snr));
    assert(ks_home.decode_frame(OMB_LORA_CH3_HOME_FOB, OMB_ROLE_HOME_CONTAINER, rx_buf, rx_len, &dec) == OMB_DECODE_OK);
    assert(dec.pkt_type == OMB_PKT_TRACKER_BEACON && dec.src_id == 0x04);
    assert(memcmp(dec.payload, &trk, sizeof(trk)) == 0);

    // Keyfob 1 also heard the RF wave on CH3, MUST FAIL to decrypt Bike 1->Home (compromise isolation!)
    assert(drv_fob1.poll_rx(rx_buf, sizeof(rx_buf), &rx_len, &rssi, &snr));
    assert(ks_fob1.decode_frame(OMB_LORA_CH3_HOME_FOB, OMB_ROLE_KEYFOB_PCBA07, rx_buf, rx_len, &dec) == OMB_DECODE_ERR_WRONG_DIRECTION);

    // Anti-replay: Replaying exact same Bike 1->Home wire frame to Container MUST FAIL!
    assert(ks_home.decode_frame(OMB_LORA_CH3_HOME_FOB, OMB_ROLE_HOME_CONTAINER, wire, wire_len, &dec) == OMB_DECODE_ERR_REPLAY);

    // --- B) CH3: Keyfob 1 -> Bike 1 (ARM, dir=0) & Bike 1 -> Keyfob 1 (ACK, dir=1) ---
    assert(drv_bike1.start_rx(OMB_LORA_CH3_HOME_FOB));
    assert(drv_home.start_rx(OMB_LORA_CH3_HOME_FOB));
    OmbKeyfobCmdPayload_t arm_cmd = { OMB_FOB_CMD_ARM, 1, 0, 0xFF, 88 };
    assert(ks_fob1.encode_frame(OMB_TARGET_BIKE, OMB_LORA_CH3_HOME_FOB, OMB_PKT_KEYFOB_CMD,
                                0x08, reinterpret_cast<const uint8_t*>(&arm_cmd), sizeof(arm_cmd),
                                wire, sizeof(wire), &wire_len, 0));
    assert(wire_len == 20);
    assert(drv_fob1.transmit(OMB_LORA_CH3_HOME_FOB, wire, wire_len));

    // Bike 1 accepts Fob 1 ARM command
    assert(drv_bike1.poll_rx(rx_buf, sizeof(rx_buf), &rx_len, &rssi, &snr));
    assert(ks_bike1.decode_frame(OMB_LORA_CH3_HOME_FOB, OMB_ROLE_BIKE_PCBA01, rx_buf, rx_len, &dec) == OMB_DECODE_OK);
    assert(dec.pkt_type == OMB_PKT_KEYFOB_CMD && !dec.dir_reply);

    // Waveshare Container CANNOT decrypt Bike<->Fob direct traffic!
    assert(drv_home.poll_rx(rx_buf, sizeof(rx_buf), &rx_len, &rssi, &snr));
    assert(ks_home.decode_frame(OMB_LORA_CH3_HOME_FOB, OMB_ROLE_HOME_CONTAINER, rx_buf, rx_len, &dec) == OMB_DECODE_ERR_AUTH_FAILED);

    // Bike 1 sends ACK reply (dir=1) -> Keyfob 1 accepts; reflecting it back to Bike 1 MUST FAIL!
    assert(drv_fob1.start_rx(OMB_LORA_CH3_HOME_FOB));
    OmbKeyfobCmdPayload_t ack_reply = { OMB_FOB_CMD_ACK_REPLY, 1, 1, 95, 88 };
    assert(ks_bike1.encode_frame(OMB_TARGET_FOB_SLOT, OMB_LORA_CH3_HOME_FOB, OMB_PKT_KEYFOB_CMD,
                                 0x04, reinterpret_cast<const uint8_t*>(&ack_reply), sizeof(ack_reply),
                                 wire, sizeof(wire), &wire_len, 0));
    assert(drv_bike1.transmit(OMB_LORA_CH3_HOME_FOB, wire, wire_len));

    assert(drv_fob1.poll_rx(rx_buf, sizeof(rx_buf), &rx_len, &rssi, &snr));
    assert(ks_fob1.decode_frame(OMB_LORA_CH3_HOME_FOB, OMB_ROLE_KEYFOB_PCBA07, rx_buf, rx_len, &dec) == OMB_DECODE_OK);
    assert(dec.dir_reply && dec.pkt_type == OMB_PKT_KEYFOB_CMD);

    // Reflection attack check: feeding Bike's own dir=1 reply into Bike RX MUST fail!
    assert(ks_bike1.decode_frame(OMB_LORA_CH3_HOME_FOB, OMB_ROLE_BIKE_PCBA01, wire, wire_len, &dec) == OMB_DECODE_ERR_WRONG_DIRECTION);

    // --- C) Lost Keyfob Revocation (Tag 0 & Bike 1 remain 100% operational!) ---
    assert(ks_home.revoke_key_id(prov_fob1.key_id));
    assert(ks_bike1.revoke_key_id(kid_bike1_fob1));

    // Revoked Keyfob 1 -> Home is blocked!
    assert(ks_fob1.encode_frame(OMB_TARGET_HOME, OMB_LORA_CH3_HOME_FOB, OMB_PKT_TRACKER_BEACON,
                                0x08, reinterpret_cast<const uint8_t*>(&trk), sizeof(trk),
                                wire, sizeof(wire), &wire_len));
    assert(ks_home.decode_frame(OMB_LORA_CH3_HOME_FOB, OMB_ROLE_HOME_CONTAINER, wire, wire_len, &dec) == OMB_DECODE_ERR_REVOKED);

    // Wishmesh Tag 0 -> Home STILL WORKS cleanly!
    OmbTrackerBeaconPayload_t tag_trk = trk;
    tag_trk.device_class = OMB_DEV_CLASS_WISHMESH_TAG;
    assert(drv_home.start_rx(OMB_LORA_CH3_HOME_FOB));
    assert(ks_tag0.encode_frame(OMB_TARGET_HOME, OMB_LORA_CH3_HOME_FOB, OMB_PKT_TRACKER_BEACON,
                                0x00, reinterpret_cast<const uint8_t*>(&tag_trk), sizeof(tag_trk),
                                wire, sizeof(wire), &wire_len));
    assert(drv_tag0.transmit(OMB_LORA_CH3_HOME_FOB, wire, wire_len));
    assert(drv_home.poll_rx(rx_buf, sizeof(rx_buf), &rx_len, &rssi, &snr));
    assert(ks_home.decode_frame(OMB_LORA_CH3_HOME_FOB, OMB_ROLE_HOME_CONTAINER, rx_buf, rx_len, &dec) == OMB_DECODE_OK);
    assert(dec.src_id == 0x00);

    // --- D) CH1 (868.200 MHz, Open Discovery & eCall) + RF Isolation from CH3 ---
    assert(drv_bike2.start_rx(OMB_LORA_CH1_DISCOVERY));
    assert(drv_home.start_rx(OMB_LORA_CH3_HOME_FOB)); // Different freq/SF -> must NOT hear CH1!
    OmbGroupAnnouncePayload_t ann = {};
    ann.group_id = group_id; ann.lifecycle_state = 1; ann.member_count = 4;
    ann.group_nonce_hash = 0x1122334455667788ULL;
    assert(ks_bike1.encode_frame(OMB_TARGET_OPEN_CH1, OMB_LORA_CH1_DISCOVERY, OMB_PKT_GROUP_ANNOUNCE,
                                 0x04, reinterpret_cast<const uint8_t*>(&ann), sizeof(ann),
                                 wire, sizeof(wire), &wire_len));
    assert(wire_len == 28);
    assert(drv_bike1.transmit(OMB_LORA_CH1_DISCOVERY, wire, wire_len));

    assert(drv_bike2.poll_rx(rx_buf, sizeof(rx_buf), &rx_len, &rssi, &snr));
    assert(ks_bike2.decode_frame(OMB_LORA_CH1_DISCOVERY, OMB_ROLE_BIKE_PCBA01, rx_buf, rx_len, &dec) == OMB_DECODE_OK);
    assert(dec.pkt_type == OMB_PKT_GROUP_ANNOUNCE && !dec.encrypted);

    // Waveshare on CH3 MUST NOT receive CH1 packet (register mismatch!)
    assert(!drv_home.poll_rx(rx_buf, sizeof(rx_buf), &rx_len, &rssi, &snr));

    // Security check: Telemetry/Voice MUST NOT be encodable as open CH1 packets!
    assert(!ks_bike1.encode_frame(OMB_TARGET_OPEN_CH1, OMB_LORA_CH1_DISCOVERY, OMB_PKT_GROUP_RADAR,
                                  0x04, reinterpret_cast<const uint8_t*>(&ann), 15,
                                  wire, sizeof(wire), &wire_len));

    // --- E) CH2 (868.450 MHz, Group Data) + Unencrypted Spoof Rejection ---
    assert(drv_bike2.start_rx(OMB_LORA_CH2_GROUP));
    OmbFrwBridgeLockPayload_t frw = { 0, 1, 1, 1, 1042 };
    assert(ks_bike1.encode_frame(OMB_TARGET_GROUP, OMB_LORA_CH2_GROUP, OMB_PKT_FRW_BRIDGE_LOCK,
                                 0x04, reinterpret_cast<const uint8_t*>(&frw), sizeof(frw),
                                 wire, sizeof(wire), &wire_len));
    assert(wire_len == 20);
    assert(drv_bike1.transmit(OMB_LORA_CH2_GROUP, wire, wire_len));
    assert(drv_bike2.poll_rx(rx_buf, sizeof(rx_buf), &rx_len, &rssi, &snr));
    assert(ks_bike2.decode_frame(OMB_LORA_CH2_GROUP, OMB_ROLE_BIKE_PCBA01, rx_buf, rx_len, &dec) == OMB_DECODE_OK);
    assert(dec.pkt_type == OMB_PKT_FRW_BRIDGE_LOCK && dec.encrypted);

    // Unencrypted spoof on CH2 MUST be rejected!
    wire[1] &= static_cast<uint8_t>(~OMB_LORA_FLAG_ENCRYPTED);
    assert(ks_bike2.decode_frame(OMB_LORA_CH2_GROUP, OMB_ROLE_BIKE_PCBA01, wire, wire_len, &dec) == OMB_DECODE_ERR_UNENCRYPTED_REJECTED);

    // --- F) CH4 (869.525 MHz, +22 dBm / 10% DC, 450-Byte Codec2 2-Fragment Voice Burst) ---
    assert(drv_bike2.start_rx(OMB_LORA_CH4_VOICE_SPLIT));
    uint8_t codec2_audio[450];
    for (size_t i = 0; i < sizeof(codec2_audio); i++) codec2_audio[i] = static_cast<uint8_t>((i * 7 + 3) & 0xFFu);
    uint8_t reassembled[450] = {};

    for (uint8_t frag = 0; frag < 2; frag++) {
        uint8_t payload[sizeof(OmbVoiceBurstHeader_t) + OMB_LORA_MAX_VOICE_AUDIO];
        OmbVoiceBurstHeader_t vh = { 0x01, 7, frag, 2 };
        memcpy(payload, &vh, sizeof(vh));
        memcpy(payload + sizeof(vh), codec2_audio + frag * OMB_LORA_MAX_VOICE_AUDIO, OMB_LORA_MAX_VOICE_AUDIO);

        assert(ks_bike1.encode_frame(OMB_TARGET_GROUP, OMB_LORA_CH4_VOICE_SPLIT, OMB_PKT_VOICE_BURST,
                                     0x04, payload, sizeof(payload), wire, sizeof(wire), &wire_len));
        assert(wire_len == 243 && wire_len <= OMB_LORA_MAX_FIFO_BYTES);
        assert(drv_bike1.transmit(OMB_LORA_CH4_VOICE_SPLIT, wire, wire_len));
        assert(chip_bike1.tx_power_dbm == 22 && chip_bike1.rf_freq_reg == 0x36586666u);

        assert(drv_bike2.poll_rx(rx_buf, sizeof(rx_buf), &rx_len, &rssi, &snr));
        assert(ks_bike2.decode_frame(OMB_LORA_CH4_VOICE_SPLIT, OMB_ROLE_BIKE_PCBA01, rx_buf, rx_len, &dec) == OMB_DECODE_OK);
        assert(dec.pkt_type == OMB_PKT_VOICE_BURST && dec.payload_len == sizeof(payload));
        memcpy(reassembled + frag * OMB_LORA_MAX_VOICE_AUDIO, dec.payload + sizeof(vh), OMB_LORA_MAX_VOICE_AUDIO);
    }
    assert(memcmp(codec2_audio, reassembled, sizeof(codec2_audio)) == 0);

    // --- G) Sentry Low-Power RxDutyCycle SPI Command Check ---
    assert(drv_bike1.enter_rx_duty_cycle_sentry(OMB_LORA_CH3_HOME_FOB));
    assert(chip_bike1.in_rx_dc && chip_bike1.rf_freq_reg == 0x36400000u);

    printf("  [PASS] Test 2: Virtual-SX1262-Ether (4 channels, %zu delivered, %zu RF-isolated, HKDF, Revocation, Reflection, 450B Codec2 Voice)\n",
           ether.delivered_count, ether.rejected_rf_mismatch);
}

// =============================================================================
// Test 3: ETSI EN 300 220 / BAKOM Sliding-Window Subband Duty-Cycle Limiter
// =============================================================================
static void test_etsi_duty_cycle_buckets() {
    OmbDutyCycleLimiter lim;
    uint64_t t = 10000;

    // CH3 (28 B -> 300 ms ToA) in h1.4 1% bucket (36,000 ms/h): max 120 packets, ring holds 64
    // Use 240 B payload on CH3 (~1400 ms) so we hit 36,000 ms cleanly within 64-event window
    const uint32_t big_toa = omb_lora_calc_airtime_ms(OMB_LORA_CH3_HOME_FOB, 240);
    assert(big_toa > 1000);
    size_t sent = 0;
    while (lim.record_transmit(OMB_LORA_CH3_HOME_FOB, 240, t)) {
        sent++;
        t += 100;
        assert(sent <= 40);
    }
    assert(sent >= 15 && sent <= 35);
    // h1.4 bucket is now saturated -> CH3 MUST be blocked, but separate h1.6 CH4 MUST still pass!
    assert(!lim.can_transmit(OMB_LORA_CH3_HOME_FOB, 240, t));
    assert(lim.can_transmit(OMB_LORA_CH4_VOICE_SPLIT, 243, t));

    // After 1 hour sliding window passes, CH3 is allowed again
    assert(lim.can_transmit(OMB_LORA_CH3_HOME_FOB, 240, t + OmbDutyCycleLimiter::WINDOW_MS + 1000));

    printf("  [PASS] Test 3: ETSI/BAKOM Subband Duty-Cycle isolation (h1.4 1%% blocked after %zu frames, h1.6 10%% still open)\n", sent);
}

// =============================================================================
// Test 4: RFC 7748 X25519 Official Vector + Over-the-Air CH1 Zero-Touch Join -> CH2
// =============================================================================
static void test_ch1_x25519_zero_touch_group_join() {
    // RFC 7748 Section 6.1 Official Test Vector (Alice & Bob)
    const uint8_t alice_priv[32] = {
        0x77,0x07,0x6d,0x0a,0x73,0x18,0xa5,0x7d,0x3c,0x16,0xc1,0x72,0x51,0xb2,0x66,0x45,
        0xdf,0x4c,0x2f,0x87,0xeb,0xc0,0x99,0x2a,0xb1,0x77,0xfb,0xa5,0x1d,0xb9,0x2c,0x2a
    };
    const uint8_t alice_pub_exp[32] = {
        0x85,0x20,0xf0,0x09,0x89,0x30,0xa7,0x54,0x74,0x8b,0x7d,0xdc,0xb4,0x3e,0xf7,0x5a,
        0x0d,0xbf,0x3a,0x0d,0x26,0x38,0x1a,0xf4,0xeb,0xa4,0xa9,0x8e,0xaa,0x9b,0x4e,0x6a
    };
    const uint8_t bob_priv[32] = {
        0x5d,0xab,0x08,0x7e,0x62,0x4a,0x8a,0x4b,0x79,0xe1,0x7f,0x8b,0x83,0x80,0x0e,0xe6,
        0x6f,0x3b,0xb1,0x29,0x26,0x18,0xb6,0xfd,0x1c,0x2f,0x8b,0x27,0xff,0x88,0xe0,0xeb
    };
    const uint8_t shared_exp[32] = {
        0x4a,0x5d,0x9d,0x5b,0xa4,0xce,0x2d,0xe1,0x72,0x8e,0x3b,0xf4,0x80,0x35,0x0f,0x25,
        0xe0,0x7e,0x21,0xc9,0x47,0xd1,0x9e,0x33,0x76,0xf0,0x9b,0x3c,0x1e,0x16,0x17,0x42
    };
    uint8_t alice_pub[32] = {}, bob_pub[32] = {}, s1[32] = {}, s2[32] = {};
    assert(omb_x25519_public_from_private(alice_priv, alice_pub));
    assert(memcmp(alice_pub, alice_pub_exp, 32) == 0);
    assert(omb_x25519_public_from_private(bob_priv, bob_pub));
    assert(omb_x25519_shared_secret(alice_priv, bob_pub, s1));
    assert(omb_x25519_shared_secret(bob_priv, alice_pub, s2));
    assert(memcmp(s1, shared_exp, 32) == 0 && memcmp(s2, shared_exp, 32) == 0);

    // End-to-End Over-the-Air CH1 X25519 Join -> Encrypted CH2 Radar (NO pre-shared K_group on Joiner!)
    VirtualRfEther ether;
    VirtualSx1262Chip chip_leader(&ether, "Leader");
    VirtualSx1262Chip chip_joiner(&ether, "Joiner");
    OmbSx1262Driver drv_leader(&chip_leader), drv_joiner(&chip_joiner);
    assert(drv_leader.init(OMB_LORA_CH1_DISCOVERY));
    assert(drv_joiner.init(OMB_LORA_CH1_DISCOVERY));

    OmbLoraKeyStore ks_leader, ks_joiner;
    const uint16_t grp_id = 0xCAFEu;
    const uint8_t  k_group[16] = { 0x91,0x82,0x73,0x64,0x55,0x46,0x37,0x28,0x19,0x0A,0xBC,0xDE,0xF0,0x11,0x22,0x33 };
    ks_leader.set_group_session_key(grp_id, k_group);
    assert(!ks_joiner.has_group_session());

    // Step 1: Joiner transmits JOIN_REQ (0x11, step=0) on CH1
    assert(drv_leader.start_rx(OMB_LORA_CH1_DISCOVERY));
    OmbEcdhHandshakePayload_t req = {};
    assert(ks_joiner.build_ecdh_join_request(grp_id, &req));
    uint8_t wire[255], rx[255]; size_t wlen = 0, rlen = 0; int8_t rssi = 0, snr = 0;
    assert(ks_joiner.encode_frame(OMB_TARGET_OPEN_CH1, OMB_LORA_CH1_DISCOVERY, OMB_PKT_ECDH_HANDSHAKE,
                                  0x05, reinterpret_cast<const uint8_t*>(&req), 36, wire, sizeof(wire), &wlen));
    assert(wlen == 46);
    assert(drv_joiner.transmit(OMB_LORA_CH1_DISCOVERY, wire, wlen));

    // Step 2: Leader receives JOIN_REQ, wraps K_group via ECDH+HKDF+AES-GCM, transmits JOIN_ACK (step=1)
    assert(drv_joiner.start_rx(OMB_LORA_CH1_DISCOVERY));
    assert(drv_leader.poll_rx(rx, sizeof(rx), &rlen, &rssi, &snr));
    OmbLoraDecodedFrame_t dec = {};
    assert(ks_leader.decode_frame(OMB_LORA_CH1_DISCOVERY, OMB_ROLE_BIKE_PCBA01, rx, rlen, &dec) == OMB_DECODE_OK);
    OmbEcdhHandshakePayload_t rx_req = {}, ack = {};
    memcpy(&rx_req, dec.payload, 36);
    assert(ks_leader.handle_ecdh_join_request(rx_req, dec.src_id, &ack));
    assert(ks_leader.encode_frame(OMB_TARGET_OPEN_CH1, OMB_LORA_CH1_DISCOVERY, OMB_PKT_ECDH_HANDSHAKE,
                                  0x04, reinterpret_cast<const uint8_t*>(&ack), sizeof(ack), wire, sizeof(wire), &wlen));
    assert(wlen == 66);
    assert(drv_leader.transmit(OMB_LORA_CH1_DISCOVERY, wire, wlen));

    // Step 3: Joiner completes ECDH, unwraps K_group, switches to CH2 and decrypts Leader's Radar!
    assert(drv_joiner.poll_rx(rx, sizeof(rx), &rlen, &rssi, &snr));
    assert(ks_joiner.decode_frame(OMB_LORA_CH1_DISCOVERY, OMB_ROLE_BIKE_PCBA01, rx, rlen, &dec) == OMB_DECODE_OK);
    OmbEcdhHandshakePayload_t rx_ack = {};
    memcpy(&rx_ack, dec.payload, sizeof(rx_ack));
    assert(ks_joiner.complete_ecdh_join_ack(rx_ack));
    assert(ks_joiner.has_group_session() && ks_joiner.group_id() == grp_id);

    // Proof: Leader sends encrypted CH2 Radar -> Joiner decrypts immediately!
    assert(drv_joiner.start_rx(OMB_LORA_CH2_GROUP));
    OmbGroupRadarPayload_t radar = { 473769000, 85417000, 412, 85, 90, 22, 0x03, 97 };
    assert(ks_leader.encode_frame(OMB_TARGET_GROUP, OMB_LORA_CH2_GROUP, OMB_PKT_GROUP_RADAR,
                                  0x04, reinterpret_cast<const uint8_t*>(&radar), sizeof(radar), wire, sizeof(wire), &wlen));
    assert(drv_leader.transmit(OMB_LORA_CH2_GROUP, wire, wlen));
    assert(drv_joiner.poll_rx(rx, sizeof(rx), &rlen, &rssi, &snr));
    assert(ks_joiner.decode_frame(OMB_LORA_CH2_GROUP, OMB_ROLE_BIKE_PCBA01, rx, rlen, &dec) == OMB_DECODE_OK);
    assert(dec.pkt_type == OMB_PKT_GROUP_RADAR && memcmp(dec.payload, &radar, sizeof(radar)) == 0);

    printf("  [PASS] Test 4: RFC 7748 X25519 vector + Zero-Touch CH1 Group Join -> Encrypted CH2 Radar\n");
}

static void test_chapter04_lifecycle_frw_and_voice_fallback() {
    // -------------------------------------------------------------------------
    // A) FRW Audio Bridge Arbiter + FLAG_DO_NOT_TRANSLATE Anti-Loop (§3.1-3.3)
    // -------------------------------------------------------------------------
    OmbFrwBridgeArbiter frw_a, frw_b;
    frw_a.set_local_node_id(0x04);
    frw_b.set_local_node_id(0x05);
    assert(frw_a.compute_bridge_score(0x0F, -55, 95, true) > frw_b.compute_bridge_score(0x03, -80, 60, false));

    OmbFrwBridgeLockPayload_t lock_pkt = {};
    bool should_tx = false;
    // Bike A detects Sena voice -> acquires Sena->Cardo lock & transmits 0x21
    assert(frw_a.request_local_translation(OMB_NET_SENA, OMB_NET_CARDO, false, 1000, &lock_pkt, &should_tx));
    assert(should_tx && lock_pkt.bridge_state == 1u && (lock_pkt.dnt_flags & OMB_DNT_FLAG_BIT));

    // Bike B receives 0x21 from Bike A -> BOTH Sena->Cardo AND reverse Cardo->Sena HARD BLOCKED!
    frw_b.on_remote_frw_lock(0x04, lock_pkt, 1005);
    assert(!frw_b.request_local_translation(OMB_NET_SENA, OMB_NET_CARDO, false, 1010, &lock_pkt, &should_tx));
    assert(!frw_b.request_local_translation(OMB_NET_CARDO, OMB_NET_SENA, false, 1010, &lock_pkt, &should_tx));
    // Even Bike A itself MUST refuse re-translating any frame already tagged with DNT!
    assert(!frw_a.request_local_translation(OMB_NET_CARDO, OMB_NET_SENA, true, 1010, &lock_pkt, &should_tx));
    // After 400 ms hangover expires, Bike B can acquire cleanly
    assert(frw_b.request_local_translation(OMB_NET_SENA, OMB_NET_CARDO, false, 1500, &lock_pkt, &should_tx));

    // -------------------------------------------------------------------------
    // B) CH4 Voice Fallback Strict One-Way Rule + IMA-ADPCM Frag/Reassembly (§3.4 & §4.3)
    // -------------------------------------------------------------------------
    OmbLoraVoiceFallback v_tx, v_rx;
    int16_t pcm_in[900];
    for (size_t i = 0; i < 900; i++) {
        pcm_in[i] = static_cast<int16_t>(12000.0 * sin(2.0 * 3.14159265 * 440.0 * static_cast<double>(i) / 8000.0));
    }
    OmbVoiceBurstTxPlan_t plan = {};
    // §3.4 One-Way Rule: Remote Mesh and Pillion Whisper MUST be rejected!
    assert(!v_tx.encode_ptt_voice_burst(OMB_VOICE_SRC_REMOTE_MESH, pcm_in, 900, &plan));
    assert(!v_tx.encode_ptt_voice_burst(OMB_VOICE_SRC_PILLION_WHISPER, pcm_in, 900, &plan));
    // Local driver mic MUST compress into 2 x <=225 B SX1262-safe fragments
    assert(v_tx.encode_ptt_voice_burst(OMB_VOICE_SRC_LOCAL_DRIVER_MIC, pcm_in, 900, &plan));
    assert(plan.frag_count == 2u);
    assert(plan.frag_lens[0] <= sizeof(OmbVoiceBurstHeader_t) + OMB_LORA_MAX_VOICE_AUDIO);
    assert(plan.frag_lens[1] <= sizeof(OmbVoiceBurstHeader_t) + OMB_LORA_MAX_VOICE_AUDIO);

    // Reassemble on receiver & verify non-zero reconstructed audio energy
    assert(!v_rx.on_rx_voice_fragment(plan.frag_payloads[0], plan.frag_lens[0], 2000));
    assert(v_rx.on_rx_voice_fragment(plan.frag_payloads[1], plan.frag_lens[1], 2190));
    int16_t pcm_out[900] = {};
    size_t got = v_rx.pop_decoded_pcm(pcm_out, 900);
    assert(got == 900);
    int64_t energy = 0;
    for (size_t i = 0; i < got; i++) energy += (pcm_out[i] >= 0 ? pcm_out[i] : -pcm_out[i]);
    assert(energy > 500000);

    // -------------------------------------------------------------------------
    // C) Hierarchical Zero-Touch Group Lifecycle (§2.1-2.8 & Mode-Aware RX Scheduler)
    // -------------------------------------------------------------------------
    OmbGroupLifecycleEngine bike_a, bike_b;
    bike_a.init(0x04, 0x0F);
    bike_b.init(0x05, 0x03);
    const uint8_t k_micro[16] = { 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16 };
    bike_a.configure_micro_cluster(0x1111u, k_micro);
    assert(bike_a.state() == OMB_LC_MICRO_CLUSTER && bike_a.has_micro_layer());

    // Rally point standstill -> PRE_MERGE -> Macro Leader Election preserving Micro sub-layer
    OmbLifecycleActions_t act_a = {}, act_b = {};
    OmbGroupAnnouncePayload_t ann_b = { 0x2222u, OMB_LC_STANDBY, 1, 0, 0, 45, 0 /* standstill */, 0x03, 1, 0x1234 };
    bike_a.on_rx_group_announce(0x05, ann_b, 10000);
    assert(bike_a.state() == OMB_LC_PRE_MERGE);
    bike_a.update(11000, 47.3769, 8.5417, 20.0f, 90.0f, true, true, &act_a);
    assert(bike_a.state() == OMB_LC_MACRO_ACTIVE && act_a.install_new_group_key && bike_a.has_micro_layer());
    uint16_t macro_gid = bike_a.active_group_id();

    // Bike B learns active Macro group via ECDH join + receives Bike A radar (heading = 90 deg)
    bike_b.on_ecdh_group_joined(macro_gid, act_a.new_group_key, 12000);
    OmbGroupRadarPayload_t rdr_a = { 473769000, 85417000, 400, 75, 45 /* 90 deg */, 5, 0x03, 96 };
    bike_b.on_rx_group_radar(0x04, rdr_a, 200000); // Past 3-min learning phase

    // Doubt-Timer Scenario A: Bike B diverges to 180 deg and slows/stops -> CH4 Split-Rescue Beacon (0x41) + Local Chime!
    bike_b.set_doubt_timeout_ms(15000);
    bike_b.update(201000, 47.3700, 8.5417, 60.0f, 180.0f, true, true, &act_b);
    assert(bike_b.state() == OMB_LC_DOUBT_SPLIT && act_b.trigger_local_chime && act_b.chime_pattern == 2u);
    bike_b.update(217000, 47.3650, 8.5417, 0.0f, 180.0f, true, true, &act_b);
    assert(bike_b.state() == OMB_LC_RESCUE_ESCALATION && act_b.tx_ch4_split_beacon && act_b.split_pkt.split_reason == OMB_SPLIT_STALLED);

    // 60-Minute Coffee Break NVS Snapshot Export & < 50 ms Restore (§2.4)
    OmbGroupNvsSnapshot_t snap = {};
    assert(bike_a.export_nvs_snapshot(1000, &snap));
    OmbGroupLifecycleEngine bike_a_reboot;
    bike_a_reboot.init(0x04, 0x0F);
    assert(bike_a_reboot.restore_nvs_snapshot(snap, 4200)); // 53 min later (< 60 min!)
    assert(bike_a_reboot.state() == OMB_LC_MACRO_ACTIVE && bike_a_reboot.active_group_id() == macro_gid);

    // End-of-Trip PRE_DISPERSE -> Silent Dispersion automatically restores Micro-Cluster (§2.6)!
    OmbGroupControlPayload_t pre_disp = { 3u /* PRE_DISPERSE */, 0xFFu, 0, 0 };
    bike_a_reboot.on_rx_group_control(0x05, pre_disp, 500000);
    assert(bike_a_reboot.state() == OMB_LC_PRE_DISPERSE);
    OmbGroupRadarPayload_t rdr_peer = { 473769000, 85417000, 400, 50, 45 /* 90 deg */, 0, 0x03, 95 };
    bike_a_reboot.on_rx_group_radar(0x05, rdr_peer, 505000);
    bike_a_reboot.update(510000, 47.3769, 8.5417, 45.0f, 220.0f, true, true, &act_a); // Fanning out > 40 deg!
    assert(bike_a_reboot.state() == OMB_LC_MICRO_CLUSTER && bike_a_reboot.active_group_id() == 0x1111u);
    assert(!act_a.tx_ch4_split_beacon); // Zero false split alarms on dispersion!

    // Mode-Aware RX Channel Scheduler verification
    assert(bike_a_reboot.select_rx_channel(0, false) == OMB_LORA_CH3_HOME_FOB);     // Parked -> CH3 Sentry
    assert(bike_a_reboot.select_rx_channel(100, true) == OMB_LORA_CH2_GROUP);      // Active -> CH2 primary
    assert(bike_b.select_rx_channel(100, true) == OMB_LORA_CH4_VOICE_SPLIT);       // Split -> CH4 primary

    printf("  [PASS] Test 5: Chapter 04 Multi-Bike Lifecycle, FRW+DNT Anti-Loop, CH4 Voice Burst & RX Scheduler\n");
}

int main() {
    printf("=== OpenMotorBridge LoRa v2 Virtual-SX1262-Ether Verification ===\n");
    test_nist_aes128_gcm_and_hkdf();
    test_virtual_sx1262_ether_all_4_channels();
    test_etsi_duty_cycle_buckets();
    test_ch1_x25519_zero_touch_group_join();
    test_chapter04_lifecycle_frw_and_voice_fallback();
    printf("=== ALL LORA VIRTUAL-ETHER TESTS PASSED ===\n");
    return 0;
}
