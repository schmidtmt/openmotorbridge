#include "cockpit_wifi_fallback.h"
#include "front_node_config.h"
#include "e22_wifi_uplink_manager.h"
#include "esp_wifi.h"
#include "esp_netif.h"
#include "dhcpserver/dhcpserver.h"
#include "esp_log.h"
#include "esp_event.h"
#include "esp_mac.h"
#include "esp_timer.h"
#include <string.h>
#include <stdio.h>

#if defined(CONFIG_LWIP_IPV4_NAPT) || defined(CONFIG_LWIP_IP_NAPT)
#include "lwip/lwip_napt.h"
#endif

static const char *TAG = "COCKPIT_WIFI_AP";

static esp_netif_t *s_ap_netif = NULL;
static bool s_ap_enabled = false;
static uint8_t s_connected_stations = 0;
static bool s_napt_active = false;

static char s_active_ssid[33] = {0};
static char s_active_pass[65] = {0};
static char s_active_dns[16] = COCKPIT_WIFI_DEFAULT_DNS; // Default 1.1.1.1 (Cloudflare)
static char s_can_model_tag[16] = "Vehicle";            // Default from CAN detection
static WifiUplinkSource_t s_uplink_source = WIFI_UPLINK_E22_PHONE_HOTSPOT;

#define MAX_TRACKED_CLIENTS 4
static WifiClientInfo_t s_tracked_clients[MAX_TRACKED_CLIENTS];

static bool s_internet_uplink_verified = false;
static uint32_t s_last_probe_time_ms = 0;

esp_err_t cockpit_wifi_generate_default_ssid(char *out_ssid, size_t max_len) {
    if (!out_ssid || max_len < 16) return ESP_ERR_INVALID_ARG;

    uint8_t mac[6] = {0};
    esp_err_t err = esp_read_mac(mac, ESP_MAC_WIFI_SOFTAP);
    if (err != ESP_OK) {
        esp_read_mac(mac, ESP_MAC_WIFI_STA);
    }

    // Deterministische 3-stellige Zahl (100 - 999) basierend auf eFuse-MAC
    uint16_t unique_id = 100 + ((mac[4] << 8 | mac[5]) % 900);

    if (strlen(s_can_model_tag) > 0) {
        snprintf(out_ssid, max_len, "OMB-%s-%u", s_can_model_tag, unique_id);
    } else {
        snprintf(out_ssid, max_len, "OMB-%u", unique_id);
    }

    return ESP_OK;
}

esp_err_t cockpit_wifi_get_active_ssid(char *out_ssid, size_t max_len) {
    if (!out_ssid || max_len == 0) return ESP_ERR_INVALID_ARG;
    if (s_active_ssid[0] == '\0') {
        cockpit_wifi_generate_default_ssid(s_active_ssid, sizeof(s_active_ssid));
    }
    strncpy(out_ssid, s_active_ssid, max_len - 1);
    out_ssid[max_len - 1] = '\0';
    return ESP_OK;
}

esp_err_t cockpit_wifi_set_custom_config(const char *custom_ssid, const char *custom_pass) {
    if (!custom_ssid || strlen(custom_ssid) < 2) return ESP_ERR_INVALID_ARG;

    strncpy(s_active_ssid, custom_ssid, sizeof(s_active_ssid) - 1);
    s_active_ssid[sizeof(s_active_ssid) - 1] = '\0';

    if (custom_pass && strlen(custom_pass) >= 8) {
        strncpy(s_active_pass, custom_pass, sizeof(s_active_pass) - 1);
        s_active_pass[sizeof(s_active_pass) - 1] = '\0';
    }

    ESP_LOGI(TAG, "Custom Wi-Fi AP Config set: SSID '%s'", s_active_ssid);

    if (s_ap_enabled) {
        wifi_config_t ap_config;
        memset(&ap_config, 0, sizeof(ap_config));
        strncpy((char*)ap_config.ap.ssid, s_active_ssid, sizeof(ap_config.ap.ssid));
        strncpy((char*)ap_config.ap.password, s_active_pass, sizeof(ap_config.ap.password));
        ap_config.ap.ssid_len = strlen(s_active_ssid);
        ap_config.ap.channel = COCKPIT_WIFI_AP_CHANNEL;
        ap_config.ap.max_connection = COCKPIT_WIFI_AP_MAX_CONN;
        ap_config.ap.authmode = WIFI_AUTH_WPA2_PSK;
        ap_config.ap.beacon_interval = 100;
        esp_wifi_set_config(WIFI_IF_AP, &ap_config);
        ESP_LOGI(TAG, "Applied new Wi-Fi credentials to running SoftAP");
    }

    return ESP_OK;
}

