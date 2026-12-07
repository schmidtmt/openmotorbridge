#pragma once

#include <stdint.h>
#include "driver/gpio.h"

// Forward compatibility definitions for ESP32-S31 extended GPIOs when building under ESP32-S3 target
#ifndef GPIO_NUM_22
#define GPIO_NUM_22 ((gpio_num_t)22)
#endif
#ifndef GPIO_NUM_23
#define GPIO_NUM_23 ((gpio_num_t)23)
#endif
#ifndef GPIO_NUM_24
#define GPIO_NUM_24 ((gpio_num_t)24)
#endif
#ifndef GPIO_NUM_25
#define GPIO_NUM_25 ((gpio_num_t)25)
#endif
#ifndef GPIO_NUM_56
#define GPIO_NUM_56 ((gpio_num_t)56)
#endif
#ifndef GPIO_NUM_57
#define GPIO_NUM_57 ((gpio_num_t)57)
#endif
#ifndef GPIO_NUM_59
#define GPIO_NUM_59 ((gpio_num_t)59)
#endif
#ifndef GPIO_NUM_60
#define GPIO_NUM_60 ((gpio_num_t)60)
#endif
#ifndef GPIO_NUM_61
#define GPIO_NUM_61 ((gpio_num_t)61)
#endif

// =============================================================================
// OpenMotorBridge v10.0 - Universal Front-Node (PCBA 05) Ground-Truth Pinout
// Extracted 1:1 from hardware/kicad_front_node/openmotorbridge_front_node.kicad_pcb
// Core Architecture:
//   - U1: ESP32-S31-WROOM-1U (Dual-Core 320 MHz RISC-V, 480 Mbps HS USB 2.0, 2.4 GHz SoftAP via onboard U.FL)
//   - U9: ESP32-C5-WROOM-1U-N8R8T2 on B.Cu (5 GHz Wi-Fi 6 1T1R via 4-Bit SDIO / ESP-Hosted & top-side ANT1 U.FL)
//   - U2: Feasycom FSC-BT802 (CSR8670 BT 5.1 Audio Gateway to Cockpit Navi / SkylineOS via ANT3 ceramic antenna)
//   - U5: Ismartware SW3526 QFN-24 Autonomous 30W USB-PD Buck Controller (J4 Glovebox output)
//   - U3: TI TPS54302 5V/3A Buck + U7 TLV75533P 3.3V LDO + Q3 AO3401A Reverse Polarity + D4 SMBJ36CA TVS
//   - J1: Direct 4-Wire USB 2.0 Backbone to Central Box PCBA 01 (U8 USB2517I Port 1)
//   - J_SENSOR_EXT (J6): External Sensor-Puck PCBA 05D (SAM-M10Q GNSS + TMP117 + OPT3001 + BMP390)
//   - J_DISP_L / J_DISP_R: Dual Cockpit Speaker-Corner OLED Displays (I2C 0x3C / 0x3D)
//   - NO local flash port (flashed via Central USB-Bus DFU 0x50 on J1!)
// =============================================================================

#define FRONT_NODE_HW_REV_MAJOR         10
#define FRONT_NODE_HW_REV_MINOR         0

// --- 1. U1 (ESP32-S31-WROOM-1U) Exact KiCad Pad & GPIO Assignments on PCBA 05 ---
#define PIN_BOOT_BUTTON         GPIO_NUM_61  // U1 Pad 27 (GPIO 61 / ESP_BOOT -> SW2 Boot / Service Mode Sense)

// U5 (Ismartware SW3526) 30W USB-PD & 15W Qi-Puck Fast Charger at J4 (Glovebox)
// SW3526 runs autonomously on +12V_PROT (no GPIO EN/FAULT or I2C bus on U1)
#define PIN_FAST_CHARGE_EN      GPIO_NUM_NC  // Autonomous hardware regulator
#define PIN_FAST_CHARGE_FAULT_N GPIO_NUM_NC  // Autonomous hardware regulator
#define PIN_CP2AA_PWR_EN        PIN_FAST_CHARGE_EN
#define PIN_CP2AA_FAULT_N       PIN_FAST_CHARGE_FAULT_N
#define PIN_OTTOCAST_PWR_EN     PIN_FAST_CHARGE_EN
#define PIN_OTTOCAST_FAULT_N    PIN_FAST_CHARGE_FAULT_N

