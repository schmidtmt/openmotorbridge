#include "e22_wifi_uplink_manager.h"
#include "front_node_config.h"
#include "usb_vehicle_backbone.h"
#include "agps_client.h"
#include "c5_sdio_protocol.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "driver/gpio.h"
#include "driver/sdmmc_host.h"
#include "sdmmc_cmd.h"
#include "esp_log.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_heap_caps.h"
#include "nvs.h"
#include "lwip/sockets.h"
#include "lwip/inet.h"

#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <stdio.h>

static const char *TAG = "C5_WIFI_UPLINK";
#define NVS_NS_WIFI_PROF "omb_wifi_prof"

// Static SDIO host state (kept out of header to avoid exposing sdmmc_card_t globally)
static sdmmc_card_t s_sdio_card = {};
static SemaphoreHandle_t s_sdio_mutex = NULL;
static TaskHandle_t s_sdio_rx_task = NULL;
static uint8_t *s_sdio_tx_dma_buf = NULL;
static uint8_t *s_sdio_rx_dma_buf = NULL;

// Custom esp_netif L2 IO driver bridging U1 lwIP <-> U9 ESP32-C5 4-Bit SDIO
struct C5NetifDriver {
    esp_netif_driver_base_t base;
    E22WifiUplinkManager *owner;
};
static C5NetifDriver s_netif_driver = {};

static esp_err_t c5_netif_transmit(void *h, void *buffer, size_t len) {
    C5NetifDriver *drv = static_cast<C5NetifDriver *>(h);
    if (!drv || !drv->owner || !buffer || len == 0) return ESP_ERR_INVALID_ARG;
    return drv->owner->sdio_send_eth_frame(buffer, len);
}

static void c5_netif_free_rx_buf(void *h, void *buffer) {
    (void)h;
    if (buffer) free(buffer);
}

static esp_err_t c5_netif_post_attach(esp_netif_t *esp_netif, esp_netif_iodriver_handle args) {
    C5NetifDriver *drv = static_cast<C5NetifDriver *>(args);
    drv->base.netif = esp_netif;

    const esp_netif_driver_ifconfig_t driver_ifconfig = {
        .handle = drv,
        .transmit = c5_netif_transmit,
        .transmit_wrap = NULL,
        .driver_free_rx_buffer = c5_netif_free_rx_buf,
        .driver_set_mac_filter = NULL,
    };
    return esp_netif_set_driver_config(esp_netif, &driver_ifconfig);
}

static void c5_ip_event_handler(void *arg, esp_event_base_t event_base,
                                int32_t event_id, void *event_data) {
    (void)event_base;
    E22WifiUplinkManager *mgr = static_cast<E22WifiUplinkManager *>(arg);
    if (mgr) {
        mgr->handle_ip_event(event_id, event_data);
    }
}

static void c5_sdio_rx_task_entry(void *arg) {
    E22WifiUplinkManager *mgr = static_cast<E22WifiUplinkManager *>(arg);
    if (mgr) {
        mgr->sdio_rx_task_loop();
    }
    vTaskDelete(NULL);
}

E22WifiUplinkManager& E22WifiUplinkManager::instance() {
    static E22WifiUplinkManager s_instance;
    return s_instance;
}

E22WifiUplinkManager::E22WifiUplinkManager()
    : m_state(E22_STATE_DISABLED),
      m_power_enabled(true),
      m_sdio_ready(false),
      m_sta_associated(false),
      m_has_dhcp_ip(false),
      m_internet_verified(false),
      m_sdio_rx_byte_cnt(0),
      m_sdio_tx_seq(0),
      m_rx_bytes(0),
      m_tx_bytes(0),
      m_state_timer_ms(0),
      m_reconnect_backoff_ms(2000),
      m_offline_probe_interval_ms(2000),
      m_cellular_probe_interval_ms(2000),
      m_departure_confirm_timer_ms(0),
      m_stationary_pause_timer_ms(0),
      m_connected_duration_s(0),
      m_failed_probe_count(0),
      m_cellular_failed_checks(0),
      m_is_neutral(true),
      m_speed_kmh(0.0f),
      m_ride_in_progress(false),
      m_has_cellular_data(false),
      m_phone_bt_connected(false),
      m_using_home_fallback(false),
      m_rssi(-127),
      m_channel(0),
      m_is_6ghz(false),
      m_netif(nullptr),
      m_state_callback(nullptr) {
    memset(m_bssid, 0, sizeof(m_bssid));
    memset(m_phone_ssid, 0, sizeof(m_phone_ssid));
    memset(m_phone_pass, 0, sizeof(m_phone_pass));
    memset(m_home_ssid, 0, sizeof(m_home_ssid));
    memset(m_home_pass, 0, sizeof(m_home_pass));
    memset(m_active_ssid, 0, sizeof(m_active_ssid));
    memset(m_ip_addr, 0, sizeof(m_ip_addr));
    memset(m_gateway_addr, 0, sizeof(m_gateway_addr));
    memset(m_primary_dns, 0, sizeof(m_primary_dns));
    memset(m_secondary_dns, 0, sizeof(m_secondary_dns));

    // Default primary: Smartphone Hotspot (5 GHz Wi-Fi 6)
    strncpy(m_phone_ssid, "OMB-Phone-Hotspot", sizeof(m_phone_ssid) - 1);
    strncpy(m_phone_pass, "openmotor2026", sizeof(m_phone_pass) - 1);

    // Default fallback: Home / Garage Wi-Fi
    strncpy(m_home_ssid, "Garage-WiFi", sizeof(m_home_ssid) - 1);
    strncpy(m_home_pass, "garage2026", sizeof(m_home_pass) - 1);

    strncpy(m_active_ssid, m_phone_ssid, sizeof(m_active_ssid) - 1);
}

void E22WifiUplinkManager::load_profiles_from_nvs() {
    WifiNetworkProfile_t prof = {};
    if (get_wifi_profile_by_role(WIFI_ROLE_PHONE_HOTSPOT, &prof) == ESP_OK && prof.is_configured) {
        strncpy(m_phone_ssid, prof.ssid, sizeof(m_phone_ssid) - 1);
        strncpy(m_phone_pass, prof.pass, sizeof(m_phone_pass) - 1);
    }
    if (get_wifi_profile_by_role(WIFI_ROLE_HOME_GARAGE, &prof) == ESP_OK && prof.is_configured) {
        strncpy(m_home_ssid, prof.ssid, sizeof(m_home_ssid) - 1);
        strncpy(m_home_pass, prof.pass, sizeof(m_home_pass) - 1);
    }
}

