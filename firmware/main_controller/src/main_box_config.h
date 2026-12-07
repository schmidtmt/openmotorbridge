#pragma once

#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "driver/i2c_master.h"
#include "driver/uart.h"

// =============================================================================
// OpenMotorBridge v10.1 - Central Box (PCBA 01) Ground-Truth Hardware Pinout
// Synchronized with data/pcba_pinouts.json (PCBA_01 Rev 10.1 Target)
// Core MCU: U2 ESP32-S31-WROOM-1U (Dual-Core 320 MHz RISC-V, 64-Pad Module)
// Note: NO ES8388 analog codec on PCBA 01 (100% digital I2S to 3x FSC-BT802).
// =============================================================================

#define MAIN_BOX_HW_REV_MAJOR           10
#define MAIN_BOX_HW_REV_MINOR           1
#define MAIN_BOX_MCU_MODEL_NAME         "ESP32-S31-WROOM-1U"

// -----------------------------------------------------------------------------
// 1. Native High-Speed USB 2.0 PHY -> U8 (USB2517I-JZX Port 1)
// On ESP32-S31-WROOM-1U, HS_USB_DM (Pad 54) and HS_USB_DP (Pad 55) are dedicated
// non-GPIO PHY pads (no GPIO_NUM collision with I2S_DOUT on GPIO 20).
// -----------------------------------------------------------------------------
#define MAIN_USB_PHY_PAD_DM             54           // U2 Pad 54 -> U8 Pin 16 (ESP_USB_DM)
#define MAIN_USB_PHY_PAD_DP             55           // U2 Pad 55 -> U8 Pin 17 (ESP_USB_DP)

// -----------------------------------------------------------------------------
// 2. Ignition Sense (KL15), Pairing Button (SW1) & Status RGB LED (D1 / J4)
// -----------------------------------------------------------------------------
#define PIN_MAIN_KL15_SENSE             GPIO_NUM_3   // U2 Pad 5  (GPIO 3)  -> R3/D4/Q1 Digital KL15 Sense
#define PIN_MAIN_BOOT_PAIR_BTN          GPIO_NUM_61  // U2 Pad 27 (GPIO 61) -> SW1 Pairing / Boot Button (Active Low)
#define PIN_MAIN_RGB_LED_DATA           GPIO_NUM_60  // U2 Pad 26 (GPIO 60) -> D1 & J4 WS2812B-2020 (High-Z CMOS DIN)

// -----------------------------------------------------------------------------
// 3. UPS LiPo Charger (U4 BQ24075), 10k NTC Guard (J5) & KL30 Starter Battery ADC
// ESP32-S31 ADC1 channels: GPIO 42..49 = ADC1_CH0..ADC1_CH7 (soc/adc_channel.h)
// -----------------------------------------------------------------------------
#define PIN_MAIN_BAT_SENSE_ADC          GPIO_NUM_45  // U2 Pad 31 (GPIO 45, ADC1_CH3) -> R12/R13 1S LiPo Divider
#define PIN_MAIN_BAT_NTC_ADC            GPIO_NUM_48  // U2 Pad 56 (GPIO 48, ADC1_CH6) -> J5.3 10k NTC Thermistor
#define PIN_MAIN_KL30_SENSE_ADC         GPIO_NUM_49  // U2 Pad 57 (GPIO 49, ADC1_CH7) -> KL30 12V Battery Divider
#define MAIN_ADC_CH_BAT_SENSE           ADC_CHANNEL_3
#define MAIN_ADC_CH_BAT_NTC             ADC_CHANNEL_6
#define MAIN_ADC_CH_KL30_SENSE          ADC_CHANNEL_7
// JEITA LiPo Temperature Limits: Charge allowed only between 0.0 C and +45.0 C
#define MAIN_LIPO_JEITA_MIN_TEMP_C      0.0f
#define MAIN_LIPO_JEITA_MAX_TEMP_C      45.0f

// -----------------------------------------------------------------------------
// 4. Internal I2C Bus (U5 Bosch BMI270 6-Axis IMU ONLY — no ES8388 on PCBA 01)
// -----------------------------------------------------------------------------
#define MAIN_I2C_PORT                   I2C_NUM_0
#define PIN_MAIN_I2C_SDA                GPIO_NUM_22  // U2 Pad 17 (GPIO 22) -> U5 Pin 13 (BMI270 SDA)
#define PIN_MAIN_I2C_SCL                GPIO_NUM_23  // U2 Pad 18 (GPIO 23) -> U5 Pin 12 (BMI270 SCL)
#define I2C_ADDR_BMI270_IMU             0x68         // U5 Bosch BMI270 6-Axis IMU + Shock/Motion Interrupt

