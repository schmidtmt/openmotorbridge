#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

// =============================================================================
// OpenMotorBridge v10.0 - Onboard Semtech SX1262 868 MHz LoRa Engine (PCBA 01, U10)
// Exact KiCad Pinout (openmotorbridge_main.kicad_pcb):
//   SPI_SCK  = GPIO 12 (U2 Pad 4  -> U10 Pin 20)
//   SPI_MISO = GPIO 13 (U2 Pad 6  -> U10 Pin 18)
//   SPI_MOSI = GPIO 11 (U2 Pad 7  -> U10 Pin 19)
//   LORA_NSS = GPIO 10 (U2 Pad 24 -> U10 Pin 21)
//   LORA_RST = GPIO 7  (U2 Pad 23 -> U10 Pin 1)
//   LORA_BUSY= GPIO 21 (U2 Pad 20 -> U10 Pin 14)
//   LORA_DIO1= GPIO 14 (U2 Pad 19 -> U10 Pin 15)
// =============================================================================

typedef enum : uint8_t {
    LORA_STATUS_NORMAL_TELEMETRY      = 0x00, // Regular convoy beacon
    LORA_STATUS_LEFT_INTENTIONALLY    = 0x01, // Rider Double-Clicked: "Alles OK / Absichtlich abgebogen"
    LORA_STATUS_TECH_STOP_WAIT        = 0x02, // Rider Long-Pressed: "Technischer Stopp / Bitte warten"
    LORA_STATUS_UNCONFIRMED_EMERGENCY = 0x03  // No response after 15s: "Unbestätigt / Peilung & Notfall"
} LoRaHumanLoopStatus_t;

typedef struct __attribute__((packed)) {
    uint8_t  magic;           // 0x4C ('L')
    uint8_t  packet_type;     // 0xA1 = LoRaAlarmPacket (Convoy Split), 0xFE = Bike Theft Alarm
    uint8_t  human_status;    // LoRaHumanLoopStatus_t
    uint32_t sender_uid_low;  // 32-bit Bike ID
    int32_t  latitude_1e7;    // WGS84 Latitude * 1e7
    int32_t  longitude_1e7;   // WGS84 Longitude * 1e7
    uint16_t speed_kph_10;    // Speed * 10
    uint16_t heading_deg_10;  // Heading * 10
    uint8_t  battery_soc_pct; // UPS LiPo SoC %
    uint8_t  crc8;
} LoRaConvoyAlarmPacket_t;

// =============================================================================
// Smart Home / Waveshare LoRa Dongle & Wishmesh Custom Tag Beacon Protocol
// Used for automated home arrival detection, vehicle GPS tracking & battery alerts
// Unified 18-Byte Binary Frame Layout (OpenMotorBridge & Wishmesh Tags)
// =============================================================================
#define LORA_MAGIC_UNIFIED                0xAA

typedef enum : uint8_t {
    LORA_MSG_TYPE_BEACON_TRACKER         = 0x01, // Standard periodic tracker / home arrival beacon
    LORA_MSG_TYPE_CONVOY_STATUS          = 0x02, // Convoy split & human-in-the-loop status
    LORA_MSG_TYPE_ALARM_EVENT            = 0x03, // Sentry theft alarm / crash eCall
    LORA_MSG_TYPE_LOW_BATT_SHUTDOWN      = 0x04  // Final "Please charge me!" death gasp before deep sleep
} LoRaMsgType_t;

typedef enum : uint8_t {
    // 0x00 .. 0x03: Wishmesh Standalone Tags
    LORA_NODE_TAG_0                      = 0x00, // Wishmesh Tag 0
    LORA_NODE_TAG_1                      = 0x01, // Wishmesh Tag 1
    LORA_NODE_TAG_2                      = 0x02, // Wishmesh Tag 2
    LORA_NODE_TAG_3                      = 0x03, // Wishmesh Tag 3

    // 0x04 .. 0x07: OpenMotorBridge Fahrzeuge
    LORA_NODE_VEHICLE_MOTORCYCLE         = 0x04, // OpenMotorBridge on Motorcycle (PCBA 01)
    LORA_NODE_VEHICLE_SUPPORT_VAN        = 0x05, // OpenMotorBridge on Support Van / Car (Kit 5)
    LORA_NODE_VEHICLE_3                  = 0x06, // Vehicle 3
    LORA_NODE_VEHICLE_4                  = 0x07, // Vehicle 4

    // 0x08 .. 0x0F: Peripherie & Infrastruktur
    LORA_NODE_KEYFOB_PAGER               = 0x08, // Smart Keyfob (PCBA 07)
    LORA_NODE_SMARTHOME_GATEWAY          = 0x09  // Waveshare USB Dongle Gateway
} LoRaNodeId_t;