// MK1 (Knowles SPH0645LM4H-B) & J_SENSOR_EXT (6-Pin: 1=3V3, 2=GND, 3=SDA, 4=SCL, 5=MIC_DATA, 6=MIC_WS)
#define PIN_MIC_I2S_WS          GPIO_NUM_4   // U1 GPIO4  -> MK1 Pin 2 & J_SENSOR_EXT Pin 6 (MIC_I2S_WS)
#define PIN_MIC_I2S_BCLK        GPIO_NUM_5   // U1 GPIO5  -> MK1 Pin 3 (MIC_I2S_BCLK)
#define PIN_MIC_I2S_DATA        GPIO_NUM_35  // U1 Pad 12 (GPIO35) -> MK1 Pin 1 & J_SENSOR_EXT Pin 5 (MIC_I2S_DATA)

// J_POD_L & J_POD_R Wired Handlebar / Mirror Pod Buttons (Active Low)
// Per Espressif Table 3-2: Pad 8 = GPIO 0, Pad 9 = GPIO 1
#define PIN_BTN_SIG_L           GPIO_NUM_0   // U1 Pad 8 (GPIO 0) -> J_POD_L Pin 3 (BTN_SIG_L_N: Intercom PTT / HFP)
#define PIN_BTN_SIG_L_N         PIN_BTN_SIG_L
#define PIN_BTN_SIG_R           GPIO_NUM_1   // U1 Pad 9 (GPIO 1) -> J_POD_R Pin 3 (BTN_SIG_R_N: Action-Cam / Mode)
#define PIN_BTN_SIG_R_N         PIN_BTN_SIG_R
#define PIN_PTT_IN1_N           PIN_BTN_SIG_L
#define PIN_PTT_IN2_N           PIN_BTN_SIG_R

// U2 Feasycom FSC-BT802 (CSR8670) Bluetooth 5.1 Infotainment Bridge & SkylineOS / Boom! Box Audio Mux
// S31 Silicon GPIOs per Espressif ESP32-S31-WROOM-1U Datasheet Table 3-2
#define PIN_BT_EN               GPIO_NUM_57  // U1 Pad 39 (GPIO57) -> U2 Pin 3 (BT_EN / Power Enable)
#define PIN_BT_RST              GPIO_NUM_56  // U1 Pad 38 (GPIO56) -> U2 Pin 4 (BT_RST / Hardware Reset)
#define PIN_BT_UART_TX          GPIO_NUM_33  // U1 Pad 13 (GPIO33) -> U2 Pin 18 (UART_RX on BT802 V1.6)
#define PIN_BT_UART_RX          GPIO_NUM_34  // U1 Pad 14 (GPIO34) -> U2 Pin 17 (UART_TX on BT802 V1.6)
#define PIN_BT_I2S_BCLK         GPIO_NUM_38  // U1 Pad 23 (GPIO38) -> U2 Pin 20 (I2S_CLK / PCM Bit Clock)
#define PIN_BT_I2S_WS           GPIO_NUM_39  // U1 Pad 24 (GPIO39) -> U2 Pin 23 (I2S_WS / PCM Word Select)
#define PIN_BT_I2S_DOUT         GPIO_NUM_40  // U1 Pad 25 (GPIO40) -> U2 Pin 22 (I2S_IN / Audio stream from S31)
#define PIN_BT_I2S_DIN          GPIO_NUM_42  // U1 Pad 28 (GPIO42) -> U2 Pin 21 (I2S_OUT / Audio return to S31)

// Backward compatibility defines
#define PIN_FRONT_BT_EN         PIN_BT_EN
#define PIN_FRONT_BT_RST        PIN_BT_RST
#define PIN_FRONT_BT_UART_TX    PIN_BT_UART_TX
#define PIN_FRONT_BT_UART_RX    PIN_BT_UART_RX
#define PIN_FRONT_BT_I2S_BCLK   PIN_BT_I2S_BCLK
#define PIN_FRONT_BT_I2S_WS     PIN_BT_I2S_WS
#define PIN_FRONT_BT_I2S_DOUT   PIN_BT_I2S_DOUT
#define PIN_FRONT_BT_I2S_DIN    PIN_BT_I2S_DIN

#define PIN_C3_EN               PIN_BT_EN
#define PIN_C3_BOOT             PIN_BT_RST
#define PIN_C3_UART_RX          PIN_BT_UART_RX
#define PIN_C3_UART_TX          PIN_BT_UART_TX
#define PIN_C3_I2S_BCLK         PIN_BT_I2S_BCLK
#define PIN_C3_I2S_WS           PIN_BT_I2S_WS
#define PIN_C3_I2S_SDO          PIN_BT_I2S_DOUT
#define PIN_C3_I2S_SDI          PIN_BT_I2S_DIN

