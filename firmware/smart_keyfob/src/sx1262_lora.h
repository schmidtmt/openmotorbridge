#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "omb_lora_rf_plan.h"
#include "omb_lora_packets.h"
#include "omb_lora_protocol.h"

// =============================================================================
// OpenMotorBridge v10.0 - PCBA 07 Smart-Keyfob SX1262 LoRa Wrapper
// Uses shared firmware/components/lora_protocol (Unified 0xAB AES-128-GCM)
//   - CH3 (868.000 MHz, SF9/BW125/CR4:7, +14 dBm, Hardware 16-bit LoRa CRC)
//   - K_omb_fob  (dir=0 Fob->Bike / dir=1 Bike->Fob): ARM/DISARM/ACK/ALARM
//   - K_fob_home (dir=0 Dev->Home): Low-Batt Dying Gasp / Status / SOS
// =============================================================================

typedef void (*lora_alarm_cb_t)(const OmbLoraDecodedFrame_t& frame, int8_t rssi_dbm);

class Sx1262LoRa {
public:
    static Sx1262LoRa& instance();

    bool init();
    void set_alarm_callback(lora_alarm_cb_t cb);

    // Key Provisioning (18-byte BLE-GATT Home Key & BLE-ECDH Bike Link Key)
    bool provision_home_key(const OmbHomeKeyProvision_t& prov);
    bool set_paired_bike_key(uint16_t key_id, const uint8_t key_16b[16]);

    bool start_rx();

    // Deterministic TX targeting
    bool send_bike_command(OmbKeyfobCmdCode cmd_code, uint16_t batt_mv);
    bool send_sos_panic(uint16_t batt_mv);
    bool send_low_battery_shutdown(uint16_t batt_mv);
    void update();

private:
    Sx1262LoRa();
    static uint8_t batt_mv_to_soc_pct(uint16_t batt_mv);

    lora_alarm_cb_t m_alarm_cb;
    OmbLoraKeyStore m_keys;
    bool            m_initialized;
};