esp_err_t E22WifiUplinkManager::set_wifi_profile(const WifiNetworkProfile_t& profile) {
    if (profile.ssid[0] == '\0') return ESP_ERR_INVALID_ARG;

    const char *key = (profile.role == WIFI_ROLE_PHONE_HOTSPOT) ? "phone_ap" :
                      (profile.role == WIFI_ROLE_HOME_GARAGE)   ? "home_ap" :
                      (profile.role == WIFI_ROLE_HOTEL_GUEST)   ? "guest_ap" : NULL;
    if (!key) return ESP_ERR_INVALID_ARG;

    nvs_handle_t h = 0;
    esp_err_t ret = nvs_open(NVS_NS_WIFI_PROF, NVS_READWRITE, &h);
    if (ret == ESP_OK) {
        ret = nvs_set_blob(h, key, &profile, sizeof(profile));
        if (ret == ESP_OK) nvs_commit(h);
        nvs_close(h);
    }

    if (profile.role == WIFI_ROLE_PHONE_HOTSPOT) {
        set_hotspot_credentials(profile.ssid, profile.pass);
    } else if (profile.role == WIFI_ROLE_HOME_GARAGE) {
        set_home_wifi_credentials(profile.ssid, profile.pass);
    }
    return ret;
}

esp_err_t E22WifiUplinkManager::get_wifi_profile_by_role(WifiNetworkRole role,
                                                         WifiNetworkProfile_t* out_profile) const {
    if (!out_profile) return ESP_ERR_INVALID_ARG;
    const char *key = (role == WIFI_ROLE_PHONE_HOTSPOT) ? "phone_ap" :
                      (role == WIFI_ROLE_HOME_GARAGE)   ? "home_ap" :
                      (role == WIFI_ROLE_HOTEL_GUEST)   ? "guest_ap" : NULL;
    if (!key) return ESP_ERR_INVALID_ARG;

    nvs_handle_t h = 0;
    esp_err_t ret = nvs_open(NVS_NS_WIFI_PROF, NVS_READONLY, &h);
    if (ret != ESP_OK) return ret;

    size_t len = sizeof(WifiNetworkProfile_t);
    ret = nvs_get_blob(h, key, out_profile, &len);
    nvs_close(h);
    return ret;
}

bool E22WifiUplinkManager::init() {
    ESP_LOGI(TAG, "Initializing U9 ESP32-C5-WROOM-1U 5 GHz Wi-Fi 6 Uplink Manager (4-Bit SDIO Host + lwIP L2)...");

    load_profiles_from_nvs();

    if (!s_sdio_mutex) {
        s_sdio_mutex = xSemaphoreCreateMutex();
    }
    if (!s_sdio_tx_dma_buf) {
        s_sdio_tx_dma_buf = static_cast<uint8_t *>(heap_caps_malloc(2048, MALLOC_CAP_DMA));
    }
    if (!s_sdio_rx_dma_buf) {
        s_sdio_rx_dma_buf = static_cast<uint8_t *>(heap_caps_malloc(2048, MALLOC_CAP_DMA));
    }

    // 1. Configure Hardware GPIOs: C5_EN (Pad 36, GPIO59 -> U9.3) & C5_IRQ (Pad 37, GPIO58 <- U9.21 IO23)
    gpio_config_t en_conf = {
        .pin_bit_mask = (1ULL << PIN_C5_EN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&en_conf);

    gpio_config_t irq_conf = {
        .pin_bit_mask = (1ULL << PIN_C5_IRQ),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&irq_conf);

    // 2. Create custom lwIP STA esp_netif attached to U9 4-Bit SDIO L2 driver
    if (!m_netif) {
        esp_netif_inherent_config_t base_cfg = ESP_NETIF_INHERENT_DEFAULT_WIFI_STA();
        base_cfg.if_key = "C5_5G_STA";
        base_cfg.if_desc = "c5_5g_sta";
        base_cfg.route_prio = 100; // Primary default gateway interface for external traffic
        esp_netif_config_t cfg = {
            .base = &base_cfg,
            .driver = NULL,
            .stack = ESP_NETIF_NETSTACK_DEFAULT_WIFI_STA
        };
        m_netif = esp_netif_new(&cfg);
        if (m_netif) {
            s_netif_driver.base.post_attach = c5_netif_post_attach;
            s_netif_driver.base.netif = m_netif;
            s_netif_driver.owner = this;
            esp_netif_attach(m_netif, &s_netif_driver);
            esp_netif_action_start(m_netif, NULL, 0, NULL);
        }
    }

    esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &c5_ip_event_handler, this, NULL);
    esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_LOST_IP, &c5_ip_event_handler, this, NULL);

    // 3. Power-on reset sequence for U9 ESP32-C5-WROOM-1U (respects R4 10k / C29 1uF RC delay)
    trigger_hardware_reset();

    if (!s_sdio_rx_task) {
        xTaskCreate(c5_sdio_rx_task_entry, "c5_sdio_rx", 4096, this, 10, &s_sdio_rx_task);
    }

    ESP_LOGI(TAG, "U9 ESP32-C5-WROOM-1U 4-Bit SDIO Manager ready (Primary: '%s', Fallback: '%s')",
             m_phone_ssid, m_home_ssid);
    return true;
}

