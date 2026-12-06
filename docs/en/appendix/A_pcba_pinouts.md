# Appendix A – Complete PCBA Pinout, Sub-Chip & Connector Reference Tables (SSOT)

> **SSOT Source File:** [`data/pcba_pinouts.json`](../../../data/pcba_pinouts.json)  
> **Main Architecture Chapter:** [Chapter 07 – Hardware Architecture & Board Lineup](../07_pcba_hardware_architecture.md)  
> **Revision:** `1.0.0`  

This appendix contains all machine-generated MCU pinout tables, sub-chip matrices, and external connector pinouts for every active OpenMotorBridge PCB assembly. For board architecture, layer stackup, 3D renders, and functional descriptions, see [Chapter 07](../07_pcba_hardware_architecture.md).

## Quick Navigation

| Board ID | Designation | MCU / SoC | MCU Pins | Sub-Chips | Connectors |
| :--- | :--- | :--- | :---: | :---: | :---: |
| [**PCBA 01**](#pcba-01) | Zentralbox Main Controller | `-` | 46 | 6 | 3 |
| [**PCBA 03**](#pcba-03) | Universal Smart Cartridge Pod Interface | `-` | 24 | 5 | 4 |
| [**PCBA 05**](#pcba-05) | Universal Front Node | `-` | 38 | 3 | 2 |
| [**PCBA 07**](#pcba-07) | 2-in-1 LoRa Smart-Keyfob & Acoustic Pager | `-` | 33 | 2 | 2 |
| [**PCBA 08**](#pcba-08) | Radar 2.0 Sub-MCU & Visual Warning Wings | `-` | 9 | 0 | 2 |
| [**PCBA 09**](#pcba-09) | OMM 2.4 GHz UCS Helm-Intercom | `-` | 24 | 3 | 2 |
| [**PCBA 10**](#pcba-10) | OMM 446 MHz UCS Funk-Intercom (PMR/DMR) | `-` | 24 | 2 | 2 |

---

<a id="pcba-01"></a>
## PCBA 01: Zentralbox Main Controller

> **MCU:** `-`

### PCBA 01 – External Connectors

#### Connector `J1`: Fahrzeug-Stromversorgung & CAN-Bus Eingang
> **Type:** `Molex MicroLock Plus 6-Pin 1.25mm SMD Vertikal (5055680671)` | **Mating Connector:** `Molex 5055650601 (Crimp 5054311000 AWG26-30)`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **1** | `KL30_IN` | **Power In (+12V Dauer)** | Batterie-Dauerplus über externe Sicherung (5A) |
| **2** | `KL15_IN` | **Power In (+12V Zündung)** | Zündungsplus für Aufwach-Logik & Sleep-Trigger |
| **3** | `GND_PWR` | **Power Return** | Fahrzeugmasse Leistungsrückstrom |
| **4** | `CAN_H` | **Automotive CAN High** | Fahrzeug-CAN Bus Signal High (HD-LAN) |
| **5** | `CAN_L` | **Automotive CAN Low** | Fahrzeug-CAN Bus Signal Low (HD-LAN) |
| **6** | `GND_SHIELD` | **Shield** | Kabelbaum-Schirmungsanschluss |

#### Connector `J6`: Automotive 4-Strang USB-Backbone & Power Hub
> **Type:** `Molex MicroLock Plus 16-Pin 2x08 1.25mm SMD Vertikal (5054331671)` | **Mating Connector:** `Molex 5054321601 (Crimp 5054311000 AWG26-30)`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **1** | `VBUS_FRONT` | **Power Out (+12V/60W)** | Strang 1: Front-Knoten Stromversorgung (eFuse CH1) |
| **2** | `GND_PWR` | **Power Return** | Strang 1: Masse Rückstrom |
| **3** | `BUS1_DM` | **USB 2.0 D-** | Strang 1: Front-Knoten USB 2.0 Datenleitung D- |
| **4** | `BUS1_DP` | **USB 2.0 D+** | Strang 1: Front-Knoten USB 2.0 Datenleitung D+ |
| **5** | `VBUS_POD1` | **Power Out (+12V/30W)** | Strang 2: Intercom-Pod 1 Links Stromversorgung (eFuse CH2) |
| **6** | `GND_PWR` | **Power Return** | Strang 2: Masse Rückstrom |
| **7** | `BUS2_DM` | **USB 2.0 D-** | Strang 2: Pod 1 USB 2.0 Datenleitung D- |
| **8** | `BUS2_DP` | **USB 2.0 D+** | Strang 2: Pod 1 USB 2.0 Datenleitung D+ |
| **9** | `VBUS_POD2` | **Power Out (+12V/30W)** | Strang 3: Intercom-Pod 2 Rechts Stromversorgung (eFuse CH3) |
| **10** | `GND_PWR` | **Power Return** | Strang 3: Masse Rückstrom |
| **11** | `BUS3_DM` | **USB 2.0 D-** | Strang 3: Pod 2 USB 2.0 Datenleitung D- |
| **12** | `BUS3_DP` | **USB 2.0 D+** | Strang 3: Pod 2 USB 2.0 Datenleitung D+ |
| **13** | `VBUS_RADAR` | **Power Out (+12V/15W)** | Strang 4: Heck-Radar 2.0 Stromversorgung (eFuse CH4) |
| **14** | `GND_PWR` | **Power Return** | Strang 4: Masse Rückstrom |
| **15** | `BUS4_DM` | **USB 2.0 D-** | Strang 4: Heck-Radar USB 2.0 Datenleitung D- |
| **16** | `BUS4_DP` | **USB 2.0 D+** | Strang 4: Heck-Radar USB 2.0 Datenleitung D+ |

#### Connector `J5`: USV Li-Ion Puffer-Akku & NTC-Temperatursensor
> **Type:** `JST-GH 4-Pin 1.25mm SMD Vertikal (BM04B-GHS-TBT)` | **Mating Connector:** `JST GHR-04V-S (AWG26-30)`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **1** | `BAT_PLUS` | **Power (3.7V Li-Ion)** | Puffer-Akku Pluspol (3.0V - 4.2V) |
| **2** | `GND_PWR` | **Power Return** | Puffer-Akku Masse |
| **3** | `BAT_NTC` | **Analog In** | 10k NTC Thermistor zu GND zur Lade-Temperaturüberwachung |
| **4** | `GND_PWR` | **Power Return** | NTC Referenzmasse |

### PCBA 01 – MCU Pinout Matrix (`-`)

| Pad | Signal / KiCad Net | ESP32 GPIO | Firmware Define | Target / IC | Signal Type & Electrical Spec |
| :---: | :--- | :---: | :--- | :--- | :--- |
| 3 | `ESP_EN` | - | - | R2 / C1 / SW1 | **Power/Reset** – Chip Enable / Hardware Reset (Active High with RC delay) |
| 4 | `SPI_SCK` | GPIO 2 | `PIN_MAIN_LORA_SCK` | U10.20 | **SPI2_CLK** – LoRa Semtech SX1262 SPI Serial Clock |
| 5 | `KL15_SENSE` | GPIO 3 | `PIN_MAIN_KL15_SENSE` | R3 / D4 / Q1 | **Digital In** – Zündungserkennung (KL15 Ignition Sense) |
| 6 | `SPI_MISO` | GPIO 4 | `PIN_MAIN_LORA_MISO` | U10.18 | **SPI2_MISO** – LoRa Semtech SX1262 SPI Master In Slave Out |
| 7 | `SPI_MOSI` | GPIO 5 | `PIN_MAIN_LORA_MOSI` | U10.19 | **SPI2_MOSI** – LoRa Semtech SX1262 SPI Master Out Slave In |
| 8 | `HELM1_EN` | GPIO 0 | `PIN_MAIN_HELM1_EN` | U13.3 | **GPIO / Control** – Feasycom FSC-BT802 Helm 1 Hardware Enable (VREGENABLE, Active High) |
| 9 | `BT_EN` | GPIO 1 | `PIN_MAIN_BT_EN` | U9.3 | **Digital Out** – Feasycom FSC-BT802 Enable / Reset Control (Smartphone-Link) |
| 10 | `BT_UART_RX` | GPIO 6 | `PIN_MAIN_BT_UART_RX` | U9.18 | **UART1_RX** – Feasycom FSC-BT802 AT-Command / Control UART RX |
| 11 | `BT_UART_TX` | GPIO 7 | `PIN_MAIN_BT_UART_TX` | U9.17 | **UART1_TX** – Feasycom FSC-BT802 AT-Command / Control UART TX |
| 12 | `SW_POD1_EN` | GPIO 35 | `PIN_MAIN_SW_POD1_EN` | U12.4 (TPS4H160 IN2) | **GPIO / Power Ctrl** – TPS4H160-Q1 Branch 2 Enable (Pod Bay 1, 2.5 A) |
| 13 | `HELM1_UART_TX` | GPIO 33 | `PIN_MAIN_HELM1_UART_TX` | U13.17 | **UART2_TX** – Feasycom FSC-BT802 Helm 1 UART TX (AT Commands) |
| 14 | `HELM1_UART_RX` | GPIO 34 | `PIN_MAIN_HELM1_UART_RX` | U13.18 | **UART2_RX** – Feasycom FSC-BT802 Helm 1 UART RX (AT Responses) |
| 15 | `I2S_DOUT` | GPIO 20 | `PIN_MAIN_I2S_DOUT` | U9.20 / U13.20 / U14.20 | **I2S_DOUT** – Digital Audio Serial Data Out (I2S Master -> FSC-BT802 PCM_IN) |
| 16 | `I2S_DIN` | GPIO 21 | `PIN_MAIN_I2S_DIN` | U9.21 | **I2S_DIN** – Digital Audio Serial Data In (U9 Smartphone FSC-BT802 PCM_OUT) |
| 17 | `I2C_SDA` | GPIO 22 | `PIN_MAIN_I2C_SDA` | U5.13 (BMI270) | **I2C_SDA** – Interner I2C-Datenbus zu U5 Bosch BMI270 6-Achs-IMU (kein ES8388 auf PCBA 01) |
| 18 | `I2C_SCL` | GPIO 23 | `PIN_MAIN_I2C_SCL` | U5.12 (BMI270) | **I2C_SCL** – Interner I2C-Taktbus zu U5 Bosch BMI270 6-Achs-IMU (kein ES8388 auf PCBA 01) |
| 19 | `LORA_DIO1` | GPIO 24 | `PIN_MAIN_LORA_DIO1` | U10.15 | **Digital In** – Semtech SX1262 LoRa Interrupt Request (Packet / TX Done) |
| 20 | `LORA_BUSY` | GPIO 25 | `PIN_MAIN_LORA_BUSY` | U10.14 | **Digital In** – Semtech SX1262 LoRa Busy Indicator |
| 21 | `CAN_TX` | GPIO 36 | `PIN_MAIN_CAN_TX` | U6.1 | **TWAI_TX** – Automotive CAN-FD Transceiver Transmit (TCAN334G) |
| 22 | `CAN_RX` | GPIO 37 | `PIN_MAIN_CAN_RX` | U6.4 | **TWAI_RX** – Automotive CAN-FD Transceiver Receive (TCAN334G) |
| 23 | `LORA_RST` | GPIO 38 | `PIN_MAIN_LORA_RST` | U10.1 | **Digital Out** – Semtech SX1262 LoRa Hardware Reset Active Low |
| 24 | `LORA_NSS` | GPIO 39 | `PIN_MAIN_LORA_NSS` | U10.21 | **SPI2_CS** – Semtech SX1262 LoRa SPI Chip Select Active Low |
| 25 | `SW_POD2_EN` | GPIO 40 | `PIN_MAIN_SW_POD2_EN` | U12.5 (TPS4H160 IN3) | **GPIO / Power Ctrl** – TPS4H160-Q1 Branch 3 Enable (Pod Bay 2, 2.5 A) |
| 26 | `RGB_LED_DATA` | GPIO 60 | `PIN_MAIN_RGB_LED_DATA` | D1 / J4 | **WS2812B Data** – Status WS2812B-2020 Data (High-Z CMOS DIN, strapping-safe) |
| 27 | `ESP_BOOT` | GPIO 61 | `PIN_MAIN_BOOT_PAIR_BTN` | SW1 | **Strapping / In** – Strapping Pin GPIO 61 / Pairing Button Active Low |
| 28 | `SW_RADAR_EN` | GPIO 42 | `PIN_MAIN_SW_RADAR_EN` | U12.6 (TPS4H160 IN4) | **GPIO / Power Ctrl** – TPS4H160-Q1 Branch 4 Enable (Rear Radar, 1.5 A) |
| 29 | `HELM2_EN` | GPIO 43 | `PIN_MAIN_HELM2_EN` | U14.3 | **GPIO / Control** – Feasycom FSC-BT802 Helm 2 Hardware Enable (VREGENABLE, Active High) |
| 30 | `I2S_BCLK` | GPIO 44 | `PIN_MAIN_I2S_BCLK` | U9.23 / U13.23 / U14.23 | **I2S_BCLK** – Digital Audio Bit Clock 3.072 MHz |
| 31 | `BAT_SENSE` | GPIO 45 | `PIN_MAIN_BAT_SENSE_ADC` | R12 / R13 | **ADC_IN** – USV LiPo Batteriespannungsüberwachung (Spannungsteiler) |
| 32 | `I2S_WS` | GPIO 46 | `PIN_MAIN_I2S_WS` | U9.22 / U13.22 / U14.22 | **I2S_WS** – Digital Audio Word Select / Frame Sync 48 kHz |
| 33 | `HELM1_I2S_DIN` | GPIO 47 | `PIN_MAIN_HELM1_I2S_DIN` | U13.21 | **I2S_DIN** – Feasycom FSC-BT802 Helm 1 Mikrofon-Rückkanal (HFP Wideband Speech) |
| 34 | `HELM2_I2S_DIN` | GPIO 54 | `PIN_MAIN_HELM2_I2S_DIN` | U14.21 | **I2S_DIN** – Feasycom FSC-BT802 Helm 2 Mikrofon-Rückkanal (HFP Wideband Speech) |
| 35 | `SD_CLK` | GPIO 55 | `PIN_MAIN_SD_CLK` | J2.5 | **SD_CLK** – MicroSD 1-Bit SDIO Serial Clock (50 MHz) |
| 36 | `SD_CMD` | GPIO 59 | `PIN_MAIN_SD_CMD` | J2.3 | **SD_CMD** – MicroSD 1-Bit SDIO Command Line |
| 37 | `SD_DAT0` | GPIO 58 | `PIN_MAIN_SD_DAT0` | J2.7 | **SD_DAT0** – MicroSD 1-Bit SDIO Data 0 Line |
| 38 | `HELM2_UART_TX` | GPIO 56 | `PIN_MAIN_HELM2_UART_TX` | U14.17 | **UART0_TX** – Feasycom FSC-BT802 Helm 2 UART TX (AT Commands) |
| 39 | `HELM2_UART_RX` | GPIO 57 | `PIN_MAIN_HELM2_UART_RX` | U14.18 | **UART0_RX** – Feasycom FSC-BT802 Helm 2 UART RX (AT Responses) |
| 54 | `ESP_USB_DM` | - | `PIN_MAIN_USB_DM` | U8.16 | **USB_DM** – Native High-Speed USB 2.0 PHY D- an USB2517I Hub Port 1 |
| 55 | `ESP_USB_DP` | - | `PIN_MAIN_USB_DP` | U8.17 | **USB_DP** – Native High-Speed USB 2.0 PHY D+ an USB2517I Hub Port 1 |
| 56 | `BAT_NTC` | GPIO 48 | `PIN_MAIN_BAT_NTC_ADC` | J5.3 | **ADC1_CH6** – USV LiPo 10k NTC Thermistor an echtem ESP32-S31 ADC1_CH6 |
| 57 | `KL30_SENSE` | GPIO 49 | `PIN_MAIN_KL30_SENSE_ADC` | R_KL30_TOP / R_KL30_BOT | **ADC1_CH7** – Starterbatterie KL30 Spannungsteiler (Langzeit-Standzeit-Monitoring bei KL15 AUS) |
| 58 | `SD_DAT1` | GPIO 50 | `PIN_MAIN_SD_DAT1` | J2.8 | **SDIO_D1** – 4-Bit High-Speed SDIO MicroSD Datenleitung 1 |
| 59 | `SD_DAT2` | GPIO 51 | `PIN_MAIN_SD_DAT2` | J2.1 | **SDIO_D2** – 4-Bit High-Speed SDIO MicroSD Datenleitung 2 |
| 60 | `SD_DAT3` | GPIO 52 | `PIN_MAIN_SD_DAT3` | J2.2 | **SDIO_D3** – 4-Bit High-Speed SDIO MicroSD Datenleitung 3 |
| 61 | `SW_FRONT_EN` | GPIO 53 | `PIN_MAIN_SW_FRONT_EN` | U12.3 (TPS4H160 IN1) | **GPIO / Power Ctrl** – TPS4H160-Q1 Branch 1 Enable (Front Node, 5.0 A) |
| 63 | `BLE_RF_2G4` | - | - | ANT3 | **RF_2G4** – Dedicated 2.4 GHz BLE Keramikantenne Johanson 2450AT18D0100 |

### PCBA 01 – Sub-Chips & Peripheral ICs

#### Sub-Chip `U8`: Microchip USB2517I 7-Port Automotive USB 2.0 Hub (QFN-64 (9x9 mm))
> **Manufacturer Datasheet:** [Microchip USB2517I 7-Port Automotive USB 2.0 Hub](https://ww1.microchip.com/downloads/en/DeviceDoc/00001692C.pdf) | **Pin Definitions:** [Table 3-1: 64-Pin QFN Pin Descriptions](https://ww1.microchip.com/downloads/en/DeviceDoc/00001692C.pdf#page=12)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `USBDN_DM7` | `USBC_DM` | **USB D-** | J3 (USB-C Service) | Port 7 Downstream USB D- |
| 2 | `USBDN_DP7` | `USBC_DP` | **USB D+** | J3 (USB-C Service) | Port 7 Downstream USB D+ |
| 3 | `USBDN_DM4` | `BUS4_DM` | **USB D-** | J6.15 (Strang 4 Radar) | Port 4 Downstream USB D- |
| 4 | `USBDN_DP4` | `BUS4_DP` | **USB D+** | J6.16 (Strang 4 Radar) | Port 4 Downstream USB D+ |
| 6 | `USBDN_DM3` | `BUS3_DM` | **USB D-** | J6.11 (Strang 3 Pod R) | Port 3 Downstream USB D- |
| 7 | `USBDN_DP3` | `BUS3_DP` | **USB D+** | J6.12 (Strang 3 Pod R) | Port 3 Downstream USB D+ |
| 8 | `USBDN_DM2` | `BUS2_DM` | **USB D-** | J6.7 (Strang 2 Pod L) | Port 2 Downstream USB D- |
| 9 | `USBDN_DP2` | `BUS2_DP` | **USB D+** | J6.8 (Strang 2 Pod L) | Port 2 Downstream USB D+ |
| 11 | `USBDN_DM1` | `BUS1_DM` | **USB D-** | J6.3 (Strang 1 Front) | Port 1 Downstream USB D- |
| 12 | `USBDN_DP1` | `BUS1_DP` | **USB D+** | J6.4 (Strang 1 Front) | Port 1 Downstream USB D+ |
| 43 | `RESET_N` | `HUB_RESET_N` | **Control In** | U2 (ESP32-S31) | Active-Low Hardware Reset via GPIO |
| 53 | `USBDN_DM5` | `BT_USB_DM` | **USB D-** | U9.7 (FSC-BT802) | Port 5 Downstream USB D- an Feasycom FSC-BT802 (CSR8670) |
| 54 | `USBDN_DP5` | `BT_USB_DP` | **USB D+** | U9.6 (FSC-BT802) | Port 5 Downstream USB D+ an Feasycom FSC-BT802 (CSR8670) |
| 55 | `USBDN_DM6` | `RES_USB_DM` | **USB D-** | J7.3 (Reserve) | Port 6 Downstream USB D- |
| 56 | `USBDN_DP6` | `RES_USB_DP` | **USB D+** | J7.4 (Reserve) | Port 6 Downstream USB D+ |
| 58 | `USBUP_DM` | `ESP_USB_DM` | **USB D-** | U2.54 (ESP32-S31) | Upstream Port USB High-Speed D- |
| 59 | `USBUP_DP` | `ESP_USB_DP` | **USB D+** | U2.55 (ESP32-S31) | Upstream Port USB High-Speed D+ |
| 61 | `XTALIN` | `XTALIN_24M` | **Clock In** | Y2 (24 MHz CMOS Osc) | 24.000 MHz External Clock Input |
| 63 | `RBIAS` | `HUB_RBIAS` | **Analog Bias** | R21 (12.0 kOhm 1%) | USB PHY Reference Resistor to GND |

#### Sub-Chip `U9`: Feasycom FSC-BT802 Bluetooth 5.1 Dual-Mode Modul (Phone Link Transceiver) (36-Pad SMD LGA / Castellated Module (9.7x11.5 mm))
> **Manufacturer Datasheet:** [Feasycom FSC-BT802 Bluetooth 5.1 Dual-Mode Modul (Phone Link Transceiver)](https://www.feasycom.com/uploads/20210323/FSC-BT802-Datasheet.pdf) | **Pin Definitions:** [Table 3-1: Pin Descriptions (36 Pins V1.4)](https://www.feasycom.com/uploads/20210323/FSC-BT802-Datasheet.pdf#page=6)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `1.8V_OUT` | - | **Power Out** | NC | Interner 1.8V LDO Ausgang (offen lassen) |
| 2 | `VDD_IO` | `VCC_3V3` | **Power In (+3.3V)** | 3.3V Rail | I/O Versorgungsspannung |
| 3 | `VREGENABLE` | `BT_EN` | **Control In** | U2 (ESP32-S31) | Power Enable Active High |
| 4 | `RESETB` | `VCC_3V3` | **Control In** | 3.3V Rail | Hardware Reset (Internal Pullup) |
| 5 | `NC_5` | - | **NC** | NC | Not Connected |
| 6 | `USB_DP` | `BT_USB_DP` | **USB DP** | U8 (Hub) | USB D+ |
| 7 | `USB_DN` | `BT_USB_DM` | **USB DM** | U8 (Hub) | USB D- |
| 8 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 9 | `VBAT_IN` | `VCC_3V3` | **Power In (+3.3V)** | 3.3V Rail | Hauptversorgung |
| 10 | `NC_10` | - | **NC** | NC | Not Connected |
| 11 | `NC_11` | - | **NC** | NC | Not Connected |
| 12 | `NC_12` | - | **NC** | NC | Not Connected |
| 13 | `NC_13` | - | **NC** | NC | Not Connected |
| 14 | `SPI_PCM_SEL` | `GND_PWR` | **Power Return** | Ground Plane | PCM/I2S Interface Select (Low = PCM/I2S) |
| 15 | `NC_15` | - | **NC** | NC | Not Connected |
| 16 | `NC_16` | - | **NC** | NC | Not Connected |
| 17 | `UART_RX` | `BT_UART_TX` | **UART In** | U2 (ESP32-S31) | AT Command RX |
| 18 | `UART_TX` | `BT_UART_RX` | **UART Out** | U2 (ESP32-S31) | AT Command TX |
| 19 | `NC_19` | - | **NC** | NC | Not Connected |
| 20 | `PCM_IN` | `I2S_DOUT` | **Audio In** | U2 (ESP32-S31) | I2S Audio RX von S31 MCU |
| 21 | `PCM_OUT` | `I2S_DIN` | **Audio Out** | U2 (ESP32-S31) | I2S Audio TX zur S31 MCU |
| 22 | `PCM_SYNC` | `I2S_WS` | **Clock In** | U2 (ESP32-S31) | I2S Word Select / Frame Sync |
| 23 | `PCM_CLK` | `I2S_BCLK` | **Clock In** | U2 (ESP32-S31) | I2S Bit Clock |
| 24 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 25 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 26 | `ANT` | `BT_RF_AUDIO` | **RF 2.4 GHz** | ANT2 (U.FL) | 50 Ohm RF-Ausgang |
| 27 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 28 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 29 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 30 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 31 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 32 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 33 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 34 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 35 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 36 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |

#### Sub-Chip `U13`: Feasycom FSC-BT802 Bluetooth 5.1 Dual-Mode Modul (Sozius Helm 1 Source) (36-Pad SMD LGA / Castellated Module (9.7x11.5 mm))
> **Manufacturer Datasheet:** [Feasycom FSC-BT802 Bluetooth 5.1 Dual-Mode Modul (Sozius Helm 1 Source)](https://www.feasycom.com/uploads/20210323/FSC-BT802-Datasheet.pdf) | **Pin Definitions:** [Table 3-1: Pin Descriptions (36 Pins V1.4)](https://www.feasycom.com/uploads/20210323/FSC-BT802-Datasheet.pdf#page=6)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `1.8V_OUT` | - | **Power Out** | NC | Interner 1.8V LDO Ausgang (offen lassen) |
| 2 | `VDD_IO` | `VCC_3V3` | **Power In (+3.3V)** | 3.3V Rail | I/O Versorgungsspannung |
| 3 | `VREGENABLE` | `HELM1_EN` | **Control In** | U2 (ESP32-S31) | Power Enable Active High |
| 4 | `RESETB` | `VCC_3V3` | **Control In** | 3.3V Rail | Hardware Reset (Internal Pullup) |
| 5 | `NC_5` | - | **NC** | NC | Not Connected |
| 6 | `NC_6` | - | **NC** | NC | Not Connected |
| 7 | `NC_7` | - | **NC** | NC | Not Connected |
| 8 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 9 | `VBAT_IN` | `VCC_3V3` | **Power In (+3.3V)** | 3.3V Rail | Hauptversorgung |
| 10 | `NC_10` | - | **NC** | NC | Not Connected |
| 11 | `NC_11` | - | **NC** | NC | Not Connected |
| 12 | `NC_12` | - | **NC** | NC | Not Connected |
| 13 | `NC_13` | - | **NC** | NC | Not Connected |
| 14 | `SPI_PCM_SEL` | `GND_PWR` | **Power Return** | Ground Plane | PCM/I2S Interface Select (Low = PCM/I2S) |
| 15 | `NC_15` | - | **NC** | NC | Not Connected |
| 16 | `NC_16` | - | **NC** | NC | Not Connected |
| 17 | `UART_RX` | `HELM1_UART_TX` | **UART In** | U2 (ESP32-S31) | AT Command RX |
| 18 | `UART_TX` | `HELM1_UART_RX` | **UART Out** | U2 (ESP32-S31) | AT Command TX |
| 19 | `NC_19` | - | **NC** | NC | Not Connected |
| 20 | `PCM_IN` | `I2S_DOUT` | **Audio In** | U2 (ESP32-S31) | I2S Audio RX von S31 MCU |
| 21 | `PCM_OUT` | `HELM1_I2S_DIN` | **Audio Out** | U2 (ESP32-S31) | I2S Audio TX zur S31 MCU |
| 22 | `PCM_SYNC` | `I2S_WS` | **Clock In** | U2 (ESP32-S31) | I2S Word Select / Frame Sync |
| 23 | `PCM_CLK` | `I2S_BCLK` | **Clock In** | U2 (ESP32-S31) | I2S Bit Clock |
| 24 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 25 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 26 | `ANT` | `HELM1_RF_2G4` | **RF 2.4 GHz** | ANT4 (Johanson) | 50 Ohm RF-Ausgang |
| 27 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 28 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 29 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 30 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 31 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 32 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 33 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 34 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 35 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 36 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |

#### Sub-Chip `U14`: Feasycom FSC-BT802 Bluetooth 5.1 Dual-Mode Modul (Fahrer Helm 2 Source) (36-Pad SMD LGA / Castellated Module (9.7x11.5 mm))
> **Manufacturer Datasheet:** [Feasycom FSC-BT802 Bluetooth 5.1 Dual-Mode Modul (Fahrer Helm 2 Source)](https://www.feasycom.com/uploads/20210323/FSC-BT802-Datasheet.pdf) | **Pin Definitions:** [Table 3-1: Pin Descriptions (36 Pins V1.4)](https://www.feasycom.com/uploads/20210323/FSC-BT802-Datasheet.pdf#page=6)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `1.8V_OUT` | - | **Power Out** | NC | Interner 1.8V LDO Ausgang (offen lassen) |
| 2 | `VDD_IO` | `VCC_3V3` | **Power In (+3.3V)** | 3.3V Rail | I/O Versorgungsspannung |
| 3 | `VREGENABLE` | `HELM2_EN` | **Control In** | U2 (ESP32-S31) | Power Enable Active High |
| 4 | `RESETB` | `VCC_3V3` | **Control In** | 3.3V Rail | Hardware Reset (Internal Pullup) |
| 5 | `NC_5` | - | **NC** | NC | Not Connected |
| 6 | `NC_6` | - | **NC** | NC | Not Connected |
| 7 | `NC_7` | - | **NC** | NC | Not Connected |
| 8 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 9 | `VBAT_IN` | `VCC_3V3` | **Power In (+3.3V)** | 3.3V Rail | Hauptversorgung |
| 10 | `NC_10` | - | **NC** | NC | Not Connected |
| 11 | `NC_11` | - | **NC** | NC | Not Connected |
| 12 | `NC_12` | - | **NC** | NC | Not Connected |
| 13 | `NC_13` | - | **NC** | NC | Not Connected |
| 14 | `SPI_PCM_SEL` | `GND_PWR` | **Power Return** | Ground Plane | PCM/I2S Interface Select (Low = PCM/I2S) |
| 15 | `NC_15` | - | **NC** | NC | Not Connected |
| 16 | `NC_16` | - | **NC** | NC | Not Connected |
| 17 | `UART_RX` | `HELM2_UART_TX` | **UART In** | U2 (ESP32-S31) | AT Command RX |
| 18 | `UART_TX` | `HELM2_UART_RX` | **UART Out** | U2 (ESP32-S31) | AT Command TX |
| 19 | `NC_19` | - | **NC** | NC | Not Connected |
| 20 | `PCM_IN` | `I2S_DOUT` | **Audio In** | U2 (ESP32-S31) | I2S Audio RX von S31 MCU |
| 21 | `PCM_OUT` | `HELM2_I2S_DIN` | **Audio Out** | U2 (ESP32-S31) | I2S Audio TX zur S31 MCU |
| 22 | `PCM_SYNC` | `I2S_WS` | **Clock In** | U2 (ESP32-S31) | I2S Word Select / Frame Sync |
| 23 | `PCM_CLK` | `I2S_BCLK` | **Clock In** | U2 (ESP32-S31) | I2S Bit Clock |
| 24 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 25 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 26 | `ANT` | `HELM2_RF_2G4` | **RF 2.4 GHz** | ANT5 (Johanson) | 50 Ohm RF-Ausgang |
| 27 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 28 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 29 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 30 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 31 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 32 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 33 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 34 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 35 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |
| 36 | `GND` | `GND_PWR` | **Power Return** | Ground Plane | Modul-Masse |

#### Sub-Chip `U10`: Semtech SX1262 LoRa 868 MHz Transceiver (QFN-24 (4x4 mm))
> **Manufacturer Datasheet:** [Semtech SX1262 LoRa 868 MHz Transceiver](https://semtech.my.salesforce.com/sfc/p/#E0000000JelG/a/2R000000HT76/bvyK.51kF34K_iR49Q04kHjG4s3E2_q2kM8Q6u2k7d4) | **Pin Definitions:** [Section 4: Pinout & Pin Description (QFN-24)](https://semtech.my.salesforce.com/sfc/p/#E0000000JelG/a/2R000000HT76/bvyK.51kF34K_iR49Q04kHjG4s3E2_q2kM8Q6u2k7d4)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `NRESET` | `LORA_RST` | **Control In** | U2 (ESP32-S31) | Hardware Reset Active Low |
| 10 | `RFI_P / RFO` | `LORA_RF_868` | **RF Sub-GHz** | ANT1 (U.FL) | LoRa HF-Ausgang (ETSI h1.4 +14 dBm / h1.6 CH4 869.525 MHz bis +22 dBm PA) |
| 14 | `BUSY` | `LORA_BUSY` | **Digital Out** | U2 (ESP32-S31) | LoRa Modem Busy Indicator |
| 15 | `DIO1` | `LORA_DIO1` | **Digital Out** | U2 (ESP32-S31) | LoRa Paket-Interrupt / TX-Done IRQ |
| 18 | `MISO` | `SPI_MISO` | **SPI MISO** | U2 (ESP32-S31) | SPI Serial Data Out |
| 19 | `MOSI` | `SPI_MOSI` | **SPI MOSI** | U2 (ESP32-S31) | SPI Serial Data In |
| 20 | `SCK` | `SPI_SCK` | **SPI CLK** | U2 (ESP32-S31) | SPI Serial Clock |
| 21 | `NSS` | `LORA_NSS` | **SPI CS** | U2 (ESP32-S31) | SPI Chip Select Active Low |

#### Sub-Chip `U6`: TI TCAN334G Automotive 3.3V CAN-FD Transceiver (SOIC-8)
> **Manufacturer Datasheet:** [TI TCAN334G Automotive 3.3V CAN-FD Transceiver](https://www.ti.com/lit/ds/symlink/tcan334g.pdf) | **Pin Definitions:** [Pin Functions (SOIC-8)](https://www.ti.com/lit/ds/symlink/tcan334g.pdf#page=4)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `TXD` | `CAN_TX` | **Digital In** | U2 (ESP32-S31) | CAN Sendedaten von ESP32-S31 TWAI |
| 4 | `RXD` | `CAN_RX` | **Digital Out** | U2 (ESP32-S31) | CAN Empfangsdaten an ESP32-S31 TWAI |
| 6 | `CANL` | `CAN_L` | **CAN Bus** | J1.5 | Differenzielle CAN-Bus-Leitung LOW |
| 7 | `CANH` | `CAN_H` | **CAN Bus** | J1.4 | Differenzielle CAN-Bus-Leitung HIGH |

---

<a id="pcba-03"></a>
## PCBA 03: Universal Smart Cartridge Pod Interface

> **MCU:** `-`

### PCBA 03 – External Connectors

#### Connector `J1`: J_BUS (Backbone Bus-Eingang von Zentralbox)
> **Type:** `JST-GH 4-Pin 1.25mm SMD Vertikal (BM04B-GHS-TBT)` | **Mating Connector:** `JST GHR-04V-S (AWG26-30)`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **1** | `VCC_BUS` | **Power In (+12V...+20V)** | Bordnetz-/PD-Speisung von Zentralbox (abgesichert 30W) |
| **2** | `GND` | **Power Return** | Leistungs- und Signalmasse |
| **3** | `USB_DP` | **USB 2.0 D+** | USB 2.0 High-Speed D+ zur Zentralbox |
| **4** | `USB_DM` | **USB 2.0 D-** | USB 2.0 High-Speed D- zur Zentralbox |
| **MP** | `GND` | **Shield** | Rastlaschen auf Masse-Plane gelegt |

#### Connector `J2`: J_USB_OUT (In-Bag 30W USB-PD Ladedose)
> **Type:** `JST-GH 4-Pin 1.25mm SMD Vertikal (BM04B-GHS-TBT)` | **Mating Connector:** `JST GHR-04V-S (AWG26-30)`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **1** | `VBUS_30W` | **Power Out (+5V..+20V)** | Geregelte 30W USB-PD Ladespannung (SW3516) |
| **2** | `GND` | **Power Return** | Ladeleistungs-Rückstrom |
| **3** | `CC1` | **PD Config** | Configuration Channel 1 für USB-PD Aushandlung |
| **4** | `CC2` | **PD Config** | Configuration Channel 2 für USB-PD Aushandlung |
| **MP** | `GND` | **Shield** | Rastlaschen auf Masse-Plane |

#### Connector `J3`: J_ACT (4-Kanal Mechatronik-Aktuatorschiene)
> **Type:** `JST-SH 8-Pin 1.0mm SMD Vertikal (BM08B-SRSS-TB)` | **Mating Connector:** `JST SHR-08V-S-B (AWG28-30)`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **1** | `GND` | **Power Return** | Massebezug |
| **2** | `GND` | **Power Return** | Massebezug |
| **3** | `ACT_4` | **Open-Drain Out** | Aktuator 4 (Mesh-Taste, geschaltet via Q4 AO3400A) |
| **4** | `ACT_3` | **Open-Drain Out** | Aktuator 3 (Center-Taste, geschaltet via Q3 AO3400A) |
| **5** | `ACT_2` | **Open-Drain Out** | Aktuator 2 (Minus-Taste, geschaltet via Q2 AO3400A) |
| **6** | `ACT_1` | **Open-Drain Out** | Aktuator 1 (Plus-Taste, geschaltet via Q1 AO3400A) |
| **7** | `VCC_5V_PROT` | **Power Out (+5V)** | Polyfuse-geschützte 5V Speisung für Aktuatoren |
| **8** | `VCC_5V_PROT` | **Power Out (+5V)** | Polyfuse-geschützte 5V Speisung für Aktuatoren |
| **MP** | `GND` | **Shield** | Rastlaschen auf Masse |

#### Connector `J4`: J_AUDIO_PWR (Hybrid Intercom & OMM Module Header)
> **Type:** `JST-SH 8-Pin 1.0mm SMD Vertikal (BM08B-SRSS-TB)` | **Mating Connector:** `JST SHR-08V-S-B (AWG28-30)`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **1** | `GND` | **Power Return** | Gemeinsame Signal- und Lastmasse |
| **2** | `VCC_5V_PROT` | **Power Out (+5V)** | Polyfuse-geschützte 5V Speisung (F1 1.1A gesichert) |
| **3** | `GND` | **Power Return** | Massebezug |
| **4** | `POD_IO_DP_L` | **Dual-Mode I/O** | Modus A: Line-In Links / Modus B: OMM USB D+ |
| **5** | `POD_IO_DM_R` | **Dual-Mode I/O** | Modus A: Line-In Rechts / Modus B: OMM USB D- |
| **6** | `OMM_DETECT` | **Control In** | Mode-Sense (HIGH 3.3V = Analog-Codec, LOW 0V = Digital-OMM USB Host) |
| **7** | `VOICE_OUT` | **Analog Audio Out** | Modus A: Sprache vom ES8388 DAC an Headset Mic-In |
| **8** | `PTT_BTN` | **Digital In** | Hardware PTT-Taster (Active-Low gegen Masse, 10k PU) |
| **MP** | `GND` | **Shield** | Rastlaschen auf Masse |

### PCBA 03 – MCU Pinout Matrix (`-`)

| Pad | Signal / KiCad Net | ESP32 GPIO | Firmware Define | Target / IC | Signal Type & Electrical Spec |
| :---: | :--- | :---: | :--- | :--- | :--- |
| 3 | `VCC_3V3` | - | - | 3.3V Power Rail | **Power** – Betriebsspannung ESP32-C6 (3.0V - 3.6V) |
| 5 | `PTT_BTN` | GPIO 2 | `PIN_POD_PTT_BTN` | J4.8 | **Digital In** – Hardware PTT-Taster Eingang (Active Low, 10k Pull-Up) |
| 6 | `ACT3_GATE` | GPIO 3 | `PIN_ACT3_CENTER` | Q3 Gate (AO3400A) | **Digital Out** – Mechatronik Aktuator 3 Gate (Center / Phone Taste) |
| 8 | `VCC_3V3` | - | - | VCC_3V3 Pull-Up | **Power/Reset** – Chip Enable / Hardware Reset |
| 9 | `ACT4_GATE` | GPIO 4 | `PIN_ACT4_MESH` | Q4 Gate (AO3400A) | **Digital Out** – Mechatronik Aktuator 4 Gate (Mesh Taste) |
| 10 | `ACT1_GATE` | GPIO 5 | `PIN_ACT1_PLUS` | Q1 Gate (AO3400A) | **Digital Out** – Mechatronik Aktuator 1 Gate (Plus / Vol+ Taste, Active High via Q1 AO3400A) |
| 12 | `OMM_DETECT` | GPIO 0 | `PIN_OMM_DETECT` | J4.6 / U4.1, U4.5 / R9 Pull-Up | **Digital In** – OMM Kabelerkennung (HIGH = Sena/Cardo via Codec, LOW = OMM via CH554E USB-Host) |
| 13 | `I2C_SCL` | GPIO 1 | `PIN_CODEC_I2C_SCL` | U3.28 / U2 (SW3516) | **I2C_SCL** – I2C Taktleitung (SCL) für ES8388 Audio-Codec & SW3516 30W Ladecontroller |
| 15 | `I2S_MCLK` | GPIO 6 | `PIN_I2S_MCLK` | U3.1 | **I2S_MCLK** – I2S Master-Clock (12.288 MHz an ES8388 Audio-Codec) |
| 16 | `I2S_BCLK` | GPIO 7 | `PIN_I2S_BCLK` | U3.5 / J4 | **I2S_BCLK** – I2S Bit-Clock (3.072 MHz) |
| 17 | `USB_DM` | GPIO 12 | `PIN_POD_USB_DM` | J1.4 | **USB_D-** – Backbone USB 2.0 D- (J_BUS Pin 4) |
| 18 | `USB_DP` | GPIO 13 | `PIN_POD_USB_DP` | J1.3 | **USB_D+** – Backbone USB 2.0 D+ (J_BUS Pin 3) |
| 19 | `I2S_WS` | GPIO 14 | `PIN_I2S_WS` | U3.7 / J4 | **I2S_WS** – I2S Word Select / Frame Sync (48 kHz LRCLK an ES8388 & J4) |
| 20 | `I2S_DOUT` | GPIO 15 | `PIN_I2S_DOUT` | U3.6 / J4 | **I2S_DOUT** – I2S Serial Data Out (DAC Data an ES8388 Codec & FSC-BT802) |
| 22 | `ACT2_GATE` | GPIO 8 | `PIN_ACT2_MINUS` | Q2 Gate (AO3400A) | **Digital Out** – Mechatronik Aktuator 2 Gate (Minus / Vol- Taste, Active High via Q2 AO3400A) |
| 23 | `I2C_SDA` | GPIO 9 | `PIN_CODEC_I2C_SDA` | U3.27 / U2 (SW3516) | **I2C_SDA** – I2C Datenleitung (SDA) für ES8388 Audio-Codec & SW3516 |
| 24 | `I2S_DIN` | GPIO 18 | `PIN_I2S_DIN` | U3.8 / J4 | **I2S_DIN** – I2S Serial Data In (ADC Data vom ES8388 Codec) |
| 25 | `DSA_LE` | GPIO 19 | `PIN_DSA_LE` | U9.9 (PE4312) | **SPI_CS** – Latch Enable SPI für PE4312 RF-Dämpfungsglied |
| 26 | `CH554_UART_TX` | GPIO 20 | `PIN_CH554_UART_TX` | U7.7 (CH554E) | **UART_TX** – High-Speed UART TX (2 Mbps) zu CH554E USB-Host Controller |
| 27 | `CH554_UART_RX` | GPIO 21 | `PIN_CH554_UART_RX` | U7.6 (CH554E) | **UART_RX** – High-Speed UART RX (2 Mbps) vom CH554E USB-Host Controller |
| 28 | `DSA_DATA` | GPIO 22 | `PIN_DSA_DATA` | U9.7 (PE4312) | **SPI_MOSI** – Serial Data In SPI für PE4312 RF-Dämpfungsglied |
| 29 | `DSA_CLK` | GPIO 23 | `PIN_DSA_CLK` | U9.8 (PE4312) | **SPI_SCK** – Serial Clock SPI für PE4312 RF-Dämpfungsglied |
| 30 | `BT_UART_RX` | GPIO 17 | `PIN_BT_UART_RX` | U8.18 (FSC-BT802) | **UART_RX** – AT Command RX vom Feasycom FSC-BT802 Bluetooth Modul |
| 31 | `BT_UART_TX` | GPIO 16 | `PIN_BT_UART_TX` | U8.17 (FSC-BT802) | **UART_TX** – AT Command TX an Feasycom FSC-BT802 Bluetooth Modul |

### PCBA 03 – Sub-Chips & Peripheral ICs

#### Sub-Chip `U7`: WCH CH554E USB 2.0 Full-Speed Host Controller (MSOP-10)
> **Manufacturer Datasheet:** [WCH CH554E USB 2.0 Full-Speed Host Controller](https://www.wch-ic.com/downloads/CH554DS1_PDF.html) | **Pin Definitions:** [Section 3: Pin Definitions (MSOP-10)](https://www.wch-ic.com/downloads/CH554DS1_PDF.html#page=5)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 3 | `RXD1 / P1.6` | `CH554_UART_TX` | **UART In** | U1.26 (ESP32-C6 GPIO20) | 3.0 Mbps UART RX vom ESP32-C6 (TX) |
| 4 | `TXD1 / P1.7` | `CH554_UART_RX` | **UART Out** | U1.27 (ESP32-C6 GPIO21) | 3.0 Mbps UART TX zum ESP32-C6 (RX) |
| 5 | `GND` | `GND` | **Power Return** | GND Plane | Massebezug |
| 6 | `UDM` | `OMM_USB_DM` | **USB D-** | U4.7 (TS5A23157) | USB 2.0 Host Datenleitung D- zum OMM-Modul via U4/J4 |
| 7 | `UDP` | `OMM_USB_DP` | **USB D+** | U4.9 (TS5A23157) | USB 2.0 Host Datenleitung D+ zum OMM-Modul via U4/J4 |
| 8 | `GND` | `GND` | **Power Return** | GND Plane | Massebezug |
| 9 | `V33` | `VCC_3V3` | **Power In** | 3.3V Rail (C8 100nF) | 3.3V Versorgungsspannung |
| 10 | `VCC` | `VCC_3V3` | **Power In** | 3.3V Rail | 3.3V Versorgungsspannung |

#### Sub-Chip `U4`: TI TS5A23157 Dual SPDT Analog/USB-Switch (MSOP-10)
> **Manufacturer Datasheet:** [TI TS5A23157 Dual SPDT Analog/USB-Switch](https://www.ti.com/lit/ds/symlink/ts5a23157.pdf) | **Pin Definitions:** [Pin Functions (MSOP-10 / VSSOP-10)](https://www.ti.com/lit/ds/symlink/ts5a23157.pdf#page=3)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `1IN` | `OMM_DETECT` | **Control In** | J4.6 / R9 Pull-Up | Steuereingang Schalter 1 (HIGH=Analog Codec, LOW=Digital OMM) |
| 2 | `1NO` | `AUDIO_IN_L` | **Analog Audio In** | U3.8 (ES8388 LIN1) | Schließer 1: Analog Line-In Links vom OEM Headset |
| 3 | `GND` | `GND` | **Power Return** | GND Plane | Massebezug |
| 4 | `2NO` | `AUDIO_IN_R` | **Analog Audio In** | U3.9 (ES8388 RIN1) | Schließer 2: Analog Line-In Rechts vom OEM Headset |
| 5 | `2IN` | `OMM_DETECT` | **Control In** | J4.6 / R9 Pull-Up | Steuereingang Schalter 2 |
| 6 | `2COM` | `POD_IO_DM_R` | **Dual-Mode I/O** | J4.5 | Gemeinsamer Kontakt 2 zu Pin 5 des Hybrid-Steckers J4 |
| 7 | `2NC` | `OMM_USB_DM` | **USB D-** | U7.6 (CH554E UDM) | Öffner 2: Digital USB D- Verbindung zum CH554E Host |
| 8 | `V+` | `VCC_3V3` | **Power In** | 3.3V Rail | 3.3V Versorgungsspannung |
| 9 | `1NC` | `OMM_USB_DP` | **USB D+** | U7.7 (CH554E UDP) | Öffner 1: Digital USB D+ Verbindung zum CH554E Host |
| 10 | `1COM` | `POD_IO_DP_L` | **Dual-Mode I/O** | J4.4 | Gemeinsamer Kontakt 1 zu Pin 4 des Hybrid-Steckers J4 |

#### Sub-Chip `U3`: Everest Semi ES8388 24-Bit Audio Codec (QFN-28 (4x4 mm))
> **Manufacturer Datasheet:** [Everest Semi ES8388 24-Bit Audio Codec](http://www.everest-semi.com/pdf/ES8388%20DS.pdf) | **Pin Definitions:** [Pin Configuration & Description (QFN-28)](http://www.everest-semi.com/pdf/ES8388%20DS.pdf#page=4)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `MCLK` | `I2S_MCLK` | **Clock In** | U1.15 (ESP32-C6) | I2S Master Clock (12.288 MHz) |
| 5 | `SCLK` | `I2S_BCLK` | **Clock In** | U1.16 (ESP32-C6) | I2S Bit Clock (3.072 MHz) |
| 6 | `DSDIN` | `I2S_DOUT` | **Audio In** | U1.20 (ESP32-C6) | Downlink Audio vom DSP zum DAC |
| 7 | `LRCK` | `I2S_WS` | **Sync In** | U1.19 (ESP32-C6) | I2S Word Select / Frame Sync (48 kHz) |
| 8 | `ASDOUT` | `I2S_DIN` | **Audio Out** | U1.24 (ESP32-C6) | Digitalisiertes Mikrofon-Signal an MCU |
| 11 | `ROUT1` | `VOICE_OUT` | **Analog Out** | J4.7 | Analoger Mikrofon-Pegel Ausgang an OEM-Headset Mic-In |
| 23 | `RIN1` | `AUDIO_IN_R` | **Analog In** | U4.4 (via J4.5) | Analoger Audio-Eingang Rechts vom OEM-Intercom |
| 24 | `LIN1` | `AUDIO_IN_L` | **Analog In** | U4.2 (via J4.4) | Analoger Audio-Eingang Links vom OEM-Intercom |
| 27 | `CDATA` | `I2C_SDA` | **I2C SDA** | U1.23 (ESP32-C6) | I2C Datenleitung zur Codec-Registerprogrammierung |
| 28 | `CCLK` | `I2C_SCL` | **I2C SCL** | U1.13 (ESP32-C6) | I2C Taktleitung zur Codec-Registerprogrammierung |

#### Sub-Chip `U8`: Feasycom FSC-BT802 Bluetooth 5.1 Dual-Mode Modul (CSR8670) (36-Pad SMD LGA / Castellated Module (9.7x11.5 mm))
> **Manufacturer Datasheet:** [Feasycom FSC-BT802 Bluetooth 5.1 Dual-Mode Modul (CSR8670)](https://www.feasycom.com/uploads/20210323/FSC-BT802-Datasheet.pdf) | **Pin Definitions:** [Table 3-1: Pin Descriptions (36 Pins V1.4)](https://www.feasycom.com/uploads/20210323/FSC-BT802-Datasheet.pdf#page=6)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `1.8V_OUT` | - | **Power Out** | NC | Internal 1.8V LDO |
| 2 | `VDD_IO` | `VCC_3V3` | **Power In** | 3.3V Rail | 3.3V Power |
| 3 | `VREGENABLE` | `VCC_3V3` | **Power In** | 3.3V Rail | 3.3V Power |
| 4 | `RESETB` | `VCC_3V3` | **Power In** | 3.3V Rail | 3.3V Power |
| 5 | `NC_5` | - | **NC** | NC | Not Connected |
| 6 | `NC_6` | - | **NC** | NC | Not Connected |
| 7 | `NC_7` | - | **NC** | NC | Not Connected |
| 8 | `GND` | `GND` | **Power Return** | Ground | GND |
| 9 | `VBAT_IN` | `VCC_3V3` | **Power In** | 3.3V Rail | 3.3V Power |
| 10 | `NC_10` | - | **NC** | NC | Not Connected |
| 11 | `NC_11` | - | **NC** | NC | Not Connected |
| 12 | `NC_12` | - | **NC** | NC | Not Connected |
| 13 | `NC_13` | - | **NC** | NC | Not Connected |
| 14 | `SPI_PCM_SEL` | `GND` | **Power Return** | Ground | GND |
| 15 | `NC_15` | - | **NC** | NC | Not Connected |
| 16 | `NC_16` | - | **NC** | NC | Not Connected |
| 17 | `UART_RX` | `BT_UART_TX` | **UART In** | U1.31 (ESP32-C6) | AT RX |
| 18 | `UART_TX` | `BT_UART_RX` | **UART Out** | U1.30 (ESP32-C6) | AT TX |
| 19 | `NC_19` | - | **NC** | NC | Not Connected |
| 20 | `PCM_IN` | `I2S_DOUT` | **Audio In** | U1.20 (ESP32-C6) | I2S DOUT |
| 21 | `PCM_OUT` | `I2S_DIN` | **Audio Out** | U1.24 (ESP32-C6) | I2S DIN |
| 22 | `PCM_SYNC` | `I2S_WS` | **Clock In** | U1.19 (ESP32-C6) | I2S WS |
| 23 | `PCM_CLK` | `I2S_BCLK` | **Clock In** | U1.16 (ESP32-C6) | I2S BCLK |
| 24 | `GND` | `GND` | **Power Return** | Ground | GND |
| 25 | `GND` | `GND` | **Power Return** | Ground | GND |
| 26 | `ANT` | `BT_RF_ATTEN` | **RF 2.4 GHz** | U9.2 (PE4312) | 50 Ohm RF to DSA |
| 27 | `GND` | `GND` | **Power Return** | Ground | GND |
| 28 | `GND` | `GND` | **Power Return** | Ground | GND |
| 29 | `GND` | `GND` | **Power Return** | Ground | GND |
| 30 | `GND` | `GND` | **Power Return** | Ground | GND |
| 31 | `GND` | `GND` | **Power Return** | Ground | GND |
| 32 | `GND` | `GND` | **Power Return** | Ground | GND |
| 33 | `GND` | `GND` | **Power Return** | Ground | GND |
| 34 | `GND` | `GND` | **Power Return** | Ground | GND |
| 35 | `GND` | `GND` | **Power Return** | Ground | GND |
| 36 | `GND` | `GND` | **Power Return** | Ground | GND |

#### Sub-Chip `U9`: pSemi PE4312 6-Bit 50 Ohm Digital Step Attenuator (0 to 31.5 dB) (20-Lead 4x4 mm QFN-20-1EP)
> **Manufacturer Datasheet:** [pSemi PE4312 6-Bit 50 Ohm Digital Step Attenuator (0 to 31.5 dB)](https://www.psemi.com/pdf/datasheets/pe4312ds.pdf) | **Pin Definitions:** [Table 4: Pin Descriptions (20 Pins + Exposed Pad)](https://www.psemi.com/pdf/datasheets/pe4312ds.pdf#page=4)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `VDD` | `VCC_3V3` | **Power In** | 3.3V Rail | Supply Voltage |
| 2 | `RF1` | `BT_RF_ATTEN` | **RF 50 Ohm** | U8.26 (FSC-BT802) | RF In from BT802 |
| 3 | `GND` | `GND` | **Ground** | Ground | GND / Ground Pad |
| 4 | `GND` | `GND` | **Ground** | Ground | GND / Ground Pad |
| 5 | `GND` | `GND` | **Ground** | Ground | GND / Ground Pad |
| 6 | `GND` | `GND` | **Ground** | Ground | GND / Ground Pad |
| 7 | `DATA` | `DSA_DATA` | **Data In** | U1.28 (ESP32-C6) | SPI Serial Data |
| 8 | `CLK` | `DSA_CLK` | **Clock In** | U1.29 (ESP32-C6) | SPI Clock |
| 9 | `LE` | `DSA_LE` | **Control In** | U1.25 (ESP32-C6) | SPI Latch Enable |
| 10 | `VDD` | `VCC_3V3` | **Power In** | 3.3V Rail | Supply Voltage |
| 11 | `GND` | `GND` | **Ground** | Ground | GND / Ground Pad |
| 12 | `RF2` | `BT_RF_ANT` | **RF 50 Ohm** | ANT1 (Johanson 2450AT18A100) | Attenuated RF Output to Ceramic Chip Antenna |
| 13 | `GND` | `GND` | **Ground** | Ground | GND / Ground Pad |
| 14 | `GND` | `GND` | **Ground** | Ground | GND / Ground Pad |
| 15 | `P/S` | `GND` | **Control In** | Ground | Parallel/Serial Mode Select (GND = Serial) |
| 16 | `D0` | `GND` | **Ground** | Ground | GND / Ground Pad |
| 17 | `D1` | `GND` | **Ground** | Ground | GND / Ground Pad |
| 18 | `D2` | `GND` | **Ground** | Ground | GND / Ground Pad |
| 19 | `D3` | `GND` | **Ground** | Ground | GND / Ground Pad |
| 20 | `D4` | `GND` | **Ground** | Ground | GND / Ground Pad |
| 21 | `EP` | `GND` | **Ground** | Ground | GND / Ground Pad |

---

<a id="pcba-05"></a>
## PCBA 05: Universal Front Node

> **MCU:** `-`

### PCBA 05 – External Connectors

#### Connector `J1`: Backbone Bus-Eingang von Zentralbox (Molex J6.1-4)
> **Type:** `JST-GH 4-Pin 1.25mm SMD Horizontal (SM04B-GHS-TB)` | **Mating Connector:** `JST GHR-04V-S (AWG26-30)`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **1** | `VIN_60W` | **Power In (+12V/60W)** | Bordnetz-/PD-Speisung von Zentralbox |
| **2** | `GND` | **Power Return** | Masse Leistungsrückstrom |
| **3** | `USB_UP_DP` | **USB 2.0 D+** | USB 2.0 High-Speed D+ direkt zu ESP32-S31 (U1.55) |
| **4** | `USB_UP_DM` | **USB 2.0 D-** | USB 2.0 High-Speed D- direkt zu ESP32-S31 (U1.54) |
| **MP** | `GND` | **Shield** | Rastlaschen auf Masse |

#### Connector `J4`: Handschuhfach Qi / 5V Aux Power Receptacle
> **Type:** `JST-GH 6-Pin 1.25mm SMD Horizontal (SM06B-GHS-TB)` | **Mating Connector:** `JST GHR-06V-S (AWG24-28)`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **1** | `VBUS_PD1_OUT` | **Power Out (5-20V/30W)** | USB Power Delivery von SW3526 (U5) für Handschuhfach |
| **2** | `GND` | **Power Return** | Masse Leistungsrückstrom für USB-PD |
| **3** | `USB_DN1_CC1` | **CC1** | Type-C Configuration Channel 1 für PD-Aushandlung |
| **4** | `USB_DN1_CC2` | **CC2** | Type-C Configuration Channel 2 für PD-Aushandlung |
| **5** | `VCC_5V` | **Power Out (+5V/3A)** | Gepufferte 5V Hilfsspannung |
| **6** | `GND` | **Power Return** | Masse Leistungsrückstrom |
| **MP** | `SHIELD` | **Shield** | Rastlaschen auf Schirmmasse |

### PCBA 05 – MCU Pinout Matrix (`-`)

| Pad | Signal / KiCad Net | ESP32 GPIO | Firmware Define | Target / IC | Signal Type & Electrical Spec |
| :---: | :--- | :---: | :--- | :--- | :--- |
| 3 | `ESP_EN` | - | - | R1 / C3 / SW1 | **Power/Reset** – Chip Enable / Hardware Reset |
| 4 | `GNSS_TIMEPULSE` | GPIO 2 | - | J6.5 | **Digital In** – u-blox SAM-M10Q 1-PPS Timepulse Synchronization |
| 5 | `GNSS_TXD` | GPIO 3 | - | J6.6 | **UART_RX** – u-blox SAM-M10Q Primary NMEA / UBX Stream RX |
| 6 | `MIC_I2S_WS` | GPIO 4 | `PIN_MIC_I2S_WS` | MK1.2 | **I2S_WS** – Fahrtwindmikrofon Knowles SPH0645 Word Select |
| 7 | `MIC_I2S_BCLK` | GPIO 5 | `PIN_MIC_I2S_BCLK` | MK1.3 | **I2S_BCLK** – Fahrtwindmikrofon Knowles SPH0645 Bit Clock |
| 8 | `BTN_SIG_L_N` | GPIO 0 | `PIN_BTN_SIG_L` | J2.3 | **Digital In** – Linker Spiegeltaster (PTT / Intercom / HFP) |
| 9 | `BTN_SIG_R_N` | GPIO 1 | `PIN_BTN_SIG_R` | J3.3 | **Digital In** – Rechter Spiegeltaster (Action-Cam Tagging / Mode) |
| 10 | `GNSS_RXD` | GPIO 6 | - | J6.7 | **UART_TX** – u-blox SAM-M10Q Configuration Stream TX |
| 11 | `GNSS_RESET_N` | GPIO 7 | - | J6.8 | **Control Out** – u-blox SAM-M10Q Hardware Reset (Active Low) |
| 12 | `MIC_I2S_DATA` | GPIO 35 | `PIN_MIC_I2S_DATA` | MK1.1 | **I2S_DATA** – Fahrtwindmikrofon Knowles SPH0645 Serial Data |
| 13 | `BT_UART_TX` | GPIO 33 | `PIN_BT_UART_TX` | U2.17 | **UART_TX** – AT Command TX an Feasycom FSC-BT802 Pin 17 (CSR8670) |
| 14 | `BT_UART_RX` | GPIO 34 | `PIN_BT_UART_RX` | U2.18 | **UART_RX** – AT Command RX von Feasycom FSC-BT802 Pin 18 (CSR8670) |
| 15 | `GPIO15` | GPIO 20 | - | Testpunkt | **GPIO** – General Purpose I/O (Reserve) |
| 16 | `GPIO16` | GPIO 21 | - | Testpunkt | **GPIO** – General Purpose I/O (Reserve) |
| 17 | `I2C_SDA` | GPIO 22 | `PIN_I2C_SDA` | J6.3 / J9.4 / J11.4 | **I2C_SDA** – Cockpit I2C Data (Sensoren & Dual OLEDs) |
| 18 | `I2C_SCL` | GPIO 23 | `PIN_I2C_SCL` | J6.4 / J9.3 / J11.3 | **I2C_SCL** – Cockpit I2C Clock (400 kHz Fast-Mode) |
| 19 | `WS2812B_DIN` | GPIO 24 | `PIN_WS2812B_DIN` | LED1.4 | **Digital Out** – Onboard RGB-Status-LED WS2812B-2020 Data |
| 20 | `BSD_LED_LEFT` | GPIO 25 | `PIN_BSD_LED_L` | Q1.2 -> J2.2 | **Digital Out** – Toter-Winkel-Warn-LED Spiegel Links (BSD) |
| 21 | `BSD_LED_RIGHT` | GPIO 36 | `PIN_BSD_LED_R` | Q1.5 -> J3.2 | **Digital Out** – Toter-Winkel-Warn-LED Spiegel Rechts (BSD) |
| 22 | `AUX_LIGHT_EN` | GPIO 37 | `PIN_AUX_LIGHT_EN` | Q2.3 -> J7.1 | **Digital Out** – Zusatzscheinwerfer High-Power Schaltausgang (12V/10A via MOSFET) |
| 23 | `BT_I2S_BCLK` | GPIO 38 | `PIN_BT_I2S_BCLK` | U2.23 | **I2S_BCLK** – Digital Audio I2S Bit Clock an U2 Feasycom FSC-BT802 (CSR8670) |
| 24 | `BT_I2S_WS` | GPIO 39 | `PIN_BT_I2S_WS` | U2.22 | **I2S_WS** – Digital Audio I2S Word Select / Frame Sync an U2 Feasycom FSC-BT802 |
| 25 | `BT_I2S_DOUT` | GPIO 40 | `PIN_BT_I2S_DOUT` | U2.20 | **I2S_DOUT** – Digital Audio I2S Serial Data Out an U2 (PCM_IN vom FSC-BT802) |
| 27 | `ESP_BOOT` | GPIO 61 | - | SW2 | **Strapping** – Boot Mode Strapping Pin / Service Taster |
| 28 | `BT_I2S_DIN` | GPIO 42 | `PIN_BT_I2S_DIN` | U2.21 | **I2S_DIN** – Digital Audio I2S Serial Data In von U2 (PCM_OUT vom FSC-BT802) |
| 29 | `GPIO29` | GPIO 43 | - | Testpunkt | **GPIO** – General Purpose I/O (Reserve) |
| 30 | `SDIO_CLK` | GPIO 44 | - | U9.11 | **SDIO_CLK** – ESP32-C5-WROOM-1U 5 GHz Wi-Fi 6 SDIO Clock (IO10) |
| 31 | `SDIO_CMD` | GPIO 45 | - | U9.12 | **SDIO_CMD** – ESP32-C5-WROOM-1U 5 GHz Wi-Fi 6 SDIO Command (IO9) |
| 32 | `SDIO_D0` | GPIO 46 | - | U9.10 | **SDIO_D0** – ESP32-C5-WROOM-1U 5 GHz Wi-Fi 6 SDIO Data 0 (IO8) |
| 33 | `SDIO_D1` | GPIO 47 | - | U9.9 | **SDIO_D1** – ESP32-C5-WROOM-1U 5 GHz Wi-Fi 6 SDIO Data 1 (IO7) |
| 34 | `SDIO_D2` | GPIO 54 | - | U9.14 | **SDIO_D2** – ESP32-C5-WROOM-1U 5 GHz Wi-Fi 6 SDIO Data 2 (IO14) |
| 35 | `SDIO_D3` | GPIO 55 | - | U9.13 | **SDIO_D3** – ESP32-C5-WROOM-1U 5 GHz Wi-Fi 6 SDIO Data 3 (IO13) |
| 36 | `C5_EN` | GPIO 59 | `PIN_C5_EN` | U9.3 | **Digital Out** – ESP32-C5-WROOM-1U 5GHz Wi-Fi 6 Chip Enable / Power Gate |
| 37 | `C5_IRQ` | GPIO 58 | `PIN_C5_IRQ` | U9.21 | **Digital In** – ESP32-C5-WROOM-1U 5GHz Wi-Fi 6 Interrupt Request (IO23) |
| 38 | `BT_RST` | GPIO 56 | `PIN_BT_RST` | U2.4 | **Digital Out** – Feasycom FSC-BT802 Hardware Reset Active Low (RESETB) |
| 39 | `BT_EN` | GPIO 57 | `PIN_BT_EN` | U2.3 | **Digital Out** – Feasycom FSC-BT802 Power Enable Active High (VREGENABLE) |
| 54 | `USB_UP_DM` | - | - | J1.4 | **USB_DM** – Native USB 2.0 High-Speed D- (Direct 4-Wire Backbone zu Zentralbox) |
| 55 | `USB_UP_DP` | - | - | J1.3 | **USB_DP** – Native USB 2.0 High-Speed D+ (Direct 4-Wire Backbone zu Zentralbox) |

### PCBA 05 – Sub-Chips & Peripheral ICs

#### Sub-Chip `U2`: Feasycom FSC-BT802 Bluetooth 5.1 Dual-Mode Modul (CSR8670) (36-Pad SMD LGA / Castellated Module (9.7x11.5 mm))
> **Manufacturer Datasheet:** [Feasycom FSC-BT802 Bluetooth 5.1 Dual-Mode Modul (CSR8670)](https://www.feasycom.com/uploads/20210323/FSC-BT802-Datasheet.pdf) | **Pin Definitions:** [Table 3-1: Pin Descriptions (36 Pins V1.4)](https://www.feasycom.com/uploads/20210323/FSC-BT802-Datasheet.pdf#page=6)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `1.8V_OUT` | - | **Power Out** | NC | Interner 1.8V LDO Ausgang (offen lassen) |
| 2 | `VDD_IO` | `VCC_3V3` | **Power In (+3.3V)** | 3.3V Rail | I/O Versorgungsspannung |
| 3 | `VREGENABLE` | `BT_EN` | **Control In** | U1.39 (ESP32-S31) | Power Enable Active High |
| 4 | `RESETB` | `BT_RST` | **Control In** | U1.38 (ESP32-S31) | Hardware Reset Active Low |
| 8 | `GND` | `GND` | **Power Return** | Ground Plane | Modul-Masse |
| 9 | `VBAT_IN` | `VCC_3V3` | **Power In (+3.3V)** | 3.3V Rail | Batterie-/Hauptversorgung |
| 14 | `SPI_PCM_SEL` | `GND` | **Control In** | Ground Plane | PCM/I2S Interface Select (Low = PCM/I2S) |
| 17 | `UART_RX` | `BT_UART_TX` | **UART In** | U1.13 (ESP32-S31) | AT Command RX von S31 MCU |
| 18 | `UART_TX` | `BT_UART_RX` | **UART Out** | U1.14 (ESP32-S31) | AT Command TX an S31 MCU |
| 20 | `PCM_IN` | `BT_I2S_DOUT` | **Audio In** | U1.25 (ESP32-S31) | I2S Audio RX von S31 MCU |
| 21 | `PCM_OUT` | `BT_I2S_DIN` | **Audio Out** | U1.28 (ESP32-S31) | I2S Audio TX zur S31 MCU |
| 22 | `PCM_SYNC` | `BT_I2S_WS` | **Clock In** | U1.24 (ESP32-S31) | I2S Word Select / Frame Sync |
| 23 | `PCM_CLK` | `BT_I2S_BCLK` | **Clock In** | U1.23 (ESP32-S31) | I2S Bit Clock |
| 24 | `GND` | `GND` | **Power Return** | Ground Plane | Modul-Masse |
| 25 | `GND` | `GND` | **Power Return** | Ground Plane | Modul-Masse |
| 26 | `ANT` | `BT_RF_ANT` | **RF 2.4 GHz** | ANT3 (Johanson 2450AT18A100) | 50 Ohm RF-Ausgang an Keramikantenne |
| 27 | `GND` | `GND` | **Power Return** | Ground Plane | Modul-Masse |
| 28 | `GND` | `GND` | **Power Return** | Ground Plane | Modul-Masse |
| 29 | `GND` | `GND` | **Power Return** | Ground Plane | Modul-Masse |
| 30 | `GND` | `GND` | **Power Return** | Ground Plane | Modul-Masse |
| 31 | `GND` | `GND` | **Power Return** | Ground Plane | Modul-Masse |
| 32 | `GND` | `GND` | **Power Return** | Ground Plane | Modul-Masse |
| 33 | `GND` | `GND` | **Power Return** | Ground Plane | Modul-Masse |
| 34 | `GND` | `GND` | **Power Return** | Ground Plane | Modul-Masse |
| 35 | `GND` | `GND` | **Power Return** | Ground Plane | Modul-Masse |
| 36 | `GND` | `GND` | **Power Return** | Ground Plane | Modul-Masse |

#### Sub-Chip `U9`: Espressif ESP32-C5-WROOM-1U-N8R8T2 5 GHz Wi-Fi 6 Co-Prozessor (B.Cu, ESP-Hosted SDIO Slave) (32-Pad SMD Module (18.0x21.2x3.3 mm, -T2 ANT2 Pin 31))

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `GND` | `GND` | **Power Return** | GND Plane | Modul-Masse |
| 2 | `3V3` | `VCC_3V3` | **Power In (+3.3V)** | 3.3V Rail | Versorgungsspannung |
| 3 | `EN` | `C5_EN` | **Control In** | U1.36 + R4/C29 RC | Chip Enable (Active High, RC Power-On Delay) |
| 9 | `IO7 / SDIO_DATA1` | `SDIO_D1` | **SDIO Data** | U1.33 (ESP32-S31) | 4-Bit SDIO Slave Data 1 |
| 10 | `IO8 / SDIO_DATA0` | `SDIO_D0` | **SDIO Data** | U1.32 (ESP32-S31) | 4-Bit SDIO Slave Data 0 |
| 11 | `IO10 / SDIO_CLK` | `SDIO_CLK` | **SDIO Clock** | U1.30 (ESP32-S31) | 4-Bit SDIO Slave Clock |
| 12 | `IO9 / SDIO_CMD` | `SDIO_CMD` | **SDIO Cmd** | U1.31 (ESP32-S31) | 4-Bit SDIO Slave Command |
| 13 | `IO13 / SDIO_DATA3` | `SDIO_D3` | **SDIO Data** | U1.35 (ESP32-S31) | 4-Bit SDIO Slave Data 3 |
| 14 | `IO14 / SDIO_DATA2` | `SDIO_D2` | **SDIO Data** | U1.34 (ESP32-S31) | 4-Bit SDIO Slave Data 2 |
| 21 | `IO23 / HOST_IRQ` | `C5_IRQ` | **IRQ Out** | U1.37 (ESP32-S31) | ESP-Hosted SDIO Host Interrupt / Data Ready |
| 31 | `ANT2 (RF Out)` | `WIFI_5G_RF_ANT` | **RF 5 GHz** | ANT1 (Top-Side Hirose U.FL) | 50 Ohm Durchkontaktierung zur F.Cu U.FL-Buchse ANT1 (-T2 Variante) |

#### Sub-Chip `U5`: Ismartware SW3526 Autonomer 30W USB-PD Fast-Charge Buck Controller (B.Cu) (QFN-24 (4x4 mm))

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1,24 | `VOUT` | `VBUS_PD1_OUT` | **Power Out** | J4 (Glovebox PD) | 30W USB-PD Ausgang (5V/9V/12V) |
| 2-6 | `SW` | `SW_PD1_BUCK` | **Switch Node** | L2 (10 uH) | Synchroner Buck-Schaltknoten |
| 7 | `BST` | `U5_BST` | **Bootstrap** | C27 (100 nF -> SW) | High-Side Gate-Driver Bootstrap |
| 10 | `VDRV` | `U5_VDRV` | **LDO Out** | C28 (1 uF -> GND) | Interner 5V Gate-Treiber LDO |
| 12 | `PSET` | `U5_PSET` | **Config** | R21 (13 kOhm 1% -> GND) | 30W Leistungsbegrenzung |
| 13-16 | `VIN` | `+12V_PROT` | **Power In** | KL15 / +12V_PROT | Geschützte 12V-Bordnetz-Versorgung (SMBJ36CA D4) |
| 18 | `CC1` | `USB_DN1_CC1` | **USB-PD CC** | J4 | USB-C PD Configuration Channel 1 |
| 19 | `CC2` | `USB_DN1_CC2` | **USB-PD CC** | J4 | USB-C PD Configuration Channel 2 |

---

<a id="pcba-07"></a>
## PCBA 07: 2-in-1 LoRa Smart-Keyfob & Acoustic Pager

> **MCU:** `-`

### PCBA 07 – External Connectors

#### Connector `J1`: LiPo Akku-Anschluss (150 mAh Zelle)
> **Type:** `JST-SH 2-Pin 1.0mm SMD Vertikal (BM02B-SRSS-TB)` | **Mating Connector:** `JST SHR-02V-S-B (AWG28-30)`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **1** | `VBAT` | **Power In (+3.7V)** | LiPo Akku Pluspol (3.0V .. 4.2V) |
| **2** | `GND` | **Power Return** | LiPo Akku Masse |
| **MP** | `GND` | **Shield** | Rastlaschen auf Masse |

#### Connector `J3`: Qi Drahtlos-Ladespule Eingang
> **Type:** `JST-SH 2-Pin 1.0mm SMD Vertikal (BM02B-SRSS-TB)` | **Mating Connector:** `JST SHR-02V-S-B (AWG28-30)`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **1** | `QI_AC1` | **AC In** | Resonanz-Empfangsspule Anschluss 1 |
| **2** | `QI_AC2` | **AC In** | Resonanz-Empfangsspule Anschluss 2 |
| **MP** | `GND` | **Shield** | Rastlaschen auf Masse |

### PCBA 07 – MCU Pinout Matrix (`-`)

| Pad | Signal / KiCad Net | ESP32 GPIO | Firmware Define | Target / IC | Signal Type & Electrical Spec |
| :---: | :--- | :---: | :--- | :--- | :--- |
| 1 | `BLE_ANT_50R` | - | - | ANT2 (2.4 GHz Antenna) | **RF_50_OHM** – 2.4 GHz BLE HF-Antennenausgang (LNA_IN) |
| 2 | `VCC_3V3` | - | - | 3.3V Power Rail | **Power** – Analoge Betriebsspannung 3.3V |
| 3 | `VCC_3V3` | - | - | 3.3V Power Rail | **Power** – Analoge Betriebsspannung 3.3V |
| 4 | `BAT_SENSE` | GPIO 0 | `KEYFOB_PIN_BAT_SENSE` | R10/R11 (100k/100k) | **ADC1_CH0** – Analoge Akkuspannungsmessung LiPo |
| 5 | `LORA_DIO1` | GPIO 1 | `KEYFOB_PIN_LORA_DIO1` | U2.15 (SX1262) | **Digital In / IRQ** – SX1262 LoRa Packet RX/TX Interrupt |
| 6 | `BTN_ARM_N` | GPIO 2 | `PIN_KEYFOB_BTN_ARM` | SW1 | **RTC GPIO Wakeup** – Taster 1 (Arm/Disarm, Active-Low mit Pull-Up, ESP32-C3 RTC Deep-Sleep Wakeup) |
| 7 | `ESP_EN` | - | - | R3/C3 | **Power/Reset** – Chip Enable / Hardware Reset |
| 8 | `BTN_SOS_N` | GPIO 3 | `PIN_KEYFOB_BTN_SOS` | SW2 | **RTC GPIO Wakeup** – Taster 2 (SOS/Find-Bike, Active-Low mit Pull-Up, ESP32-C3 RTC Deep-Sleep Wakeup) |
| 9 | `LORA_SCK` | GPIO 4 | `KEYFOB_PIN_LORA_SCK` | U2.20 (SX1262) | **FSPI_CLK** – SX1262 LoRa SPI Serial Clock (FSPIHD/CLK) |
| 10 | `LORA_NSS` | GPIO 5 | `KEYFOB_PIN_LORA_NSS` | U2.21 (SX1262) | **FSPI_CS** – SX1262 LoRa Chip Select (Active Low) |
| 11 | `VCC_3V3` | - | - | 3.3V Power Rail | **Power** – Betriebsspannung RTC Domäne |
| 12 | `LORA_BUSY` | GPIO 6 | `KEYFOB_PIN_LORA_BUSY` | U2.14 (SX1262) | **Digital In** – SX1262 LoRa Transceiver Busy Line |
| 13 | `LORA_RESET` | GPIO 7 | `KEYFOB_PIN_LORA_RESET` | U2.1 (SX1262) | **Digital Out** – SX1262 LoRa Transceiver Hardware Reset |
| 14 | `LED_DATA` | GPIO 8 | `KEYFOB_PIN_LED_DATA` | D1.4 | **Digital Out** – WS2812B-2020 Smart RGB Status-LED Datenleitung |
| 15 | `LORA_MISO` | GPIO 9 | `PIN_KEYFOB_LORA_MISO` | U2.18 (SX1262) | **SPI2_MISO** – SX1262 SPI MISO (Hi-Z bei NSS=1, strapping-safe auf GPIO 9) |
| 16 | `LORA_MOSI` | GPIO 10 | `PIN_KEYFOB_LORA_MOSI` | U2.19 (SX1262) | **SPI2_MOSI** – SX1262 SPI MOSI |
| 17 | `VCC_3V3` | - | - | 3.3V Power Rail | **Power** – Betriebsspannung CPU Domäne |
| 18 | `NC` | - | - | NC | **SIP_FLASH_NC** – Intern für C3FH4 SIP Flash belegt (darf extern nicht kontaktiert werden) |
| 19 | `NC` | - | - | NC | **SIP_FLASH_NC** – Intern für C3FH4 SIP Flash belegt (darf extern nicht kontaktiert werden) |
| 20 | `NC` | - | - | NC | **SIP_FLASH_NC** – Intern für C3FH4 SIP Flash belegt (darf extern nicht kontaktiert werden) |
| 21 | `NC` | - | - | NC | **SIP_FLASH_NC** – Intern für C3FH4 SIP Flash belegt (darf extern nicht kontaktiert werden) |
| 22 | `NC` | - | - | NC | **SIP_FLASH_NC** – Intern für C3FH4 SIP Flash belegt (darf extern nicht kontaktiert werden) |
| 23 | `NC` | - | - | NC | **SIP_FLASH_NC** – Intern für C3FH4 SIP Flash belegt (darf extern nicht kontaktiert werden) |
| 24 | `NC` | - | - | NC | **SIP_FLASH_NC** – Intern für C3FH4 SIP Flash belegt (darf extern nicht kontaktiert werden) |
| 25 | `USB_DM` | GPIO 18 | `KEYFOB_PIN_USB_DM` | J2.2 (USB D-) | **USB_D-** – Nativer USB Serial/JTAG Controller D- |
| 26 | `USB_DP` | GPIO 19 | `KEYFOB_PIN_USB_DP` | J2.3 (USB D+) | **USB_D+** – Nativer USB Serial/JTAG Controller D+ |
| 27 | `BUZZER_PWM` | GPIO 20 | `KEYFOB_PIN_BUZZER_PWM` | LS1 (CPT-9019S) | **LEDC_PWM** – Akustischer Pager 9mm Piezo-Summer PWM |
| 28 | `CHG_STAT` | GPIO 21 | `KEYFOB_PIN_CHG_STAT` | U3.5 (BQ51050B) | **Digital In** – Qi Wireless Ladestatus (Active-Low) |
| 29 | `XTAL2` | - | - | Y1.3 (40 MHz) | **Oscillator** – 40 MHz Quarz Oszillator Eingang N |
| 30 | `XTAL1` | - | - | Y1.1 (40 MHz) | **Oscillator** – 40 MHz Quarz Oszillator Eingang P |
| 31 | `VCC_3V3` | - | - | 3.3V Power Rail | **Power** – Analoge Versorgungsspannung 3.3V |
| 32 | `VCC_3V3` | - | - | 3.3V Power Rail | **Power** – Analoge Versorgungsspannung 3.3V |
| 33 | `GND` | - | - | GND Plane mit Thermal Vias | **Power Ground** – Zentrales Massepads & Kühlung |

### PCBA 07 – Sub-Chips & Peripheral ICs

#### Sub-Chip `U2`: Semtech SX1262 LoRa 868 MHz Transceiver (QFN-24 (4x4 mm))
> **Manufacturer Datasheet:** [Semtech SX1262 LoRa 868 MHz Transceiver](https://semtech.my.salesforce.com/sfc/p/#E0000000JelG/a/2R000000HT76/bvyK.51kF34K_iR49Q04kHjG4s3E2_q2kM8Q6u2k7d4) | **Pin Definitions:** [Section 4: Pinout & Pin Description (QFN-24)](https://semtech.my.salesforce.com/sfc/p/#E0000000JelG/a/2R000000HT76/bvyK.51kF34K_iR49Q04kHjG4s3E2_q2kM8Q6u2k7d4)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `NRESET` | `LORA_RST` | **Control In** | U1 (ESP32-C3) | Hardware Reset Active Low |
| 10 | `RFI_P / RFO` | `LORA_RF_868` | **RF 868 MHz** | Johanson 868M Chip-Antenne | LoRa HF-Ausgang |
| 14 | `BUSY` | `LORA_BUSY` | **Digital Out** | U1 (ESP32-C3) | LoRa Busy Status |
| 15 | `DIO1` | `LORA_DIO1` | **Digital Out** | U1 (ESP32-C3) | LoRa Interrupt IRQ |
| 18 | `MISO` | `SPI_MISO` | **SPI MISO** | U1 (ESP32-C3) | SPI Data Out |
| 19 | `MOSI` | `SPI_MOSI` | **SPI MOSI** | U1 (ESP32-C3) | SPI Data In |
| 20 | `SCK` | `SPI_SCK` | **SPI CLK** | U1 (ESP32-C3) | SPI Clock |
| 21 | `NSS` | `LORA_NSS` | **SPI CS** | U1 (ESP32-C3) | SPI Chip Select Active Low |

#### Sub-Chip `U4`: TI BQ51050BRHLR Qi Wireless Power Receiver & Li-Ion Charger (VQFN-20 / RHL-20 (4.5x3.5 mm))
> **Manufacturer Datasheet:** [TI BQ51050BRHLR Qi Wireless Power Receiver & Li-Ion Charger](https://www.ti.com/lit/ds/symlink/bq51050b.pdf) | **Pin Definitions:** [Table 6-1: Pin Functions (RHL-20)](https://www.ti.com/lit/ds/symlink/bq51050b.pdf#page=4)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `PGND` | `GND` | **Power Ground** | GND Plane | Leistungsmasse |
| 2 | `AC1` | `QI_AC1` | **AC In** | J3.1 (Qi Spule) | Resonanz-Empfangsspule AC1 |
| 3 | `BOOT1` | `QI_BOOT1` | **Bootstrap** | C5 (10nF zu AC1) | Bootstrap Kondensator 1 |
| 4 | `BAT` | `VBAT` | **Power Out** | J1.1 (LiPo Akku) | Li-Ion Ladeausgang (4.20V) |
| 5 | `CLAMP1` | `QI_CLAMP1` | **Resonance** | C7 (470nF zu AC1) | Serienresonanz Clamp 1 |
| 6 | `COMM1` | `QI_COMM1` | **Communication** | C9 (47nF zu AC1) | Qi Modulationskapazität 1 |
| 7 | `/CHG` | `CHG_STAT` | **Open-Drain Out** | U1.28 (ESP32-C3) | Ladezustand Active-Low (10k Pullup) |
| 8 | `AD_EN` | `GND` | **Control In** | GND Plane | Adapter Enable deaktiviert |
| 9 | `AD` | `GND` | **Power In** | GND Plane | Kabel-Adaptereingang auf Masse |
| 10 | `/EN1` | `GND` | **Control In** | GND Plane | Wireless Rx Freigabe 1 |
| 11 | `/EN2` | `GND` | **Control In** | GND Plane | Wireless Rx Freigabe 2 |
| 12 | `ILIM` | `QI_ILIM` | **Analog** | R3 (1.5k zu GND) | Ladestrom-Programmierung (~200mA) |
| 13 | `TS/CTRL` | `QI_TS` | **Analog** | R4 (10k zu GND) | Temperatursinn / Normalbetrieb |
| 14 | `FOD` | `QI_FOD` | **Analog** | R5 (200R zu GND) | Fremdkörpererkennungs-Kalibrierung |
| 15 | `COMM2` | `QI_COMM2` | **Communication** | C10 (47nF zu AC2) | Qi Modulationskapazität 2 |
| 16 | `CLAMP2` | `QI_CLAMP2` | **Resonance** | C8 (470nF zu AC2) | Serienresonanz Clamp 2 |
| 17 | `BOOT2` | `QI_BOOT2` | **Bootstrap** | C6 (10nF zu AC2) | Bootstrap Kondensator 2 |
| 18 | `RECT` | `QI_RECT` | **Power Out** | C11 (4.7uF zu GND) | Gleichrichterausgang Filter |
| 19 | `AC2` | `QI_AC2` | **AC In** | J3.2 (Qi Spule) | Resonanz-Empfangsspule AC2 |
| 20 | `PGND` | `GND` | **Power Ground** | GND Plane | Leistungsmasse |
| 21 | `EPAD` | `GND` | **Power Ground** | GND Plane mit Thermal Vias | Thermisches Massepad (PGND) |

---

<a id="pcba-08"></a>
## PCBA 08: Radar 2.0 Sub-MCU & Visual Warning Wings

> **MCU:** `-`

### PCBA 08 – External Connectors

#### Connector `J1`: Backbone Bus-Eingang von Zentralbox (Molex J6.13-16)
> **Type:** `JST-GH 4-Pin 1.25mm SMD Vertikal (BM04B-GHS-TBT)` | **Mating Connector:** `JST GHR-04V-S (AWG26-30)`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **1** | `VCC_12V` | **Power In (+12V/15W)** | Bordnetz-Speisung von Zentralbox (eFuse CH4) |
| **2** | `GND` | **Power Return** | Leistungs- und Signalmasse |
| **3** | `BUS_DP` | **USB 2.0 D+** | USB 2.0 High-Speed D+ zur Zentralbox |
| **4** | `BUS_DM` | **USB 2.0 D-** | USB 2.0 High-Speed D- zur Zentralbox |
| **MP** | `GND` | **Shield** | Rastlaschen auf Masse |

#### Connector `J2`: MR20 77 GHz Radar-Modul Verbindung
> **Type:** `JST-SH 4-Pin 1.0mm SMD Vertikal (BM04B-SRSS-TB)` | **Mating Connector:** `JST SHR-04V-S-B (AWG28-30)`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **1** | `VCC_12V` | **Power Out (+12V)** | +12V geschaltetes Bordnetz für MR20 Radarmodul (ca. 200 mA @ 12V / 2.5W) |
| **2** | `GND` | **Power Return** | Sensor-Masse |
| **3** | `MR20_TX` | **UART In** | Objekt-Target Stream vom Radar-Modul |
| **4** | `MR20_RX` | **UART Out** | Konfigurationsbefehle an Radar-Modul |

### PCBA 08 – MCU Pinout Matrix (`-`)

| Pad | Signal / KiCad Net | ESP32 GPIO | Firmware Define | Target / IC | Signal Type & Electrical Spec |
| :---: | :--- | :---: | :--- | :--- | :--- |
| 1 | `GND` | - | - | Systemmasse | **Power Ground** – Power Ground |
| 2 | `VCC_3V3` | - | - | 3.3V Power Rail | **Power** – Betriebsspannung ESP32-C5 |
| 3 | `ESP_EN` | - | - | R1 / C1 / SW1 | **Power/Reset** – Chip Enable / Hardware Reset |
| 4 | `MR20_TX` | GPIO 2 | `PIN_MR20_RX` | J2.3 (MR20 TX) | **UART_RX** – Radar Zielvektoren Datenstrom vom Wheeltec MR20 mmWave Modul (115200 Baud) |
| 5 | `MR20_RX` | GPIO 3 | `PIN_MR20_TX` | J2.4 (MR20 RX) | **UART_TX** – Radar Konfigurationsbefehle zum Wheeltec MR20 mmWave Modul |
| 12 | `WS2812_DATA` | GPIO 10 | `PIN_NEOPIXEL` | D1..D36 (Halo Wings) | **Digital Out** – 36-LED Warnflügel Bitstream (18 Links / 18 Rechts für Brems-, Warn- & Abstands-Glow) |
| 13 | `BUS_DM` | GPIO 13 | `PIN_RADAR_USB_DM` | J1.4 | **USB_D-** – Backbone USB 2.0 Client Data Minus zur Zentralbox |
| 14 | `BUS_DP` | GPIO 14 | `PIN_RADAR_USB_DP` | J1.3 | **USB_D+** – Backbone USB 2.0 Client Data Plus zur Zentralbox |
| 15 | `ESP_IO28_BOOT` | GPIO 28 | `PIN_RADAR_BOOT` | SW1 | **Digital In** – Boot Mode Strapping Pin / Manueller Service-Taster |

### PCBA 08 – Sub-Chips & Peripheral ICs

*No separate sub-chips on this assembly.*

---

<a id="pcba-09"></a>
## PCBA 09: OMM 2.4 GHz UCS Helm-Intercom

> **MCU:** `-`

### PCBA 09 – External Connectors

#### Connector `J1`: USB-C IP67 Service- & Ladeport
> **Type:** `USB-C 16-Pin SMD/Hybrid (HRO TYPE-C-31-M-12)` | **Mating Connector:** `Standard USB-C Kabel`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **A1** | `GND` | **Power Return** | Power Ground (unified GND plane) |
| **A4** | `VBUS_5V` | **Power In (+5V)** | 5V USB Ladespannung für BQ24075 |
| **A6** | `USB_DP` | **USB D+** | USB 2.0 Full-Speed D+ zu ESP32-C6 |
| **A7** | `USB_DN` | **USB D-** | USB 2.0 Full-Speed D- zu ESP32-C6 |
| **B6** | `USB_DP` | **USB D+** | USB 2.0 Full-Speed D+ zu ESP32-C6 |
| **B7** | `USB_DN` | **USB D-** | USB 2.0 Full-Speed D- zu ESP32-C6 |
| **B12** | `GND` | **Power Return** | Power Ground (unified GND plane) |

#### Connector `J2`: UCS ECE 22.06 Helm-Headset Audio-Interface
> **Type:** `JST-SH 6-Pin 1.0mm SMD Vertikal (BM06B-SRSS-TB)` | **Mating Connector:** `JST SHR-06V-S-B (AWG28-30)`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **1** | `AUDIO_OUT_L` | **Analog Out** | Lautsprecher Links (32 Ohm Treiber) |
| **2** | `AUDIO_OUT_R` | **Analog Out** | Lautsprecher Rechts (32 Ohm Treiber) |
| **3** | `GND` | **Power Return** | Lautsprechermasse (unified GND plane) |
| **4** | `VOICE_IN` | **Analog In** | Mikrofonsignal Positiv |
| **5** | `GND` | **Power Return** | Mikrofonmasse (unified GND plane) |
| **6** | `BTN_1` | **Digital In** | Helm PTT-Taster gegen Masse |

### PCBA 09 – MCU Pinout Matrix (`-`)

| Pad | Signal / KiCad Net | ESP32 GPIO | Firmware Define | Target / IC | Signal Type & Electrical Spec |
| :---: | :--- | :---: | :--- | :--- | :--- |
| 3 | `VCC_3V3` | - | - | 3.3V Rail | **Power In** – 3.3V Versorgungsspannung |
| 5 | `BTN_1` | GPIO 2 | `OMM_PIN_SW_POWER` | SW1 / J2.6 | **Digital In** – PTT / Power Taster |
| 6 | `BTN_2` | GPIO 3 | `OMM_PIN_SW_MESH` | SW2 | **Digital In** – Mesh / Tri-Band Mode Taster |
| 8 | `VCC_3V3` | - | - | 3.3V Rail | **Power In** – 3.3V Versorgungsspannung |
| 9 | `BTN_3` | GPIO 4 | `OMM_PIN_SW_VOL_UP` | SW3 | **Digital In** – Lautstärke / Kanal Auf |
| 10 | `BTN_4` | GPIO 5 | `OMM_PIN_SW_VOL_DOWN` | SW4 | **Digital In** – Lautstärke / Kanal Ab |
| 12 | `WS2812_DATA` | GPIO 0 | `OMM_PIN_WS2812B` | D1.4 | **Digital Out** – WS2812B RGB Status-LED |
| 13 | `CHG_STAT` | GPIO 1 | `OMM_PIN_CHG_STAT` | U2.11 | **Digital In** – BQ24075 Ladestatusanzeige |
| 15 | `I2C_SCL` | GPIO 6 | `OMM_PIN_I2C_SCL` | U4.28 | **I2C_SCL** – ES8388 Codec I2C Clock |
| 16 | `I2C_SDA` | GPIO 7 | `OMM_PIN_I2C_SDA` | U4.27 | **I2C_SDA** – ES8388 Codec I2C Data |
| 17 | `USB_DN` | GPIO 12 | `OMM_PIN_USB_DN` | J1.A7/B7 | **USB_DM** – USB 2.0 D- Datenleitung |
| 18 | `USB_DP` | GPIO 13 | `OMM_PIN_USB_DP` | J1.A6/B6 | **USB_DP** – USB 2.0 D+ Datenleitung |
| 19 | `SA818_TXD` | GPIO 14 | `OMM_PIN_SA818_TXD` | U3.3 | **UART_TX** – DMR818S UART-RX (57600 Bd Binärprotokoll 0x68) |
| 20 | `SA818_RXD` | GPIO 15 | `OMM_PIN_SA818_RXD` | U3.2 | **UART_RX** – DMR818S UART-TX (57600 Bd Binärprotokoll 0x68) |
| 22 | `SA818_PTT` | GPIO 8 | `OMM_PIN_SA818_PTT` | U3.14 | **Digital Out** – DMR818S PTT Steuerausgang (Active Low) |
| 23 | `SA818_SQL` | GPIO 9 | `OMM_PIN_SA818_SQL` | U3.18 | **Digital In** – DMR818S SPKEN Voice/Audio Active Detect |
| 24 | `SA818_PWR_HL` | GPIO 18 | `OMM_PIN_SA818_PWR_HL` | U3.13 | **Digital Out** – DMR818S CS Sleep/Active Pin (Leistung 0.5W/2W via CMD 0x17) |
| 25 | `I2S_MCLK` | GPIO 19 | `OMM_PIN_I2S_MCLK` | U4.1 | **I2S_MCLK** – I2S Master Clock (12.288 MHz) |
| 26 | `I2S_BCLK` | GPIO 20 | `OMM_PIN_I2S_BCLK` | U4.5 | **I2S_BCLK** – I2S Bit Clock (3.072 MHz) |
| 27 | `I2S_WS` | GPIO 21 | `OMM_PIN_I2S_WS` | U4.7 | **I2S_WS** – I2S Word Select (48 kHz) |
| 28 | `I2S_DOUT` | GPIO 22 | `OMM_PIN_I2S_DOUT` | U4.6 | **I2S_DOUT** – I2S DAC Data Out |
| 29 | `I2S_DIN` | GPIO 23 | `OMM_PIN_I2S_DIN` | U4.8 | **I2S_DIN** – I2S ADC Data In |
| 30 | `BT_UART_RX` | GPIO 17 | `OMM_PIN_BT_UART_RX` | U6.28 | **UART_RX** – UART RX von U6 (ESP32-PICO-V3-02 Bluetooth Co-Prozessor) |
| 31 | `BT_UART_TX` | GPIO 16 | `OMM_PIN_BT_UART_TX` | U6.27 | **UART_TX** – UART TX an U6 (ESP32-PICO-V3-02 Bluetooth Co-Prozessor) |

### PCBA 09 – Sub-Chips & Peripheral ICs

#### Sub-Chip `U3`: NiceRF DMR818S UHF Transceiver [DNP / unbestückt auf PCBA 09] (20-Pad SMD Module (39.5x24.0 mm, 4.50 mm Pitch))

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `MIC_IN` | `SA818_MIC_IN` | **Analog Audio In** | U4.14 (ES8388 ROUT2) | TX-Modulations-Audio vom Codec |
| 2 | `UART-TX` | `SA818_RXD` | **UART Out** | U1.20 (ESP32-C6 RX) | 57600 Bd Binärprotokoll (0x68) TX an MCU |
| 3 | `UART-RX` | `SA818_TXD` | **UART In** | U1.19 (ESP32-C6 TX) | 57600 Bd Binärprotokoll (0x68) RX von MCU |
| 7 | `ANT` | `RF_ANT` | **RF 446 MHz** | J3 (U.FL -> SMA_446) | 50 Ohm UHF RF-Ausgang (0.5 W Low / 2 W High) |
| 11 | `VCC` | `SYS_PWR` | **Power In (3.3-5.0V)** | BQ24075 SYS_PWR | Direkte 1S-LiPo/Power-Path Versorgung |
| 13 | `CS` | `SA818_PWR_HL` | **Control In** | U1.24 (ESP32-C6) | Chip Sleep/Active (HIGH = Aktiv, LOW = Sleep; Leistung via CMD 0x17) |
| 14 | `PTT` | `SA818_PTT` | **Control In** | U1.22 (ESP32-C6) | PTT Sendeaktivierung (Active Low) |
| 16 | `LINE_OUT` | `SA818_AF_OUT` | **Analog Audio Out** | U4.21 (ES8388 RIN2) | RX-Empfangsaudio an Codec |
| 18 | `SPKEN` | `SA818_SQL` | **Digital Out** | U1.23 (ESP32-C6) | Voice / Audio Active Detect (HIGH bei empfangenem Signal) |

#### Sub-Chip `U4`: Everest Semi ES8388 24-Bit Audio Codec (QFN-28 (4x4 mm))
> **Manufacturer Datasheet:** [Everest Semi ES8388 24-Bit Audio Codec](http://www.everest-semi.com/pdf/ES8388%20DS.pdf) | **Pin Definitions:** [Pin Configuration & Description (QFN-28)](http://www.everest-semi.com/pdf/ES8388%20DS.pdf#page=4)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `MCLK` | `I2S_MCLK` | **Clock In** | U1 (ESP32-C6) | I2S Master Clock (12.288 MHz) |
| 5 | `SCLK` | `I2S_BCLK` | **Clock In** | U1 (ESP32-C6) | I2S Bit Clock (3.072 MHz) |
| 6 | `DSDIN` | `I2S_DOUT` | **Audio In** | U1 (ESP32-C6) | Mesh/Funk Audio Stream zum Kopfhörer DAC |
| 7 | `LRCK` | `I2S_WS` | **Sync In** | U1 (ESP32-C6) | I2S Word Select (48 kHz) |
| 8 | `ASDOUT` | `I2S_DIN` | **Audio Out** | U1 (ESP32-C6) | Digitalisiertes Mikrofon-/Funk-Signal an MCU |
| 11 | `ROUT1` | `AUDIO_OUT_R` | **Analog Out** | J_HELMET (Lautsprecher R) | Helmlautsprecher Rechts |
| 12 | `LOUT1` | `AUDIO_OUT_L` | **Analog Out** | J_HELMET (Lautsprecher L) | Helmlautsprecher Links |
| 14 | `ROUT2` | `SA818_MIC_IN` | **Analog Out** | U3.1 (DMR818S MIC_IN) | TX-Audioausgang an DMR818S |
| 21 | `RIN2` | `SA818_AF_OUT` | **Analog In** | U3.16 (DMR818S LINE_OUT) | RX-Audioeingang von DMR818S |
| 24 | `LIN1` | `VOICE_IN` | **Analog In** | J_HELMET (Mikrofon) | Helmmikrofon-Eingang |
| 27 | `CDATA` | `I2C_SDA` | **I2C SDA** | U1.16 (ESP32-C6) | ES8388 Codec I2C Data |
| 28 | `CCLK` | `I2C_SCL` | **I2C SCL** | U1.15 (ESP32-C6) | ES8388 Codec I2C Clock |

#### Sub-Chip `U2`: TI BQ24075 Li-Ion Akkulader & Power-Path PMIC (QFN-16 (3x3 mm))
> **Manufacturer Datasheet:** [TI BQ24075 Li-Ion Akkulader & Power-Path PMIC](https://www.ti.com/lit/ds/symlink/bq24075.pdf) | **Pin Definitions:** [Pin Functions (QFN-16)](https://www.ti.com/lit/ds/symlink/bq24075.pdf#page=4)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 13 | `IN` | `VBUS_USB` | **Power In (+5V)** | J1 (USB-C) | 5V Ladespannungseingang über USB-C |
| 2 | `OUT` | `SYS_PWR` | **Power Out** | LDO / System Rail | System-Betriebsspannung mit unterbrechungsfreier Umschaltung |
| 3 | `BAT` | `BAT_3V7` | **Power (3.7V)** | LiPo Akku | Li-Ion Akku Lade- und Entladeanschluss |
| 11 | `CHG` | `CHG_STAT` | **Digital Out** | U1 (ESP32-C6) | Ladestatusanzeige (Active Low) |

---

<a id="pcba-10"></a>
## PCBA 10: OMM 446 MHz UCS Funk-Intercom (PMR/DMR)

> **MCU:** `-`

### PCBA 10 – External Connectors

#### Connector `J1`: USB-C IP67 Service- & Ladeport
> **Type:** `USB-C 16-Pin SMD/Hybrid (HRO TYPE-C-31-M-12)` | **Mating Connector:** `Standard USB-C Kabel`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **A1** | `GND` | **Power Return** | Power Ground (unified GND plane) |
| **A4** | `VBUS_5V` | **Power In (+5V)** | 5V USB Ladespannung für BQ24075 |
| **A6** | `USB_DP` | **USB D+** | USB 2.0 Full-Speed D+ zu ESP32-C6 |
| **A7** | `USB_DN` | **USB D-** | USB 2.0 Full-Speed D- zu ESP32-C6 |
| **B6** | `USB_DP` | **USB D+** | USB 2.0 Full-Speed D+ zu ESP32-C6 |
| **B7** | `USB_DN` | **USB D-** | USB 2.0 Full-Speed D- zu ESP32-C6 |
| **B12** | `GND` | **Power Return** | Power Ground (unified GND plane) |

#### Connector `J2`: UCS ECE 22.06 Helm-Headset Audio-Interface
> **Type:** `JST-SH 6-Pin 1.0mm SMD Vertikal (BM06B-SRSS-TB)` | **Mating Connector:** `JST SHR-06V-S-B (AWG28-30)`  

| Pin | Signal / KiCad Net | Signal Type | Electrical Specification & Function |
| :---: | :--- | :---: | :--- |
| **1** | `AUDIO_OUT_L` | **Analog Out** | Lautsprecher Links (32 Ohm Treiber) |
| **2** | `AUDIO_OUT_R` | **Analog Out** | Lautsprecher Rechts (32 Ohm Treiber) |
| **3** | `GND` | **Power Return** | Lautsprechermasse (unified GND plane) |
| **4** | `VOICE_IN` | **Analog In** | Mikrofonsignal Positiv |
| **5** | `GND` | **Power Return** | Mikrofonmasse (unified GND plane) |
| **6** | `BTN_1` | **Digital In** | Helm PTT-Taster gegen Masse |

### PCBA 10 – MCU Pinout Matrix (`-`)

| Pad | Signal / KiCad Net | ESP32 GPIO | Firmware Define | Target / IC | Signal Type & Electrical Spec |
| :---: | :--- | :---: | :--- | :--- | :--- |
| 3 | `VCC_3V3` | - | - | 3.3V Rail | **Power In** – 3.3V Versorgungsspannung |
| 5 | `BTN_1` | GPIO 2 | `OMM_PIN_SW_POWER` | SW1 / J2.6 | **Digital In** – PTT / Power Taster |
| 6 | `BTN_2` | GPIO 3 | `OMM_PIN_SW_MESH` | SW2 | **Digital In** – Mesh / Tri-Band Mode Taster |
| 8 | `VCC_3V3` | - | - | 3.3V Rail | **Power In** – 3.3V Versorgungsspannung |
| 9 | `BTN_3` | GPIO 4 | `OMM_PIN_SW_VOL_UP` | SW3 | **Digital In** – Lautstärke / Kanal Auf |
| 10 | `BTN_4` | GPIO 5 | `OMM_PIN_SW_VOL_DOWN` | SW4 | **Digital In** – Lautstärke / Kanal Ab |
| 12 | `WS2812_DATA` | GPIO 0 | `OMM_PIN_WS2812B` | D1.4 | **Digital Out** – WS2812B RGB Status-LED |
| 13 | `CHG_STAT` | GPIO 1 | `OMM_PIN_CHG_STAT` | U2.11 | **Digital In** – BQ24075 Ladestatusanzeige |
| 15 | `I2C_SCL` | GPIO 6 | `OMM_PIN_I2C_SCL` | U4.28 | **I2C_SCL** – ES8388 Codec I2C Clock |
| 16 | `I2C_SDA` | GPIO 7 | `OMM_PIN_I2C_SDA` | U4.27 | **I2C_SDA** – ES8388 Codec I2C Data |
| 17 | `USB_DN` | GPIO 12 | `OMM_PIN_USB_DN` | J1.A7/B7 | **USB_DM** – USB 2.0 D- Datenleitung |
| 18 | `USB_DP` | GPIO 13 | `OMM_PIN_USB_DP` | J1.A6/B6 | **USB_DP** – USB 2.0 D+ Datenleitung |
| 19 | `SA818_TXD` | GPIO 14 | `OMM_PIN_SA818_TXD` | U3.3 | **UART_TX** – DMR818S UART-RX (57600 Bd Binärprotokoll 0x68) |
| 20 | `SA818_RXD` | GPIO 15 | `OMM_PIN_SA818_RXD` | U3.2 | **UART_RX** – DMR818S UART-TX (57600 Bd Binärprotokoll 0x68) |
| 22 | `SA818_PTT` | GPIO 8 | `OMM_PIN_SA818_PTT` | U3.14 | **Digital Out** – DMR818S PTT Steuerausgang (Active Low) |
| 23 | `SA818_SQL` | GPIO 9 | `OMM_PIN_SA818_SQL` | U3.18 | **Digital In** – DMR818S SPKEN Voice/Audio Active Detect |
| 24 | `SA818_PWR_HL` | GPIO 18 | `OMM_PIN_SA818_PWR_HL` | U3.13 | **Digital Out** – DMR818S CS Sleep/Active Pin (Leistung 0.5W/2W via CMD 0x17) |
| 25 | `I2S_MCLK` | GPIO 19 | `OMM_PIN_I2S_MCLK` | U4.1 | **I2S_MCLK** – I2S Master Clock (12.288 MHz) |
| 26 | `I2S_BCLK` | GPIO 20 | `OMM_PIN_I2S_BCLK` | U4.5 | **I2S_BCLK** – I2S Bit Clock (3.072 MHz) |
| 27 | `I2S_WS` | GPIO 21 | `OMM_PIN_I2S_WS` | U4.7 | **I2S_WS** – I2S Word Select (48 kHz) |
| 28 | `I2S_DOUT` | GPIO 22 | `OMM_PIN_I2S_DOUT` | U4.6 | **I2S_DOUT** – I2S DAC Data Out |
| 29 | `I2S_DIN` | GPIO 23 | `OMM_PIN_I2S_DIN` | U4.8 | **I2S_DIN** – I2S ADC Data In |
| 30 | `BT_UART_RX` | GPIO 17 | `OMM_PIN_BT_UART_RX` | U6.28 | **UART_RX** – UART RX von U6 (ESP32-PICO-V3-02 Bluetooth Co-Prozessor) |
| 31 | `BT_UART_TX` | GPIO 16 | `OMM_PIN_BT_UART_TX` | U6.27 | **UART_TX** – UART TX an U6 (ESP32-PICO-V3-02 Bluetooth Co-Prozessor) |

### PCBA 10 – Sub-Chips & Peripheral ICs

#### Sub-Chip `U3`: NiceRF DMR818S DMR Tier I/II & Analog PMR446 Transceiver (0.5 W / 2 W) (20-Pad SMD Module (39.5x24.0 mm, 4.50 mm Pitch))

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `MIC_IN` | `SA818_MIC_IN` | **Analog Audio In** | U4.14 (ES8388 ROUT2) | TX-Modulations-Audio vom Codec |
| 2 | `UART-TX` | `SA818_RXD` | **UART Out** | U1.20 (ESP32-C6 RX) | 57600 Bd Binärprotokoll (0x68) TX an MCU |
| 3 | `UART-RX` | `SA818_TXD` | **UART In** | U1.19 (ESP32-C6 TX) | 57600 Bd Binärprotokoll (0x68) RX von MCU |
| 7 | `ANT` | `RF_ANT` | **RF 446 MHz** | J3 (U.FL -> SMA_446) | 50 Ohm UHF RF-Ausgang (0.5 W Low / 2 W High) |
| 11 | `VCC` | `SYS_PWR` | **Power In (3.3-5.0V)** | BQ24075 SYS_PWR | Direkte 1S-LiPo/Power-Path Versorgung |
| 13 | `CS` | `SA818_PWR_HL` | **Control In** | U1.24 (ESP32-C6) | Chip Sleep/Active (HIGH = Aktiv, LOW = Sleep; Leistung via CMD 0x17) |
| 14 | `PTT` | `SA818_PTT` | **Control In** | U1.22 (ESP32-C6) | PTT Sendeaktivierung (Active Low) |
| 16 | `LINE_OUT` | `SA818_AF_OUT` | **Analog Audio Out** | U4.21 (ES8388 RIN2) | RX-Empfangsaudio an Codec |
| 18 | `SPKEN` | `SA818_SQL` | **Digital Out** | U1.23 (ESP32-C6) | Voice / Audio Active Detect (HIGH bei empfangenem Signal) |

#### Sub-Chip `U4`: Everest Semi ES8388 24-Bit Audio Codec (QFN-28 (4x4 mm))
> **Manufacturer Datasheet:** [Everest Semi ES8388 24-Bit Audio Codec](http://www.everest-semi.com/pdf/ES8388%20DS.pdf) | **Pin Definitions:** [Pin Configuration & Description (QFN-28)](http://www.everest-semi.com/pdf/ES8388%20DS.pdf#page=4)  

| Pad | Pin Name | Signal / KiCad Net | Signal Type | Target / Source | Function & Electrical Spec |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | `MCLK` | `I2S_MCLK` | **Clock In** | U1 (ESP32-C6) | I2S Master Clock (12.288 MHz) |
| 5 | `SCLK` | `I2S_BCLK` | **Clock In** | U1 (ESP32-C6) | I2S Bit Clock (3.072 MHz) |
| 6 | `DSDIN` | `I2S_DOUT` | **Audio In** | U1 (ESP32-C6) | Mesh/Funk Audio Stream zum Kopfhörer DAC |
| 7 | `LRCK` | `I2S_WS` | **Sync In** | U1 (ESP32-C6) | I2S Word Select (48 kHz) |
| 8 | `ASDOUT` | `I2S_DIN` | **Audio Out** | U1 (ESP32-C6) | Digitalisiertes Mikrofon-/Funk-Signal an MCU |
| 11 | `ROUT1` | `AUDIO_OUT_R` | **Analog Out** | J_HELMET (Lautsprecher R) | Helmlautsprecher Rechts |
| 12 | `LOUT1` | `AUDIO_OUT_L` | **Analog Out** | J_HELMET (Lautsprecher L) | Helmlautsprecher Links |
| 14 | `ROUT2` | `SA818_MIC_IN` | **Analog Out** | U3.1 (DMR818S MIC_IN) | TX-Audioausgang an DMR818S |
| 21 | `RIN2` | `SA818_AF_OUT` | **Analog In** | U3.16 (DMR818S LINE_OUT) | RX-Audioeingang von DMR818S |
| 24 | `LIN1` | `VOICE_IN` | **Analog In** | J_HELMET (Mikrofon) | Helmmikrofon-Eingang |
| 27 | `CDATA` | `I2C_SDA` | **I2C SDA** | U1.16 (ESP32-C6) | ES8388 Codec I2C Data |
| 28 | `CCLK` | `I2C_SCL` | **I2C SCL** | U1.15 (ESP32-C6) | ES8388 Codec I2C Clock |

---

*Automatically generated by `tools/generate_pinout_docs.py` from `data/pcba_pinouts.json`.*