// Shared I2C Bus: J_SENSOR_EXT Pin 3/4 (SAM-M10Q 0x42, TMP117 0x48, OPT3001 0x44, BMP390 0x76) + Dual OLEDs (J_DISP_L 0x3C, J_DISP_R 0x3D)
#define PIN_I2C_SDA             GPIO_NUM_22  // U1 Pad 17 (GPIO22) -> J_SENSOR_EXT Pin 3, J_DISP_L/R Pin 4 (I2C_SDA)
#define PIN_I2C_SCL             GPIO_NUM_23  // U1 Pad 18 (GPIO23) -> J_SENSOR_EXT Pin 4, J_DISP_L/R Pin 3 (I2C_SCL)
#define PIN_GNSS_RESET_N        GPIO_NUM_7   // U1 Pad 11 (GPIO7)  -> J_SENSOR_EXT Pin 8 (GNSS_RESET_N, Active-Low)
#define I2C_ADDR_OLED_LEFT      0x3C         // J_DISP_L Left Speaker-Corner Cockpit OLED
#define I2C_ADDR_OLED_RIGHT     0x3D         // J_DISP_R Right Speaker-Corner Cockpit OLED
#define I2C_ADDR_BMP390_BARO    0x76         // Sensor Puck BMP390 Barometer/Altimeter

// LED1 (WS2812B-2020), Q1 (DMN63D8 Dual MOSFET Mirror BSD LEDs) & Q2 (TPS1H100 Aux Light)
#define PIN_WS2812B_DIN         GPIO_NUM_24  // U1 Pad 19 (GPIO24) -> LED1 Pin 4 (WS2812B_DIN)
#define PIN_BSD_LED_L           GPIO_NUM_25  // U1 Pad 20 (GPIO25) -> Q1 Pin 2 -> J_POD_L Pin 2 (BSD_LED_LEFT)
#define PIN_BSD_LED_LEFT        PIN_BSD_LED_L
#define PIN_BSD_LED_R           GPIO_NUM_36  // U1 Pad 21 (GPIO36) -> Q1 Pin 5 -> J_POD_R Pin 2 (BSD_LED_RIGHT)
#define PIN_BSD_LED_RIGHT       PIN_BSD_LED_R
#define PIN_AUX_LIGHT_EN        GPIO_NUM_37  // U1 Pad 22 (GPIO37) -> Q2 Pin 3 -> J_AUX_LIGHT Pin 1 (AUX_LIGHT_EN)

// U1 Native High-Speed USB 2.0 PHY (480 Mbps) -> J1 Pins 3 & 4 (Direct 4-Wire Central Box Backbone)
// On ESP32-S31-WROOM-1U, HS_USB_DM (Pad 54) and HS_USB_DP (Pad 55) are dedicated non-GPIO PHY pads
// (NOT legacy ESP32-S3 GPIO 19/20, and NOT USB-Serial/JTAG which shares GPIO 33/34 with BT_UART).
#define FRONT_USB_PHY_PAD_DM            54   // U1 Pad 54 -> J1 Pin 4 (USB_UP_DM)
#define FRONT_USB_PHY_PAD_DP            55   // U1 Pad 55 -> J1 Pin 3 (USB_UP_DP)

// U9 (ESP32-C5-WROOM-1U-N8R8T2 on B.Cu) 4-Bit SDIO 5 GHz Wi-Fi 6 (ESP-Hosted) Co-Processor Interface
#define PIN_C5_SDIO_CLK         GPIO_NUM_44  // U1 Pad 30 (GPIO44) -> U9 Pin 11 (IO10 / SDIO_CLK)
#define PIN_C5_SDIO_CMD         GPIO_NUM_45  // U1 Pad 31 (GPIO45) -> U9 Pin 12 (IO9  / SDIO_CMD)
#define PIN_C5_SDIO_D0          GPIO_NUM_46  // U1 Pad 32 (GPIO46) -> U9 Pin 10 (IO8  / SDIO_DATA0)
#define PIN_C5_SDIO_D1          GPIO_NUM_47  // U1 Pad 33 (GPIO47) -> U9 Pin 9  (IO7  / SDIO_DATA1)
#define PIN_C5_SDIO_D2          GPIO_NUM_54  // U1 Pad 34 (GPIO54) -> U9 Pin 14 (IO14 / SDIO_DATA2)
#define PIN_C5_SDIO_D3          GPIO_NUM_55  // U1 Pad 35 (GPIO55) -> U9 Pin 13 (IO13 / SDIO_DATA3)
#define PIN_C5_IRQ              GPIO_NUM_58  // U1 Pad 37 (GPIO58) -> U9 Pin 21 (IO23 / C5_IRQ)
#define PIN_C5_EN               GPIO_NUM_59  // U1 Pad 36 (GPIO59) -> U9 Pin 3  (EN / C5_EN + R4/C29 RC)