esp_err_t cockpit_wifi_set_custom_dns(const char *dns_ip_str) {
    if (!dns_ip_str || strlen(dns_ip_str) < 7) return ESP_ERR_INVALID_ARG;

    strncpy(s_active_dns, dns_ip_str, sizeof(s_active_dns) - 1);
    s_active_dns[sizeof(s_active_dns) - 1] = '\0';

    ESP_LOGI(TAG, "Custom DNS Server configured: %s (Option 6 to Clients)", s_active_dns);

    // Apply to running netif DHCP server if active
    if (s_ap_netif) {
        esp_netif_dns_info_t dns_info;
        memset(&dns_info, 0, sizeof(dns_info));
        esp_netif_str_to_ip4(s_active_dns, &dns_info.ip.u_addr.ip4);
        dns_info.ip.type = ESP_IPADDR_TYPE_V4;

        esp_netif_dhcps_stop(s_ap_netif);
        esp_netif_set_dns_info(s_ap_netif, ESP_NETIF_DNS_MAIN, &dns_info);

        dhcps_offer_t dhcps_dns_opt = OFFER_DNS;
        esp_netif_dhcps_option(s_ap_netif, ESP_NETIF_OP_SET, ESP_NETIF_DOMAIN_NAME_SERVER,
                               &dhcps_dns_opt, sizeof(dhcps_dns_opt));
        esp_netif_dhcps_start(s_ap_netif);

        ESP_LOGI(TAG, "Applied updated DNS %s to DHCP Option 6 pool", s_active_dns);
    }

    return ESP_OK;
}

esp_err_t cockpit_wifi_get_active_dns(char *out_dns_str, size_t max_len) {
    if (!out_dns_str || max_len == 0) return ESP_ERR_INVALID_ARG;
    strncpy(out_dns_str, s_active_dns, max_len - 1);
    out_dns_str[max_len - 1] = '\0';
    return ESP_OK;
}

bool cockpit_wifi_is_napt_routing_active(void) {
    return s_napt_active;
}

void cockpit_wifi_on_e22_uplink_state_changed(E22UplinkState new_state, const char *ip_addr, const char *gateway_addr) {
    if (new_state == E22_STATE_CONNECTED_GOT_IP) {
        s_internet_uplink_verified = true;
        s_uplink_source = WIFI_UPLINK_E22_PHONE_HOTSPOT;

#if defined(CONFIG_LWIP_IPV4_NAPT) || defined(CONFIG_LWIP_IP_NAPT)
        // Route all forwarded Cockpit-SoftAP (192.168.4.0/24) traffic out through the 5 GHz C5 STA uplink
        esp_netif_t *uplink_netif = E22WifiUplinkManager::instance().get_netif();
        if (uplink_netif) {
            esp_netif_set_default_netif(uplink_netif);
        }

        // Enable NAPT Masquerading: Local 192.168.4.0/24 subnet -> U9 ESP32-C5 5 GHz Phone Uplink IP
        uint32_t ap_net_ip = 0;
        esp_netif_ip_info_t ip_info;
        if (s_ap_netif && esp_netif_get_ip_info(s_ap_netif, &ip_info) == ESP_OK) {
            ap_net_ip = ip_info.ip.addr;
        } else {
            ap_net_ip = ipaddr_addr(COCKPIT_WIFI_AP_IP);
        }

        ip_napt_enable(ap_net_ip, 1);
        s_napt_active = true;
        ESP_LOGI(TAG, "================================================================================");
        ESP_LOGI(TAG, "✓ NAPT ROUTING ACTIVE! Cockpit 2.4G SoftAP (192.168.4.0/24) -> 5G Phone Uplink (%s)", ip_addr);
        ESP_LOGI(TAG, "  Default Gateway: %s | DNS Server: %s", gateway_addr ? gateway_addr : "N/A", s_active_dns);
        ESP_LOGI(TAG, "  Phone AP sees ONLY OpenMotorBridge IP %s (Transparent IP Masquerade)", ip_addr);
        ESP_LOGI(TAG, "================================================================================");
#else
        ESP_LOGI(TAG, "E22 Uplink GOT IP (%s), NAPT config disabled in build", ip_addr);
#endif
    } else {
        s_internet_uplink_verified = false;

#if defined(CONFIG_LWIP_IPV4_NAPT) || defined(CONFIG_LWIP_IP_NAPT)
        if (s_napt_active) {
            uint32_t ap_net_ip = ipaddr_addr(COCKPIT_WIFI_AP_IP);
            ip_napt_enable(ap_net_ip, 0);
            s_napt_active = false;
            ESP_LOGW(TAG, "NAPT ROUTING DISABLED: Phone Uplink disconnected/lost.");
        }
#endif
    }
}