bool E22WifiUplinkManager::init_sdio_bus() {
    if (m_sdio_ready) return true;

    sdmmc_host_t host = SDMMC_HOST_DEFAULT();
    host.flags = SDMMC_HOST_FLAG_4BIT | SDMMC_HOST_FLAG_ALLOC_ALIGNED_BUF;
    host.max_freq_khz = SDMMC_FREQ_DEFAULT; // 20 MHz 4-Bit SDIO (80 Mbps raw)

    sdmmc_slot_config_t slot_cfg = SDMMC_SLOT_CONFIG_DEFAULT();
    slot_cfg.width = 4;
    slot_cfg.clk = PIN_C5_SDIO_CLK;
    slot_cfg.cmd = PIN_C5_SDIO_CMD;
    slot_cfg.d0  = PIN_C5_SDIO_D0;
    slot_cfg.d1  = PIN_C5_SDIO_D1;
    slot_cfg.d2  = PIN_C5_SDIO_D2;
    slot_cfg.d3  = PIN_C5_SDIO_D3;
    slot_cfg.cd  = GPIO_NUM_NC;
    slot_cfg.wp  = GPIO_NUM_NC;
    slot_cfg.flags |= SDMMC_SLOT_FLAG_INTERNAL_PULLUP;

    esp_err_t ret = sdmmc_host_init();
    if (ret != ESP_OK && ret != ESP_ERR_INVALID_STATE) {
        ESP_LOGW(TAG, "sdmmc_host_init failed: %s", esp_err_to_name(ret));
        return false;
    }

    ret = sdmmc_host_init_slot(host.slot, &slot_cfg);
    if (ret != ESP_OK) {
        ESP_LOGW(TAG, "sdmmc_host_init_slot failed: %s", esp_err_to_name(ret));
        return false;
    }

    memset(&s_sdio_card, 0, sizeof(s_sdio_card));
    ret = sdmmc_card_init(&host, &s_sdio_card);
    if (ret != ESP_OK) {
        ESP_LOGW(TAG, "U9 ESP32-C5 SDIO card probe returned %s (slave booting or absent)", esp_err_to_name(ret));
        return false;
    }

    // Enable SDIO Function 1 (CCCR 0x02) & wait for I/O Ready (CCCR 0x03)
    sdmmc_io_write_byte(&s_sdio_card, 0, C5_SDIO_CCCR_IO_ENABLE, 0x02, NULL);
    uint8_t io_ready = 0;
    for (int i = 0; i < 20; ++i) {
        if (sdmmc_io_read_byte(&s_sdio_card, 0, C5_SDIO_CCCR_IO_READY, &io_ready) == ESP_OK && (io_ready & 0x02)) {
            break;
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }

    // Configure Function 1 Block Size = 512 bytes & enable SDIO interrupts
    sdmmc_io_write_byte(&s_sdio_card, 0, C5_SDIO_FBR_F1_BLKSIZE_LO, (uint8_t)(C5_SDIO_BLOCK_SIZE & 0xFF), NULL);
    sdmmc_io_write_byte(&s_sdio_card, 0, C5_SDIO_FBR_F1_BLKSIZE_HI, (uint8_t)(C5_SDIO_BLOCK_SIZE >> 8), NULL);
    sdmmc_io_write_byte(&s_sdio_card, 0, C5_SDIO_CCCR_INT_ENABLE, 0x03, NULL);
    sdmmc_io_enable_int(&s_sdio_card);

    // Sync initial cumulative RX byte counter from slave
    uint32_t rx_len_reg = 0;
    if (sdmmc_io_read_bytes(&s_sdio_card, C5_SDIO_FUNC_NUM, C5_SDIO_REG_RX_PKT_LEN, &rx_len_reg, 4) == ESP_OK) {
        m_sdio_rx_byte_cnt = rx_len_reg & 0x000FFFFFu;
    } else {
        m_sdio_rx_byte_cnt = 0;
    }

    m_sdio_ready = true;
    ESP_LOGI(TAG, "4-Bit SDIO Host linked to U9 ESP32-C5 (OCR=0x%08lX, CIS ready)", (unsigned long)s_sdio_card.ocr);

    // Request initial MAC & STA status from U9
    sdio_tx_packet(C5_SDIO_PKT_CTRL_QUERY_STATUS, NULL, 0);
    return true;
}

void E22WifiUplinkManager::deinit_sdio_bus() {
    if (!m_sdio_ready) return;
    if (s_sdio_mutex && xSemaphoreTake(s_sdio_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        m_sdio_ready = false;
        sdmmc_card_deinit(&s_sdio_card);
        sdmmc_host_deinit();
        xSemaphoreGive(s_sdio_mutex);
    }
}

esp_err_t E22WifiUplinkManager::sdio_tx_packet(uint8_t pkt_type, const void* payload, uint16_t payload_len) {
    if (!m_sdio_ready || !s_sdio_tx_dma_buf || payload_len > C5_SDIO_MAX_FRAME_LEN) {
        return ESP_ERR_INVALID_STATE;
    }

    esp_err_t ret = ESP_FAIL;
    if (s_sdio_mutex && xSemaphoreTake(s_sdio_mutex, pdMS_TO_TICKS(50)) == pdTRUE) {
        size_t total_len = sizeof(C5SdioFrameHdr_t) + payload_len;
        C5SdioFrameHdr_t *hdr = reinterpret_cast<C5SdioFrameHdr_t *>(s_sdio_tx_dma_buf);
        hdr->magic = C5_SDIO_MAGIC;
        hdr->pkt_type = pkt_type;
        hdr->flags = 0;
        hdr->payload_len = payload_len;
        hdr->seq = ++m_sdio_tx_seq;
        if (payload_len > 0 && payload != NULL) {
            memcpy(s_sdio_tx_dma_buf + sizeof(C5SdioFrameHdr_t), payload, payload_len);
        }

        // Write into ESP32-C5 SDIO Slave TX FIFO window (0x1F800 - total_len)
        uint32_t fifo_addr = C5_SDIO_SLAVE_FIFO_BASE - (uint32_t)total_len;
        if (total_len >= C5_SDIO_BLOCK_SIZE) {
            size_t padded = ((total_len + C5_SDIO_BLOCK_SIZE - 1u) / C5_SDIO_BLOCK_SIZE) * C5_SDIO_BLOCK_SIZE;
            if (padded > total_len) {
                memset(s_sdio_tx_dma_buf + total_len, 0, padded - total_len);
            }
            ret = sdmmc_io_write_blocks(&s_sdio_card, C5_SDIO_FUNC_NUM, fifo_addr, s_sdio_tx_dma_buf, padded);
        } else {
            size_t aligned = (total_len + 3u) & ~3u;
            if (aligned > total_len) {
                memset(s_sdio_tx_dma_buf + total_len, 0, aligned - total_len);
            }
            ret = sdmmc_io_write_bytes(&s_sdio_card, C5_SDIO_FUNC_NUM, fifo_addr, s_sdio_tx_dma_buf, aligned);
        }
        if (ret == ESP_OK) {
            m_tx_bytes += total_len;
        }
        xSemaphoreGive(s_sdio_mutex);
    }
    return ret;
}

esp_err_t E22WifiUplinkManager::sdio_send_eth_frame(const void* buf, size_t len) {
    if (!m_sta_associated || !buf || len == 0 || len > C5_SDIO_MAX_FRAME_LEN) {
        return ESP_ERR_INVALID_STATE;
    }
    return sdio_tx_packet(C5_SDIO_PKT_ETH_DATA, buf, static_cast<uint16_t>(len));
}

esp_err_t E22WifiUplinkManager::send_connect_command(const char* ssid, const char* pass,
                                                     bool prefer_5ghz, WifiNetworkRole role) {
    if (!ssid || ssid[0] == '\0') return ESP_ERR_INVALID_ARG;
    C5SdioConnectCmd_t cmd = {};
    strncpy(cmd.ssid, ssid, sizeof(cmd.ssid) - 1);
    if (pass) strncpy(cmd.pass, pass, sizeof(cmd.pass) - 1);
    cmd.prefer_5ghz = prefer_5ghz ? 1 : 0;
    cmd.role = static_cast<uint8_t>(role);
    return sdio_tx_packet(C5_SDIO_PKT_CTRL_CONNECT, &cmd, sizeof(cmd));
}

esp_err_t E22WifiUplinkManager::send_disconnect_command() {
    return sdio_tx_packet(C5_SDIO_PKT_CTRL_DISCONNECT, NULL, 0);
}

esp_err_t E22WifiUplinkManager::send_scan_command() {
    C5SdioScanCmd_t cmd = {};
    strncpy(cmd.phone_ssid, m_phone_ssid, sizeof(cmd.phone_ssid) - 1);
    strncpy(cmd.home_ssid, m_home_ssid, sizeof(cmd.home_ssid) - 1);
    return sdio_tx_packet(C5_SDIO_PKT_CTRL_SCAN, &cmd, sizeof(cmd));
}

void E22WifiUplinkManager::sdio_rx_task_loop() {
    while (true) {
        if (!m_sdio_ready || !s_sdio_rx_dma_buf) {
            vTaskDelay(pdMS_TO_TICKS(50));
            continue;
        }

        // Wait for SDIO D1 interrupt or C5_IRQ pulse (50 ms max timeout)
        (void)sdmmc_io_wait_int(&s_sdio_card, pdMS_TO_TICKS(50));
        if (!m_sdio_ready) continue;

        uint32_t intr_raw = 0;
        uint32_t pkt_len_reg = 0;
        size_t pending_bytes = 0;

        if (s_sdio_mutex && xSemaphoreTake(s_sdio_mutex, pdMS_TO_TICKS(50)) == pdTRUE) {
            if (sdmmc_io_read_bytes(&s_sdio_card, C5_SDIO_FUNC_NUM, C5_SDIO_REG_HOST_INTR_RAW, &intr_raw, 4) == ESP_OK &&
                (intr_raw & C5_SDIO_INTR_NEW_PKT_BIT)) {
                uint32_t clr = C5_SDIO_INTR_NEW_PKT_BIT;
                sdmmc_io_write_bytes(&s_sdio_card, C5_SDIO_FUNC_NUM, C5_SDIO_REG_HOST_INTR_CLR, &clr, 4);
            }
            if (sdmmc_io_read_bytes(&s_sdio_card, C5_SDIO_FUNC_NUM, C5_SDIO_REG_RX_PKT_LEN, &pkt_len_reg, 4) == ESP_OK) {
                uint32_t cur_cnt = pkt_len_reg & 0x000FFFFFu;
                uint32_t delta = (cur_cnt - m_sdio_rx_byte_cnt) & 0x000FFFFFu;
                if (delta > 0 && delta <= 2048u) {
                    size_t rd_len = delta;
                    esp_err_t rd_err = ESP_FAIL;
                    if (rd_len >= C5_SDIO_BLOCK_SIZE) {
                        size_t blk_len = ((rd_len + C5_SDIO_BLOCK_SIZE - 1u) / C5_SDIO_BLOCK_SIZE) * C5_SDIO_BLOCK_SIZE;
                        if (blk_len <= 2048u) {
                            rd_err = sdmmc_io_read_blocks(&s_sdio_card, C5_SDIO_FUNC_NUM,
                                                          C5_SDIO_SLAVE_FIFO_BASE, s_sdio_rx_dma_buf, blk_len);
                        }
                    } else {
                        size_t aligned = (rd_len + 3u) & ~3u;
                        rd_err = sdmmc_io_read_bytes(&s_sdio_card, C5_SDIO_FUNC_NUM,
                                                     C5_SDIO_SLAVE_FIFO_BASE, s_sdio_rx_dma_buf, aligned);
                    }
                    if (rd_err == ESP_OK) {
                        m_sdio_rx_byte_cnt = cur_cnt;
                        pending_bytes = rd_len;
                        m_rx_bytes += rd_len;
                    }
                }
            }
            xSemaphoreGive(s_sdio_mutex);
        }

        if (pending_bytes < sizeof(C5SdioFrameHdr_t)) continue;

        const C5SdioFrameHdr_t *hdr = reinterpret_cast<const C5SdioFrameHdr_t *>(s_sdio_rx_dma_buf);
        if (hdr->magic != C5_SDIO_MAGIC || (sizeof(C5SdioFrameHdr_t) + hdr->payload_len > pending_bytes)) {
            continue;
        }
        const uint8_t *payload = s_sdio_rx_dma_buf + sizeof(C5SdioFrameHdr_t);

        if (hdr->pkt_type == C5_SDIO_PKT_ETH_DATA && hdr->payload_len > 0 && m_netif) {
            void *eth_copy = malloc(hdr->payload_len);
            if (eth_copy) {
                memcpy(eth_copy, payload, hdr->payload_len);
                if (esp_netif_receive(m_netif, eth_copy, hdr->payload_len, NULL) != ESP_OK) {
                    free(eth_copy);
                }
            }
        } else if (hdr->pkt_type == C5_SDIO_PKT_EVT_STA_STATUS && hdr->payload_len >= sizeof(C5SdioStaStatusEvt_t)) {
            const C5SdioStaStatusEvt_t *ev = reinterpret_cast<const C5SdioStaStatusEvt_t *>(payload);
            if (m_netif && (ev->sta_mac[0] | ev->sta_mac[1] | ev->sta_mac[2])) {
                esp_netif_set_mac(m_netif, const_cast<uint8_t *>(ev->sta_mac));
            }
            m_rssi = ev->rssi_dbm;
            m_channel = ev->channel;
            memcpy(m_bssid, ev->bssid, sizeof(m_bssid));
            if (ev->ssid[0] != '\0') {
                strncpy(m_active_ssid, ev->ssid, sizeof(m_active_ssid) - 1);
            }

            bool was_assoc = m_sta_associated;
            m_sta_associated = (ev->associated != 0);
            if (m_sta_associated && !was_assoc && m_netif) {
                ESP_LOGI(TAG, "U9 ESP32-C5 associated to '%s' (Ch %u, RSSI %d dBm) -> starting lwIP DHCP...",
                         m_active_ssid, (unsigned)m_channel, (int)m_rssi);
                esp_netif_action_connected(m_netif, NULL, 0, NULL);
            } else if (!m_sta_associated && was_assoc && m_netif) {
                ESP_LOGW(TAG, "U9 ESP32-C5 disassociated -> tearing down lwIP link");
                m_has_dhcp_ip = false;
                m_internet_verified = false;
                m_ip_addr[0] = '\0';
                m_gateway_addr[0] = '\0';
                esp_netif_action_disconnected(m_netif, NULL, 0, NULL);
                m_state = E22_STATE_CONNECTION_LOST;
                m_state_timer_ms = 0;
                notify_state_change(E22_STATE_CONNECTION_LOST);
            }
        } else if (hdr->pkt_type == C5_SDIO_PKT_EVT_SCAN_RESULT && hdr->payload_len >= sizeof(C5SdioScanResultEvt_t)) {
            const C5SdioScanResultEvt_t *res = reinterpret_cast<const C5SdioScanResultEvt_t *>(payload);
            if (m_state == E22_STATE_OFFLINE_PROBING || m_state == E22_STATE_SCANNING) {
                if (!m_ride_in_progress && res->home_found && m_home_ssid[0] != '\0') {
                    m_using_home_fallback = true;
                    strncpy(m_active_ssid, m_home_ssid, sizeof(m_active_ssid) - 1);
                    m_state = E22_STATE_CONNECTING;
                    m_state_timer_ms = 0;
                    m_failed_probe_count = 0;
                    send_connect_command(m_home_ssid, m_home_pass, false, WIFI_ROLE_HOME_GARAGE);
                } else if (res->phone_found && m_phone_ssid[0] != '\0') {
                    m_using_home_fallback = false;
                    strncpy(m_active_ssid, m_phone_ssid, sizeof(m_active_ssid) - 1);
                    m_state = E22_STATE_CONNECTING;
                    m_state_timer_ms = 0;
                    m_failed_probe_count = 0;
                    send_connect_command(m_phone_ssid, m_phone_pass, true, WIFI_ROLE_PHONE_HOTSPOT);
                }
            }
        }
    }
}

void E22WifiUplinkManager::handle_ip_event(int32_t event_id, void* event_data) {
    if (event_id == IP_EVENT_STA_GOT_IP && event_data) {
        const ip_event_got_ip_t *ev = static_cast<const ip_event_got_ip_t *>(event_data);
        if (ev->esp_netif != m_netif) return;

        esp_ip4addr_ntoa(&ev->ip_info.ip, m_ip_addr, sizeof(m_ip_addr));
        esp_ip4addr_ntoa(&ev->ip_info.gw, m_gateway_addr, sizeof(m_gateway_addr));

        esp_netif_dns_info_t dns = {};
        if (esp_netif_get_dns_info(m_netif, ESP_NETIF_DNS_MAIN, &dns) == ESP_OK && dns.ip.u_addr.ip4.addr != 0) {
            esp_ip4addr_ntoa(&dns.ip.u_addr.ip4, m_primary_dns, sizeof(m_primary_dns));
        } else {
            strncpy(m_primary_dns, "1.1.1.1", sizeof(m_primary_dns) - 1);
        }
        if (esp_netif_get_dns_info(m_netif, ESP_NETIF_DNS_BACKUP, &dns) == ESP_OK && dns.ip.u_addr.ip4.addr != 0) {
            esp_ip4addr_ntoa(&dns.ip.u_addr.ip4, m_secondary_dns, sizeof(m_secondary_dns));
        } else {
            strncpy(m_secondary_dns, "8.8.8.8", sizeof(m_secondary_dns) - 1);
        }

        m_has_dhcp_ip = true;
        m_connected_duration_s = 0;
        m_state_timer_ms = 0;
        ESP_LOGI(TAG, "U9 ESP32-C5 DHCP lease acquired on '%s': IP=%s GW=%s DNS=%s",
                 m_active_ssid, m_ip_addr, m_gateway_addr, m_primary_dns);

        if (m_using_home_fallback) {
            m_internet_verified = probe_internet_tcp(1200);
            m_state = E22_STATE_CONNECTED_GOT_IP;
            notify_state_change(E22_STATE_CONNECTED_GOT_IP);
        } else {
            m_state = E22_STATE_CHECKING_CELLULAR_INTERNET;
            m_cellular_probe_interval_ms = 500;
            m_cellular_failed_checks = 0;
        }
    } else if (event_id == IP_EVENT_STA_LOST_IP && event_data) {
        m_has_dhcp_ip = false;
        m_internet_verified = false;
        m_ip_addr[0] = '\0';
        m_gateway_addr[0] = '\0';
        m_state = E22_STATE_CONNECTION_LOST;
        m_state_timer_ms = 0;
        notify_state_change(E22_STATE_CONNECTION_LOST);
    }
}

bool E22WifiUplinkManager::probe_internet_tcp(uint32_t timeout_ms) {
    if (!m_has_dhcp_ip || m_ip_addr[0] == '\0') return false;

    const char *target_ip = (m_primary_dns[0] != '\0') ? m_primary_dns : "1.1.1.1";
    int sock = lwip_socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock < 0) return false;

    int flags = lwip_fcntl(sock, F_GETFL, 0);
    lwip_fcntl(sock, F_SETFL, flags | O_NONBLOCK);

    struct sockaddr_in dest = {};
    dest.sin_family = AF_INET;
    dest.sin_port = htons(443);
    inet_aton(target_ip, &dest.sin_addr);

    bool reachable = false;
    int rc = lwip_connect(sock, reinterpret_cast<struct sockaddr *>(&dest), sizeof(dest));
    if (rc == 0) {
        reachable = true;
    } else if (errno == EINPROGRESS) {
        fd_set wfds;
        FD_ZERO(&wfds);
        FD_SET(sock, &wfds);
        struct timeval tv = {
            .tv_sec = static_cast<long>(timeout_ms / 1000u),
            .tv_usec = static_cast<long>((timeout_ms % 1000u) * 1000u)
        };
        if (lwip_select(sock + 1, NULL, &wfds, NULL, &tv) > 0) {
            int so_err = 0;
            socklen_t len = sizeof(so_err);
            if (lwip_getsockopt(sock, SOL_SOCKET, SO_ERROR, &so_err, &len) == 0 && so_err == 0) {
                reachable = true;
            }
        }
    }
    lwip_close(sock);
    return reachable;
}

void E22WifiUplinkManager::trigger_hardware_reset() {
    ESP_LOGI(TAG, "Triggering hardware reset for U9 ESP32-C5-WROOM-1U (PIN_C5_EN=%d)...", PIN_C5_EN);
    deinit_sdio_bus();
    m_sta_associated = false;
    m_has_dhcp_ip = false;
    m_internet_verified = false;
    m_ip_addr[0] = '\0';
    m_gateway_addr[0] = '\0';
    gpio_set_level(PIN_C5_EN, 0);
    m_state = E22_STATE_POWERING_ON;
    m_state_timer_ms = 0;
}

void E22WifiUplinkManager::set_power(bool enable) {
    m_power_enabled = enable;
    if (!enable) {
        deinit_sdio_bus();
        gpio_set_level(PIN_C5_EN, 0);
        m_sta_associated = false;
        m_has_dhcp_ip = false;
        m_internet_verified = false;
        m_state = E22_STATE_DISABLED;
        notify_state_change(E22_STATE_DISABLED);
        ESP_LOGI(TAG, "U9 ESP32-C5-WROOM-1U powered OFF (Sleep mode)");
    } else {
        trigger_hardware_reset();
    }
}

void E22WifiUplinkManager::set_hotspot_credentials(const char* ssid, const char* pass) {
    if (!ssid || strlen(ssid) == 0) return;
    strncpy(m_phone_ssid, ssid, sizeof(m_phone_ssid) - 1);
    m_phone_ssid[sizeof(m_phone_ssid) - 1] = '\0';
    if (pass) {
        strncpy(m_phone_pass, pass, sizeof(m_phone_pass) - 1);
        m_phone_pass[sizeof(m_phone_pass) - 1] = '\0';
    } else {
        m_phone_pass[0] = '\0';
    }
    ESP_LOGI(TAG, "Updated Primary Hotspot Target: SSID '%s'", m_phone_ssid);
}

void E22WifiUplinkManager::get_hotspot_ssid(char* out_ssid, size_t max_len) const {
    if (!out_ssid || max_len == 0) return;
    strncpy(out_ssid, m_phone_ssid, max_len - 1);
    out_ssid[max_len - 1] = '\0';
}

void E22WifiUplinkManager::set_home_wifi_credentials(const char* ssid, const char* pass) {
    if (!ssid || strlen(ssid) == 0) return;
    strncpy(m_home_ssid, ssid, sizeof(m_home_ssid) - 1);
    m_home_ssid[sizeof(m_home_ssid) - 1] = '\0';
    if (pass) {
        strncpy(m_home_pass, pass, sizeof(m_home_pass) - 1);
        m_home_pass[sizeof(m_home_pass) - 1] = '\0';
    } else {
        m_home_pass[0] = '\0';
    }
    ESP_LOGI(TAG, "Updated Fallback Home/Garage Wi-Fi Target: SSID '%s'", m_home_ssid);
}

void E22WifiUplinkManager::get_home_wifi_ssid(char* out_ssid, size_t max_len) const {
    if (!out_ssid || max_len == 0) return;
    strncpy(out_ssid, m_home_ssid, max_len - 1);
    out_ssid[max_len - 1] = '\0';
}

bool E22WifiUplinkManager::is_connected() const {
    return (m_state == E22_STATE_CONNECTED_GOT_IP && m_has_dhcp_ip);
}

bool E22WifiUplinkManager::is_cloud_reachable() const {
    return (m_has_dhcp_ip && m_internet_verified &&
            m_ip_addr[0] != '\0' && strcmp(m_ip_addr, "0.0.0.0") != 0);
}

void E22WifiUplinkManager::set_vehicle_dynamics(bool is_neutral, float speed_kmh) {
    m_is_neutral = is_neutral;
    m_speed_kmh = speed_kmh;

    if (is_neutral && speed_kmh < 1.0f) {
        m_stationary_pause_timer_ms += 100;
        if (m_stationary_pause_timer_ms >= 15000) {
            if (m_state == E22_STATE_OFFLINE_SUSPENDED) {
                m_state = E22_STATE_OFFLINE_PROBING;
                m_offline_probe_interval_ms = 2000;
                m_state_timer_ms = 0;
                m_failed_probe_count = 0;
                m_stationary_pause_timer_ms = 0;
            } else if (m_state == E22_STATE_CHECKING_CELLULAR_INTERNET && m_cellular_failed_checks >= 5) {
                m_cellular_probe_interval_ms = 2000;
                m_state_timer_ms = 0;
                m_stationary_pause_timer_ms = 0;
            }
        }
    } else {
        m_stationary_pause_timer_ms = 0;
    }
}

void E22WifiUplinkManager::notify_phone_bluetooth_state(bool is_connected) {
    bool prev = m_phone_bt_connected;
    m_phone_bt_connected = is_connected;
    if (is_connected && !prev) {
        if (m_state == E22_STATE_OFFLINE_SUSPENDED || m_state == E22_STATE_OFFLINE_PROBING) {
            m_state = E22_STATE_OFFLINE_PROBING;
            m_offline_probe_interval_ms = 1000;
            m_state_timer_ms = 0;
            m_failed_probe_count = 0;
        }
    } else if (!is_connected && prev) {
        if (m_state == E22_STATE_OFFLINE_PROBING && m_ride_in_progress) {
            m_state = E22_STATE_OFFLINE_SUSPENDED;
        }
    }
}

void E22WifiUplinkManager::notify_phone_hotspot_announced(const char* ssid, const char* pass,
                                                         bool has_cellular_data, bool hotspot_active) {
    if (!ssid || strlen(ssid) == 0) return;

    set_hotspot_credentials(ssid, pass);
    m_phone_bt_connected = true;
    m_has_cellular_data = has_cellular_data;

    if (hotspot_active) {
        if (m_sdio_ready && (m_state == E22_STATE_OFFLINE_SUSPENDED ||
                             m_state == E22_STATE_OFFLINE_PROBING ||
                             m_state == E22_STATE_CONNECTION_LOST)) {
            m_using_home_fallback = false;
            strncpy(m_active_ssid, m_phone_ssid, sizeof(m_active_ssid) - 1);
            m_state = E22_STATE_CONNECTING;
            m_state_timer_ms = 0;
            m_failed_probe_count = 0;
            send_connect_command(m_phone_ssid, m_phone_pass, true, WIFI_ROLE_PHONE_HOTSPOT);
        } else if (m_state == E22_STATE_CONNECTED_GOT_IP && m_using_home_fallback) {
            if (agps_client_is_data_fresh() || m_connected_duration_s >= 2) {
                trigger_handover_to_phone();
            }
        }
    } else {
        if (!m_using_home_fallback && (m_state == E22_STATE_CONNECTING ||
                                       m_state == E22_STATE_CHECKING_CELLULAR_INTERNET ||
                                       m_state == E22_STATE_CONNECTED_GOT_IP)) {
            send_disconnect_command();
            m_state = E22_STATE_CONNECTION_LOST;
            m_state_timer_ms = 0;
        }
    }
}

void E22WifiUplinkManager::trigger_handover_to_phone() {
    m_using_home_fallback = false;
    m_ride_in_progress = true;
    m_state = E22_STATE_HANDOVER_TO_PHONE;
    m_state_timer_ms = 0;
    send_disconnect_command();
}

CloudUplinkState E22WifiUplinkManager::try_fallback_to_home_wifi() {
    if (m_sdio_ready && m_home_ssid[0] != '\0') {
        ESP_LOGI(TAG, "Switching U9 ESP32-C5 to Home/Garage Wi-Fi '%s'...", m_home_ssid);
        m_using_home_fallback = true;
        strncpy(m_active_ssid, m_home_ssid, sizeof(m_active_ssid) - 1);
        m_has_dhcp_ip = false;
        m_internet_verified = false;
        m_state = E22_STATE_CONNECTING;
        m_state_timer_ms = 0;

        if (send_connect_command(m_home_ssid, m_home_pass, false, WIFI_ROLE_HOME_GARAGE) == ESP_OK) {
            // Wait up to 4 s for real 802.11 association + DHCP lease over SDIO
            uint32_t waited_ms = 0;
            while (waited_ms < 4000 && !m_has_dhcp_ip) {
                vTaskDelay(pdMS_TO_TICKS(100));
                waited_ms += 100;
            }
            if (m_has_dhcp_ip) {
                m_internet_verified = probe_internet_tcp(1200);
                if (m_internet_verified) {
                    UsbCloudUplinkStatusPkt st_pkt = {};
                    st_pkt.status = (uint8_t)CLOUD_UPLINK_READY_GARAGE;
                    st_pkt.rssi_dbm = m_rssi;
                    strncpy(st_pkt.active_ssid, m_active_ssid, sizeof(st_pkt.active_ssid) - 1);
                    UsbVehicleBackbone::instance().send_cloud_uplink_status(USB_NODE_CENTRAL_BOX, st_pkt);
                    return CLOUD_UPLINK_READY_GARAGE;
                }
            }
        }
    }

    ESP_LOGW(TAG, "Home/Garage Wi-Fi unreachable over U9 SDIO -> reporting CLOUD_UPLINK_OFFLINE.");
    m_state = E22_STATE_CONNECTION_LOST;
    notify_state_change(E22_STATE_CONNECTION_LOST);

    UsbCloudUplinkStatusPkt offline_pkt = {};
    offline_pkt.status = (uint8_t)CLOUD_UPLINK_OFFLINE;
    offline_pkt.rssi_dbm = -127;
    offline_pkt.active_ssid[0] = '\0';
    UsbVehicleBackbone::instance().send_cloud_uplink_status(USB_NODE_CENTRAL_BOX, offline_pkt);
    return CLOUD_UPLINK_OFFLINE;
}

CloudUplinkState E22WifiUplinkManager::check_and_connect_for_sync(uint32_t timeout_ms) {
    (void)timeout_ms;
    ESP_LOGI(TAG, "Initiating Pre-Upload Connectivity Verification Cascade...");

    if (is_connected() && !m_using_home_fallback) {
        m_internet_verified = probe_internet_tcp(1200);
        if (m_internet_verified) {
            ESP_LOGI(TAG, "Primary Phone Hotspot '%s' ONLINE (IP %s, TCP verified).", m_phone_ssid, m_ip_addr);
            return CLOUD_UPLINK_READY_PHONE;
        }
        ESP_LOGW(TAG, "Phone Hotspot associated but TCP cloud probe failed -> trying Home Wi-Fi...");
    }

    return try_fallback_to_home_wifi();
}

E22UplinkState E22WifiUplinkManager::get_state() const { return m_state; }
const char* E22WifiUplinkManager::get_ip_address() const { return m_ip_addr; }
const char* E22WifiUplinkManager::get_gateway_address() const { return m_gateway_addr; }
const char* E22WifiUplinkManager::get_active_ssid() const { return m_active_ssid; }
int8_t E22WifiUplinkManager::get_rssi() const { return m_rssi; }
esp_netif_t* E22WifiUplinkManager::get_netif() const { return m_netif; }
void E22WifiUplinkManager::set_state_callback(E22UplinkStateCallback cb) { m_state_callback = cb; }

void E22WifiUplinkManager::get_stats(E22UplinkStats* out_stats) const {
    if (!out_stats) return;
    memset(out_stats, 0, sizeof(*out_stats));
    strncpy(out_stats->ssid, m_active_ssid, sizeof(out_stats->ssid) - 1);
    memcpy(out_stats->bssid, m_bssid, sizeof(out_stats->bssid));
    out_stats->rssi = m_rssi;
    out_stats->channel = m_channel;
    strncpy(out_stats->ip_addr, m_ip_addr, sizeof(out_stats->ip_addr) - 1);
    strncpy(out_stats->gateway_addr, m_gateway_addr, sizeof(out_stats->gateway_addr) - 1);
    strncpy(out_stats->primary_dns, m_primary_dns, sizeof(out_stats->primary_dns) - 1);
    strncpy(out_stats->secondary_dns, m_secondary_dns, sizeof(out_stats->secondary_dns) - 1);
    out_stats->rx_bytes = m_rx_bytes;
    out_stats->tx_bytes = m_tx_bytes;
    out_stats->connected_duration_s = m_connected_duration_s;
    out_stats->is_6ghz = m_is_6ghz;
    out_stats->using_fallback_home_wifi = m_using_home_fallback;
}

void E22WifiUplinkManager::notify_state_change(E22UplinkState new_state) {
    if (m_state_callback) {
        m_state_callback(new_state, m_ip_addr, m_gateway_addr);
    }
}

void E22WifiUplinkManager::update(uint32_t delta_ms) {
    if (!m_power_enabled) return;
    advance_state_machine(delta_ms);
}

void E22WifiUplinkManager::advance_state_machine(uint32_t delta_ms) {
    m_state_timer_ms += delta_ms;

    switch (m_state) {
        case E22_STATE_DISABLED:
            break;

        case E22_STATE_POWERING_ON:
            if (m_state_timer_ms >= 50) {
                gpio_set_level(PIN_C5_EN, 1);
            }
            if (m_state_timer_ms >= 350) {
                if (init_sdio_bus()) {
                    m_state = E22_STATE_SDIO_INITIALIZED;
                    m_state_timer_ms = 0;
                } else if (m_state_timer_ms >= 5000) {
                    ESP_LOGW(TAG, "U9 ESP32-C5 SDIO bus did not enumerate within 5 s -> entering FAULT backoff");
                    m_state = E22_STATE_FAULT;
                    m_state_timer_ms = 0;
                }
            }
            break;

        case E22_STATE_SDIO_INITIALIZED:
            if (m_state_timer_ms >= 150) {
                m_state = E22_STATE_OFFLINE_PROBING;
                m_offline_probe_interval_ms = 2000;
                m_state_timer_ms = 0;
            }
            break;

        case E22_STATE_SCANNING:
            m_state = E22_STATE_OFFLINE_PROBING;
            m_state_timer_ms = 0;
            break;

        case E22_STATE_OFFLINE_PROBING:
            if (m_state_timer_ms >= m_offline_probe_interval_ms) {
                m_state_timer_ms = 0;
                if (!m_sdio_ready) {
                    m_state = E22_STATE_FAULT;
                    break;
                }
                if (m_ride_in_progress && !m_phone_bt_connected) {
                    m_failed_probe_count++;
                    if (m_failed_probe_count >= 3) {
                        m_state = E22_STATE_OFFLINE_SUSPENDED;
                        break;
                    }
                }
                // Issue real 802.11 scan command to U9 ESP32-C5 over SDIO
                send_scan_command();
                m_failed_probe_count++;
                m_offline_probe_interval_ms = (m_offline_probe_interval_ms * 2 > 60000) ? 60000 : m_offline_probe_interval_ms * 2;
                if (m_ride_in_progress && m_failed_probe_count >= 5) {
                    m_state = E22_STATE_OFFLINE_SUSPENDED;
                }
            }
            break;

        case E22_STATE_OFFLINE_SUSPENDED:
            break;

        case E22_STATE_CONNECTING:
            // Transition out of CONNECTING is driven exclusively by real IP_EVENT_STA_GOT_IP;
            // apply a 12 s association/DHCP timeout to avoid getting stuck indefinitely.
            if (m_state_timer_ms >= 12000) {
                ESP_LOGW(TAG, "U9 ESP32-C5 connect/DHCP timeout on '%s' -> returning to probe backoff", m_active_ssid);
                m_state = E22_STATE_OFFLINE_PROBING;
                m_state_timer_ms = 0;
            }
            break;

        case E22_STATE_CHECKING_CELLULAR_INTERNET:
            if (m_state_timer_ms >= m_cellular_probe_interval_ms) {
                m_state_timer_ms = 0;
                m_internet_verified = probe_internet_tcp(1200);
                if (m_internet_verified) {
                    ESP_LOGI(TAG, "Phone Hotspot cellular internet verified via TCP probe (IP %s).", m_ip_addr);
                    m_state = E22_STATE_CONNECTED_GOT_IP;
                    m_cellular_probe_interval_ms = 2000;
                    m_cellular_failed_checks = 0;
                    notify_state_change(E22_STATE_CONNECTED_GOT_IP);
                } else {
                    m_cellular_failed_checks++;
                    if (m_cellular_failed_checks >= 6) {
                        m_cellular_probe_interval_ms = 900000;
                    } else {
                        m_cellular_probe_interval_ms = (m_cellular_probe_interval_ms * 2 > 60000) ? 60000 : m_cellular_probe_interval_ms * 2;
                    }
                }
            }
            break;

        case E22_STATE_CONNECTED_GOT_IP:
            m_connected_duration_s += (delta_ms / 1000);

            // Periodically refresh live RSSI & channel from U9 (every 5 s)
            if (m_state_timer_ms >= 5000) {
                m_state_timer_ms = 0;
                sdio_tx_packet(C5_SDIO_PKT_CTRL_QUERY_STATUS, NULL, 0);
            }

            if (m_using_home_fallback && !m_ride_in_progress) {
                bool agps_ready = agps_client_is_data_fresh();
                if ((agps_ready || m_connected_duration_s >= 4) && m_phone_bt_connected && m_phone_ssid[0] != '\0') {
                    trigger_handover_to_phone();
                    break;
                }
                if (!m_is_neutral && m_speed_kmh >= 15.0f) {
                    m_departure_confirm_timer_ms += delta_ms;
                    if (m_departure_confirm_timer_ms >= 3000) {
                        trigger_handover_to_phone();
                    }
                } else {
                    m_departure_confirm_timer_ms = 0;
                }
                if (m_rssi > -120 && m_rssi < -85) {
                    trigger_handover_to_phone();
                }
            }
            break;

        case E22_STATE_HANDOVER_TO_PHONE:
            if (m_state_timer_ms >= 200) {
                m_state_timer_ms = 0;
                m_using_home_fallback = false;
                m_ride_in_progress = true;
                strncpy(m_active_ssid, m_phone_ssid, sizeof(m_active_ssid) - 1);
                m_state = E22_STATE_CONNECTING;
                send_connect_command(m_phone_ssid, m_phone_pass, true, WIFI_ROLE_PHONE_HOTSPOT);
            }
            break;

        case E22_STATE_CONNECTION_LOST:
            if (m_ride_in_progress) {
                if (m_state_timer_ms >= m_reconnect_backoff_ms) {
                    m_reconnect_backoff_ms = (m_reconnect_backoff_ms * 2 > 20000) ? 20000 : m_reconnect_backoff_ms * 2;
                    m_state = E22_STATE_CONNECTING;
                    m_state_timer_ms = 0;
                    send_connect_command(m_phone_ssid, m_phone_pass, true, WIFI_ROLE_PHONE_HOTSPOT);
                }
            } else if (m_state_timer_ms >= m_offline_probe_interval_ms) {
                m_state = E22_STATE_OFFLINE_PROBING;
                m_state_timer_ms = 0;
            }
            break;

        case E22_STATE_FAULT:
            if (m_state_timer_ms >= 5000) {
                trigger_hardware_reset();
            }
            break;
    }
}
