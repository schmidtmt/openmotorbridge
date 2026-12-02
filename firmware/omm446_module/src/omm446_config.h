#pragma once

#include <stdint.h>
#include "driver/gpio.h"

// Hardware Configuration: PCBA 10 v10.0 (OMM Universal Tri-Band Intercom Module)
#define OMM446_HW_REV_MAJOR       10
#define OMM446_HW_REV_MINOR       0
#define OMM446_FW_VERSION_STRING  "v10.0.0-triband"

// ---------------------------------------------------------------------------
// Unified OMM Standard Pin Defines (SSOT Parity)
// ---------------------------------------------------------------------------
#define OMM_PIN_SW_POWER          GPIO_NUM_2  // U1 Pad 5 (IO2): SW1 (BTN_1 PTT / MFB)
#define OMM_PIN_SW_MESH           GPIO_NUM_3  // U1 Pad 6 (IO3): SW2 (BTN_2 Mode)
#define OMM_PIN_SW_VOL_UP         GPIO_NUM_4  // U1 Pad 9 (IO4): SW3 (BTN_3 CH_UP)
#define OMM_PIN_SW_VOL_DOWN       GPIO_NUM_5  // U1 Pad 10 (IO5): SW4 (BTN_4 CH_DOWN)
#define OMM_PIN_WS2812B           GPIO_NUM_0  // U1 Pad 12 (IO0) -> D1 WS2812B-2020
#define OMM_PIN_CHG_STAT          GPIO_NUM_1  // U1 Pad 13 (IO1) <- BQ24075 /STAT
#define OMM_PIN_I2C_SCL           GPIO_NUM_6  // U1 Pad 15 (IO6) -> ES8388 SCL
#define OMM_PIN_I2C_SDA           GPIO_NUM_7  // U1 Pad 16 (IO7) -> ES8388 SDA
#define OMM_PIN_USB_DN            GPIO_NUM_12 // U1 Pad 17 (IO12)
#define OMM_PIN_USB_DP            GPIO_NUM_13 // U1 Pad 18 (IO13)
#define OMM_PIN_SA818_TXD         GPIO_NUM_14 // U1 Pad 19 (IO14)
#define OMM_PIN_SA818_RXD         GPIO_NUM_15 // U1 Pad 20 (IO15)
#define OMM_PIN_SA818_PTT         GPIO_NUM_8  // U1 Pad 22 (IO8)
#define OMM_PIN_SA818_SQL         GPIO_NUM_9  // U1 Pad 23 (IO9)
#define OMM_PIN_SA818_PWR_HL      GPIO_NUM_18 // U1 Pad 24 (IO18)
#define OMM_PIN_I2S_MCLK          GPIO_NUM_19 // U1 Pad 25 (IO19)
#define OMM_PIN_I2S_BCLK          GPIO_NUM_20 // U1 Pad 26 (IO20)
#define OMM_PIN_I2S_WS            GPIO_NUM_21 // U1 Pad 27 (IO21)
#define OMM_PIN_I2S_DOUT          GPIO_NUM_22 // U1 Pad 28 (IO22)
#define OMM_PIN_I2S_DIN           GPIO_NUM_23 // U1 Pad 29 (IO23)
#define OMM_PIN_BT_UART_RX        GPIO_NUM_17 // U1 Pad 30 (IO17) <- U6 ESP32-PICO BT Co-Processor
#define OMM_PIN_BT_UART_TX        GPIO_NUM_16 // U1 Pad 31 (IO16) -> U6 ESP32-PICO BT Co-Processor

// ---------------------------------------------------------------------------
// 1. Tactile Pushbuttons (Low Active, Internal Pull-Up 45k)
// ---------------------------------------------------------------------------
#define OMM446_PIN_SW_PTT         OMM_PIN_SW_POWER
#define OMM446_PIN_SW_MODE        OMM_PIN_SW_MESH
#define OMM446_PIN_SW_CH_UP       OMM_PIN_SW_VOL_UP
#define OMM446_PIN_SW_CH_DOWN     OMM_PIN_SW_VOL_DOWN

// ---------------------------------------------------------------------------
// 2. Status Indicator LED (WS2812B-2020)
// ---------------------------------------------------------------------------
#define OMM446_PIN_WS2812B        OMM_PIN_WS2812B
#define OMM446_LED_COUNT          1

// ---------------------------------------------------------------------------
// 3. Battery & PMIC Supervision (TI BQ24075)
// ---------------------------------------------------------------------------
#define OMM446_PIN_CHG_STAT       OMM_PIN_CHG_STAT
// Note: Battery charging status is digitally monitored via /STAT on GPIO1.

