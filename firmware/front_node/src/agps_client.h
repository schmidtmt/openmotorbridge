#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Configuration for u-blox AssistNow Online Service
 */
typedef struct {
    char service_url[160];
    char token[48];
    uint32_t last_fetch_timestamp;
    bool fetch_in_progress;
} AgpsClientConfig_t;

/**
 * @brief Initialize the A-GPS AssistNow Client on Front Node
 */
esp_err_t agps_client_init(void);

/**
 * @brief Trigger background fetch of u-blox AssistNow MGA ephemeris data
 * over the active ESP32-C5 5 GHz Wi-Fi 6 uplink and inject directly into SAM-M10Q via I2C.
 */
esp_err_t agps_client_trigger_fetch(void);

/**
 * @brief Check if A-GPS data was recently successfully injected
 */
bool agps_client_is_data_fresh(void);

#ifdef __cplusplus
}
#endif