// Legacy aliases preserved for SSOT audit & backwards compatibility
#define PIN_E22_SDIO_CLK        PIN_C5_SDIO_CLK
#define PIN_E22_SDIO_CMD        PIN_C5_SDIO_CMD
#define PIN_E22_SDIO_D0         PIN_C5_SDIO_D0
#define PIN_E22_SDIO_D1         PIN_C5_SDIO_D1
#define PIN_E22_SDIO_D2         PIN_C5_SDIO_D2
#define PIN_E22_SDIO_D3         PIN_C5_SDIO_D3
#define PIN_E22_IRQ             PIN_C5_IRQ
#define PIN_E22_EN              PIN_C5_EN

// --- 2. Cockpit Wi-Fi SoftAP (ESP32-S31 2.4 GHz Low-Power Bord-WLAN für Navis) ---
#define COCKPIT_WIFI_AP_SSID        "OMB-Vehicle-2.4G"
#define COCKPIT_WIFI_AP_PASS        "openmotor2026"
#define COCKPIT_WIFI_AP_CHANNEL     1        // 2.4 GHz Kanal 1 (Coexistence mit ESP-NOW)
#define COCKPIT_WIFI_AP_MAX_CONN    4
#define COCKPIT_WIFI_TX_POWER_UNITS 8        // +2 dBm (8 * 0.25 dBm): 98% HF-Drosselung für 20 cm Abstand
#define COCKPIT_WIFI_AP_IP          "192.168.4.1"
#define COCKPIT_WIFI_AP_GW          "192.168.4.1"
#define COCKPIT_WIFI_AP_NETMASK     "255.255.255.0"
#define COCKPIT_WIFI_DEFAULT_DNS    "1.1.1.1"       // Primary Public DNS (Cloudflare) - configurable via Companion App
#define COCKPIT_WIFI_FALLBACK_DNS   "8.8.8.8"       // Secondary Public DNS (Google)
#define COCKPIT_WIFI_IP_COCKPIT_NAVI "192.168.4.20" // Dedicated IP lease for Cockpit GPS (BMW Navigator / Garmin)
#define COCKPIT_WIFI_IP_SKYLINE_OS  "192.168.4.21"

// Aux Light Operating Modes (Q2 TPS1H100)
enum AuxLightMode : uint8_t {
    AUX_LIGHT_OFF            = 0x00,
    AUX_LIGHT_ON             = 0x01,
    AUX_LIGHT_STROBE         = 0x02    // 4.5 Hz Emergency Brake / Hazard Strobe
};

// Mirror Blind Spot Warning Alert Level (Q1 DMN63D8 -> J_POD_L / J_POD_R)
enum BsdAlertLevel : uint8_t {
    BSD_LEVEL_OFF            = 0x00,
    BSD_LEVEL_SOLID_AMBER    = 0x01,   // Target in blind spot zone (< 15 m)
    BSD_LEVEL_FAST_STROBE    = 0x02    // Rapid overtake / collision hazard (< 2.5s TTC, 8 Hz flash)
};

// Handlebar Button Identifier (J_POD_L / J_POD_R)
enum HandlebarButtonId : uint8_t {
    BTN_INTERCOM_PTT         = 0x01,   // J_POD_L Pin 3 (BTN_SIG_L_N)
    BTN_CAM_HIGHLIGHT        = 0x02,   // J_POD_R Pin 3 (BTN_SIG_R_N)
    BTN_MEDIA_VOICE          = 0x03
};

// PTT Multi-Click Action Types
enum PttClickType : uint8_t {
    PTT_CLICK_NONE           = 0x00,
    PTT_CLICK_SINGLE         = 0x01,   // Short press <400ms
    PTT_CLICK_DOUBLE         = 0x02,   // Double click
    PTT_CLICK_LONG           = 0x03,   // Long press >800ms
    PTT_CLICK_RESET_PAIRING  = 0x04    // Continuous 10s hold
};

// --- 3. Functional Timing & Threshold Parameters ---
#define PTT_DEBOUNCE_MS              15      // Hardware/Software RC debounce threshold
#define PTT_DOUBLE_CLICK_MS          350     // Inter-click max duration for double click
#define PTT_LONG_PRESS_MS            800     // Duration threshold for long press
#define PTT_RESET_HOLD_MS            10000   // Continuous 10s hold
#define OTTOCAST_RESET_PULSE_MS      2500    // U4 TPS2051B power-off duration during 1-click reboot
#define CAFE_DISCONNECT_SEC          60      // Delay before disabling J_DONGLE VBUS after ignition off
#define AUDIO_RMS_INTERVAL_MS        20      // 50 Hz telemetry rate for dBA edge audio
#define HEARTBEAT_INTERVAL_MS        500     // USB 2.0 Backbone link supervision heartbeat
