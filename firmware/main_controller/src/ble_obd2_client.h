#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

// =============================================================================
// OpenMotorBridge v10.1 - Support-Van Optional BLE OBD2 Client (REQ-37)
// Wireless alternative to the flat right-angle OBD2-to-J1 CAN cable for cars
// where the OBD2 socket sits in the driver's pedal footwell (vGate / OBDLink CX).
// Strictly passive read-only Mode 01 PIDs (010D Speed, 010C RPM, 0105 Temp, 012F Fuel).
// =============================================================================

typedef struct {
    bool enabled;
    bool connected;
    float speed_kmh;
    float engine_rpm;
    float coolant_temp_c;
    float fuel_level_pct;
    uint32_t rx_pid_count;
} BleObd2State_t;

esp_err_t ble_obd2_client_init(void);
esp_err_t ble_obd2_set_enabled(bool enabled);
void      ble_obd2_client_tick_1s(void);
BleObd2State_t ble_obd2_get_state(void);

#ifdef __cplusplus
}
#endif