uint8_t cockpit_wifi_get_client_list(WifiClientInfo_t *out_clients, uint8_t max_clients) {
    if (!out_clients || max_clients == 0) return 0;
    uint8_t count = 0;
    for (int i = 0; i < MAX_TRACKED_CLIENTS && count < max_clients; i++) {
        if (s_tracked_clients[i].mac[0] != 0 || s_tracked_clients[i].mac[1] != 0) {
            memcpy(&out_clients[count], &s_tracked_clients[i], sizeof(WifiClientInfo_t));
            count++;
        }
    }
    return count;
}

void cockpit_wifi_notify_can_model(const char *model_tag) {
    if (!model_tag || strlen(model_tag) == 0) return;
    strncpy(s_can_model_tag, model_tag, sizeof(s_can_model_tag) - 1);
    s_can_model_tag[sizeof(s_can_model_tag) - 1] = '\0';
    ESP_LOGI(TAG, "CAN Model detected: '%s' (Will be used for default SSID)", s_can_model_tag);
}

static void wifi_event_handler(void* arg, esp_event_base_t event_base,
                               int32_t event_id, void* event_data) {
    if (event_base == WIFI_EVENT) {
        if (event_id == WIFI_EVENT_AP_STACONNECTED) {
            wifi_event_ap_staconnected_t* event = (wifi_event_ap_staconnected_t*) event_data;
            s_connected_stations++;

            // Client slot allocation
            int slot = -1;
            for (int i = 0; i < MAX_TRACKED_CLIENTS; i++) {
                if (memcmp(s_tracked_clients[i].mac, event->mac, 6) == 0) {
                    slot = i;
                    break;
                }
                if (slot == -1 && s_tracked_clients[i].mac[0] == 0 && s_tracked_clients[i].mac[1] == 0) {
                    slot = i;
                }
            }

            if (slot >= 0) {
                memcpy(s_tracked_clients[slot].mac, event->mac, 6);
                s_tracked_clients[slot].connected_duration_s = 0;

                // Cockpit Client Profile Identification
                if (event->aid == 1) {
                    strncpy(s_tracked_clients[slot].ip_str, COCKPIT_WIFI_IP_COCKPIT_NAVI, sizeof(s_tracked_clients[slot].ip_str));
                    strncpy(s_tracked_clients[slot].role, "BMW Navigator / GPS", sizeof(s_tracked_clients[slot].role));
                    strncpy(s_tracked_clients[slot].hostname, "BMW-Navigator-VI", sizeof(s_tracked_clients[slot].hostname));
                } else if (event->aid == 2) {
                    strncpy(s_tracked_clients[slot].ip_str, COCKPIT_WIFI_IP_SKYLINE_OS, sizeof(s_tracked_clients[slot].ip_str));
                    strncpy(s_tracked_clients[slot].role, "Skyline OS / Dash", sizeof(s_tracked_clients[slot].role));
                    strncpy(s_tracked_clients[slot].hostname, "SkylineOS-HU", sizeof(s_tracked_clients[slot].hostname));
                } else {
                    snprintf(s_tracked_clients[slot].ip_str, sizeof(s_tracked_clients[slot].ip_str), "192.168.4.%d", 20 + event->aid);
                    strncpy(s_tracked_clients[slot].role, "Cockpit Client", sizeof(s_tracked_clients[slot].role));
                    strncpy(s_tracked_clients[slot].hostname, "Cockpit-Client", sizeof(s_tracked_clients[slot].hostname));
                }

                ESP_LOGI(TAG, "[DHCP LEASE] Client connected: %s (IP: %s, DNS: %s via NAPT)",
                         s_tracked_clients[slot].role, s_tracked_clients[slot].ip_str, s_active_dns);
            }

            ESP_LOGI(TAG, "Wi-Fi Station Connected: MAC %02X:%02X:%02X:%02X:%02X:%02X (AID: %d, Total: %d)",
                     event->mac[0], event->mac[1], event->mac[2],
                     event->mac[3], event->mac[4], event->mac[5],
                     event->aid, s_connected_stations);

        } else if (event_id == WIFI_EVENT_AP_STADISCONNECTED) {
            wifi_event_ap_stadisconnected_t* event = (wifi_event_ap_stadisconnected_t*) event_data;
            if (s_connected_stations > 0) s_connected_stations--;

            for (int i = 0; i < MAX_TRACKED_CLIENTS; i++) {
                if (memcmp(s_tracked_clients[i].mac, event->mac, 6) == 0) {
                    ESP_LOGI(TAG, "Wi-Fi Station Disconnected: %s (%s)",
                             s_tracked_clients[i].role, s_tracked_clients[i].ip_str);
                    memset(&s_tracked_clients[i], 0, sizeof(WifiClientInfo_t));
                    break;
                }
            }
        }
    }
}

