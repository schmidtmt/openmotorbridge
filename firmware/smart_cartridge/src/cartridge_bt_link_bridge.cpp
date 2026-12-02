#include "cartridge_bt_link_bridge.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "driver/gpio.h"
#include "driver/uart.h"
#include "psa/crypto.h"
#include "cartridge_config.h"
#include "usb_vehicle_backbone.h"
#include "usb_backbone_types.h"

static const char *TAG = "POD_BT_BRIDGE";

// -----------------------------------------------------------------------------
// GPIO Pin Assignments for FSC-BT802 and pSemi PE4312 Digital Step Attenuator
// -----------------------------------------------------------------------------
#ifndef PIN_BT_UART_TX
#define PIN_BT_UART_TX          GPIO_NUM_16  // ESP32-C6 TX -> FSC-BT802 RXD (IO16, Pad 31)
#define PIN_BT_UART_RX          GPIO_NUM_17  // ESP32-C6 RX <- FSC-BT802 TXD (IO17, Pad 30)
#endif
#ifndef PIN_BT_RESET
#define PIN_BT_RESET            GPIO_NUM_NC  // Hardware pullup to VCC_3V3 on Pod PCB
#endif

// PE4312 6-Bit Serial Interface (0 to 31.5 dB, 0.5 dB step)
#ifndef PIN_DSA_LE
#define PIN_DSA_LE              GPIO_NUM_19  // PE4312 Latch Enable (IO19, Pad 25)
#define PIN_DSA_CLK             GPIO_NUM_23  // PE4312 Clock (IO23, Pad 29)
#define PIN_DSA_DATA            GPIO_NUM_22  // PE4312 Serial Data (IO22, Pad 28)
#endif

#define BT_UART_NUM             UART_NUM_0
#define BT_UART_BAUDRATE        115200

// -----------------------------------------------------------------------------
// Cross-Transport Key Derivation (CTKD h6): BR/EDR Link-Key -> BLE LTK
// Standard Bluetooth Core Spec 5.4, Vol 3, Part H, Sec 2.2.4
// LTK = AES-CMAC(LinkKey, "tmp1")
// -----------------------------------------------------------------------------
void cartridge_derive_ctkd_ltk(const uint8_t *link_key, uint8_t *out_ble_ltk) {
    if (!link_key || !out_ble_ltk) return;

    const uint8_t tmp1_bytes[4] = {'t', 'm', 'p', '1'};
    if (psa_crypto_init() == PSA_SUCCESS) {
        psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;
        psa_set_key_type(&attr, PSA_KEY_TYPE_AES);
        psa_set_key_bits(&attr, 128);
        psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_SIGN_MESSAGE);
        psa_set_key_algorithm(&attr, PSA_ALG_CMAC);

        psa_key_id_t kid = 0;
        if (psa_import_key(&attr, link_key, 16, &kid) == PSA_SUCCESS) {
            size_t mac_len = 0;
            psa_status_t st = psa_mac_compute(kid, PSA_ALG_CMAC, tmp1_bytes, sizeof(tmp1_bytes),
                                              out_ble_ltk, 16, &mac_len);
            psa_destroy_key(kid);
            psa_reset_key_attributes(&attr);
            if (st == PSA_SUCCESS && mac_len == 16) {
                return;
            }
        } else {
            psa_reset_key_attributes(&attr);
        }
    }
    memcpy(out_ble_ltk, link_key, 16);
}

// -----------------------------------------------------------------------------
// CartridgeBtLinkBridge Singleton Implementation
// -----------------------------------------------------------------------------
CartridgeBtLinkBridge& CartridgeBtLinkBridge::instance() {
    static CartridgeBtLinkBridge inst;
    return inst;
}

CartridgeBtLinkBridge::CartridgeBtLinkBridge()
    : m_attenuation_db(24.0f) // Default safe initial attenuation: 24.0 dB against Cardo 100mW DMC mesh
    , m_dsa_step_code(48)
    , m_initialized(false)
{
}