typedef enum : uint8_t {
    LORA_FLAG_NONE                       = 0x00,
    LORA_FLAG_HAS_FIX                    = 0x01, // Bit 0: GPS fix valid
    LORA_FLAG_MOVING                     = 0x02, // Bit 1: Motion detected via Accel / IMU
    LORA_FLAG_MANUAL_TRIGGER             = 0x04, // Bit 2: Button pressed / manual trigger
    LORA_FLAG_LOW_BATT                   = 0x08, // Bit 3: isLowBatt (Tag <= BATT_LOW_WARN_MV or Vehicle < 11.9V)
    LORA_FLAG_SENTRY_THEFT               = 0x10  // Bit 4: Parked sentry motion / theft alert
} LoRaFlags_t;

typedef struct __attribute__((packed)) {
    uint8_t  magic;         // 0xAA
    uint8_t  msg_type;      // LoRaMsgType_t (0x01 = Beacon, 0x02 = Convoy, 0x03 = Alarm, 0x04 = LowBatt)
    uint8_t  node_id;       // LoRaNodeId_t (0x00-0x03 = Tags, 0x04-0x07 = Vehicles)
    uint8_t  seq;           // Rolling sequence counter (0..255)
    uint8_t  flags;         // LoRaFlags_t bitmask
    int32_t  lat;           // WGS84 Latitude * 1e7
    int32_t  lon;           // WGS84 Longitude * 1e7
    uint16_t speedKmh;      // Speed in km/h * 10
    uint16_t battMv;        // Tag: ~3000-4200 mV | Vehicle 12V: ~11000-14500 mV
    uint8_t  crc8;          // Dallas/Maxim CRC8 over previous 17 bytes
} LoRaTrackerPacket_t;

/**
 * @brief Initialisiert den Onboard Semtech SX1262 LoRa-Transceiver (U10) auf PCBA 01
 */
esp_err_t sx1262_lora_init(void);

/**
 * @brief Prüft, ob der SX1262 per SPI erreichbar und betriebsbereit ist
 */
bool sx1262_lora_is_ready(void);

/**
 * @brief Sendet ein Roh-Datenpaket über 868.0 MHz LoRa (SF9 / BW125 / CR4:7 / +22 dBm)
 */
esp_err_t sx1262_lora_transmit(const uint8_t *data, size_t len);

/**
 * @brief Sendet ein Human-in-the-Loop Gruppen-Status-/Notrufpaket (0xA1)
 */
esp_err_t sx1262_lora_send_convoy_status(LoRaHumanLoopStatus_t status, double lat, double lon, float speed_kmh, float heading_deg);

/**
 * @brief Sendet ein einheitliches 18-Byte Wishmesh / Smart-Home Tracker Beacon (0x01)
 *        Wird adaptiv vom BMI270 Beschleunigungssensor getriggert (Fahrt: alle 10s, Stand: alle 60s/Sentry)
 */
esp_err_t sx1262_lora_send_smarthome_beacon(LoRaNodeId_t node_id, double lat, double lon,
                                            float speed_kmh, uint16_t vehicle_batt_mv,
                                            bool is_moving, uint8_t flags);

/**
 * @brief Sendet eine explizite Batterie-Warnung über LoRa an das Smart Home (z.B. < 11.9V bei längerer Standzeit)
 */
esp_err_t sx1262_lora_send_battery_warning(uint16_t vehicle_batt_mv, uint8_t ups_soc_pct);

/**
 * @brief Versetzt den SX1262 in den stromsparenden CAD / Rx-Duty-Cycle Modus für 24/7 Park-Wächter
 */
esp_err_t sx1262_lora_enter_sentry_mode(void);

#ifdef __cplusplus
}
#endif

