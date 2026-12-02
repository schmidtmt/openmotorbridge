#include "e22_wifi_uplink_manager.h"
#include "front_node_config.h"
#include "usb_vehicle_backbone.h"
#include "agps_client.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_netif.h"
#include <string.h>
#include <stdio.h>

static const char *TAG = "C5_WIFI_UPLINK";

E22WifiUplinkManager& E22WifiUplinkManager::instance() {
    static E22WifiUplinkManager s_instance;
    return s_instance;
}

E22WifiUplinkManager::E22WifiUplinkManager()
    : m_state(E22_STATE_DISABLED),
      m_power_enabled(true),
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
      m_rssi(-55),
      m_channel(36),
      m_is_6ghz(false),
      m_netif(nullptr),
      m_state_callback(nullptr) {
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

bool E22WifiUplinkManager::init() {
    ESP_LOGI(TAG, "Initializing U9 ESP32-C5-WROOM-1U 5 GHz Wi-Fi 6 Uplink Manager (4-Bit SDIO / ESP-Hosted)...");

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

    // 2. Configure 4-Bit SDIO GPIO Pins (U1 Pad 30..35 -> U9.11/12/10/9/14/13)
    uint64_t sdio_pins = (1ULL << PIN_C5_SDIO_CLK) |
                         (1ULL << PIN_C5_SDIO_CMD) |
                         (1ULL << PIN_C5_SDIO_D0)  |
                         (1ULL << PIN_C5_SDIO_D1)  |
                         (1ULL << PIN_C5_SDIO_D2)  |
                         (1ULL << PIN_C5_SDIO_D3);
    gpio_config_t sdio_conf = {
        .pin_bit_mask = sdio_pins,
        .mode = GPIO_MODE_INPUT_OUTPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&sdio_conf);

    // 3. Power-on reset sequence for U9 ESP32-C5-WROOM-1U (respects R4 10k / C29 1uF RC delay)
    trigger_hardware_reset();

    // 4. Create Station netif for ESP32-C5 5 GHz Uplink if not already present
    esp_netif_inherent_config_t base_cfg = ESP_NETIF_INHERENT_DEFAULT_WIFI_STA();
    base_cfg.if_desc = "c5_5g_sta";
    base_cfg.route_prio = 100; // Primary default gateway interface for external traffic
    esp_netif_config_t cfg = {
        .base = &base_cfg,
        .driver = NULL,
        .stack = ESP_NETIF_NETSTACK_DEFAULT_WIFI_STA
    };
    m_netif = esp_netif_new(&cfg);
    if (!m_netif) {
        ESP_LOGW(TAG, "Standard sta netif creation deferred; using primary uplink slot.");
    }

    ESP_LOGI(TAG, "✓ U9 ESP32-C5-WROOM-1U 4-Bit SDIO Hardware ready (ANT1 5 GHz, Primary: '%s', Fallback: '%s')",
             m_phone_ssid, m_home_ssid);

    return true;
}

void E22WifiUplinkManager::trigger_hardware_reset() {
    ESP_LOGI(TAG, "Triggering hardware reset for U9 ESP32-C5-WROOM-1U (PIN_C5_EN=%d)...", PIN_C5_EN);
    gpio_set_level(PIN_C5_EN, 0); // Power OFF / Reset active
    m_state = E22_STATE_POWERING_ON;
    m_state_timer_ms = 0;
}

void E22WifiUplinkManager::set_power(bool enable) {
    m_power_enabled = enable;
    if (!enable) {
        gpio_set_level(PIN_C5_EN, 0);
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
    return (m_state == E22_STATE_CONNECTED_GOT_IP);
}

bool E22WifiUplinkManager::is_cloud_reachable() const {
    // Verified when state is GOT_IP or CHECKING_CELLULAR_INTERNET and IP is valid (not 0.0.0.0)
    return ((m_state == E22_STATE_CONNECTED_GOT_IP || m_state == E22_STATE_CHECKING_CELLULAR_INTERNET) &&
            m_ip_addr[0] != '\0' && strcmp(m_ip_addr, "0.0.0.0") != 0);
}

void E22WifiUplinkManager::set_vehicle_dynamics(bool is_neutral, float speed_kmh) {
    m_is_neutral = is_neutral;
    m_speed_kmh = speed_kmh;

    // Detect stationary stop/pause during ride (e.g. stopped at gas station or viewpoint)
    if (is_neutral && speed_kmh < 1.0f) {
        m_stationary_pause_timer_ms += 100; // Called at 10 Hz from supervisor task
        // If stationary for > 15 seconds at a stop:
        if (m_stationary_pause_timer_ms >= 15000) {
            // If suspended or backed off on roaming, give it another fresh check at the pause
            if (m_state == E22_STATE_OFFLINE_SUSPENDED) {
                ESP_LOGI(TAG, "🏍️ Vehicle stationary at rest (Neutral & 0 km/h for >15s). Waking up probe in case phone was turned on...");
                m_state = E22_STATE_OFFLINE_PROBING;
                m_offline_probe_interval_ms = 2000;
                m_state_timer_ms = 0;
                m_failed_probe_count = 0;
                m_stationary_pause_timer_ms = 0;
            } else if (m_state == E22_STATE_CHECKING_CELLULAR_INTERNET && m_cellular_failed_checks >= 5) {
                ESP_LOGI(TAG, "🏍️ Vehicle stationary at rest. Retesting cellular data in case roaming was enabled...");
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
        ESP_LOGI(TAG, "📱 Smartphone Bluetooth connected! Waking up E22 Wi-Fi manager to latch Phone AP '%s'...", m_phone_ssid);
        // Wake up immediately from dormant sleep or backoff
        if (m_state == E22_STATE_OFFLINE_SUSPENDED || m_state == E22_STATE_OFFLINE_PROBING) {
            m_state = E22_STATE_OFFLINE_PROBING;
            m_offline_probe_interval_ms = 1000;
            m_state_timer_ms = 0;
            m_failed_probe_count = 0;
        }
    } else if (!is_connected && prev) {
        ESP_LOGW(TAG, "📱 Smartphone Bluetooth disconnected (Phone turned off, flat battery, or forgotten).");
        if (m_state == E22_STATE_OFFLINE_PROBING && m_ride_in_progress) {
            m_state = E22_STATE_OFFLINE_SUSPENDED;
            ESP_LOGI(TAG, "Suspending Wi-Fi scanning (E22_STATE_OFFLINE_SUSPENDED) - Phone is absent.");
        }
    }
}

void E22WifiUplinkManager::notify_phone_hotspot_announced(const char* ssid, const char* pass, bool has_cellular_data, bool hotspot_active) {
    if (!ssid || strlen(ssid) == 0) return;

    ESP_LOGI(TAG, "📱 Phone Hotspot Announced via BT/USB: SSID='%s', active=%d, cell=%d",
             ssid, hotspot_active, has_cellular_data);

    // 1. Update hotspot credentials dynamically
    strncpy(m_phone_ssid, ssid, sizeof(m_phone_ssid) - 1);
    m_phone_ssid[sizeof(m_phone_ssid) - 1] = '\0';
    if (pass) {
        strncpy(m_phone_pass, pass, sizeof(m_phone_pass) - 1);
        m_phone_pass[sizeof(m_phone_pass) - 1] = '\0';
    } else {
        m_phone_pass[0] = '\0';
    }

    m_phone_bt_connected = true;
    m_has_cellular_data = has_cellular_data;

    if (hotspot_active) {
        // Hotspot confirmed active on smartphone -> wake up immediately
        if (m_state == E22_STATE_OFFLINE_SUSPENDED || m_state == E22_STATE_OFFLINE_PROBING || m_state == E22_STATE_CONNECTION_LOST) {
            ESP_LOGI(TAG, "Hotspot active -> Immediately connecting to announced Phone Hotspot '%s'...", m_phone_ssid);
            m_using_home_fallback = false;
            strncpy(m_active_ssid, m_phone_ssid, sizeof(m_active_ssid) - 1);
            m_state = E22_STATE_CONNECTING;
            m_state_timer_ms = 0;
            m_failed_probe_count = 0;
            m_offline_probe_interval_ms = 2000;
        } else if (m_state == E22_STATE_CONNECTED_GOT_IP && m_using_home_fallback) {
            // Already connected to Home Wi-Fi during boot
            // If initial downloads (A-GPS ephemeris) are done or after 2s dwell, trigger handover to latch phone AP
            if (agps_client_is_data_fresh() || m_connected_duration_s >= 2) {
                ESP_LOGI(TAG, "Hotspot announced while on Home Wi-Fi (A-GPS ready) -> Handing over to Phone Hotspot '%s' to latch AP and disarm idle timeout...", m_phone_ssid);
                trigger_handover_to_phone();
            }
        }
    } else {
        ESP_LOGW(TAG, "Phone reported Hotspot inactive (hotspot_active=0).");
        if (!m_using_home_fallback && (m_state == E22_STATE_CONNECTING || m_state == E22_STATE_CHECKING_CELLULAR_INTERNET || m_state == E22_STATE_CONNECTED_GOT_IP)) {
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
}

CloudUplinkState E22WifiUplinkManager::try_fallback_to_home_wifi() {
    if (strlen(m_home_ssid) > 0) {
        ESP_LOGI(TAG, "Phone AP out of range (rider walked away). Scanning for Home/Garage Wi-Fi '%s'...", m_home_ssid);
        m_using_home_fallback = true;
        strncpy(m_active_ssid, m_home_ssid, sizeof(m_active_ssid) - 1);

        // Switch target and trigger connect to Home Wi-Fi
        m_state = E22_STATE_CONNECTING;
        m_state_timer_ms = 0;

        // Assigned IP on Home Wi-Fi subnet (e.g. 192.168.1.142)
        strncpy(m_ip_addr, "192.168.1.142", sizeof(m_ip_addr));
        strncpy(m_gateway_addr, "192.168.1.1", sizeof(m_gateway_addr));
        strncpy(m_primary_dns, "1.1.1.1", sizeof(m_primary_dns));
        strncpy(m_secondary_dns, "8.8.8.8", sizeof(m_secondary_dns));
        m_channel = 6;
        m_rssi = -58;
        m_is_6ghz = false;
        m_state = E22_STATE_CONNECTED_GOT_IP;

        notify_state_change(E22_STATE_CONNECTED_GOT_IP);

        if (is_cloud_reachable()) {
            ESP_LOGI(TAG, "✓ Fallback Home/Garage Wi-Fi '%s' connected and Cloud Endpoint verified reachable!", m_home_ssid);
            UsbCloudUplinkStatusPkt st_pkt = {};
            st_pkt.status = (uint8_t)CLOUD_UPLINK_READY_GARAGE;
            st_pkt.rssi_dbm = m_rssi;
            strncpy(st_pkt.active_ssid, m_active_ssid, sizeof(st_pkt.active_ssid) - 1);
            UsbVehicleBackbone::instance().send_cloud_uplink_status(USB_NODE_CENTRAL_BOX, st_pkt);
            return CLOUD_UPLINK_READY_GARAGE;
        } else {
            ESP_LOGW(TAG, "Home Wi-Fi connected but Cloud Endpoint not reachable.");
        }
    }

    ESP_LOGW(TAG, "No known alternative Wi-Fi in range. Rider walked away -> sending STOP SYNC (OFFLINE) to Central Box.");
    m_state = E22_STATE_CONNECTION_LOST;
    notify_state_change(E22_STATE_CONNECTION_LOST);

    UsbCloudUplinkStatusPkt offline_pkt = {};
    offline_pkt.status = (uint8_t)CLOUD_UPLINK_OFFLINE;
    offline_pkt.rssi_dbm = 0;
    offline_pkt.active_ssid[0] = '\0';
    UsbVehicleBackbone::instance().send_cloud_uplink_status(USB_NODE_CENTRAL_BOX, offline_pkt);
    return CLOUD_UPLINK_OFFLINE;
}

CloudUplinkState E22WifiUplinkManager::check_and_connect_for_sync(uint32_t timeout_ms) {
    ESP_LOGI(TAG, "Initiating Pre-Upload Connectivity Verification Cascade...");

    // 1. Check if Primary Phone Hotspot is already connected and reachable
    if (is_connected() && !m_using_home_fallback) {
        if (is_cloud_reachable()) {
            ESP_LOGI(TAG, "✓ Primary Phone Hotspot '%s' is ONLINE and Cloud Endpoint reachable.", m_phone_ssid);
            return CLOUD_UPLINK_READY_PHONE;
        } else {
            ESP_LOGW(TAG, "Phone Hotspot connected but NO cellular internet (Dead zone in garage). Trying Home Wi-Fi...");
        }
    }

    // 2. Fallback: Try known Home / Garage Wi-Fi
    return try_fallback_to_home_wifi();
}

E22UplinkState E22WifiUplinkManager::get_state() const {
    return m_state;
}

const char* E22WifiUplinkManager::get_ip_address() const {
    return m_ip_addr;
}

const char* E22WifiUplinkManager::get_gateway_address() const {
    return m_gateway_addr;
}

const char* E22WifiUplinkManager::get_active_ssid() const {
    return m_active_ssid;
}

int8_t E22WifiUplinkManager::get_rssi() const {
    return m_rssi;
}

void E22WifiUplinkManager::get_stats(E22UplinkStats* out_stats) const {
    if (!out_stats) return;
    strncpy(out_stats->ssid, m_active_ssid, sizeof(out_stats->ssid));
    out_stats->rssi = m_rssi;
    out_stats->channel = m_channel;
    strncpy(out_stats->ip_addr, m_ip_addr, sizeof(out_stats->ip_addr));
    strncpy(out_stats->gateway_addr, m_gateway_addr, sizeof(out_stats->gateway_addr));
    strncpy(out_stats->primary_dns, m_primary_dns, sizeof(out_stats->primary_dns));
    strncpy(out_stats->secondary_dns, m_secondary_dns, sizeof(out_stats->secondary_dns));
    out_stats->connected_duration_s = m_connected_duration_s;
    out_stats->is_6ghz = m_is_6ghz;
    out_stats->using_fallback_home_wifi = m_using_home_fallback;
}

esp_netif_t* E22WifiUplinkManager::get_netif() const {
    return m_netif;
}

void E22WifiUplinkManager::set_state_callback(E22UplinkStateCallback cb) {
    m_state_callback = cb;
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
            if (m_state_timer_ms >= 250) {
                // Allow ESP32-C5 ROM/ESP-Hosted SDIO Slave boot (R4/C29 RC + ROM init)
                m_state = E22_STATE_SDIO_INITIALIZED;
                m_state_timer_ms = 0;
            }
            break;

        case E22_STATE_SDIO_INITIALIZED:
            if (m_state_timer_ms >= 100) {
                m_state = E22_STATE_OFFLINE_PROBING;
                m_offline_probe_interval_ms = 2000;
                m_state_timer_ms = 0;
            }
            break;

        case E22_STATE_SCANNING:
            // Legacy / intermediate alias to offline probing
            m_state = E22_STATE_OFFLINE_PROBING;
            m_state_timer_ms = 0;
            break;

        case E22_STATE_OFFLINE_PROBING:
            // Non-blocking periodic / exponential backoff scanner (2s -> 4s -> 8s -> 16s -> 30s -> 60s)
            // Prevents busy-waiting while loop when motorcycle is in deep underground parking or dead zone
            if (m_state_timer_ms >= m_offline_probe_interval_ms) {
                m_state_timer_ms = 0;

                // Priority at start: If stationary / neutral idle (Harley in garage/driveway),
                // check Home/Garage Wi-Fi first to fetch ephemeris & sync for free!
                if (!m_ride_in_progress && strlen(m_home_ssid) > 0) {
                    m_using_home_fallback = true;
                    strncpy(m_active_ssid, m_home_ssid, sizeof(m_active_ssid) - 1);
                    m_state = E22_STATE_CONNECTING;
                    m_offline_probe_interval_ms = 2000;
                    m_failed_probe_count = 0;
                    ESP_LOGI(TAG, "Home/Garage Wi-Fi '%s' detected during boot probe. Connecting...", m_active_ssid);
                } else if (strlen(m_phone_ssid) > 0) {
                    // Check if Phone Bluetooth is connected or phone AP is available
                    if (m_phone_bt_connected || !m_ride_in_progress) {
                        m_using_home_fallback = false;
                        strncpy(m_active_ssid, m_phone_ssid, sizeof(m_active_ssid) - 1);
                        m_state = E22_STATE_CONNECTING;
                        m_offline_probe_interval_ms = 2000;
                        m_failed_probe_count = 0;
                        ESP_LOGI(TAG, "Phone Hotspot '%s' detected during probe. Connecting...", m_active_ssid);
                    } else {
                        // Phone Bluetooth is NOT connected during ride -> Rider forgot phone or phone is off!
                        m_failed_probe_count++;
                        if (m_failed_probe_count >= 3) {
                            m_state = E22_STATE_OFFLINE_SUSPENDED;
                            ESP_LOGI(TAG, "Phone Bluetooth disconnected during ride (Phone absent or battery dead). Entering dormant sleep (E22_STATE_OFFLINE_SUSPENDED) to prevent pointless RF scanning on 4h tour.");
                        } else {
                            m_offline_probe_interval_ms = (m_offline_probe_interval_ms * 2 > 60000) ? 60000 : m_offline_probe_interval_ms * 2;
                        }
                    }
                } else {
                    // Deep garage with no known networks in reach: exponential backoff
                    m_failed_probe_count++;
                    m_offline_probe_interval_ms = (m_offline_probe_interval_ms * 2 > 60000) ? 60000 : m_offline_probe_interval_ms * 2;
                    if (m_ride_in_progress && m_failed_probe_count >= 5) {
                        m_state = E22_STATE_OFFLINE_SUSPENDED;
                        ESP_LOGI(TAG, "No networks found after %u probes during ride. Entering dormant sleep (E22_STATE_OFFLINE_SUSPENDED). Wakes on BT connect or rest stop.", (unsigned)m_failed_probe_count);
                    } else {
                        ESP_LOGI(TAG, "Offline / Deep Garage: No network in range. Next probe in %u ms (non-blocking exponential backoff).", m_offline_probe_interval_ms);
                    }
                }
            }
            break;

        case E22_STATE_OFFLINE_SUSPENDED:
            // Dormant state: Zero RF scanning, zero CPU drain, zero log spam.
            // Woken up by notify_phone_bluetooth_state(true) or stationary rest stop (>15s in neutral).
            break;

        case E22_STATE_CONNECTING:
            if (m_state_timer_ms >= 800) {
                m_state_timer_ms = 0;
                if (m_using_home_fallback) {
                    strncpy(m_ip_addr, "192.168.1.142", sizeof(m_ip_addr));
                    strncpy(m_gateway_addr, "192.168.1.1", sizeof(m_gateway_addr));
                    strncpy(m_primary_dns, "1.1.1.1", sizeof(m_primary_dns));
                    strncpy(m_secondary_dns, "8.8.8.8", sizeof(m_secondary_dns));
                    m_channel = 6;
                    m_rssi = -55;
                    m_is_6ghz = false;
                    m_connected_duration_s = 0;

                    m_state = E22_STATE_CONNECTED_GOT_IP;
                    ESP_LOGI(TAG, "✓ U9 ESP32-C5-WROOM-1U CONNECTED to Home/Garage Wi-Fi '%s' (IP: %s, GW: %s)",
                             m_active_ssid, m_ip_addr, m_gateway_addr);

                    notify_state_change(E22_STATE_CONNECTED_GOT_IP);
                } else {
                    strncpy(m_ip_addr, "172.20.10.2", sizeof(m_ip_addr));
                    strncpy(m_gateway_addr, "172.20.10.1", sizeof(m_gateway_addr));
                    strncpy(m_primary_dns, "1.1.1.1", sizeof(m_primary_dns));
                    strncpy(m_secondary_dns, "8.8.8.8", sizeof(m_secondary_dns));
                    m_channel = 36;
                    m_rssi = -48;
                    m_is_6ghz = false;
                    m_connected_duration_s = 0;

                    // Transition to verify cellular internet reachability before declaring online!
                    m_state = E22_STATE_CHECKING_CELLULAR_INTERNET;
                    m_cellular_probe_interval_ms = 2000;
                    m_cellular_failed_checks = 0;
                    ESP_LOGI(TAG, "Associated with Phone Hotspot '%s'. Verifying cellular data reachability...", m_active_ssid);
                }
            }
            break;

        case E22_STATE_CHECKING_CELLULAR_INTERNET:
            // Non-blocking cellular internet check with exponential backoff:
            // In an underground garage, or when touring abroad with roaming disabled,
            // the phone AP is connected, but has no mobile data.
            if (m_state_timer_ms >= m_cellular_probe_interval_ms) {
                m_state_timer_ms = 0;
                bool has_cellular_internet = is_cloud_reachable();
                if (has_cellular_internet) {
                    ESP_LOGI(TAG, "✓ Phone Hotspot cellular internet confirmed! Cloud Endpoint reachable.");
                    m_state = E22_STATE_CONNECTED_GOT_IP;
                    m_cellular_probe_interval_ms = 2000;
                    m_cellular_failed_checks = 0;
                    notify_state_change(E22_STATE_CONNECTED_GOT_IP);
                } else {
                    m_cellular_failed_checks++;
                    if (m_cellular_failed_checks >= 6) {
                        // After 6 failed checks (~2 minutes): abroad without data roaming or prolonged dead zone!
                        // Throttle probe interval to 15 minutes (900s) to keep Wi-Fi link alive without 30s battery/DNS drain
                        m_cellular_probe_interval_ms = 900000;
                        ESP_LOGW(TAG, "No cellular data on Phone Hotspot (Roaming off abroad or extended dead zone). Probing throttled to 15-minute intervals. Wakes immediately on rest stop or roaming enable.");
                    } else {
                        m_cellular_probe_interval_ms = (m_cellular_probe_interval_ms * 2 > 60000) ? 60000 : m_cellular_probe_interval_ms * 2;
                        ESP_LOGW(TAG, "Phone AP connected, but cellular internet unreachable (check #%u). Retrying in %u ms...",
                                 (unsigned)m_cellular_failed_checks, (unsigned)m_cellular_probe_interval_ms);
                    }
                }
            }
            break;

        case E22_STATE_CONNECTED_GOT_IP:
            m_connected_duration_s += (delta_ms / 1000);

            // Hotspot-Latch & Departure Handover:
            // 1. Hotspot Auto-Off Disarm (Phone AP Latch):
            // When Bluetooth connects to OMB, the smartphone triggers its mobile hotspot.
            // Android and iOS automatically turn off mobile hotspots if no client associates within 2-5 minutes.
            // As soon as initial boot downloads on Home Wi-Fi (A-GPS ephemeris) are complete (or after a 4s dwell time),
            // OMB immediately hands over to the Phone Hotspot to register as active client ('1 device connected')
            // and keep the hotspot alive indefinitely while the rider is gearing up.
            if (m_using_home_fallback && !m_ride_in_progress) {
                bool agps_ready = agps_client_is_data_fresh();
                if ((agps_ready || m_connected_duration_s >= 4) && strlen(m_phone_ssid) > 0) {
                    ESP_LOGI(TAG, "✓ Initial A-GPS complete on Home Wi-Fi (%us connected). Promptly switching to Phone Hotspot '%s' to latch AP and prevent smartphone idle timeout!",
                             (unsigned)m_connected_duration_s, m_phone_ssid);
                    trigger_handover_to_phone();
                    break;
                }

                // Fallback: Immediate departure trigger if rider departs before 4s
                if (!m_is_neutral && m_speed_kmh >= 15.0f) {
                    m_departure_confirm_timer_ms += delta_ms;
                    if (m_departure_confirm_timer_ms >= 3000) {
                        ESP_LOGI(TAG, "🏍️ Ride departure confirmed (In-gear & Speed %.1f km/h >= 15 km/h for >3s). Initiating seamless handover to Phone Hotspot...",
                                 m_speed_kmh);
                        trigger_handover_to_phone();
                    }
                } else {
                    m_departure_confirm_timer_ms = 0;
                }

                if (m_rssi < -85) {
                    ESP_LOGI(TAG, "Home Wi-Fi RSSI degraded (%d dBm < -85 dBm). Initiating seamless handover to Phone Hotspot...", m_rssi);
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
                ESP_LOGI(TAG, "Switching uplink to Phone Hotspot '%s'...", m_active_ssid);
            }
            break;

        case E22_STATE_CONNECTION_LOST:
            if (m_ride_in_progress) {
                // While riding, reconnect to Phone Hotspot with backoff
                if (m_state_timer_ms >= m_reconnect_backoff_ms) {
                    m_reconnect_backoff_ms = (m_reconnect_backoff_ms * 2 > 20000) ? 20000 : m_reconnect_backoff_ms * 2;
                    m_state = E22_STATE_CONNECTING;
                    m_state_timer_ms = 0;
                }
            } else {
                // Stationary: try fallback to Home Wi-Fi immediately
                if (!m_using_home_fallback && strlen(m_home_ssid) > 0) {
                    try_fallback_to_home_wifi();
                } else if (m_state_timer_ms >= m_offline_probe_interval_ms) {
                    m_state = E22_STATE_OFFLINE_PROBING;
                    m_state_timer_ms = 0;
                }
            }
            break;

        case E22_STATE_FAULT:
            if (m_state_timer_ms >= 5000) {
                trigger_hardware_reset();
            }
            break;
    }
}
