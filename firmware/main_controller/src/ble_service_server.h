#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct __attribute__((packed)) {
    float v_ign_volts;
    float v_bat_volts;
    uint8_t remote_bat_pct;
    uint8_t operation_mode;
    bool port1_active;
    bool port2_active;
    bool pod3_gnss_fix;
    int8_t lean_angle_deg;
    uint8_t spare[2];
    uint16_t hw_baseline_mask;
    uint16_t hw_current_mask;
    uint16_t hw_lost_mask;
} SystemTelemetry_t;

/**
 * @brief Initialisiert den NimBLE GATT Server für die WebBLE PWA
 */
esp_err_t ble_server_init(void);

/**
 * @brief Sendet ein Telemetrie-Update an verbundene PWA-Clients
 */
void ble_server_notify_telemetry(const SystemTelemetry_t *telemetry);

/**
 * @brief Reifendruck- und Temperaturdaten (TPMS)
 */
typedef struct {
    float front_bar;
    float rear_bar;
    int8_t front_temp_c;
    int8_t rear_temp_c;
    bool front_valid;
    bool rear_valid;
    bool is_ble_source;
} TpmsData_t;

/**
 * @brief Aktualisiert BLE-Ventilkappendaten
 */
void ble_tpms_update(float front_bar, float rear_bar, int8_t front_temp_c, int8_t rear_temp_c);

/**
 * @brief Liefert die aktuellen TPMS Reifendruck- und Temperaturdaten
 */
TpmsData_t ble_tpms_get_data(void);

// =============================================================================
// Smart Docking Correlation & "Phone Left-Behind" Alert (Ch 01 §5.11 / REQ-35)
// =============================================================================
typedef enum {
    DOCK_DEV_NONE_OR_USB_STICK = 0, // < 0.5W or idle dock
    DOCK_DEV_RIDER_SMARTPHONE  = 1, // Dock PD/Qi active + BLE chargingchange == true
    DOCK_DEV_GUEST_DEVICE      = 2  // Dock PD/Qi active without rider BLE handshake
} SmartDockTier_t;

typedef struct {
    bool dock_power_active;
    bool phone_ble_charging;
    uint8_t phone_battery_pct;
    int8_t phone_ble_rssi;
    SmartDockTier_t device_tier;
    bool forget_phone_alert;
} SmartDockState_t;

/**
 * @brief Updates dock charging load & ignition state from Front-Node telemetry (PCBA 05 SW3526/Qi)
 */
void ble_smart_dock_update_front_power(bool pd_or_qi_active, bool ignition_on);

/**
 * @brief Returns current Smart Docking & Phone-Forgotten state
 */
SmartDockState_t ble_smart_dock_get_state(void);

/**
 * @brief FreeRTOS Task für NimBLE Server Host (Core 0)
 */
void task_ble_services(void *pvParameters);

#ifdef __cplusplus
}
#endif
