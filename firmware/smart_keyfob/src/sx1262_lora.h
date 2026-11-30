#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

// =============================================================================
// Unified OpenMotorBridge 18-Byte LoRa Protocol Definitions (PCBA 07 Smart Keyfob)
// =============================================================================
#define LORA_MAGIC_UNIFIED               0xAA

typedef enum : uint8_t {
    LORA_MSG_TYPE_BEACON_TRACKER         = 0x01, // Periodic beacon
    LORA_MSG_TYPE_CONVOY_STATUS          = 0x02, // Convoy status
    LORA_MSG_TYPE_ALARM_EVENT            = 0x03, // Sentry theft alarm / SOS Panic
    LORA_MSG_TYPE_LOW_BATT_SHUTDOWN      = 0x04  // Final "Please charge me!" death gasp before deep sleep
} LoRaMsgType_t;

typedef enum : uint8_t {
    // 0x00 .. 0x03: Wishmesh Standalone Tags
    LORA_NODE_TAG_0                      = 0x00,
    LORA_NODE_TAG_1                      = 0x01,
    LORA_NODE_TAG_2                      = 0x02,
    LORA_NODE_TAG_3                      = 0x03,

    // 0x04 .. 0x07: OpenMotorBridge Fahrzeuge
    LORA_NODE_VEHICLE_MOTORCYCLE         = 0x04,
    LORA_NODE_VEHICLE_SUPPORT_VAN        = 0x05,

    // 0x08 .. 0x0F: Peripherie & Infrastruktur
    LORA_NODE_KEYFOB_PAGER               = 0x08, // Smart Keyfob (PCBA 07)
    LORA_NODE_SMARTHOME_GATEWAY          = 0x09  // Waveshare USB Dongle Gateway
} LoRaNodeId_t;

typedef enum : uint8_t {
    LORA_FLAG_NONE                       = 0x00,
    LORA_FLAG_HAS_FIX                    = 0x01,
    LORA_FLAG_MOVING                     = 0x02,
    LORA_FLAG_MANUAL_TRIGGER             = 0x04, // Button pressed (SOS, Arm, etc.)
    LORA_FLAG_LOW_BATT                   = 0x08, // Low Battery Warning
    LORA_FLAG_SENTRY_THEFT               = 0x10  // Sentry theft / tamper alarm
} LoRaFlags_t;

#pragma pack(push, 1)
typedef struct {
    uint8_t  magic;         // 0xAA
    uint8_t  msg_type;      // LoRaMsgType_t (0x01=Beacon, 0x03=Alarm, 0x04=LowBatt)
    uint8_t  node_id;       // LoRaNodeId_t (0x08 = Keyfob, 0x04 = Motorcycle)
    uint8_t  seq;           // Rolling sequence counter
    uint8_t  flags;         // LoRaFlags_t
    int32_t  lat;           // WGS84 Lat * 1e7
    int32_t  lon;           // WGS84 Lon * 1e7
    uint16_t speedKmh;      // km/h * 10
    uint16_t battMv;        // Keyfob LiPo mV
    uint8_t  crc8;          // Dallas/Maxim CRC8
} LoRaTrackerPacket_t;
#pragma pack(pop)

typedef void (*lora_alarm_cb_t)(const LoRaTrackerPacket_t& pkt, int8_t rssi_dbm);

class Sx1262LoRa {
public:
    static Sx1262LoRa& instance();

    bool init();
    void set_alarm_callback(lora_alarm_cb_t cb);
    bool start_rx();
    bool transmit_packet(const LoRaTrackerPacket_t& pkt);
    bool send_command(uint8_t cmd_code, uint32_t target_vehicle_id, uint16_t batt_mv);
    bool send_sos_panic(uint16_t batt_mv);
    bool send_low_battery_shutdown(uint16_t batt_mv);
    void update();

    static uint8_t calculate_crc8(const uint8_t *data, size_t len);

private:
    Sx1262LoRa();
    void reset();
    void wait_on_busy();
    void write_command(uint8_t opcode, const uint8_t *data, size_t len);
    void read_command(uint8_t opcode, uint8_t *data, size_t len);
    void write_buffer(uint8_t offset, const uint8_t *data, size_t len);
    void read_buffer(uint8_t offset, uint8_t *data, size_t len);

    lora_alarm_cb_t m_alarm_cb;
    bool m_initialized;
    uint8_t m_sequence;
};