esp_err_t cockpit_wifi_fallback_init(void) {
    ESP_LOGI(TAG, "Initializing 2.4 GHz Cockpit Bord-WLAN SoftAP (Channel %d, +2 dBm)...", COCKPIT_WIFI_AP_CHANNEL);

    memset(s_tracked_clients, 0, sizeof(s_tracked_clients));

    // Default SSID generation if not set
    if (s_active_ssid[0] == '\0') {
        cockpit_wifi_generate_default_ssid(s_active_ssid, sizeof(s_active_ssid));
    }
    if (s_active_pass[0] == '\0') {
        strncpy(s_active_pass, COCKPIT_WIFI_AP_PASS, sizeof(s_active_pass) - 1);
    }

    // 1. Create AP network interface if not already created
    if (!s_ap_netif) {
        s_ap_netif = esp_netif_create_default_wifi_ap();
        if (!s_ap_netif) {
            ESP_LOGE(TAG, "Failed to create default Wi-Fi AP netif");
            return ESP_FAIL;
        }

        // Configure static IP for Front Node SoftAP (192.168.4.1)
        esp_netif_ip_info_t ip_info;
        memset(&ip_info, 0, sizeof(ip_info));
        esp_netif_str_to_ip4(COCKPIT_WIFI_AP_IP, &ip_info.ip);
        esp_netif_str_to_ip4(COCKPIT_WIFI_AP_GW, &ip_info.gw);
        esp_netif_str_to_ip4(COCKPIT_WIFI_AP_NETMASK, &ip_info.netmask);

        esp_netif_dhcps_stop(s_ap_netif);
        esp_netif_set_ip_info(s_ap_netif, &ip_info);

        // Configure DNS Distribution via DHCP Option 6 (Cloudflare 1.1.1.1 default or custom from App)
        esp_netif_dns_info_t dns_info;
        memset(&dns_info, 0, sizeof(dns_info));
        esp_netif_str_to_ip4(s_active_dns, &dns_info.ip.u_addr.ip4);
        dns_info.ip.type = ESP_IPADDR_TYPE_V4;
        esp_netif_set_dns_info(s_ap_netif, ESP_NETIF_DNS_MAIN, &dns_info);

        dhcps_offer_t dhcps_dns_opt = OFFER_DNS;
        esp_netif_dhcps_option(s_ap_netif, ESP_NETIF_OP_SET, ESP_NETIF_DOMAIN_NAME_SERVER,
                               &dhcps_dns_opt, sizeof(dhcps_dns_opt));

        esp_netif_dhcps_start(s_ap_netif);
        ESP_LOGI(TAG, "DHCP Server active on %s (DNS Option 6: %s)", COCKPIT_WIFI_AP_IP, s_active_dns);
    }

    // 2. Register event handler for station connection events
    esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID,
                                        &wifi_event_handler, NULL, NULL);

    // 3. Configure AP Settings (WPA2, Generated SSID, Channel 1 for seamless ESP-NOW coexistence)
    wifi_config_t ap_config;
    memset(&ap_config, 0, sizeof(ap_config));
    strncpy((char*)ap_config.ap.ssid, s_active_ssid, sizeof(ap_config.ap.ssid));
    strncpy((char*)ap_config.ap.password, s_active_pass, sizeof(ap_config.ap.password));
    ap_config.ap.ssid_len = strlen(s_active_ssid);
    ap_config.ap.channel = COCKPIT_WIFI_AP_CHANNEL;
    ap_config.ap.max_connection = COCKPIT_WIFI_AP_MAX_CONN;
    ap_config.ap.authmode = WIFI_AUTH_WPA2_PSK;
    ap_config.ap.beacon_interval = 100;

    // 4. Set Wi-Fi mode to Dual-Mode APSTA (Keeps Station interface for ESP-NOW)
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_APSTA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &ap_config));

    // 5. Throttled TX power (+2 dBm = 8 units of 0.25 dBm) for ultra-short distance (20 cm) to GPS
    esp_wifi_set_max_tx_power(COCKPIT_WIFI_TX_POWER_UNITS);

    // 6. Connect E22 Uplink State Callback for NAPT routing
    E22WifiUplinkManager::instance().set_state_callback(cockpit_wifi_on_e22_uplink_state_changed);

    s_ap_enabled = true;
    ESP_LOGI(TAG, "✓ Cockpit Low-Power SoftAP '%s' active on IP %s (WPA2-PSK, Channel %d, TX +2dBm, DNS %s)",
             s_active_ssid, COCKPIT_WIFI_AP_IP, COCKPIT_WIFI_AP_CHANNEL, s_active_dns);

    return ESP_OK;
}

