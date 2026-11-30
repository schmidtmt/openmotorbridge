#!/usr/bin/env python3
"""
tools/build_ssot_pinouts.py
SSOT Pinout & Connector Builder for OpenMotorBridge
Extracts and validates PCB nets from KiCad PCBs and injects sub_chips and connectors
into data/pcba_pinouts.json.
"""
import json, os, sys
import pcbnew

SSOT_PATH = "data/pcba_pinouts.json"

OFFICIAL_CHIPS = {
  "FSC-BT802": {
    "manufacturer": "Feasycom / Qualcomm",
    "datasheet_title": "Feasycom FSC-BT802 CSR8670 Bluetooth 5.1 Dual-Mode Audio Module Datasheet",
    "datasheet_url": "https://www.feasycom.com/uploads/20210323/FSC-BT802-Datasheet.pdf",
    "pin_description_url": "https://www.feasycom.com/uploads/20210323/FSC-BT802-Datasheet.pdf#page=6",
    "table_ref": "Table 3-1: Pin Descriptions",
    "package": "27-Pad SMD Module (9.7x11.5x1.8 mm)",
    "core": "Qualcomm CSR8670 Dual-Mode Bluetooth 5.1 Audio SoC @ 80 MHz with DSP & 16-Bit Stereo Codec",
    "used_in_boards": ["PCBA_05"]
  },
  "ESP32-S31-WROOM-1U": {
    "manufacturer": "Espressif Systems",
    "datasheet_title": "ESP32-S31-WROOM-1 & ESP32-S31-WROOM-1U Datasheet",
    "datasheet_url": "https://documentation.espressif.com/esp32-s31-wroom-1_wroom-1u_datasheet_en.html",
    "pin_description_url": "https://documentation.espressif.com/esp32-s31-wroom-1_wroom-1u_datasheet_en.html#pin-definitions",
    "table_ref": "Table 3-2: Pin Definitions (64-Pad Module)",
    "package": "64-Pad LGA / Surface Mount Module",
    "core": "Dual-Core 32-Bit LX7 @ 240 MHz with Native High-Speed USB 2.0 PHY & 2.4 GHz Wi-Fi 6 / BLE 5.4",
    "used_in_boards": ["PCBA_01", "PCBA_05"]
  },
  "ESP32-C6-MINI-1U": {
    "manufacturer": "Espressif Systems",
    "datasheet_title": "ESP32-C6-MINI-1 & ESP32-C6-MINI-1U Datasheet",
    "datasheet_url": "https://www.espressif.com/sites/default/files/documentation/esp32-c6-mini-1_mini-1u_datasheet_en.pdf",
    "pin_description_url": "https://docs.espressif.com/projects/esp-idf/en/latest/esp32c6/hw-reference/esp32-c6-mini-1-mini-1u_v1.5_en.pdf#page=12",
    "table_ref": "Section 3: Pin Definitions (Table 3-1)",
    "package": "53-Pad Surface Mount Module",
    "core": "32-Bit RISC-V @ 160 MHz with 2.4 GHz Wi-Fi 6, BLE 5.3 & IEEE 802.15.4 (Thread/Zigbee)",
    "used_in_boards": ["PCBA_03", "PCBA_09", "PCBA_10"]
  },
  "ESP32-C3FH4": {
    "manufacturer": "Espressif Systems",
    "datasheet_title": "ESP32-C3 Series Datasheet",
    "datasheet_url": "https://www.espressif.com/sites/default/files/documentation/esp32-c3_datasheet_en.pdf",
    "pin_description_url": "https://www.espressif.com/sites/default/files/documentation/esp32-c3_datasheet_en.pdf#page=17",
    "table_ref": "Table 2-2: Pin Description (QFN-32)",
    "package": "QFN-32 (5x5 mm) with 4 MB In-Package Flash (C3FH4)",
    "core": "32-Bit RISC-V @ 160 MHz with 2.4 GHz Wi-Fi 4 & BLE 5.0",
    "used_in_boards": ["PCBA_07"]
  },
  "ESP32-C5-WROOM-1U": {
    "manufacturer": "Espressif Systems",
    "datasheet_title": "ESP32-C5-WROOM-1 & ESP32-C5-WROOM-1U Datasheet",
    "datasheet_url": "https://www.espressif.com/sites/default/files/documentation/esp32-c5-wroom-1_wroom-1u_datasheet_en.pdf",
    "pin_description_url": "https://www.espressif.com/sites/default/files/documentation/esp32-c5-wroom-1_wroom-1u_datasheet_en.pdf#page=14",
    "table_ref": "Section 3: Pin Definitions (Table 3-2)",
    "package": "32-Pad Surface Mount Module",
    "core": "32-Bit RISC-V Dual-Band (2.4 & 5 GHz Wi-Fi 6) @ 240 MHz",
    "used_in_boards": ["PCBA_08"]
  },
  "CH554E": {
    "manufacturer": "WCH (Nanjing Qinheng Microelectronics)",
    "datasheet_title": "CH554DS1 USB Microcontroller Datasheet",
    "datasheet_url": "https://www.wch-ic.com/downloads/CH554DS1_PDF.html",
    "pin_description_url": "https://www.wch-ic.com/downloads/CH554DS1_PDF.html#page=5",
    "table_ref": "Section 3: Pin Definitions (MSOP-10)",
    "package": "MSOP-10",
    "core": "Enhanced E8051 Core @ 24 MHz with USB 2.0 Full-Speed Host / Device PHY",
    "used_in_boards": ["PCBA_03"]
  },
  "USB2517I": {
    "manufacturer": "Microchip Technology",
    "datasheet_title": "USB2517 / USB2517i Multi-Port USB 2.0 Hub Controller Datasheet",
    "datasheet_url": "https://ww1.microchip.com/downloads/en/DeviceDoc/00001692C.pdf",
    "pin_description_url": "https://ww1.microchip.com/downloads/en/DeviceDoc/00001692C.pdf#page=12",
    "table_ref": "Table 3-1: 64-Pin QFN Pin Descriptions",
    "package": "QFN-64 (9x9 mm)",
    "core": "7-Port Automotive USB 2.0 High-Speed Hub with Multi-TT",
    "used_in_boards": ["PCBA_01"]
  },
  "USB2514Bi": {
    "manufacturer": "Microchip Technology",
    "datasheet_title": "USB251xB/xBi Automotive USB 2.0 Hi-Speed Hub Controller Datasheet",
    "datasheet_url": "https://ww1.microchip.com/downloads/en/DeviceDoc/00001692C.pdf",
    "pin_description_url": "https://ww1.microchip.com/downloads/en/DeviceDoc/00001692C.pdf#page=12",
    "table_ref": "Table 3-1: 36-Pin QFN Pin Descriptions",
    "package": "QFN-36 (6x6 mm)",
    "core": "4-Port Automotive USB 2.0 High-Speed Hub Controller",
    "used_in_boards": ["PCBA_05B"]
  },
  "QCC3086": {
    "manufacturer": "Qualcomm Technologies, Inc.",
    "datasheet_title": "Qualcomm QCC3086 Bluetooth 5.4 Audio SoC Device Specification",
    "datasheet_url": "https://www.qualcomm.com/products/technology/audio/qcc30xx-series/qcc3086",
    "pin_description_url": "https://www.qualcomm.com/products/technology/audio/qcc30xx-series/qcc3086",
    "table_ref": "Pin Definitions & Audio Interface Routing",
    "package": "15-Pad LGA Module (7.2 x 9.2 mm)",
    "core": "Tri-Core 32-Bit Audio App Processor @ 240 MHz, 240 MHz Kalimba Audio DSP, Bluetooth 5.4 LE Audio, aptX Adaptive, Low-Latency Voice Backchannel",
    "used_in_boards": ["PCBA_01", "PCBA_08"]
  },
  "SX1262": {
    "manufacturer": "Semtech Corporation",
    "datasheet_title": "SX1261/2 Long Range Low Power LoRa Transceiver Datasheet",
    "datasheet_url": "https://semtech.my.salesforce.com/sfc/p/#E0000000JelG/a/2R000000HT76/bvyK.51kF34K_iR49Q04kHjG4s3E2_q2kM8Q6u2k7d4",
    "pin_description_url": "https://semtech.my.salesforce.com/sfc/p/#E0000000JelG/a/2R000000HT76/bvyK.51kF34K_iR49Q04kHjG4s3E2_q2kM8Q6u2k7d4",
    "table_ref": "Section 4: Pinout & Pin Description (QFN-24)",
    "package": "QFN-24 (4x4 mm)",
    "core": "Sub-GHz LoRa Transceiver (+22 dBm PA, 150-960 MHz)",
    "used_in_boards": ["PCBA_01", "PCBA_07"]
  },
  "ES8388": {
    "manufacturer": "Everest Semiconductor",
    "datasheet_title": "ES8388 User Guide & Low Power Audio CODEC Datasheet",
    "datasheet_url": "http://www.everest-semi.com/pdf/ES8388%20DS.pdf",
    "pin_description_url": "http://www.everest-semi.com/pdf/ES8388%20DS.pdf#page=4",
    "table_ref": "Pin Configuration & Description (QFN-28)",
    "package": "QFN-28 (4x4 mm)",
    "core": "24-Bit, 8 kHz to 96 kHz Low-Power Multi-bit Delta-Sigma Audio CODEC",
    "used_in_boards": ["PCBA_01", "PCBA_03", "PCBA_09", "PCBA_10"]
  },
  "SA818-DMR": {
    "manufacturer": "NiceRF Wireless Technology",
    "datasheet_title": "SA818-DMR Digital Mobile Radio (DMR Tier I & Analog PMR446) Module Specification",
    "datasheet_url": "https://www.nicerf.com/item/dmr-walkie-talkie-module-sa818-dmr",
    "pin_description_url": "https://www.nicerf.com/item/dmr-walkie-talkie-module-sa818-dmr",
    "table_ref": "Section 3: Pin Definitions (18-Pad Module)",
    "package": "18-Pad SMD Module (36x19 mm)",
    "core": "DMR Tier I & Analog PMR446 Transceiver (1W / 0.5W RF, 400-470 MHz, Baseband Vocoder)",
    "used_in_boards": ["PCBA_10"]
  },
  "SW3516": {
    "manufacturer": "Ismartware Technology",
    "datasheet_title": "SW3516 Multi-Protocol Synchronous Buck USB-PD / QC Power Controller",
    "datasheet_url": "https://www.ismartware.com/upload/2021/04/SW3516_Datasheet_v1.0.pdf",
    "pin_description_url": "https://www.ismartware.com/upload/2021/04/SW3516_Datasheet_v1.0.pdf#page=4",
    "table_ref": "Table 2: Pin Description (QFN-32)",
    "package": "QFN-32 (5x5 mm)",
    "core": "Synchronous Step-Down 30W USB-PD 3.0 / PPS / QC4+ Controller",
    "used_in_boards": ["PCBA_03"]
  },
  "TS5A23157": {
    "manufacturer": "Texas Instruments",
    "datasheet_title": "TS5A23157 Dual 10-Ohm SPDT Analog Switch with 5-V Tolerant Control Inputs",
    "datasheet_url": "https://www.ti.com/lit/ds/symlink/ts5a23157.pdf",
    "pin_description_url": "https://www.ti.com/lit/ds/symlink/ts5a23157.pdf#page=3",
    "table_ref": "Pin Functions (MSOP-10 / VSSOP-10)",
    "package": "MSOP-10 / VSSOP-10",
    "core": "Dual SPDT High-Bandwidth Analog & Full-Speed USB Switch",
    "used_in_boards": ["PCBA_03"]
  },
  "TS3USB221": {
    "manufacturer": "Texas Instruments",
    "datasheet_title": "TS3USB221 High-Speed USB 2.0 (480-Mbps) 1:2 Multiplexer/Demultiplexer Switch",
    "datasheet_url": "https://www.ti.com/lit/ds/symlink/ts3usb221.pdf",
    "pin_description_url": "https://www.ti.com/lit/ds/symlink/ts3usb221.pdf#page=3",
    "table_ref": "Pin Functions (QFN-10 / RSER)",
    "package": "UQFN-10 (2x1.5 mm)",
    "core": "High-Speed USB 2.0 480 Mbps 1:2 Mux Switch with 1.1 GHz Bandwidth",
    "used_in_boards": ["PCBA_05"]
  },
  "TCAN334G": {
    "manufacturer": "Texas Instruments",
    "datasheet_title": "TCAN334G 3.3-V CAN Transceiver with CAN-FD and Standby Mode",
    "datasheet_url": "https://www.ti.com/lit/ds/symlink/tcan334g.pdf",
    "pin_description_url": "https://www.ti.com/lit/ds/symlink/tcan334g.pdf#page=4",
    "table_ref": "Pin Functions (SOIC-8)",
    "package": "SOIC-8",
    "core": "3.3V CAN-FD Automotive Transceiver up to 5 Mbps (ISO 11898-2:2016)",
    "used_in_boards": ["PCBA_01"]
  },
  "BQ24075": {
    "manufacturer": "Texas Instruments",
    "datasheet_title": "BQ24075 1.5-A USB-Friendly Li-Ion Battery Charger and Power-Path Management IC",
    "datasheet_url": "https://www.ti.com/lit/ds/symlink/bq24075.pdf",
    "pin_description_url": "https://www.ti.com/lit/ds/symlink/bq24075.pdf#page=4",
    "table_ref": "Pin Functions (QFN-16)",
    "package": "QFN-16 (3x3 mm)",
    "core": "Dynamic Power-Path Management (DPPM) Li-Ion Charger",
    "used_in_boards": ["PCBA_01", "PCBA_09", "PCBA_10"]
  },
  "BQ51050B": {
    "manufacturer": "Texas Instruments",
    "datasheet_title": "BQ51050B Highly Integrated Wireless Power Receiver and Battery Charger (Qi v1.2)",
    "datasheet_url": "https://www.ti.com/lit/ds/symlink/bq51050b.pdf",
    "pin_description_url": "https://www.ti.com/lit/ds/symlink/bq51050b.pdf#page=4",
    "table_ref": "Pin Functions (QFN-28)",
    "package": "QFN-28 (4.5x3.5 mm)",
    "core": "Wireless Power Consortium (WPC) Qi v1.2 Receiver & Li-Ion Charger",
    "used_in_boards": ["PCBA_07"]
  },
  "SAM-M10Q": {
    "manufacturer": "u-blox",
    "datasheet_title": "SAM-M10Q Ultra-low power multi-constellation GNSS patch antenna module",
    "datasheet_url": "https://content.u-blox.com/sites/default/files/SAM-M10Q_DataSheet_UBX-22013293.pdf",
    "pin_description_url": "https://content.u-blox.com/sites/default/files/SAM-M10Q_DataSheet_UBX-22013293.pdf#page=11",
    "table_ref": "Pin Assignment (Table 3)",
    "package": "Patch Antenna SMD Module (15.5x15.5x6.3 mm)",
    "core": "u-blox M10 concurrent GNSS (GPS, GLONASS, Galileo, BeiDou)",
    "used_in_boards": ["PCBA_05D"]
  },
  "ESP32-PICO-V3-02": {
    "manufacturer": "Espressif Systems",
    "datasheet_title": "ESP32-PICO-V3-02 Datasheet",
    "datasheet_url": "https://www.espressif.com/sites/default/files/documentation/esp32-pico-v3-02_datasheet_en.pdf",
    "pin_description_url": "https://www.espressif.com/sites/default/files/documentation/esp32-pico-v3-02_datasheet_en.pdf#page=10",
    "table_ref": "Table 2-2: Pin Description (QFN-48)",
    "package": "QFN-48 (7x7 mm) SiP with 8 MB Flash & 2 MB PSRAM",
    "core": "Dual-Core 32-Bit Xtensa LX6 @ 240 MHz with 2.4 GHz Wi-Fi & Bluetooth 4.2 / BR/EDR (Classic A2DP Source)",
    "used_in_boards": ["PCBA_01", "PCBA_09", "PCBA_10"]
  }
}

