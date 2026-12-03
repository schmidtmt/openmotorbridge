#pragma once

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// =============================================================================
// OpenMotorBridge PCBA 05 - 4-Bit SDIO Bridge Protocol (U1 ESP32-S31 <-> U9 ESP32-C5)
// Hardware Bus: CLK=IO44->IO10, CMD=IO45->IO9, D0=IO46->IO8, D1=IO47->IO7,
//               D2=IO54->IO14, D3=IO55->IO13, IRQ=IO58<-IO23, EN=IO59->EN
// =============================================================================
#define C5_SDIO_FUNC_NUM             1u
#define C5_SDIO_BLOCK_SIZE           512u
#define C5_SDIO_MAX_FRAME_LEN        1600u

// Espressif SDIO Slave Hardware Register Map (Function 1)
#define C5_SDIO_SLAVE_FIFO_BASE      0x1F800u
#define C5_SDIO_REG_HOST_INTR_RAW    0x0050u
#define C5_SDIO_REG_HOST_INTR_ST     0x0058u
#define C5_SDIO_REG_HOST_INTR_CLR    0x00D4u
#define C5_SDIO_REG_HOST_INTR_ENA    0x00DCu
#define C5_SDIO_REG_RX_PKT_LEN       0x0060u  // 20-bit cumulative slave->host byte count
#define C5_SDIO_REG_TX_TOKEN_RDATA   0x0044u  // [27:16] cumulative slave RX buffer count
#define C5_SDIO_REG_HOST_TO_SLV_INT  0x008Cu

// SDIO Function 0 CCCR Registers
#define C5_SDIO_CCCR_IO_ENABLE       0x02u
#define C5_SDIO_CCCR_IO_READY        0x03u
#define C5_SDIO_CCCR_INT_ENABLE      0x04u
#define C5_SDIO_CCCR_BUS_IF_CTRL     0x07u
#define C5_SDIO_FBR_F1_BLKSIZE_LO    0x110u
#define C5_SDIO_FBR_F1_BLKSIZE_HI    0x111u

#define C5_SDIO_INTR_NEW_PKT_BIT     (1u << 23)
#define C5_SDIO_MAGIC                0xC55Du

typedef enum : uint8_t {
    C5_SDIO_PKT_CTRL_CONNECT      = 0x01, // Host -> C5: connect STA to SSID/pass (5 GHz preferred)
    C5_SDIO_PKT_CTRL_DISCONNECT   = 0x02, // Host -> C5: disconnect STA
    C5_SDIO_PKT_CTRL_SCAN         = 0x03, // Host -> C5: passive/active scan for known SSIDs
    C5_SDIO_PKT_CTRL_QUERY_STATUS = 0x04, // Host -> C5: query current link/MAC/RSSI/channel
    C5_SDIO_PKT_EVT_STA_STATUS    = 0x10, // C5 -> Host: link status, MAC, BSSID, RSSI, channel
    C5_SDIO_PKT_EVT_SCAN_RESULT   = 0x11, // C5 -> Host: scan presence & RSSI summary
    C5_SDIO_PKT_ETH_DATA          = 0x20, // Bidirectional IEEE 802.3 L2 Ethernet frame
} C5SdioPktType_t;

typedef struct __attribute__((packed)) {
    uint16_t magic;        // C5_SDIO_MAGIC (0xC55D)
    uint8_t  pkt_type;     // C5SdioPktType_t
    uint8_t  flags;        // Reserved / band flags
    uint16_t payload_len;  // Payload byte count following this header
    uint16_t seq;          // Monotonic sequence number
} C5SdioFrameHdr_t;

typedef struct __attribute__((packed)) {
    char    ssid[33];
    char    pass[65];
    uint8_t prefer_5ghz;   // 1 = lock/prefer 5 GHz Wi-Fi 6 (Phone Hotspot), 0 = Dual-Band Auto (Home Wi-Fi)
    uint8_t role;          // WifiNetworkRole
} C5SdioConnectCmd_t;

typedef struct __attribute__((packed)) {
    char    phone_ssid[33];
    char    home_ssid[33];
} C5SdioScanCmd_t;

typedef struct __attribute__((packed)) {
    uint8_t associated;    // 1 = Wi-Fi STA associated with AP, 0 = disconnected
    uint8_t band_5ghz;     // 1 = 5 GHz channel (>= 36), 0 = 2.4 GHz
    int8_t  rssi_dbm;      // Live AP RSSI in dBm
    uint8_t channel;       // Primary Wi-Fi channel
    uint8_t sta_mac[6];    // U9 ESP32-C5 STA MAC address (programmed into U1 esp_netif)
    uint8_t bssid[6];      // Connected AP BSSID
    char    ssid[33];      // Connected SSID
} C5SdioStaStatusEvt_t;

typedef struct __attribute__((packed)) {
    uint8_t phone_found;
    uint8_t home_found;
    int8_t  phone_rssi;
    int8_t  home_rssi;
    uint8_t phone_channel;
    uint8_t home_channel;
} C5SdioScanResultEvt_t;

#ifdef __cplusplus
}
#endif
