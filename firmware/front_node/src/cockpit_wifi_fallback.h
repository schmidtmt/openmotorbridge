#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "esp_err.h"
#include "e22_wifi_uplink_manager.h"

#ifdef __cplusplus
extern "C" {
#endif

// =============================================================================
// OpenMotorBridge - Cockpit Wi-Fi 2.4 GHz SoftAP & NAPT Gateway
// =============================================================================
// Hosts a throttled (+2 dBm) 2.4 GHz SoftAP for cockpit devices (BMW Navigator,
// Garmin Zūmo, Skyline OS). Distributes configurable DNS via DHCP Option 6 and
// bridges IP traffic transparently to the U9 ESP32-C5 5 GHz Wi-Fi 6 uplink via NAPT.

typedef enum {
    WIFI_UPLINK_E22_PHONE_HOTSPOT = 0, // High-Speed 5 GHz Wi-Fi 6 Uplink via ESP32-C5 (Primary)
    WIFI_UPLINK_E22_GARAGE_WLAN   = 1, // Fallback to Home/Workshop Wi-Fi
    WIFI_UPLINK_OFFLINE           = 2  // No internet uplink active
} WifiUplinkSource_t;

typedef struct {
    uint8_t mac[6];
    char ip_str[16];
    char hostname[32];
    char role[24];              // "BMW Navigator", "Garmin Zūmo", "Skyline OS", "Client"
    uint32_t connected_duration_s;
} WifiClientInfo_t;

/**
 * @brief Initialisiert den 2.4 GHz Cockpit SoftAP im WIFI_MODE_APSTA.
 *        Behält Station-Interface auf Kanal 1 für unterbrechungsfreies ESP-NOW bei.
 *        Drosselt Sendeleistung auf +2 dBm für 20 cm Abstand zum Cockpit-Navi.
 */
esp_err_t cockpit_wifi_fallback_init(void);

/**
 * @brief Schaltet den Wi-Fi SoftAP ein oder aus
 */
esp_err_t cockpit_wifi_fallback_set_enabled(bool enabled);

/**
 * @brief Prüft, ob der Wi-Fi SoftAP aktiv ist
 */
bool cockpit_wifi_fallback_is_enabled(void);

/**
 * @brief Liefert die Anzahl aktuell verbundener Wi-Fi Clients
 */
uint8_t cockpit_wifi_fallback_get_connected_stations(void);

/**
 * @brief Generiert die deterministische Default-SSID: OMB-[Modell]-[3-stellige ID]
 */
esp_err_t cockpit_wifi_generate_default_ssid(char *out_ssid, size_t max_len);

/**
 * @brief Liefert die aktuell aktive SSID
 */
esp_err_t cockpit_wifi_get_active_ssid(char *out_ssid, size_t max_len);

/**
 * @brief Setzt eine benutzerdefinierte SSID und WPA2-Passwort im NVS
 */
esp_err_t cockpit_wifi_set_custom_config(const char *custom_ssid, const char *custom_pass);

/**
 * @brief Konfiguriert den über DHCP Option 6 verteilten DNS-Server (z. B. 1.1.1.1, 8.8.8.8)
 *        Frei konfigurierbar über die Companion App (bar.f0o.omb)
 */
esp_err_t cockpit_wifi_set_custom_dns(const char *dns_ip_str);

/**
 * @brief Liefert den aktuell über DHCP verteilten DNS-Server
 */
esp_err_t cockpit_wifi_get_active_dns(char *out_dns_str, size_t max_len);

/**
 * @brief Prüft, ob das lwIP NAPT-Routing über die E22-Strecke aktiv ist
 */
bool cockpit_wifi_is_napt_routing_active(void);

/**
 * @brief Callback für Zustandsänderungen des ESP32-C5 5 GHz Wi-Fi 6 Uplinks
 */
void cockpit_wifi_on_e22_uplink_state_changed(E22UplinkState new_state, const char *ip_addr, const char *gateway_addr);

/**
 * @brief Liefert die Tabelle aller aktuell verbundenen Cockpit-Clients
 */
uint8_t cockpit_wifi_get_client_list(WifiClientInfo_t *out_clients, uint8_t max_clients);

/**
 * @brief Aktualisiert das passive CAN-Modellkürzel (z. B. "Skyline", "GS", "GSA")
 */
void cockpit_wifi_notify_can_model(const char *model_tag);

/**
 * @brief Prüft, ob ein funktionierender Internet-Uplink aktiv ist
 */
bool cockpit_wifi_has_internet_uplink(void);

/**
 * @brief Führt einen asynchronen Connectivity Check aus
 */
void cockpit_wifi_trigger_connectivity_probe(void);

#ifdef __cplusplus
}
#endif