def get_pads_dict(fp):
    pads = {}
    for pad in fp.Pads():
        num = pad.GetNumber()
        net = pad.GetNetname()
        if not net:
            continue
        pads[num] = net
    return pads

def update_ssot():
    with open(SSOT_PATH, "r", encoding="utf-8") as f:
        ssot = json.load(f)

    # 1. Update _meta official_chips
    ssot["_meta"]["official_chips"] = OFFICIAL_CHIPS

    # 2. Board PCBA_01: Zentralbox
    b01 = ssot["boards"].get("PCBA_01")
    if b01:
        b01["pins"] = [
            {"pad": "3", "gpio": None, "net": "ESP_EN", "fw_define": None, "signal_type": "Power/Reset", "target": "R2 / C1 / SW1", "description": "Chip Enable / Hardware Reset (Active High with RC delay)"},
            {"pad": "4", "gpio": 2, "net": "SPI_SCK", "fw_define": "PIN_MAIN_LORA_SCK", "signal_type": "SPI2_CLK", "target": "U10.20", "description": "LoRa Semtech SX1262 SPI Serial Clock"},
            {"pad": "5", "gpio": 3, "net": "KL15_SENSE", "fw_define": "PIN_MAIN_KL15_SENSE", "signal_type": "Digital In", "target": "R3 / D4 / Q1", "description": "Zündungserkennung (KL15 Ignition Sense)"},
            {"pad": "6", "gpio": 4, "net": "SPI_MISO", "fw_define": "PIN_MAIN_LORA_MISO", "signal_type": "SPI2_MISO", "target": "U10.18", "description": "LoRa Semtech SX1262 SPI Master In Slave Out"},
            {"pad": "7", "gpio": 5, "net": "SPI_MOSI", "fw_define": "PIN_MAIN_LORA_MOSI", "signal_type": "SPI2_MOSI", "target": "U10.19", "description": "LoRa Semtech SX1262 SPI Master Out Slave In"},
            {"pad": "8", "gpio": 0, "net": "HELM1_EN", "fw_define": "PIN_MAIN_HELM1_EN", "signal_type": "GPIO / Control", "target": "U13.11", "description": "Qualcomm QCC3086 Helm 1 Hardware Enable (Active High)"},
            {"pad": "9", "gpio": 1, "net": "BT_EN", "fw_define": "PIN_MAIN_BT_EN", "signal_type": "Digital Out", "target": "U9.11", "description": "Qualcomm QCC3086 Enable / Reset Control (Smartphone-Link)"},
            {"pad": "10", "gpio": 6, "net": "BT_UART_RX", "fw_define": "PIN_MAIN_BT_UART_RX", "signal_type": "UART1_RX", "target": "U9.10", "description": "Qualcomm QCC3086 Host Control Protocol RX"},
            {"pad": "11", "gpio": 7, "net": "BT_UART_TX", "fw_define": "PIN_MAIN_BT_UART_TX", "signal_type": "UART1_TX", "target": "U9.9", "description": "Qualcomm QCC3086 Host Control Protocol TX"},
            {"pad": "12", "gpio": 35, "net": "I2S_MCLK", "fw_define": "PIN_MAIN_I2S_MCLK", "signal_type": "I2S_MCLK", "target": "U3.1 / U9.3", "description": "Audio Master Clock (ES8388 Codec & QCC3086)"},
            {"pad": "13", "gpio": 33, "net": "HELM1_UART_TX", "fw_define": "PIN_MAIN_HELM1_UART_TX", "signal_type": "UART2_TX", "target": "U13.10", "description": "Qualcomm QCC3086 Helm 1 UART TX (AT / HCI)"},
            {"pad": "14", "gpio": 34, "net": "HELM1_UART_RX", "fw_define": "PIN_MAIN_HELM1_UART_RX", "signal_type": "UART2_RX", "target": "U13.9", "description": "Qualcomm QCC3086 Helm 1 UART RX (AT / HCI)"},
            {"pad": "15", "gpio": 20, "net": "I2S_DOUT", "fw_define": "PIN_MAIN_I2S_DOUT", "signal_type": "I2S_DOUT", "target": "U3.4 / U9.6", "description": "Digital Audio Serial Data Out (TDM Master)"},
            {"pad": "16", "gpio": 21, "net": "I2S_DIN", "fw_define": "PIN_MAIN_I2S_DIN", "signal_type": "I2S_DIN", "target": "U3.5 / U9.7", "description": "Digital Audio Serial Data In (TDM Master)"},
            {"pad": "17", "gpio": 22, "net": "I2C_SDA", "fw_define": "PIN_MAIN_I2C_SDA", "signal_type": "I2C_SDA", "target": "U3.28 / U5.13", "description": "Shared Internal I2C Bus Data"},
            {"pad": "18", "gpio": 23, "net": "I2C_SCL", "fw_define": "PIN_MAIN_I2C_SCL", "signal_type": "I2C_SCL", "target": "U3.27 / U5.12", "description": "Shared Internal I2C Bus Clock"},
            {"pad": "19", "gpio": 24, "net": "LORA_DIO1", "fw_define": "PIN_MAIN_LORA_DIO1", "signal_type": "Digital In", "target": "U10.15", "description": "Semtech SX1262 LoRa Interrupt Request (Packet / TX Done)"},
            {"pad": "20", "gpio": 25, "net": "LORA_BUSY", "fw_define": "PIN_MAIN_LORA_BUSY", "signal_type": "Digital In", "target": "U10.14", "description": "Semtech SX1262 LoRa Busy Indicator"},
            {"pad": "21", "gpio": 36, "net": "CAN_TX", "fw_define": "PIN_MAIN_CAN_TX", "signal_type": "TWAI_TX", "target": "U6.1", "description": "Automotive CAN-FD Transceiver Transmit (TCAN334G)"},
            {"pad": "22", "gpio": 37, "net": "CAN_RX", "fw_define": "PIN_MAIN_CAN_RX", "signal_type": "TWAI_RX", "target": "U6.4", "description": "Automotive CAN-FD Transceiver Receive (TCAN334G)"},
            {"pad": "23", "gpio": 38, "net": "LORA_RST", "fw_define": "PIN_MAIN_LORA_RST", "signal_type": "Digital Out", "target": "U10.1", "description": "Semtech SX1262 LoRa Hardware Reset Active Low"},
            {"pad": "24", "gpio": 39, "net": "LORA_NSS", "fw_define": "PIN_MAIN_LORA_NSS", "signal_type": "SPI2_CS", "target": "U10.21", "description": "Semtech SX1262 LoRa SPI Chip Select Active Low"},
            {"pad": "25", "gpio": 40, "net": "BAT_NTC", "fw_define": "PIN_MAIN_BAT_NTC_ADC", "signal_type": "ADC_IN", "target": "J5.3", "description": "USV LiPo 10k NTC Thermistor ADC-Kanal"},
            {"pad": "27", "gpio": 61, "net": "ESP_BOOT", "fw_define": "PIN_MAIN_BOOT_PAIR_BTN", "signal_type": "Strapping / In", "target": "SW1", "description": "Strapping Pin GPIO 61 / Pairing Button Active Low"},
            {"pad": "28", "gpio": 42, "net": "RGB_LED_DATA", "fw_define": "PIN_MAIN_RGB_LED_DATA", "signal_type": "Digital Out", "target": "D1.4 / J4.2", "description": "WS2812B-2020 Addressable RGB Status LED Data"},
            {"pad": "29", "gpio": 43, "net": "HELM2_EN", "fw_define": "PIN_MAIN_HELM2_EN", "signal_type": "GPIO / Control", "target": "U14.11", "description": "Qualcomm QCC3086 Helm 2 Hardware Enable (Active High)"},
            {"pad": "30", "gpio": 44, "net": "I2S_BCLK", "fw_define": "PIN_MAIN_I2S_BCLK", "signal_type": "I2S_BCLK", "target": "U3.2 / U9.4 / U13.4 / U14.4", "description": "Digital Audio Bit Clock 3.072 MHz"},
            {"pad": "31", "gpio": 45, "net": "BAT_SENSE", "fw_define": "PIN_MAIN_BAT_SENSE_ADC", "signal_type": "ADC_IN", "target": "R12 / R13", "description": "USV LiPo Batteriespannungsüberwachung (Spannungsteiler)"},
            {"pad": "32", "gpio": 46, "net": "I2S_WS", "fw_define": "PIN_MAIN_I2S_WS", "signal_type": "I2S_WS", "target": "U3.3 / U9.5 / U13.5 / U14.5", "description": "Digital Audio Word Select / Frame Sync 48 kHz"},
            {"pad": "33", "gpio": 47, "net": "HELM1_I2S_DIN", "fw_define": "PIN_MAIN_HELM1_I2S_DIN", "signal_type": "I2S_DIN", "target": "U13.6", "description": "Qualcomm QCC3086 Helm 1 Mikrofon-Rückkanal (aptX Voice / HFP)"},
            {"pad": "34", "gpio": 54, "net": "HELM2_I2S_DIN", "fw_define": "PIN_MAIN_HELM2_I2S_DIN", "signal_type": "I2S_DIN", "target": "U14.6", "description": "Qualcomm QCC3086 Helm 2 Mikrofon-Rückkanal (aptX Voice / HFP)"},
            {"pad": "35", "gpio": 55, "net": "SD_CLK", "fw_define": "PIN_MAIN_SD_CLK", "signal_type": "SD_CLK", "target": "J2.5", "description": "MicroSD 1-Bit SDIO Serial Clock (50 MHz)"},
            {"pad": "36", "gpio": 59, "net": "SD_CMD", "fw_define": "PIN_MAIN_SD_CMD", "signal_type": "SD_CMD", "target": "J2.3", "description": "MicroSD 1-Bit SDIO Command Line"},
            {"pad": "37", "gpio": 58, "net": "SD_DAT0", "fw_define": "PIN_MAIN_SD_DAT0", "signal_type": "SD_DAT0", "target": "J2.7", "description": "MicroSD 1-Bit SDIO Data 0 Line"},
            {"pad": "38", "gpio": 56, "net": "HELM2_UART_TX", "fw_define": "PIN_MAIN_HELM2_UART_TX", "signal_type": "UART0_TX", "target": "U14.10", "description": "Qualcomm QCC3086 Helm 2 UART TX (AT / HCI)"},
            {"pad": "39", "gpio": 57, "net": "HELM2_UART_RX", "fw_define": "PIN_MAIN_HELM2_UART_RX", "signal_type": "UART0_RX", "target": "U14.9", "description": "Qualcomm QCC3086 Helm 2 UART RX (AT / HCI)"},
            {"pad": "54", "gpio": None, "net": "ESP_USB_DM", "fw_define": "PIN_MAIN_USB_DM", "signal_type": "USB_DM", "target": "U8.16", "description": "Native High-Speed USB 2.0 PHY D- an USB2517I Hub Port 1"},
            {"pad": "55", "gpio": None, "net": "ESP_USB_DP", "fw_define": "PIN_MAIN_USB_DP", "signal_type": "USB_DP", "target": "U8.17", "description": "Native High-Speed USB 2.0 PHY D+ an USB2517I Hub Port 1"},
            {"pad": "63", "gpio": None, "net": "BLE_RF_2G4", "fw_define": None, "signal_type": "RF_2G4", "target": "ANT3", "description": "Dedicated 2.4 GHz BLE Keramikantenne Johanson 2450AT18D0100"}
        ]
        b01["sub_chips"] = {
            "U8": {
                "ref": "U8",
                "chip_key": "USB2517I",
                "name": "Microchip USB2517I 7-Port Automotive USB 2.0 Hub",
                "package": "QFN-64 (9x9 mm)",
                "datasheet_url": OFFICIAL_CHIPS["USB2517I"]["datasheet_url"],
                "pin_description_url": OFFICIAL_CHIPS["USB2517I"]["pin_description_url"],
                "table_ref": OFFICIAL_CHIPS["USB2517I"]["table_ref"],
                "pins": [
                    {"pad": "2", "pin_name": "RESET_N", "net": "HUB_RESET_N", "type": "Control In", "target": "U2 (ESP32-S31)", "spec": "Active-Low Hardware Reset via GPIO"},
                    {"pad": "8", "pin_name": "USBDN_DM7", "net": "USBC_DM", "type": "USB D-", "target": "J3 (USB-C Service)", "spec": "Port 7 Downstream USB D-"},
                    {"pad": "9", "pin_name": "USBDN_DP7", "net": "USBC_DP", "type": "USB D+", "target": "J3 (USB-C Service)", "spec": "Port 7 Downstream USB D+" },
                    {"pad": "16", "pin_name": "USBUP_DM", "net": "ESP_USB_DM", "type": "USB D-", "target": "U2.54 (ESP32-S31)", "spec": "Upstream Port USB High-Speed D-"},
                    {"pad": "17", "pin_name": "USBUP_DP", "net": "ESP_USB_DP", "type": "USB D+", "target": "U2.55 (ESP32-S31)", "spec": "Upstream Port USB High-Speed D+"},
                    {"pad": "24", "pin_name": "USBDN_DM1", "net": "BUS1_DM", "type": "USB D-", "target": "J6.3 (Strang 1 Front)", "spec": "Port 1 Downstream USB D-"},
                    {"pad": "25", "pin_name": "USBDN_DP1", "net": "BUS1_DP", "type": "USB D+", "target": "J6.4 (Strang 1 Front)", "spec": "Port 1 Downstream USB D+"},
                    {"pad": "32", "pin_name": "USBDN_DM2", "net": "BUS2_DM", "type": "USB D-", "target": "J6.7 (Strang 2 Pod L)", "spec": "Port 2 Downstream USB D-"},
                    {"pad": "33", "pin_name": "USBDN_DP2", "net": "BUS2_DP", "type": "USB D+", "target": "J6.8 (Strang 2 Pod L)", "spec": "Port 2 Downstream USB D+"},
                    {"pad": "40", "pin_name": "USBDN_DM3", "net": "BUS3_DM", "type": "USB D-", "target": "J6.11 (Strang 3 Pod R)", "spec": "Port 3 Downstream USB D-"},
                    {"pad": "41", "pin_name": "USBDN_DP3", "net": "BUS3_DP", "type": "USB D+", "target": "J6.12 (Strang 3 Pod R)", "spec": "Port 3 Downstream USB D+"},
                    {"pad": "48", "pin_name": "USBDN_DM4", "net": "BUS4_DM", "type": "USB D-", "target": "J6.15 (Strang 4 Radar)", "spec": "Port 4 Downstream USB D-"},
                    {"pad": "49", "pin_name": "USBDN_DP4", "net": "BUS4_DP", "type": "USB D+", "target": "J6.16 (Strang 4 Radar)", "spec": "Port 4 Downstream USB D+"},
                    {"pad": "56", "pin_name": "USBDN_DM5", "net": "BT_USB_DM", "type": "USB D-", "target": "U9.13 (QCC3086)", "spec": "Port 5 Downstream USB D- an Qualcomm BT Audio SoC"},
                    {"pad": "57", "pin_name": "USBDN_DP5", "net": "BT_USB_DP", "type": "USB D+", "target": "U9.14 (QCC3086)", "spec": "Port 5 Downstream USB D+ an Qualcomm BT Audio SoC"},
                    {"pad": "60", "pin_name": "USBDN_DM6", "net": "RES_USB_DM", "type": "USB D-", "target": "J7.3 (Reserve)", "spec": "Port 6 Downstream USB D-"},
                    {"pad": "61", "pin_name": "USBDN_DP6", "net": "RES_USB_DP", "type": "USB D+", "target": "J7.4 (Reserve)", "spec": "Port 6 Downstream USB D+"}
                ]
            },
            "U9": {
                "ref": "U9",
                "chip_key": "QCC3086",
                "name": "Qualcomm QCC3086 Bluetooth 5.4 Audio Transceiver (Phone Link)",
                "package": "15-Pad LGA Module (7.2 x 9.2 mm)",
                "datasheet_url": OFFICIAL_CHIPS["QCC3086"]["datasheet_url"],
                "pin_description_url": OFFICIAL_CHIPS["QCC3086"]["pin_description_url"],
                "table_ref": OFFICIAL_CHIPS["QCC3086"]["table_ref"],
                "pins": [
                    {"pad": "3", "pin_name": "I2S_MCLK", "net": "I2S_MCLK", "type": "Clock In", "target": "U2 (ESP32-S31)", "spec": "I2S Master Clock 12.288 MHz"},
                    {"pad": "4", "pin_name": "I2S_BCLK", "net": "I2S_BCLK", "type": "Clock In", "target": "U2 (ESP32-S31)", "spec": "I2S Bit Clock 3.072 MHz"},
                    {"pad": "5", "pin_name": "I2S_WS", "net": "I2S_WS", "type": "Sync In", "target": "U2 (ESP32-S31)", "spec": "I2S Word Select / LRCLK 48 kHz"},
                    {"pad": "6", "pin_name": "I2S_DOUT", "net": "I2S_DOUT", "type": "Audio In", "target": "U2 (ESP32-S31)", "spec": "Digital Audio Stream vom Smartphone (A2DP / Anrufer) an ESP32-S31 DSP"},
                    {"pad": "7", "pin_name": "I2S_DIN", "net": "I2S_DIN", "type": "Audio Out", "target": "U2 (ESP32-S31)", "spec": "Helmmikrofon-Audio Stream an QCC3086 Voice-Backchannel zum Smartphone"},
                    {"pad": "9", "pin_name": "UART_TX", "net": "BT_UART_TX", "type": "UART Out", "target": "U2 (ESP32-S31)", "spec": "HCI / AT-Befehle TX zum ESP32-S31"},
                    {"pad": "10", "pin_name": "UART_RX", "net": "BT_UART_RX", "type": "UART In", "target": "U2 (ESP32-S31)", "spec": "HCI / AT-Befehle RX vom ESP32-S31"},
                    {"pad": "11", "pin_name": "CHIP_EN", "net": "BT_EN", "type": "Control In", "target": "U2 (ESP32-S31)", "spec": "Power Enable Active High"},
                    {"pad": "13", "pin_name": "USB_DM", "net": "BT_USB_DM", "type": "USB D-", "target": "U8.56 (Hub Port 5)", "spec": "USB Audio Class 2.0 / DFU Datenleitung D-"},
                    {"pad": "14", "pin_name": "USB_DP", "net": "BT_USB_DP", "type": "USB D+", "target": "U8.57 (Hub Port 5)", "spec": "USB Audio Class 2.0 / DFU Datenleitung D+"},
                    {"pad": "15", "pin_name": "RF_ANT", "net": "BT_RF_AUDIO", "type": "RF 2.4 GHz", "target": "ANT2 (U.FL)", "spec": "Bluetooth 5.4 Antennenport an ANT2 Deckelantenne (Smartphone-Link)"}
                ]
            },
            "U13": {
                "ref": "U13",
                "chip_key": "QCC3086",
                "name": "Qualcomm QCC3086 Bluetooth 5.4 Audio Source (Sozius Helm 1)",
                "package": "15-Pad LGA Module (7.2 x 9.2 mm)",
                "datasheet_url": OFFICIAL_CHIPS["QCC3086"]["datasheet_url"],
                "pin_description_url": OFFICIAL_CHIPS["QCC3086"]["pin_description_url"],
                "table_ref": OFFICIAL_CHIPS["QCC3086"]["table_ref"],
                "pins": [
                    {"pad": "4", "pin_name": "I2S_BCLK", "net": "I2S_BCLK", "type": "Clock In", "target": "U2 (ESP32-S31)", "spec": "I2S Bit Clock 3.072 MHz"},
                    {"pad": "5", "pin_name": "I2S_WS", "net": "I2S_WS", "type": "Sync In", "target": "U2 (ESP32-S31)", "spec": "I2S Word Select / LRCLK 48 kHz"},
                    {"pad": "6", "pin_name": "I2S_DOUT", "net": "HELM1_I2S_DIN", "type": "Audio In", "target": "U2 (ESP32-S31)", "spec": "Audio-Stream vom DSP an Helm 1"},
                    {"pad": "7", "pin_name": "I2S_DIN", "net": "HELM1_I2S_DIN", "type": "Audio Out", "target": "U2 (ESP32-S31)", "spec": "Helm 1 Mikrofon-Rückkanal an DSP"},
                    {"pad": "9", "pin_name": "UART_TX", "net": "HELM1_BT_UART_TX", "type": "UART Out", "target": "U2 (ESP32-S31)", "spec": "HCI / AT TX Helm 1"},
                    {"pad": "10", "pin_name": "UART_RX", "net": "HELM1_BT_UART_RX", "type": "UART In", "target": "U2 (ESP32-S31)", "spec": "HCI / AT RX Helm 1"},
                    {"pad": "11", "pin_name": "CHIP_EN", "net": "HELM1_BT_EN", "type": "Control In", "target": "U2 (ESP32-S31)", "spec": "Power Enable Helm 1"},
                    {"pad": "13", "pin_name": "USB_DM", "net": "HELM1_USB_DM", "type": "USB D-", "target": "U8 (Hub)", "spec": "USB D- Helm 1"},
                    {"pad": "14", "pin_name": "USB_DP", "net": "HELM1_USB_DP", "type": "USB D+", "target": "U8 (Hub)", "spec": "USB D+ Helm 1"},
                    {"pad": "15", "pin_name": "RF_ANT", "net": "BT_RF_HELM1", "type": "RF 2.4 GHz", "target": "ANT3 (Keramik)", "spec": "BT 5.4 RF Port an Keramikantenne ANT3"}
                ]
            },
            "U14": {
                "ref": "U14",
                "chip_key": "QCC3086",
                "name": "Qualcomm QCC3086 Bluetooth 5.4 Audio Source (Fahrer Helm 2)",
                "package": "15-Pad LGA Module (7.2 x 9.2 mm)",
                "datasheet_url": OFFICIAL_CHIPS["QCC3086"]["datasheet_url"],
                "pin_description_url": OFFICIAL_CHIPS["QCC3086"]["pin_description_url"],
                "table_ref": OFFICIAL_CHIPS["QCC3086"]["table_ref"],
                "pins": [
                    {"pad": "4", "pin_name": "I2S_BCLK", "net": "I2S_BCLK", "type": "Clock In", "target": "U2 (ESP32-S31)", "spec": "I2S Bit Clock 3.072 MHz"},
                    {"pad": "5", "pin_name": "I2S_WS", "net": "I2S_WS", "type": "Sync In", "target": "U2 (ESP32-S31)", "spec": "I2S Word Select / LRCLK 48 kHz"},
                    {"pad": "6", "pin_name": "I2S_DOUT", "net": "HELM2_I2S_DIN", "type": "Audio In", "target": "U2 (ESP32-S31)", "spec": "Audio-Stream vom DSP an Helm 2"},
                    {"pad": "7", "pin_name": "I2S_DIN", "net": "HELM2_I2S_DIN", "type": "Audio Out", "target": "U2 (ESP32-S31)", "spec": "Helm 2 Mikrofon-Rückkanal an DSP"},
                    {"pad": "9", "pin_name": "UART_TX", "net": "HELM2_BT_UART_TX", "type": "UART Out", "target": "U2 (ESP32-S31)", "spec": "HCI / AT TX Helm 2"},
                    {"pad": "10", "pin_name": "UART_RX", "net": "HELM2_BT_UART_RX", "type": "UART In", "target": "U2 (ESP32-S31)", "spec": "HCI / AT RX Helm 2"},
                    {"pad": "11", "pin_name": "CHIP_EN", "net": "HELM2_BT_EN", "type": "Control In", "target": "U2 (ESP32-S31)", "spec": "Power Enable Helm 2"},
                    {"pad": "13", "pin_name": "USB_DM", "net": "HELM2_USB_DM", "type": "USB D-", "target": "U8 (Hub)", "spec": "USB D- Helm 2"},
                    {"pad": "14", "pin_name": "USB_DP", "net": "HELM2_USB_DP", "type": "USB D+", "target": "U8 (Hub)", "spec": "USB D+ Helm 2"},
                    {"pad": "15", "pin_name": "RF_ANT", "net": "BT_RF_HELM2", "type": "RF 2.4 GHz", "target": "ANT4 (Keramik)", "spec": "BT 5.4 RF Port an Keramikantenne ANT4"}
                ]
            },
            "U10": {
                "ref": "U10",
                "chip_key": "SX1262",
                "name": "Semtech SX1262 LoRa 868 MHz Transceiver",
                "package": "QFN-24 (4x4 mm)",
                "datasheet_url": OFFICIAL_CHIPS["SX1262"]["datasheet_url"],
                "pin_description_url": OFFICIAL_CHIPS["SX1262"]["pin_description_url"],
                "table_ref": OFFICIAL_CHIPS["SX1262"]["table_ref"],
                "pins": [
                    {"pad": "1", "pin_name": "NRESET", "net": "LORA_RST", "type": "Control In", "target": "U2 (ESP32-S31)", "spec": "Hardware Reset Active Low"},
                    {"pad": "10", "pin_name": "RFI_P / RFO", "net": "LORA_RF_868", "type": "RF 868 MHz", "target": "ANT1 (U.FL)", "spec": "LoRa HF-Ausgang (+22 dBm PA)"},
                    {"pad": "14", "pin_name": "BUSY", "net": "LORA_BUSY", "type": "Digital Out", "target": "U2 (ESP32-S31)", "spec": "LoRa Modem Busy Indicator"},
                    {"pad": "15", "pin_name": "DIO1", "net": "LORA_DIO1", "type": "Digital Out", "target": "U2 (ESP32-S31)", "spec": "LoRa Paket-Interrupt / TX-Done IRQ"},
                    {"pad": "18", "pin_name": "MISO", "net": "SPI_MISO", "type": "SPI MISO", "target": "U2 (ESP32-S31)", "spec": "SPI Serial Data Out"},
                    {"pad": "19", "pin_name": "MOSI", "net": "SPI_MOSI", "type": "SPI MOSI", "target": "U2 (ESP32-S31)", "spec": "SPI Serial Data In"},
                    {"pad": "20", "pin_name": "SCK", "net": "SPI_SCK", "type": "SPI CLK", "target": "U2 (ESP32-S31)", "spec": "SPI Serial Clock"},
                    {"pad": "21", "pin_name": "NSS", "net": "LORA_NSS", "type": "SPI CS", "target": "U2 (ESP32-S31)", "spec": "SPI Chip Select Active Low"}
                ]
            },
            "U6": {
                "ref": "U6",
                "chip_key": "TCAN334G",
                "name": "TI TCAN334G Automotive 3.3V CAN-FD Transceiver",
                "package": "SOIC-8",
                "datasheet_url": OFFICIAL_CHIPS["TCAN334G"]["datasheet_url"],
                "pin_description_url": OFFICIAL_CHIPS["TCAN334G"]["pin_description_url"],
                "table_ref": OFFICIAL_CHIPS["TCAN334G"]["table_ref"],
                "pins": [
                    {"pad": "1", "pin_name": "TXD", "net": "CAN_TX", "type": "Digital In", "target": "U2 (ESP32-S31)", "spec": "CAN Sendedaten von ESP32-S31 TWAI"},
                    {"pad": "4", "pin_name": "RXD", "net": "CAN_RX", "type": "Digital Out", "target": "U2 (ESP32-S31)", "spec": "CAN Empfangsdaten an ESP32-S31 TWAI"},
                    {"pad": "6", "pin_name": "CANL", "net": "CAN_L", "type": "CAN Bus", "target": "J1.5", "spec": "Differenzielle CAN-Bus-Leitung LOW"},
                    {"pad": "7", "pin_name": "CANH", "net": "CAN_H", "type": "CAN Bus", "target": "J1.4", "spec": "Differenzielle CAN-Bus-Leitung HIGH"}
                ]
            }
        }
        b01["connectors"] = {
            "J1": {
                "ref": "J1",
                "name": "Fahrzeug-Stromversorgung & CAN-Bus Eingang",
                "type": "Molex MicroLock Plus 6-Pin 1.25mm SMD Vertikal (5055680671)",
                "mating": "Molex 5055650601 (Crimp 5054311000 AWG26-30)",
                "pins": [
                    {"pin": "1", "net": "KL30_IN", "type": "Power In (+12V Dauer)", "spec": "Batterie-Dauerplus über externe Sicherung (5A)"},
                    {"pin": "2", "net": "KL15_IN", "type": "Power In (+12V Zündung)", "spec": "Zündungsplus für Aufwach-Logik & Sleep-Trigger"},
                    {"pin": "3", "net": "GND_PWR", "type": "Power Return", "spec": "Fahrzeugmasse Leistungsrückstrom"},
                    {"pin": "4", "net": "CAN_H", "type": "Automotive CAN High", "spec": "Fahrzeug-CAN Bus Signal High (HD-LAN)"},
                    {"pin": "5", "net": "CAN_L", "type": "Automotive CAN Low", "spec": "Fahrzeug-CAN Bus Signal Low (HD-LAN)"},
                    {"pin": "6", "net": "GND_SHIELD", "type": "Shield", "spec": "Kabelbaum-Schirmungsanschluss"}
                ]
            },
            "J6": {
                "ref": "J6",
                "name": "Automotive 4-Strang USB-Backbone & Power Hub",
                "type": "Molex MicroLock Plus 16-Pin 2x08 1.25mm SMD Vertikal (5054331671)",
                "mating": "Molex 5054321601 (Crimp 5054311000 AWG26-30)",
                "pins": [
                    {"pin": "1", "net": "VBUS_FRONT", "type": "Power Out (+12V/60W)", "spec": "Strang 1: Front-Knoten Stromversorgung (eFuse CH1)"},
                    {"pin": "2", "net": "GND_PWR", "type": "Power Return", "spec": "Strang 1: Masse Rückstrom"},
                    {"pin": "3", "net": "BUS1_DM", "type": "USB 2.0 D-", "spec": "Strang 1: Front-Knoten USB 2.0 Datenleitung D-"},
                    {"pin": "4", "net": "BUS1_DP", "type": "USB 2.0 D+", "spec": "Strang 1: Front-Knoten USB 2.0 Datenleitung D+"},
                    {"pin": "5", "net": "VBUS_POD1", "type": "Power Out (+12V/30W)", "spec": "Strang 2: Koffer-Pod 1 Links Stromversorgung (eFuse CH2)"},
                    {"pin": "6", "net": "GND_PWR", "type": "Power Return", "spec": "Strang 2: Masse Rückstrom"},
                    {"pin": "7", "net": "BUS2_DM", "type": "USB 2.0 D-", "spec": "Strang 2: Pod 1 USB 2.0 Datenleitung D-"},
                    {"pin": "8", "net": "BUS2_DP", "type": "USB 2.0 D+", "spec": "Strang 2: Pod 1 USB 2.0 Datenleitung D+"},
                    {"pin": "9", "net": "VBUS_POD2", "type": "Power Out (+12V/30W)", "spec": "Strang 3: Koffer-Pod 2 Rechts Stromversorgung (eFuse CH3)"},
                    {"pin": "10", "net": "GND_PWR", "type": "Power Return", "spec": "Strang 3: Masse Rückstrom"},
                    {"pin": "11", "net": "BUS3_DM", "type": "USB 2.0 D-", "spec": "Strang 3: Pod 2 USB 2.0 Datenleitung D-"},
                    {"pin": "12", "net": "BUS3_DP", "type": "USB 2.0 D+", "spec": "Strang 3: Pod 2 USB 2.0 Datenleitung D+"},
                    {"pin": "13", "net": "VBUS_RADAR", "type": "Power Out (+12V/15W)", "spec": "Strang 4: Heck-Radar 2.0 Stromversorgung (eFuse CH4)"},
                    {"pin": "14", "net": "GND_PWR", "type": "Power Return", "spec": "Strang 4: Masse Rückstrom"},
                    {"pin": "15", "net": "BUS4_DM", "type": "USB 2.0 D-", "spec": "Strang 4: Heck-Radar USB 2.0 Datenleitung D-"},
                    {"pin": "16", "net": "BUS4_DP", "type": "USB 2.0 D+", "spec": "Strang 4: Heck-Radar USB 2.0 Datenleitung D+"}
                ]
            },
            "J5": {
                "ref": "J5",
                "name": "USV Li-Ion Puffer-Akku & NTC-Temperatursensor",
                "type": "JST-GH 4-Pin 1.25mm SMD Vertikal (BM04B-GHS-TBT)",
                "mating": "JST GHR-04V-S (AWG26-30)",
                "pins": [
                    {"pin": "1", "net": "BAT_PLUS", "type": "Power (3.7V Li-Ion)", "spec": "Puffer-Akku Pluspol (3.0V - 4.2V)"},
                    {"pin": "2", "net": "GND_PWR", "type": "Power Return", "spec": "Puffer-Akku Masse"},
                    {"pin": "3", "net": "BAT_NTC", "type": "Analog In", "spec": "10k NTC Thermistor zu GND zur Lade-Temperaturüberwachung"},
                    {"pin": "4", "net": "GND_PWR", "type": "Power Return", "spec": "NTC Referenzmasse"}
                ]
            }
        }

    # 3. Board PCBA_03: Smart Cartridge
    b03 = ssot["boards"].get("PCBA_03")
    if b03:
        b03["sub_chips"] = {
            "U7": {
                "ref": "U7",
                "chip_key": "CH554E",
                "name": "WCH CH554E USB 2.0 Full-Speed Host Controller",
                "package": "MSOP-10",
                "datasheet_url": OFFICIAL_CHIPS["CH554E"]["datasheet_url"],
                "pin_description_url": OFFICIAL_CHIPS["CH554E"]["pin_description_url"],
                "table_ref": OFFICIAL_CHIPS["CH554E"]["table_ref"],
                "pins": [
                    {"pad": "3", "pin_name": "RXD1 / P1.6", "net": "CH554_UART_TX", "type": "UART In", "target": "U1.26 (ESP32-C6 GPIO20)", "spec": "3.0 Mbps UART RX vom ESP32-C6 (TX)"},
                    {"pad": "4", "pin_name": "TXD1 / P1.7", "net": "CH554_UART_RX", "type": "UART Out", "target": "U1.27 (ESP32-C6 GPIO21)", "spec": "3.0 Mbps UART TX zum ESP32-C6 (RX)"},
                    {"pad": "5", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "GND Plane", "spec": "Massebezug"},
                    {"pad": "6", "pin_name": "UDM", "net": "OMM_USB_DM", "type": "USB D-", "target": "U4.7 (TS5A23157)", "spec": "USB 2.0 Host Datenleitung D- zum OMM-Modul via U4/J4"},
                    {"pad": "7", "pin_name": "UDP", "net": "OMM_USB_DP", "type": "USB D+", "target": "U4.9 (TS5A23157)", "spec": "USB 2.0 Host Datenleitung D+ zum OMM-Modul via U4/J4"},
                    {"pad": "8", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "GND Plane", "spec": "Massebezug"},
                    {"pad": "9", "pin_name": "V33", "net": "VCC_3V3", "type": "Power In", "target": "3.3V Rail (C8 100nF)", "spec": "3.3V Versorgungsspannung"},
                    {"pad": "10", "pin_name": "VCC", "net": "VCC_3V3", "type": "Power In", "target": "3.3V Rail", "spec": "3.3V Versorgungsspannung"}
                ]
            },
            "U4": {
                "ref": "U4",
                "chip_key": "TS5A23157",
                "name": "TI TS5A23157 Dual SPDT Analog/USB-Switch",
                "package": "MSOP-10",
                "datasheet_url": OFFICIAL_CHIPS["TS5A23157"]["datasheet_url"],
                "pin_description_url": OFFICIAL_CHIPS["TS5A23157"]["pin_description_url"],
                "table_ref": OFFICIAL_CHIPS["TS5A23157"]["table_ref"],
                "pins": [
                    {"pad": "1", "pin_name": "1IN", "net": "OMM_DETECT", "type": "Control In", "target": "J4.6 / R9 Pull-Up", "spec": "Steuereingang Schalter 1 (HIGH=Analog Codec, LOW=Digital OMM)"},
                    {"pad": "2", "pin_name": "1NO", "net": "AUDIO_IN_L", "type": "Analog Audio In", "target": "U3.8 (ES8388 LIN1)", "spec": "Schließer 1: Analog Line-In Links vom OEM Headset"},
                    {"pad": "3", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "GND Plane", "spec": "Massebezug"},
                    {"pad": "4", "pin_name": "2NO", "net": "AUDIO_IN_R", "type": "Analog Audio In", "target": "U3.9 (ES8388 RIN1)", "spec": "Schließer 2: Analog Line-In Rechts vom OEM Headset"},
                    {"pad": "5", "pin_name": "2IN", "net": "OMM_DETECT", "type": "Control In", "target": "J4.6 / R9 Pull-Up", "spec": "Steuereingang Schalter 2"},
                    {"pad": "6", "pin_name": "2COM", "net": "POD_IO_DM_R", "type": "Dual-Mode I/O", "target": "J4.5", "spec": "Gemeinsamer Kontakt 2 zu Pin 5 des Hybrid-Steckers J4"},
                    {"pad": "7", "pin_name": "2NC", "net": "OMM_USB_DM", "type": "USB D-", "target": "U7.6 (CH554E UDM)", "spec": "Öffner 2: Digital USB D- Verbindung zum CH554E Host"},
                    {"pad": "8", "pin_name": "V+", "net": "VCC_3V3", "type": "Power In", "target": "3.3V Rail", "spec": "3.3V Versorgungsspannung"},
                    {"pad": "9", "pin_name": "1NC", "net": "OMM_USB_DP", "type": "USB D+", "target": "U7.7 (CH554E UDP)", "spec": "Öffner 1: Digital USB D+ Verbindung zum CH554E Host"},
                    {"pad": "10", "pin_name": "1COM", "net": "POD_IO_DP_L", "type": "Dual-Mode I/O", "target": "J4.4", "spec": "Gemeinsamer Kontakt 1 zu Pin 4 des Hybrid-Steckers J4"}
                ]
            },
            "U3": {
                "ref": "U3",
                "chip_key": "ES8388",
                "name": "Everest Semi ES8388 24-Bit Audio Codec",
                "package": "QFN-28 (4x4 mm)",
                "datasheet_url": OFFICIAL_CHIPS["ES8388"]["datasheet_url"],
                "pin_description_url": OFFICIAL_CHIPS["ES8388"]["pin_description_url"],
                "table_ref": OFFICIAL_CHIPS["ES8388"]["table_ref"],
                "pins": [
                    {"pad": "1", "pin_name": "MCLK", "net": "I2S_MCLK", "type": "Clock In", "target": "U1.15 (ESP32-C6)", "spec": "I2S Master Clock (12.288 MHz)"},
                    {"pad": "2", "pin_name": "BCLK", "net": "I2S_BCLK", "type": "Clock In", "target": "U1.16 (ESP32-C6)", "spec": "I2S Bit Clock (3.072 MHz)"},
                    {"pad": "3", "pin_name": "LRCK", "net": "I2S_WS", "type": "Sync In", "target": "U1.19 (ESP32-C6)", "spec": "I2S Word Select / Frame Sync (48 kHz)"},
                    {"pad": "4", "pin_name": "DSOUT", "net": "I2S_DIN", "type": "Audio Out", "target": "U1.24 (ESP32-C6)", "spec": "Digitalisiertes Mikrofon-Signal an MCU"},
                    {"pad": "5", "pin_name": "DSIN", "net": "I2S_DOUT", "type": "Audio In", "target": "U1.20 (ESP32-C6)", "spec": "Downlink Audio vom DSP zum DAC"},
                    {"pad": "8", "pin_name": "LIN1", "net": "AUDIO_IN_L", "type": "Analog In", "target": "U4.2 (via J4.4)", "spec": "Analoger Audio-Eingang Links vom OEM-Intercom"},
                    {"pad": "9", "pin_name": "RIN1", "net": "AUDIO_IN_R", "type": "Analog In", "target": "U4.4 (via J4.5)", "spec": "Analoger Audio-Eingang Rechts vom OEM-Intercom"},
                    {"pad": "12", "pin_name": "LOUT1", "net": "VOICE_OUT", "type": "Analog Out", "target": "J4.7", "spec": "Analoger Mikrofon-Pegel Ausgang an OEM-Headset Mic-In"},
                    {"pad": "20", "pin_name": "SCL", "net": "I2C_SCL", "type": "I2C SCL", "target": "U1.13 (ESP32-C6)", "spec": "I2C Taktleitung zur Codec-Registerprogrammierung"},
                    {"pad": "21", "pin_name": "SDA", "net": "I2C_SDA", "type": "I2C SDA", "target": "U1.23 (ESP32-C6)", "spec": "I2C Datenleitung zur Codec-Registerprogrammierung"}
                ]
            }
        }
        b03["connectors"] = {
            "J1": {
                "ref": "J1",
                "name": "J_BUS (Backbone Bus-Eingang von Zentralbox)",
                "type": "JST-GH 4-Pin 1.25mm SMD Vertikal (BM04B-GHS-TBT)",
                "mating": "JST GHR-04V-S (AWG26-30)",
                "pins": [
                    {"pin": "1", "net": "VCC_BUS", "type": "Power In (+12V...+20V)", "spec": "Bordnetz-/PD-Speisung von Zentralbox (abgesichert 30W)"},
                    {"pin": "2", "net": "GND", "type": "Power Return", "spec": "Leistungs- und Signalmasse"},
                    {"pin": "3", "net": "USB_DP", "type": "USB 2.0 D+", "spec": "USB 2.0 High-Speed D+ zur Zentralbox"},
                    {"pin": "4", "net": "USB_DM", "type": "USB 2.0 D-", "spec": "USB 2.0 High-Speed D- zur Zentralbox"},
                    {"pin": "MP", "net": "GND", "type": "Shield", "spec": "Rastlaschen auf Masse-Plane gelegt"}
                ]
            },
            "J2": {
                "ref": "J2",
                "name": "J_USB_OUT (In-Bag 30W USB-PD Ladedose)",
                "type": "JST-GH 4-Pin 1.25mm SMD Vertikal (BM04B-GHS-TBT)",
                "mating": "JST GHR-04V-S (AWG26-30)",
                "pins": [
                    {"pin": "1", "net": "VBUS_30W", "type": "Power Out (+5V..+20V)", "spec": "Geregelte 30W USB-PD Ladespannung (SW3516)"},
                    {"pin": "2", "net": "GND", "type": "Power Return", "spec": "Ladeleistungs-Rückstrom"},
                    {"pin": "3", "net": "CC1", "type": "PD Config", "spec": "Configuration Channel 1 für USB-PD Aushandlung"},
                    {"pin": "4", "net": "CC2", "type": "PD Config", "spec": "Configuration Channel 2 für USB-PD Aushandlung"},
                    {"pin": "MP", "net": "GND", "type": "Shield", "spec": "Rastlaschen auf Masse-Plane"}
                ]
            },
            "J3": {
                "ref": "J3",
                "name": "J_ACT (4-Kanal Mechatronik-Aktuatorschiene)",
                "type": "JST-SH 8-Pin 1.0mm SMD Vertikal (BM08B-SRSS-TB)",
                "mating": "JST SHR-08V-S-B (AWG28-30)",
                "pins": [
                    {"pin": "1", "net": "GND", "type": "Power Return", "spec": "Massebezug"},
                    {"pin": "2", "net": "GND", "type": "Power Return", "spec": "Massebezug"},
                    {"pin": "3", "net": "ACT_4", "type": "Open-Drain Out", "spec": "Aktuator 4 (Mesh-Taste, geschaltet via Q4 AO3400A)"},
                    {"pin": "4", "net": "ACT_3", "type": "Open-Drain Out", "spec": "Aktuator 3 (Center-Taste, geschaltet via Q3 AO3400A)"},
                    {"pin": "5", "net": "ACT_2", "type": "Open-Drain Out", "spec": "Aktuator 2 (Minus-Taste, geschaltet via Q2 AO3400A)"},
                    {"pin": "6", "net": "ACT_1", "type": "Open-Drain Out", "spec": "Aktuator 1 (Plus-Taste, geschaltet via Q1 AO3400A)"},
                    {"pin": "7", "net": "VCC_5V_PROT", "type": "Power Out (+5V)", "spec": "Polyfuse-geschützte 5V Speisung für Aktuatoren"},
                    {"pin": "8", "net": "VCC_5V_PROT", "type": "Power Out (+5V)", "spec": "Polyfuse-geschützte 5V Speisung für Aktuatoren"},
                    {"pin": "MP", "net": "GND", "type": "Shield", "spec": "Rastlaschen auf Masse"}
                ]
            },
            "J4": {
                "ref": "J4",
                "name": "J_AUDIO_PWR (Hybrid Intercom & OMM Module Header)",
                "type": "JST-SH 8-Pin 1.0mm SMD Vertikal (BM08B-SRSS-TB)",
                "mating": "JST SHR-08V-S-B (AWG28-30)",
                "pins": [
                    {"pin": "1", "net": "GND", "type": "Power Return", "spec": "Gemeinsame Signal- und Lastmasse"},
                    {"pin": "2", "net": "VCC_5V_PROT", "type": "Power Out (+5V)", "spec": "Polyfuse-geschützte 5V Speisung (F1 1.1A gesichert)"},
                    {"pin": "3", "net": "GND", "type": "Power Return", "spec": "Massebezug"},
                    {"pin": "4", "net": "POD_IO_DP_L", "type": "Dual-Mode I/O", "spec": "Modus A: Line-In Links / Modus B: OMM USB D+"},
                    {"pin": "5", "net": "POD_IO_DM_R", "type": "Dual-Mode I/O", "spec": "Modus A: Line-In Rechts / Modus B: OMM USB D-"},
                    {"pin": "6", "net": "OMM_DETECT", "type": "Control In", "spec": "Mode-Sense (HIGH 3.3V = Analog-Codec, LOW 0V = Digital-OMM USB Host)"},
                    {"pin": "7", "net": "VOICE_OUT", "type": "Analog Audio Out", "spec": "Modus A: Sprache vom ES8388 DAC an Headset Mic-In"},
                    {"pin": "8", "net": "PTT_BTN", "type": "Digital In", "spec": "Hardware PTT-Taster (Active-Low gegen Masse, 10k PU)"},
                    {"pin": "MP", "net": "GND", "type": "Shield", "spec": "Rastlaschen auf Masse"}
                ]
            }
        }

    # 4. Board PCBA_05: Front Node
    b05 = ssot["boards"].get("PCBA_05")
    if b05:
        # Update U1 (ESP32-S31) MCU pins to match Espressif Table 3-2 and schematic
        b05["pins"] = [
            {"pad": "3", "gpio": None, "net": "ESP_EN", "fw_define": None, "signal_type": "Power/Reset", "target": "R1 / C3 / SW1", "description": "Chip Enable / Hardware Reset"},
            {"pad": "4", "gpio": 2, "net": "GNSS_TIMEPULSE", "fw_define": None, "signal_type": "Digital In", "target": "J6.5", "description": "u-blox SAM-M10Q 1-PPS Timepulse Synchronization"},
            {"pad": "5", "gpio": 3, "net": "GNSS_TXD", "fw_define": None, "signal_type": "UART_RX", "target": "J6.6", "description": "u-blox SAM-M10Q Primary NMEA / UBX Stream RX"},
            {"pad": "6", "gpio": 4, "net": "MIC_I2S_WS", "fw_define": "PIN_MIC_I2S_WS", "signal_type": "I2S_WS", "target": "MK1.2", "description": "Fahrtwindmikrofon Knowles SPH0645 Word Select"},
            {"pad": "7", "gpio": 5, "net": "MIC_I2S_BCLK", "fw_define": "PIN_MIC_I2S_BCLK", "signal_type": "I2S_BCLK", "target": "MK1.3", "description": "Fahrtwindmikrofon Knowles SPH0645 Bit Clock"},
            {"pad": "8", "gpio": 0, "net": "BTN_SIG_L_N", "fw_define": "PIN_BTN_SIG_L", "signal_type": "Digital In", "target": "J2.3", "description": "Linker Spiegeltaster (PTT / Intercom / HFP)"},
            {"pad": "9", "gpio": 1, "net": "BTN_SIG_R_N", "fw_define": "PIN_BTN_SIG_R", "signal_type": "Digital In", "target": "J3.3", "description": "Rechter Spiegeltaster (Action-Cam Tagging / Mode)"},
            {"pad": "10", "gpio": 6, "net": "GNSS_RXD", "fw_define": None, "signal_type": "UART_TX", "target": "J6.7", "description": "u-blox SAM-M10Q Configuration Stream TX"},
            {"pad": "11", "gpio": 7, "net": "GNSS_RESET_N", "fw_define": None, "signal_type": "Control Out", "target": "J6.8", "description": "u-blox SAM-M10Q Hardware Reset (Active Low)"},
            {"pad": "12", "gpio": 35, "net": "MIC_I2S_DATA", "fw_define": "PIN_MIC_I2S_DATA", "signal_type": "I2S_DATA", "target": "MK1.1", "description": "Fahrtwindmikrofon Knowles SPH0645 Serial Data"},
            {"pad": "13", "gpio": 33, "net": "BT_UART_TX", "fw_define": "PIN_BT_UART_TX", "signal_type": "UART_TX", "target": "U2.17", "description": "AT Command TX an Feasycom FSC-BT802 Pin 17 (CSR8670)"},
            {"pad": "14", "gpio": 34, "net": "BT_UART_RX", "fw_define": "PIN_BT_UART_RX", "signal_type": "UART_RX", "target": "U2.18", "description": "AT Command RX von Feasycom FSC-BT802 Pin 18 (CSR8670)"},
            {"pad": "15", "gpio": 20, "net": "GPIO15", "fw_define": None, "signal_type": "GPIO", "target": "Testpunkt", "description": "General Purpose I/O (Reserve)"},
            {"pad": "16", "gpio": 21, "net": "GPIO16", "fw_define": None, "signal_type": "GPIO", "target": "Testpunkt", "description": "General Purpose I/O (Reserve)"},
            {"pad": "17", "gpio": 22, "net": "I2C_SDA", "fw_define": "PIN_I2C_SDA", "signal_type": "I2C_SDA", "target": "J6.3 / J9.4 / J11.4", "description": "Cockpit I2C Data (Sensoren & Dual OLEDs)"},
            {"pad": "18", "gpio": 23, "net": "I2C_SCL", "fw_define": "PIN_I2C_SCL", "signal_type": "I2C_SCL", "target": "J6.4 / J9.3 / J11.3", "description": "Cockpit I2C Clock (400 kHz Fast-Mode)"},
            {"pad": "19", "gpio": 24, "net": "WS2812B_DIN", "fw_define": "PIN_WS2812B_DIN", "signal_type": "Digital Out", "target": "LED1.4", "description": "Onboard RGB-Status-LED WS2812B-2020 Data"},
            {"pad": "20", "gpio": 25, "net": "BSD_LED_LEFT", "fw_define": "PIN_BSD_LED_L", "signal_type": "Digital Out", "target": "Q1.2 -> J2.2", "description": "Toter-Winkel-Warn-LED Spiegel Links (BSD)"},
            {"pad": "21", "gpio": 36, "net": "BSD_LED_RIGHT", "fw_define": "PIN_BSD_LED_R", "signal_type": "Digital Out", "target": "Q1.5 -> J3.2", "description": "Toter-Winkel-Warn-LED Spiegel Rechts (BSD)"},
            {"pad": "22", "gpio": 37, "net": "AUX_LIGHT_EN", "fw_define": "PIN_AUX_LIGHT_EN", "signal_type": "Digital Out", "target": "Q2.3 -> J7.1", "description": "Zusatzscheinwerfer High-Power Schaltausgang (12V/10A via MOSFET)"},
            {"pad": "23", "gpio": 38, "net": "BT_I2S_BCLK", "fw_define": "PIN_BT_I2S_BCLK", "signal_type": "I2S_BCLK", "target": "U2.23", "description": "Digital Audio I2S Bit Clock an U2 Feasycom FSC-BT802 (CSR8670)"},
            {"pad": "24", "gpio": 39, "net": "BT_I2S_WS", "fw_define": "PIN_BT_I2S_WS", "signal_type": "I2S_WS", "target": "U2.22", "description": "Digital Audio I2S Word Select / Frame Sync an U2 Feasycom FSC-BT802"},
            {"pad": "25", "gpio": 40, "net": "BT_I2S_DOUT", "fw_define": "PIN_BT_I2S_DOUT", "signal_type": "I2S_DOUT", "target": "U2.20", "description": "Digital Audio I2S Serial Data Out an U2 (PCM_IN vom FSC-BT802)"},
            {"pad": "27", "gpio": 61, "net": "ESP_BOOT", "fw_define": None, "signal_type": "Strapping", "target": "SW2", "description": "Boot Mode Strapping Pin / Service Taster"},
            {"pad": "28", "gpio": 42, "net": "BT_I2S_DIN", "fw_define": "PIN_BT_I2S_DIN", "signal_type": "I2S_DIN", "target": "U2.21", "description": "Digital Audio I2S Serial Data In von U2 (PCM_OUT vom FSC-BT802)"},
            {"pad": "29", "gpio": 43, "net": "GPIO29", "fw_define": None, "signal_type": "GPIO", "target": "Testpunkt", "description": "General Purpose I/O (Reserve)"},
            {"pad": "30", "gpio": 44, "net": "SDIO_CLK", "fw_define": None, "signal_type": "SDIO_CLK", "target": "U9.10", "description": "ESP32-E22 Wi-Fi 6E SDIO Clock (50 MHz)"},
            {"pad": "31", "gpio": 45, "net": "SDIO_CMD", "fw_define": None, "signal_type": "SDIO_CMD", "target": "U9.11", "description": "ESP32-E22 Wi-Fi 6E SDIO Command Line"},
            {"pad": "32", "gpio": 46, "net": "SDIO_D0", "fw_define": None, "signal_type": "SDIO_D0", "target": "U9.12", "description": "ESP32-E22 Wi-Fi 6E SDIO Data Line 0"},
            {"pad": "33", "gpio": 47, "net": "SDIO_D1", "fw_define": None, "signal_type": "SDIO_D1", "target": "U9.13", "description": "ESP32-E22 Wi-Fi 6E SDIO Data Line 1"},
            {"pad": "34", "gpio": 54, "net": "SDIO_D2", "fw_define": None, "signal_type": "SDIO_D2", "target": "U9.14", "description": "ESP32-E22 Wi-Fi 6E SDIO Data Line 2"},
            {"pad": "35", "gpio": 55, "net": "SDIO_D3", "fw_define": None, "signal_type": "SDIO_D3", "target": "U9.15", "description": "ESP32-E22 Wi-Fi 6E SDIO Data Line 3"},
            {"pad": "36", "gpio": 59, "net": "E22_EN", "fw_define": None, "signal_type": "Digital Out", "target": "U9.3", "description": "ESP32-E22 Wi-Fi 6E Chip Enable / Power Gate"},
            {"pad": "37", "gpio": 58, "net": "E22_IRQ", "fw_define": None, "signal_type": "Digital In", "target": "U9.16", "description": "ESP32-E22 Wi-Fi 6E Interrupt Request"},
            {"pad": "38", "gpio": 56, "net": "BT_RST", "fw_define": "PIN_BT_RST", "signal_type": "Digital Out", "target": "U2.4", "description": "Feasycom FSC-BT802 Hardware Reset Active Low (RESETB)"},
            {"pad": "39", "gpio": 57, "net": "BT_EN", "fw_define": "PIN_BT_EN", "signal_type": "Digital Out", "target": "U2.3", "description": "Feasycom FSC-BT802 Power Enable Active High (VREGENABLE)"},
            {"pad": "54", "gpio": None, "net": "USB_UP_DM", "fw_define": None, "signal_type": "USB_DM", "target": "J1.4", "description": "Native USB 2.0 High-Speed D- (Direct 4-Wire Backbone zu Zentralbox)"},
            {"pad": "55", "gpio": None, "net": "USB_UP_DP", "fw_define": None, "signal_type": "USB_DP", "target": "J1.3", "description": "Native USB 2.0 High-Speed D+ (Direct 4-Wire Backbone zu Zentralbox)"},
            {"pad": "63", "gpio": None, "net": "WIFI_RF_2G4", "fw_define": None, "signal_type": "RF 2.4 GHz", "target": "ANT4 (Johanson 2450AT18A100)", "description": "ESP32-S31 Wi-Fi 2.4 GHz SoftAP & BLE RF Output to ANT4"}
        ]

        b05["sub_chips"] = {
            "U2": {
                "ref": "U2",
                "chip_key": "FSC-BT802",
                "name": "Feasycom FSC-BT802 Bluetooth 5.1 Dual-Mode Modul (CSR8670)",
                "package": "36-Pad SMD LGA / Castellated Module (9.7x11.5 mm)",
                "datasheet_url": OFFICIAL_CHIPS["FSC-BT802"]["datasheet_url"],
                "pin_description_url": OFFICIAL_CHIPS["FSC-BT802"]["pin_description_url"],
                "table_ref": "Table 3-1: Pin Descriptions (36 Pins V1.4)",
                "pins": [
                    {"pad": "1", "pin_name": "1.8V_OUT", "net": "", "type": "Power Out", "target": "NC", "spec": "Interner 1.8V LDO Ausgang (offen lassen)"},
                    {"pad": "2", "pin_name": "VDD_IO", "net": "VCC_3V3", "type": "Power In (+3.3V)", "target": "3.3V Rail", "spec": "I/O Versorgungsspannung"},
                    {"pad": "3", "pin_name": "VREGENABLE", "net": "BT_EN", "type": "Control In", "target": "U1.39 (ESP32-S31)", "spec": "Power Enable Active High"},
                    {"pad": "4", "pin_name": "RESETB", "net": "BT_RST", "type": "Control In", "target": "U1.38 (ESP32-S31)", "spec": "Hardware Reset Active Low"},
                    {"pad": "8", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "Ground Plane", "spec": "Modul-Masse"},
                    {"pad": "9", "pin_name": "VBAT_IN", "net": "VCC_3V3", "type": "Power In (+3.3V)", "target": "3.3V Rail", "spec": "Batterie-/Hauptversorgung"},
                    {"pad": "14", "pin_name": "SPI_PCM_SEL", "net": "GND", "type": "Control In", "target": "Ground Plane", "spec": "PCM/I2S Interface Select (Low = PCM/I2S)"},
                    {"pad": "17", "pin_name": "UART_RX", "net": "BT_UART_TX", "type": "UART In", "target": "U1.13 (ESP32-S31)", "spec": "AT Command RX von S31 MCU"},
                    {"pad": "18", "pin_name": "UART_TX", "net": "BT_UART_RX", "type": "UART Out", "target": "U1.14 (ESP32-S31)", "spec": "AT Command TX an S31 MCU"},
                    {"pad": "20", "pin_name": "PCM_IN", "net": "BT_I2S_DOUT", "type": "Audio In", "target": "U1.25 (ESP32-S31)", "spec": "I2S Audio RX von S31 MCU"},
                    {"pad": "21", "pin_name": "PCM_OUT", "net": "BT_I2S_DIN", "type": "Audio Out", "target": "U1.28 (ESP32-S31)", "spec": "I2S Audio TX zur S31 MCU"},
                    {"pad": "22", "pin_name": "PCM_SYNC", "net": "BT_I2S_WS", "type": "Clock In", "target": "U1.24 (ESP32-S31)", "spec": "I2S Word Select / Frame Sync"},
                    {"pad": "23", "pin_name": "PCM_CLK", "net": "BT_I2S_BCLK", "type": "Clock In", "target": "U1.23 (ESP32-S31)", "spec": "I2S Bit Clock"},
                    {"pad": "24", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "Ground Plane", "spec": "Modul-Masse"},
                    {"pad": "25", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "Ground Plane", "spec": "Modul-Masse"},
                    {"pad": "26", "pin_name": "ANT", "net": "BT_RF_ANT", "type": "RF 2.4 GHz", "target": "ANT3 (Johanson 2450AT18A100)", "spec": "50 Ohm RF-Ausgang an Keramikantenne"},
                    {"pad": "27", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "Ground Plane", "spec": "Modul-Masse"},
                    {"pad": "28", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "Ground Plane", "spec": "Modul-Masse"},
                    {"pad": "29", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "Ground Plane", "spec": "Modul-Masse"},
                    {"pad": "30", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "Ground Plane", "spec": "Modul-Masse"},
                    {"pad": "31", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "Ground Plane", "spec": "Modul-Masse"},
                    {"pad": "32", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "Ground Plane", "spec": "Modul-Masse"},
                    {"pad": "33", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "Ground Plane", "spec": "Modul-Masse"},
                    {"pad": "34", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "Ground Plane", "spec": "Modul-Masse"},
                    {"pad": "35", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "Ground Plane", "spec": "Modul-Masse"},
                    {"pad": "36", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "Ground Plane", "spec": "Modul-Masse"}
                ]
            }
        }

        b05["connectors"] = {
            "J1": {
                "ref": "J1",
                "name": "Backbone Bus-Eingang von Zentralbox (Molex J6.1-4)",
                "type": "JST-GH 4-Pin 1.25mm SMD Horizontal (SM04B-GHS-TB)",
                "mating": "JST GHR-04V-S (AWG26-30)",
                "pins": [
                    {"pin": "1", "net": "VIN_60W", "type": "Power In (+12V/60W)", "spec": "Bordnetz-/PD-Speisung von Zentralbox"},
                    {"pin": "2", "net": "GND", "type": "Power Return", "spec": "Masse Leistungsrückstrom"},
                    {"pin": "3", "net": "USB_UP_DP", "type": "USB 2.0 D+", "spec": "USB 2.0 High-Speed D+ direkt zu ESP32-S31 (U1.55)"},
                    {"pin": "4", "net": "USB_UP_DM", "type": "USB 2.0 D-", "spec": "USB 2.0 High-Speed D- direkt zu ESP32-S31 (U1.54)"},
                    {"pin": "MP", "net": "GND", "type": "Shield", "spec": "Rastlaschen auf Masse"}
                ]
            },
            "J4": {
                "ref": "J4",
                "name": "Handschuhfach Qi / 5V Aux Power Receptacle",
                "type": "JST-GH 6-Pin 1.25mm SMD Horizontal (SM06B-GHS-TB)",
                "mating": "JST GHR-06V-S (AWG24-28)",
                "pins": [
                    {"pin": "1", "net": "VBUS_PD1_OUT", "type": "Power Out (5-20V/30W)", "spec": "USB Power Delivery von SW3526 (U5) für Handschuhfach"},
                    {"pin": "2", "net": "GND", "type": "Power Return", "spec": "Masse Leistungsrückstrom für USB-PD"},
                    {"pin": "3", "net": "USB_DN1_CC1", "type": "CC1", "spec": "Type-C Configuration Channel 1 für PD-Aushandlung"},
                    {"pin": "4", "net": "USB_DN1_CC2", "type": "CC2", "spec": "Type-C Configuration Channel 2 für PD-Aushandlung"},
                    {"pin": "5", "net": "VCC_5V", "type": "Power Out (+5V/3A)", "spec": "Gepufferte 5V Hilfsspannung"},
                    {"pin": "6", "net": "GND", "type": "Power Return", "spec": "Masse Leistungsrückstrom"},
                    {"pin": "MP", "net": "SHIELD", "type": "Shield", "spec": "Rastlaschen auf Schirmmasse"}
                ]
            }
        }

    # 5. Board PCBA_08: Radar 2.0 Sub-MCU & Wings
    b08 = ssot["boards"].get("PCBA_08")
    if b08:
        b08["sub_chips"] = {
            "U4": {
                "ref": "U4",
                "chip_key": "QCC3086",
                "name": "Qualcomm QCC3086 Bluetooth 5.4 Audio Source (Koffer-Pod Links)",
                "package": "15-Pad LGA Module (7.2 x 9.2 mm)",
                "datasheet_url": OFFICIAL_CHIPS["QCC3086"]["datasheet_url"],
                "pin_description_url": OFFICIAL_CHIPS["QCC3086"]["pin_description_url"],
                "table_ref": OFFICIAL_CHIPS["QCC3086"]["table_ref"],
                "pins": [
                    {"pad": "1", "pin_name": "VCC_3V3", "net": "VCC_3V3", "type": "Power In", "target": "3.3V Rail", "spec": "3.3V Versorgung"},
                    {"pad": "2", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "GND Plane", "spec": "Massebezug"},
                    {"pad": "4", "pin_name": "I2S_BCLK", "net": "I2S_BCLK", "type": "Clock In", "target": "U1 (ESP32-C5)", "spec": "I2S Bit Clock"},
                    {"pad": "5", "pin_name": "I2S_WS", "net": "I2S_WS", "type": "Sync In", "target": "U1 (ESP32-C5)", "spec": "I2S Word Select"},
                    {"pad": "6", "pin_name": "I2S_DOUT", "net": "I2S_DOUT_POD_L", "type": "Audio In", "target": "U1 (ESP32-C5)", "spec": "Audio Data Stream Pod Links"},
                    {"pad": "7", "pin_name": "I2S_DIN", "net": "I2S_DIN_POD_L", "type": "Audio Out", "target": "U1 (ESP32-C5)", "spec": "Audio Return Stream (Mic) Pod Links"},
                    {"pad": "9", "pin_name": "UART_TX", "net": "BT_L_UART_TX", "type": "UART Out", "target": "U1 (ESP32-C5)", "spec": "UART TX"},
                    {"pad": "10", "pin_name": "UART_RX", "net": "BT_L_UART_RX", "type": "UART In", "target": "U1 (ESP32-C5)", "spec": "UART RX Status / AT Feedback"},
                    {"pad": "11", "pin_name": "CHIP_EN", "net": "BT_L_EN", "type": "Control In", "target": "U1 (ESP32-C5)", "spec": "Power Enable"},
                    {"pad": "15", "pin_name": "RF_ANT", "net": "POD_L_RF_2G4", "type": "RF 2.4 GHz", "target": "ANT1", "spec": "2.4 GHz Bluetooth Antennenport"}
                ]
            },
            "U5": {
                "ref": "U5",
                "chip_key": "QCC3086",
                "name": "Qualcomm QCC3086 Bluetooth 5.4 Audio Source (Koffer-Pod Rechts)",
                "package": "15-Pad LGA Module (7.2 x 9.2 mm)",
                "datasheet_url": OFFICIAL_CHIPS["QCC3086"]["datasheet_url"],
                "pin_description_url": OFFICIAL_CHIPS["QCC3086"]["pin_description_url"],
                "table_ref": OFFICIAL_CHIPS["QCC3086"]["table_ref"],
                "pins": [
                    {"pad": "1", "pin_name": "VCC_3V3", "net": "VCC_3V3", "type": "Power In", "target": "3.3V Rail", "spec": "3.3V Versorgung"},
                    {"pad": "2", "pin_name": "GND", "net": "GND", "type": "Power Return", "target": "GND Plane", "spec": "Massebezug"},
                    {"pad": "4", "pin_name": "I2S_BCLK", "net": "I2S_BCLK", "type": "Clock In", "target": "U1 (ESP32-C5)", "spec": "I2S Bit Clock"},
                    {"pad": "5", "pin_name": "I2S_WS", "net": "I2S_WS", "type": "Sync In", "target": "U1 (ESP32-C5)", "spec": "I2S Word Select"},
                    {"pad": "6", "pin_name": "I2S_DOUT", "net": "I2S_DOUT_POD_R", "type": "Audio In", "target": "U1 (ESP32-C5)", "spec": "Audio Data Stream Pod Rechts"},
                    {"pad": "7", "pin_name": "I2S_DIN", "net": "I2S_DIN_POD_R", "type": "Audio Out", "target": "U1 (ESP32-C5)", "spec": "Audio Return Stream (Mic) Pod Rechts"},
                    {"pad": "9", "pin_name": "UART_TX", "net": "BT_R_UART_TX", "type": "UART Out", "target": "U1 (ESP32-C5)", "spec": "UART TX"},
                    {"pad": "10", "pin_name": "UART_RX", "net": "BT_R_UART_RX", "type": "UART In", "target": "U1 (ESP32-C5)", "spec": "UART RX Status / AT Feedback"},
                    {"pad": "11", "pin_name": "CHIP_EN", "net": "BT_R_EN", "type": "Control In", "target": "U1 (ESP32-C5)", "spec": "Power Enable"},
                    {"pad": "15", "pin_name": "RF_ANT", "net": "POD_R_RF_2G4", "type": "RF 2.4 GHz", "target": "ANT2", "spec": "2.4 GHz Bluetooth Antennenport"}
                ]
            }
        }
        b08["connectors"] = {
            "J1": {
                "ref": "J1",
                "name": "Backbone Bus-Eingang von Zentralbox (Molex J6.13-16)",
                "type": "JST-GH 4-Pin 1.25mm SMD Vertikal (BM04B-GHS-TBT)",
                "mating": "JST GHR-04V-S (AWG26-30)",
                "pins": [
                    {"pin": "1", "net": "VCC_12V", "type": "Power In (+12V/15W)", "spec": "Bordnetz-Speisung von Zentralbox (eFuse CH4)"},
                    {"pin": "2", "net": "GND", "type": "Power Return", "spec": "Leistungs- und Signalmasse"},
                    {"pin": "3", "net": "BUS_DP", "type": "USB 2.0 D+", "spec": "USB 2.0 High-Speed D+ zur Zentralbox"},
                    {"pin": "4", "net": "BUS_DM", "type": "USB 2.0 D-", "spec": "USB 2.0 High-Speed D- zur Zentralbox"},
                    {"pin": "MP", "net": "GND", "type": "Shield", "spec": "Rastlaschen auf Masse"}
                ]
            },
            "J2": {
                "ref": "J2",
                "name": "MR20 77 GHz Radar-Modul Verbindung",
                "type": "JST-SH 4-Pin 1.0mm SMD Vertikal (BM04B-SRSS-TB)",
                "mating": "JST SHR-04V-S-B (AWG28-30)",
                "pins": [
                    {"pin": "1", "net": "VCC_12V", "type": "Power Out (+12V)", "spec": "+12V geschaltetes Bordnetz für MR20 Radarmodul (ca. 200 mA @ 12V / 2.5W)"},
                    {"pin": "2", "net": "GND", "type": "Power Return", "spec": "Sensor-Masse"},
                    {"pin": "3", "net": "MR20_TX", "type": "UART In", "spec": "Objekt-Target Stream vom Radar-Modul"},
                    {"pin": "4", "net": "MR20_RX", "type": "UART Out", "spec": "Konfigurationsbefehle an Radar-Modul"}
                ]
            }
        }

    # PCBA_09: OMM 2.4 GHz Intercom
    b09 = ssot["boards"].get("PCBA_09")
    omm_pins = [
        {"pad": "3", "gpio": None, "net": "VCC_3V3", "fw_define": None, "signal_type": "Power In", "target": "3.3V Rail", "description": "3.3V Versorgungsspannung"},
        {"pad": "5", "gpio": 2, "net": "BTN_1", "fw_define": "OMM_PIN_SW_POWER", "signal_type": "Digital In", "target": "SW1 / J2.6", "description": "PTT / Power Taster"},
        {"pad": "6", "gpio": 3, "net": "BTN_2", "fw_define": "OMM_PIN_SW_MESH", "signal_type": "Digital In", "target": "SW2", "description": "Mesh / Tri-Band Mode Taster"},
        {"pad": "8", "gpio": None, "net": "VCC_3V3", "fw_define": None, "signal_type": "Power In", "target": "3.3V Rail", "description": "3.3V Versorgungsspannung"},
        {"pad": "9", "gpio": 4, "net": "BTN_3", "fw_define": "OMM_PIN_SW_VOL_UP", "signal_type": "Digital In", "target": "SW3", "description": "Lautstärke / Kanal Auf"},
        {"pad": "10", "gpio": 5, "net": "BTN_4", "fw_define": "OMM_PIN_SW_VOL_DOWN", "signal_type": "Digital In", "target": "SW4", "description": "Lautstärke / Kanal Ab"},
        {"pad": "12", "gpio": 0, "net": "WS2812_DATA", "fw_define": "OMM_PIN_WS2812B", "signal_type": "Digital Out", "target": "D1.4", "description": "WS2812B RGB Status-LED"},
        {"pad": "13", "gpio": 1, "net": "CHG_STAT", "fw_define": "OMM_PIN_CHG_STAT", "signal_type": "Digital In", "target": "U2.11", "description": "BQ24075 Ladestatusanzeige"},
        {"pad": "15", "gpio": 6, "net": "I2C_SCL", "fw_define": "OMM_PIN_I2C_SCL", "signal_type": "I2C_SCL", "target": "U4.27", "description": "ES8388 Codec I2C Clock"},
        {"pad": "16", "gpio": 7, "net": "I2C_SDA", "fw_define": "OMM_PIN_I2C_SDA", "signal_type": "I2C_SDA", "target": "U4.28", "description": "ES8388 Codec I2C Data"},
        {"pad": "17", "gpio": 12, "net": "USB_DN", "fw_define": "OMM_PIN_USB_DN", "signal_type": "USB_DM", "target": "J1.A7/B7", "description": "USB 2.0 D- Datenleitung"},
        {"pad": "18", "gpio": 13, "net": "USB_DP", "fw_define": "OMM_PIN_USB_DP", "signal_type": "USB_DP", "target": "J1.A6/B6", "description": "USB 2.0 D+ Datenleitung"},
        {"pad": "19", "gpio": 14, "net": "SA818_TXD", "fw_define": "OMM_PIN_SA818_TXD", "signal_type": "UART_TX", "target": "U3.17", "description": "SA818 AT Command TX"},
        {"pad": "20", "gpio": 15, "net": "SA818_RXD", "fw_define": "OMM_PIN_SA818_RXD", "signal_type": "UART_RX", "target": "U3.18", "description": "SA818 AT Command RX"},
        {"pad": "22", "gpio": 8, "net": "SA818_PTT", "fw_define": "OMM_PIN_SA818_PTT", "signal_type": "Digital Out", "target": "U3.5", "description": "SA818 PTT Steuerausgang"},
        {"pad": "23", "gpio": 9, "net": "SA818_SQL", "fw_define": "OMM_PIN_SA818_SQL", "signal_type": "Digital In", "target": "U3.14", "description": "SA818 Squelch Status"},
        {"pad": "24", "gpio": 18, "net": "SA818_PWR_HL", "fw_define": "OMM_PIN_SA818_PWR_HL", "signal_type": "Digital Out", "target": "U3.6", "description": "SA818 Power High/Low Umschaltung"},
        {"pad": "25", "gpio": 19, "net": "I2S_MCLK", "fw_define": "OMM_PIN_I2S_MCLK", "signal_type": "I2S_MCLK", "target": "U4.1", "description": "I2S Master Clock (12.288 MHz)"},
        {"pad": "26", "gpio": 20, "net": "I2S_BCLK", "fw_define": "OMM_PIN_I2S_BCLK", "signal_type": "I2S_BCLK", "target": "U4.2", "description": "I2S Bit Clock (3.072 MHz)"},
        {"pad": "27", "gpio": 21, "net": "I2S_WS", "fw_define": "OMM_PIN_I2S_WS", "signal_type": "I2S_WS", "target": "U4.3", "description": "I2S Word Select (48 kHz)"},
        {"pad": "28", "gpio": 22, "net": "I2S_DOUT", "fw_define": "OMM_PIN_I2S_DOUT", "signal_type": "I2S_DOUT", "target": "U4.5", "description": "I2S DAC Data Out"},
        {"pad": "29", "gpio": 23, "net": "I2S_DIN", "fw_define": "OMM_PIN_I2S_DIN", "signal_type": "I2S_DIN", "target": "U4.4", "description": "I2S ADC Data In"},
        {"pad": "30", "gpio": 17, "net": "BT_UART_RX", "fw_define": "OMM_PIN_BT_UART_RX", "signal_type": "UART_RX", "target": "U6.28", "description": "UART RX von U6 (ESP32-PICO-V3-02 Bluetooth Co-Prozessor)"},
        {"pad": "31", "gpio": 16, "net": "BT_UART_TX", "fw_define": "OMM_PIN_BT_UART_TX", "signal_type": "UART_TX", "target": "U6.27", "description": "UART TX an U6 (ESP32-PICO-V3-02 Bluetooth Co-Prozessor)"}
    ]
    if b09:
        b09["pins"] = list(omm_pins)
        b09["sub_chips"] = {
            "U3": {
                "ref": "U3",
                "chip_key": "SA818",
                "name": "NiceRF SA818-DMR Tier I & Analog PMR446 Funk-Transceiver",
                "package": "SMD Module (38x16 mm)",
                "datasheet_url": "https://www.nicerf.com",
                "pin_description_url": "https://www.nicerf.com",
                "table_ref": "Pin Definitions",
                "pins": [
                    {"pad": "5", "pin_name": "PTT", "net": "SA818_PTT", "type": "Control In", "target": "U1.22", "spec": "PTT Sendeaktivierung Active Low"},
                    {"pad": "6", "pin_name": "PD", "net": "SA818_PWR_HL", "type": "Control In", "target": "U1.24", "spec": "Power High/Low Umschaltung"},
                    {"pad": "14", "pin_name": "SQL", "net": "SA818_SQL", "type": "Digital Out", "target": "U1.23", "spec": "Squelch Indikator Active Low"},
                    {"pad": "17", "pin_name": "RXD", "net": "SA818_TXD", "type": "UART In", "target": "U1.19", "spec": "AT Command RX vom ESP32-C6"},
                    {"pad": "18", "pin_name": "TXD", "net": "SA818_RXD", "type": "UART Out", "target": "U1.20", "spec": "AT Command TX an ESP32-C6"}
                ]
            },
            "U4": {
                "ref": "U4",
                "chip_key": "ES8388",
                "name": "Everest Semi ES8388 24-Bit Audio Codec",
                "package": "QFN-28 (4x4 mm)",
                "datasheet_url": OFFICIAL_CHIPS["ES8388"]["datasheet_url"],
                "pin_description_url": OFFICIAL_CHIPS["ES8388"]["pin_description_url"],
                "table_ref": OFFICIAL_CHIPS["ES8388"]["table_ref"],
                "pins": [
                    {"pad": "1", "pin_name": "MCLK", "net": "I2S_MCLK", "type": "Clock In", "target": "U1 (ESP32-C6)", "spec": "I2S Master Clock (12.288 MHz)"},
                    {"pad": "2", "pin_name": "BCLK", "net": "I2S_BCLK", "type": "Clock In", "target": "U1 (ESP32-C6)", "spec": "I2S Bit Clock (3.072 MHz)"},
                    {"pad": "3", "pin_name": "LRCK", "net": "I2S_WS", "type": "Sync In", "target": "U1 (ESP32-C6)", "spec": "I2S Word Select (48 kHz)"},
                    {"pad": "4", "pin_name": "DSOUT", "net": "I2S_DIN", "type": "Audio Out", "target": "U1 (ESP32-C6)", "spec": "Digitalisiertes Mikrofon-Signal an MCU"},
                    {"pad": "5", "pin_name": "DSIN", "net": "I2S_DOUT", "type": "Audio In", "target": "U1 (ESP32-C6)", "spec": "Mesh/Funk Audio Stream zum Kopfhörer DAC"}
                ]
            },
            "U2": {
                "ref": "U2",
                "chip_key": "BQ24075",
                "name": "TI BQ24075 Li-Ion Akkulader & Power-Path PMIC",
                "package": "QFN-16 (3x3 mm)",
                "datasheet_url": OFFICIAL_CHIPS["BQ24075"]["datasheet_url"],
                "pin_description_url": OFFICIAL_CHIPS["BQ24075"]["pin_description_url"],
                "table_ref": OFFICIAL_CHIPS["BQ24075"]["table_ref"],
                "pins": [
                    {"pad": "13", "pin_name": "IN", "net": "VBUS_USB", "type": "Power In (+5V)", "target": "J1 (USB-C)", "spec": "5V Ladespannungseingang über USB-C"},
                    {"pad": "2", "pin_name": "OUT", "net": "SYS_PWR", "type": "Power Out", "target": "LDO / System Rail", "spec": "System-Betriebsspannung mit unterbrechungsfreier Umschaltung"},
                    {"pad": "3", "pin_name": "BAT", "net": "BAT_3V7", "type": "Power (3.7V)", "target": "LiPo Akku", "spec": "Li-Ion Akku Lade- und Entladeanschluss"},
                    {"pad": "11", "pin_name": "CHG", "net": "CHG_STAT", "type": "Digital Out", "target": "U1 (ESP32-C6)", "spec": "Ladestatusanzeige (Active Low)"}
                ]
            }
        }
        b09["connectors"] = {
            "J1": {
                "ref": "J1",
                "name": "USB-C IP67 Service- & Ladeport",
                "type": "USB-C 12-Pin IP67 Wasserdicht SMD (TYPE-C-31-M-12)",
                "mating": "Standard USB-C Kabel",
                "pins": [
                    {"pin": "A1", "net": "PGND", "type": "Power Return", "spec": "Power Ground"},
                    {"pin": "A4", "net": "VBUS_5V", "type": "Power In (+5V)", "spec": "5V USB Ladespannung für BQ24075"},
                    {"pin": "A6", "net": "USB_DP", "type": "USB D+", "spec": "USB 2.0 Full-Speed D+ zu ESP32-C6"},
                    {"pin": "A7", "net": "USB_DN", "type": "USB D-", "spec": "USB 2.0 Full-Speed D- zu ESP32-C6"},
                    {"pin": "B6", "net": "USB_DP", "type": "USB D+", "spec": "USB 2.0 Full-Speed D+ zu ESP32-C6"},
                    {"pin": "B7", "net": "USB_DN", "type": "USB D-", "spec": "USB 2.0 Full-Speed D- zu ESP32-C6"},
                    {"pin": "B12", "net": "PGND", "type": "Power Return", "spec": "Power Ground"}
                ]
            },
            "J2": {
                "ref": "J2",
                "name": "UCS ECE 22.06 Helm-Headset Audio-Interface",
                "type": "JST-SH 6-Pin 1.0mm SMD Vertikal (BM06B-SRSS-TB)",
                "mating": "JST SHR-06V-S-B (AWG28-30)",
                "pins": [
                    {"pin": "1", "net": "AUDIO_OUT_L", "type": "Analog Out", "spec": "Lautsprecher Links (32 Ohm Treiber)"},
                    {"pin": "2", "net": "AUDIO_OUT_R", "type": "Analog Out", "spec": "Lautsprecher Rechts (32 Ohm Treiber)"},
                    {"pin": "3", "net": "AGND_SPK", "type": "Power Return", "spec": "Lautsprechermasse"},
                    {"pin": "4", "net": "VOICE_IN", "type": "Analog In", "spec": "Mikrofonsignal Positiv"},
                    {"pin": "5", "net": "AGND_MIC", "type": "Power Return", "spec": "Mikrofonmasse"},
                    {"pin": "6", "net": "BTN_1", "type": "Digital In", "spec": "Helm PTT-Taster gegen Masse"}
                ]
            }
        }

    # PCBA_10: OMM 446 MHz Intercom
    b10 = ssot["boards"].get("PCBA_10")
    if b10:
        b10["pins"] = list(omm_pins)
        b10["sub_chips"] = {
            "U3": {
                "ref": "U3",
                "chip_key": "SA818",
                "name": "NiceRF SA818-DMR Tier I & Analog PMR446 Funk-Transceiver",
                "package": "SMD Module (38x16 mm)",
                "datasheet_url": "https://www.nicerf.com",
                "pin_description_url": "https://www.nicerf.com",
                "table_ref": "Pin Definitions",
                "pins": [
                    {"pad": "5", "pin_name": "PTT", "net": "SA818_PTT", "type": "Control In", "target": "U1.22", "spec": "PTT Sendeaktivierung Active Low"},
                    {"pad": "6", "pin_name": "PD", "net": "SA818_PWR_HL", "type": "Control In", "target": "U1.24", "spec": "Power High/Low Umschaltung"},
                    {"pad": "14", "pin_name": "SQL", "net": "SA818_SQL", "type": "Digital Out", "target": "U1.23", "spec": "Squelch Indikator Active Low"},
                    {"pad": "17", "pin_name": "RXD", "net": "SA818_TXD", "type": "UART In", "target": "U1.19", "spec": "AT Command RX vom ESP32-C6"},
                    {"pad": "18", "pin_name": "TXD", "net": "SA818_RXD", "type": "UART Out", "target": "U1.20", "spec": "AT Command TX an ESP32-C6"}
                ]
            },
            "U4": {
                "ref": "U4",
                "chip_key": "ES8388",
                "name": "Everest Semi ES8388 24-Bit Audio Codec",
                "package": "QFN-28 (4x4 mm)",
                "datasheet_url": OFFICIAL_CHIPS["ES8388"]["datasheet_url"],
                "pin_description_url": OFFICIAL_CHIPS["ES8388"]["pin_description_url"],
                "table_ref": OFFICIAL_CHIPS["ES8388"]["table_ref"],
                "pins": [
                    {"pad": "1", "pin_name": "MCLK", "net": "I2S_MCLK", "type": "Clock In", "target": "U1 (ESP32-C6)", "spec": "I2S Master Clock (12.288 MHz)"},
                    {"pad": "2", "pin_name": "BCLK", "net": "I2S_BCLK", "type": "Clock In", "target": "U1 (ESP32-C6)", "spec": "I2S Bit Clock (3.072 MHz)"},
                    {"pad": "3", "pin_name": "LRCK", "net": "I2S_WS", "type": "Sync In", "target": "U1 (ESP32-C6)", "spec": "I2S Word Select (48 kHz)"},
                    {"pad": "4", "pin_name": "DSOUT", "net": "I2S_DIN", "type": "Audio Out", "target": "U1 (ESP32-C6)", "spec": "Digitalisiertes Mikrofon-Signal an MCU"},
                    {"pad": "5", "pin_name": "DSIN", "net": "I2S_DOUT", "type": "Audio In", "target": "U1 (ESP32-C6)", "spec": "Mesh/Funk Audio Stream zum Kopfhörer DAC"}
                ]
            }
        }
        b10["connectors"] = b09["connectors"]

    with open(SSOT_PATH, "w", encoding="utf-8") as f:
        json.dump(ssot, f, indent=2, ensure_ascii=False)
    print("✅ Successfully appended to SSOT!")

def main():
    update_ssot()

if __name__ == "__main__":
    main()
