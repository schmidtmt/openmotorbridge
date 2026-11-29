#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

// Derives BLE LTK from Bluetooth Classic BR/EDR Link Key using CTKD h6 (RFC 4493 CMAC with 'tmp1')
void cartridge_derive_ctkd_ltk(const uint8_t *link_key, uint8_t *out_ble_ltk);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
class CartridgeBtLinkBridge {
public:
    static CartridgeBtLinkBridge& instance();

    // Initialize UART to FSC-BT802 and GPIOs for PE4312 Digital Step Attenuator (DSA)
    esp_err_t init(void);

    // Set attenuation on PE4312 DSA (0.0 dB to 31.5 dB in 0.5 dB steps)
    // Used to dampen Cardo DMC Mesh RF near the pod antenna (prevents LNA saturation)
    esp_err_t set_attenuation_db(float attenuation_db);
    float get_attenuation_db(void) const { return m_attenuation_db; }

    // Parse incoming UART stream from FSC-BT802 (+LINKKEY:, +PAIRED:, status)
    void parse_bt_uart_line(const char *line);

    // Periodic processing / telemetry task
    void update(void);

private:
    CartridgeBtLinkBridge();
    ~CartridgeBtLinkBridge() = default;
    CartridgeBtLinkBridge(const CartridgeBtLinkBridge&) = delete;
    CartridgeBtLinkBridge& operator=(const CartridgeBtLinkBridge&) = delete;

    float m_attenuation_db;
    uint8_t m_dsa_step_code; // 6 bits: 0 = 0dB, 63 = 31.5dB
    bool m_initialized;
};
#endif