// ---------------------------------------------------------------------------
// 4. I2C Codec Control Bus (Everest Semi ES8388)
// ---------------------------------------------------------------------------
#define OMM446_PIN_I2C_SDA        OMM_PIN_I2C_SDA
#define OMM446_PIN_I2C_SCL        OMM_PIN_I2C_SCL
#define OMM446_I2C_PORT           I2C_NUM_0
#define OMM446_I2C_FREQ_HZ        400000
#define ES8388_I2C_ADDR           0x10        // AD0 = 0 (GND) -> 0x10

// ---------------------------------------------------------------------------
// 5. USB 2.0 PHY (Native DFU & Serial)
// ---------------------------------------------------------------------------
#define OMM446_PIN_USB_DN         OMM_PIN_USB_DN
#define OMM446_PIN_USB_DP         OMM_PIN_USB_DP

// ---------------------------------------------------------------------------
// 6. NiceRF DMR818S-U Transceiver Control Interface (Binary 0x68 @ 57600 Bd)
// ---------------------------------------------------------------------------
#define OMM446_PIN_SA818_TXD      OMM_PIN_SA818_TXD  // -> DMR818S Pin 3 (UART-RX)
#define OMM446_PIN_SA818_RXD      OMM_PIN_SA818_RXD  // <- DMR818S Pin 2 (UART-TX)
#define OMM446_UART_PORT          UART_NUM_1
#define OMM446_UART_BAUDRATE      57600              // Official NiceRF DMR818S-U UART baudrate

#define OMM446_PIN_SA818_PTT      OMM_PIN_SA818_PTT    // -> DMR818S Pin 14 (PTT, Active-LOW = TX)
#define OMM446_PIN_SA818_SQL      OMM_PIN_SA818_SQL    // <- DMR818S Pin 18 (SPKEN, Active-HIGH = Voice Active)
#define OMM446_PIN_SA818_PWR_HL   OMM_PIN_SA818_PWR_HL // -> DMR818S Pin 13 (CS: HIGH = Active, LOW = Sleep; RF power via CMD 0x17)

// Pre-configured DMR818S EEPROM channel bank slots (Note 3 of FCC manual)
#define OMM446_DMR818_ANALOG_SLOT   1
#define OMM446_DMR818_DIGITAL_SLOT  2

// ---------------------------------------------------------------------------
// 7. I2S Audio Bus (Everest Semi ES8388 Stereo Codec)
// ---------------------------------------------------------------------------
#define OMM446_PIN_I2S_MCLK       OMM_PIN_I2S_MCLK
#define OMM446_PIN_I2S_BCLK       OMM_PIN_I2S_BCLK
#define OMM446_PIN_I2S_WS         OMM_PIN_I2S_WS
#define OMM446_PIN_I2S_DOUT       OMM_PIN_I2S_DOUT
#define OMM446_PIN_I2S_DIN        OMM_PIN_I2S_DIN

#define OMM446_AUDIO_SAMPLE_RATE  16000       // 16 kHz optimized for narrow-band PMR voice
#define OMM446_AUDIO_BITS         16
#define OMM446_AUDIO_CHANNELS     2
#define OMM446_AUDIO_FRAME_MS     10
#define OMM446_AUDIO_FRAME_SAMPLES (OMM446_AUDIO_SAMPLE_RATE * OMM446_AUDIO_FRAME_MS / 1000)

// ---------------------------------------------------------------------------
// 8. RF Parameters & Legal Limits (ETSI PMR446 & DMR Tier I)
// ---------------------------------------------------------------------------
#define OMM446_NUM_CHANNELS       16
#define OMM446_PTT_MAX_TIMEOUT_MS 60000       // 60 s stuck-mic watchdog

// 16 Standard PMR446 Frequencies (12.5 kHz Channel Spacing)
static const double OMM446_CHANNEL_FREQS[OMM446_NUM_CHANNELS] = {
    446.00625, // Ch 1
    446.01875, // Ch 2
    446.03125, // Ch 3
    446.04375, // Ch 4
    446.05625, // Ch 5
    446.06875, // Ch 6
    446.08125, // Ch 7
    446.09375, // Ch 8 (Standard Motorcycle / Mountain Safety Channel)
    446.10625, // Ch 9
    446.11875, // Ch 10
    446.13125, // Ch 11
    446.14375, // Ch 12
    446.15625, // Ch 13
    446.16875, // Ch 14
    446.18125, // Ch 15
    446.19375  // Ch 16
};

// Standard CTCSS Subtone Frequencies (Hz * 10)
static const uint16_t OMM446_CTCSS_TONES[40] = {
    0,     // 0 = Off
    670,   693,   719,   744,   770,   797,   825,   854,   885,   915,
    948,   974,   1000,  1035,  1072,  1109,  1148,  1188,  1230,  1273,
    1318,  1365,  1413,  1462,  1514,  1567,  1622,  1679,  1738,  1799,
    1862,  1928,  2035,  2107,  2181,  2257,  2336,  2418,  2503
};