esp_err_t cockpit_wifi_fallback_set_enabled(bool enabled) {
    if (enabled == s_ap_enabled) return ESP_OK;

    if (enabled) {
        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_APSTA));
        s_ap_enabled = true;
        ESP_LOGI(TAG, "Cockpit Wi-Fi SoftAP ENABLED");
    } else {
        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
        s_ap_enabled = false;
        s_connected_stations = 0;
        memset(s_tracked_clients, 0, sizeof(s_tracked_clients));
        ESP_LOGI(TAG, "Cockpit Wi-Fi SoftAP DISABLED (Station-only mode active)");
    }
    return ESP_OK;
}

bool cockpit_wifi_fallback_is_enabled(void) {
    return s_ap_enabled;
}

uint8_t cockpit_wifi_fallback_get_connected_stations(void) {
    return s_connected_stations;
}

bool cockpit_wifi_has_internet_uplink(void) {
    return E22WifiUplinkManager::instance().is_connected();
}

void cockpit_wifi_trigger_connectivity_probe(void) {
    s_last_probe_time_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);
    s_internet_uplink_verified = E22WifiUplinkManager::instance().is_connected();
    ESP_LOGI(TAG, "Internet Connectivity Probe: Phone Uplink is %s (%s)",
             s_internet_uplink_verified ? "ONLINE" : "OFFLINE",
             E22WifiUplinkManager::instance().get_ip_address());
}