// -----------------------------------------------------------------------------
// 5. Master Digital I2S Audio Bus (Shared by 3x Feasycom FSC-BT802: U9/U13/U14)
// -----------------------------------------------------------------------------
#define PIN_MAIN_I2S_MCLK               GPIO_NUM_NC  // FSC-BT802 requires no MCLK (Pad 12 freed for SW_POD1_EN)
#define PIN_MAIN_I2S_BCLK               GPIO_NUM_44  // U2 Pad 30 (GPIO 44) -> U9/U13/U14 Pin 20 (I2S_CLK / PCM_CLK)
#define PIN_MAIN_I2S_WS                 GPIO_NUM_46  // U2 Pad 32 (GPIO 46) -> U9/U13/U14 Pin 23 (I2S_WS / PCM_SYNC)
#define PIN_MAIN_I2S_DOUT               GPIO_NUM_20  // U2 Pad 15 (GPIO 20) -> U9/U13/U14 Pin 22 (I2S_IN / PCM_IN)
#define PIN_MAIN_I2S_DIN                GPIO_NUM_21  // U2 Pad 16 (GPIO 21) -> U9 Pin 21 (I2S_OUT / PCM_OUT)

// -----------------------------------------------------------------------------
// 6. Feasycom FSC-BT802 (CSR8670) Bluetooth 5.1 Triple-Module Hub (PCBA 01)
// - U9:  Smartphone Link (A2DP Sink, HFP 1.8, AVRCP 1.6) — I2S + UART only (no USB)
// - U13: Rider Helmet Link (A2DP Source, aptX/AAC/SBC, HFP 1.8)
// - U14: Pillion Helmet Link (A2DP Source, aptX/AAC/SBC, HFP 1.8)
// Verified Feasycom FSC-BT802 V1.6: Pin 17 = UART_TX (Out), Pin 18 = UART_RX (In)
// -----------------------------------------------------------------------------
#define BT802_PHONE_UART_PORT           UART_NUM_1
#define PIN_MAIN_BT_EN                  GPIO_NUM_1   // U2 Pad 9  (GPIO 1)  -> U9 Pin 3  (VREGENABLE / BT_EN)
#define PIN_MAIN_BT_UART_RX             GPIO_NUM_6   // U2 Pad 10 (GPIO 6)  -> U9 Pin 17 (UART_TX -> MCU RX)
#define PIN_MAIN_BT_UART_TX             GPIO_NUM_7   // U2 Pad 11 (GPIO 7)  -> U9 Pin 18 (UART_RX <- MCU TX)

#define BT802_HELM1_UART_PORT           UART_NUM_2
#define PIN_MAIN_HELM1_EN               GPIO_NUM_0   // U2 Pad 8  (GPIO 0)  -> U13 Pin 3  (VREGENABLE / HELM1_EN)
#define PIN_MAIN_HELM1_UART_TX          GPIO_NUM_33  // U2 Pad 13 (GPIO 33) -> U13 Pin 18 (UART_RX <- MCU TX)
#define PIN_MAIN_HELM1_UART_RX          GPIO_NUM_34  // U2 Pad 14 (GPIO 34) -> U13 Pin 17 (UART_TX -> MCU RX)
#define PIN_MAIN_HELM1_I2S_DIN          GPIO_NUM_47  // U2 Pad 33 (GPIO 47) -> U13 Pin 21 (I2S_OUT Mic Return)

#define BT802_HELM2_UART_PORT           UART_NUM_0
#define PIN_MAIN_HELM2_EN               GPIO_NUM_43  // U2 Pad 29 (GPIO 43) -> U14 Pin 3  (VREGENABLE / HELM2_EN)
#define PIN_MAIN_HELM2_I2S_DIN          GPIO_NUM_54  // U2 Pad 34 (GPIO 54) -> U14 Pin 21 (I2S_OUT Mic Return)
#define PIN_MAIN_HELM2_UART_TX          GPIO_NUM_56  // U2 Pad 38 (GPIO 56) -> U14 Pin 18 (UART_RX <- MCU TX)
#define PIN_MAIN_HELM2_UART_RX          GPIO_NUM_57  // U2 Pad 39 (GPIO 57) -> U14 Pin 17 (UART_TX -> MCU RX)