esp_err_t CartridgeBtLinkBridge::init(void) {
    // 1. Configure PE4312 Digital Step Attenuator Control Lines
    gpio_config_t dsa_cfg = {
        .pin_bit_mask = (1ULL << PIN_DSA_LE) | (1ULL << PIN_DSA_CLK) | (1ULL << PIN_DSA_DATA),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&dsa_cfg);
    gpio_set_level(PIN_DSA_LE, 0);
    gpio_set_level(PIN_DSA_CLK, 0);
    gpio_set_level(PIN_DSA_DATA, 0);

    // Apply default attenuation (24.0 dB)
    set_attenuation_db(24.0f);

    // 2. Configure FSC-BT802 Reset Pin (if connected to GPIO)
    if constexpr (PIN_BT_RESET != GPIO_NUM_NC) {
        gpio_config_t rst_cfg = {
            .pin_bit_mask = (1ULL << PIN_BT_RESET),
            .mode = GPIO_MODE_OUTPUT,
            .pull_up_en = GPIO_PULLUP_ENABLE,
            .pull_down_en = GPIO_PULLDOWN_DISABLE,
            .intr_type = GPIO_INTR_DISABLE,
        };
        gpio_config(&rst_cfg);
        gpio_set_level(PIN_BT_RESET, 1); // Release reset
    }

    // 3. Configure UART for FSC-BT802 AT Command Interface
    const uart_config_t bt_uart_cfg = {
        .baud_rate = BT_UART_BAUDRATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    uart_param_config(BT_UART_NUM, &bt_uart_cfg);
    uart_set_pin(BT_UART_NUM, PIN_BT_UART_TX, PIN_BT_UART_RX, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    uart_driver_install(BT_UART_NUM, 1024, 512, 0, NULL, 0);

    m_initialized = true;
    ESP_LOGI(TAG, "✓ Pod FSC-BT802 Bridge & PE4312 DSA initialized (Attenuation: %.1f dB, UART TX=%d, RX=%d)",
             m_attenuation_db, PIN_BT_UART_TX, PIN_BT_UART_RX);
    return ESP_OK;
}

esp_err_t CartridgeBtLinkBridge::set_attenuation_db(float attenuation_db) {
    if (attenuation_db < 0.0f) attenuation_db = 0.0f;
    if (attenuation_db > 31.5f) attenuation_db = 31.5f;

    m_attenuation_db = attenuation_db;
    // 0.5 dB per step: 0.0 dB -> 0, 31.5 dB -> 63
    m_dsa_step_code = (uint8_t)(roundf(attenuation_db * 2.0f)) & 0x3F;

    // PE4312 Serial Programming: 6-bit shift register, MSB first (B5 to B0)
    // Clock low -> data set -> clock high -> clock low
    gpio_set_level(PIN_DSA_LE, 0);
    esp_rom_delay_us(1);

    for (int8_t i = 5; i >= 0; i--) {
        uint8_t bit = (m_dsa_step_code >> i) & 0x01;
        gpio_set_level(PIN_DSA_DATA, bit);
        esp_rom_delay_us(1);
        gpio_set_level(PIN_DSA_CLK, 1);
        esp_rom_delay_us(1);
        gpio_set_level(PIN_DSA_CLK, 0);
        esp_rom_delay_us(1);
    }

    // Latch Enable Pulse (LE active HIGH to latch shift register into attenuator core)
    gpio_set_level(PIN_DSA_LE, 1);
    esp_rom_delay_us(2);
    gpio_set_level(PIN_DSA_LE, 0);

    ESP_LOGI(TAG, "📶 PE4312 DSA updated: %.1f dB attenuation (Step Code: 0x%02X / %d)",
             m_attenuation_db, m_dsa_step_code, m_dsa_step_code);
    return ESP_OK;
}

void CartridgeBtLinkBridge::parse_bt_uart_line(const char *line) {
    if (!line) return;

    const char *p = strstr(line, "+LINKKEY:");
    if (!p) p = strstr(line, "+PAIRED:");
    if (p) {
        const char *data_start = strchr(p, ':');
        if (!data_start) return;
        data_start++;
        while (*data_start == ' ') data_start++;

        uint8_t mac[6] = {0};
        uint8_t lk[16] = {0};
        unsigned int m[6];
        if (sscanf(data_start, "%02x:%02x:%02x:%02x:%02x:%02x",
                   &m[0], &m[1], &m[2], &m[3], &m[4], &m[5]) == 6) {
            for (int k = 0; k < 6; k++) mac[k] = (uint8_t)m[k];
            const char *comma = strchr(data_start, ',');
            if (comma) {
                const char *hex_key = comma + 1;
                for (int k = 0; k < 16; k++) {
                    unsigned int byte_val = 0;
                    if (sscanf(hex_key + (k * 2), "%02x", &byte_val) == 1) {
                        lk[k] = (uint8_t)byte_val;
                    }
                }

                UsbPodBondingKeyPkt key_pkt = {};
                key_pkt.pod_id = (UsbVehicleBackbone::instance().get_local_node_type() == USB_NODE_POD_BAY2) ? 2 : 1;
                memcpy(key_pkt.mac, mac, 6);
                memcpy(key_pkt.link_key, lk, 16);
                cartridge_derive_ctkd_ltk(lk, key_pkt.ble_ltk);
                key_pkt.key_valid = 1;

                ESP_LOGI(TAG, "🔑 [Pod %d] BT Classic Link-Key captured from FSC-BT802!", key_pkt.pod_id);
                ESP_LOGI(TAG, "   MAC: %02X:%02X:%02X:%02X:%02X:%02X",
                         mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
                ESP_LOGI(TAG, "   Derived BLE LTK (CTKD h6): %02X%02X%02X%02X...%02X%02X",
                         key_pkt.ble_ltk[0], key_pkt.ble_ltk[1], key_pkt.ble_ltk[2], key_pkt.ble_ltk[3],
                         key_pkt.ble_ltk[14], key_pkt.ble_ltk[15]);

                // Forward bonding key packet to Central Box over 4-Wire USB Backbone
                UsbVehicleBackbone::instance().send_pod_bonding_key(key_pkt);
                ESP_LOGI(TAG, "✓ Dispatched UsbPodBondingKeyPkt to Central Box over 4-Wire USB Backbone.");
            }
        }
    }
}

void CartridgeBtLinkBridge::update(void) {
    if (!m_initialized) return;

    uint8_t rx_buf[128];
    static char line_buf[256];
    static size_t line_pos = 0;

    int bytes = uart_read_bytes(BT_UART_NUM, rx_buf, sizeof(rx_buf) - 1, 0);
    if (bytes > 0) {
        for (int i = 0; i < bytes; i++) {
            char c = (char)rx_buf[i];
            if (c == '\r' || c == '\n') {
                if (line_pos > 0) {
                    line_buf[line_pos] = '\0';
                    parse_bt_uart_line(line_buf);
                    line_pos = 0;
                }
            } else if (line_pos < sizeof(line_buf) - 1) {
                line_buf[line_pos++] = c;
            }
        }
    }
}