// -----------------------------------------------------------------------------
// 7. Onboard Semtech SX1262IMLTRT 868/869 MHz LoRa Transceiver (U10, 4-Channel)
// -----------------------------------------------------------------------------
#define MAIN_LORA_SPI_HOST              SPI2_HOST
#define PIN_MAIN_LORA_SCK               GPIO_NUM_2   // U2 Pad 4  (GPIO 2)  -> U10 Pin 20 (SPI_SCK)
#define PIN_MAIN_LORA_MISO              GPIO_NUM_4   // U2 Pad 6  (GPIO 4)  -> U10 Pin 18 (SPI_MISO)
#define PIN_MAIN_LORA_MOSI              GPIO_NUM_5   // U2 Pad 7  (GPIO 5)  -> U10 Pin 19 (SPI_MOSI)
#define PIN_MAIN_LORA_NSS               GPIO_NUM_39  // U2 Pad 24 (GPIO 39) -> U10 Pin 21 (LORA_NSS)
#define PIN_MAIN_LORA_RST               GPIO_NUM_38  // U2 Pad 23 (GPIO 38) -> U10 Pin 1  (LORA_RST)
#define PIN_MAIN_LORA_BUSY              GPIO_NUM_25  // U2 Pad 20 (GPIO 25) -> U10 Pin 14 (LORA_BUSY)
#define PIN_MAIN_LORA_DIO1              GPIO_NUM_24  // U2 Pad 19 (GPIO 24) -> U10 Pin 15 (LORA_DIO1)

#define MAIN_BLE_ANTENNA_TYPE           "Johanson_2450AT18D0100_Ceramic_SMD"
#define MAIN_BLE_RF_PIN_U2_PAD          63           // ESP32-S31 Pad 63 (BLE_RF_2G4)

// -----------------------------------------------------------------------------
// 8. Automotive CAN-FD Transceiver (U6 TI TCAN334GDCNT -> J1 Pin 3/4)
// -----------------------------------------------------------------------------
#define PIN_MAIN_CAN_TX                 GPIO_NUM_36  // U2 Pad 21 (GPIO 36) -> U6 Pin 1 (CAN_TX)
#define PIN_MAIN_CAN_RX                 GPIO_NUM_37  // U2 Pad 22 (GPIO 37) -> U6 Pin 4 (CAN_RX)

// -----------------------------------------------------------------------------
// 9. High-Speed 4-Bit SDIO MicroSD Blackbox Slot (J2 Hirose DM3D-SF)
// -----------------------------------------------------------------------------
#define PIN_MAIN_SD_CLK                 GPIO_NUM_55  // U2 Pad 35 (GPIO 55) -> J2 Pin 5 (SD_CLK)
#define PIN_MAIN_SD_CMD                 GPIO_NUM_59  // U2 Pad 36 (GPIO 59) -> J2 Pin 3 (SD_CMD)
#define PIN_MAIN_SD_DAT0                GPIO_NUM_58  // U2 Pad 37 (GPIO 58) -> J2 Pin 7 (SD_DAT0)
#define PIN_MAIN_SD_DAT1                GPIO_NUM_50  // U2 Pad 58 (GPIO 50) -> J2 Pin 8 (SD_DAT1)
#define PIN_MAIN_SD_DAT2                GPIO_NUM_51  // U2 Pad 59 (GPIO 51) -> J2 Pin 1 (SD_DAT2)
#define PIN_MAIN_SD_DAT3                GPIO_NUM_52  // U2 Pad 60 (GPIO 52) -> J2 Pin 2 (SD_DAT3)

// -----------------------------------------------------------------------------
// 10. Quad Automotive High-Side Switch (U12 TI TPS4H160-Q1 -> J6 4-Branch Bus)
// Real MCU-controlled IN1..IN4 enables for staggered boot & KL15-OFF cutoff
// -----------------------------------------------------------------------------
#define PIN_MAIN_SW_FRONT_EN            GPIO_NUM_53  // U2 Pad 61 (GPIO 53) -> U12.3 (IN1: Front 5.0 A)
#define PIN_MAIN_SW_POD1_EN             GPIO_NUM_35  // U2 Pad 12 (GPIO 35) -> U12.4 (IN2: Pod 1 2.5 A)
#define PIN_MAIN_SW_POD2_EN             GPIO_NUM_40  // U2 Pad 25 (GPIO 40) -> U12.5 (IN3: Pod 2 2.5 A)
#define PIN_MAIN_SW_RADAR_EN            GPIO_NUM_42  // U2 Pad 28 (GPIO 42) -> U12.6 (IN4: Radar 1.5 A)

#define SWITCH_LIMIT_BRANCH1_FRONT_MA   5000
#define SWITCH_LIMIT_BRANCH2_POD1_MA    2500
#define SWITCH_LIMIT_BRANCH3_POD2_MA    2500
#define SWITCH_LIMIT_BRANCH4_RADAR_MA   1500
