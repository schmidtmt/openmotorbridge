#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "esp_err.h"
#include "esp_netif.h"
#include "usb_backbone_types.h"

#ifdef __cplusplus
extern "C" {
#endif

// =============================================================================
// OpenMotorBridge - Front Node ESP32-C5 5 GHz Wi-Fi 6 Multi-Network Uplink Manager
// =============================================================================
// Controls secondary 5 GHz Wi-Fi 6 (802.11ax 1T1R) co-processor
// (U9 ESP32-C5-WROOM-1U-N8R8T2 on B.Cu, top-side ANT1 U.FL) over 4-bit SDIO
// (ESP-Hosted). Manages station (STA) connectivity with fallback cascade:
// Primary: Smartphone Hotspot (5 GHz Wi-Fi 6)
// Fallback: Home / Garage Wi-Fi (when cellular unavailable or in garage)

typedef enum {
    E22_STATE_DISABLED                   = 0,
    E22_STATE_POWERING_ON                = 1,
    E22_STATE_SDIO_INITIALIZED           = 2,
    E22_STATE_SCANNING                   = 3,
    E22_STATE_OFFLINE_PROBING            = 4, // Deep garage / Funkloch non-blocking backoff (2s -> 60s)
    E22_STATE_OFFLINE_SUSPENDED          = 5, // Dormant sleep when phone absent / roaming off (wakes on BT event / vehicle stop)
    E22_STATE_CONNECTING                 = 6,
    E22_STATE_CHECKING_CELLULAR_INTERNET = 7, // Associated to Phone AP; verifying cellular data reachability
    E22_STATE_CONNECTED_GOT_IP           = 8,
    E22_STATE_HANDOVER_TO_PHONE          = 9, // Seamless handover upon ride departure or initial sync completion
    E22_STATE_CONNECTION_LOST           = 10,
    E22_STATE_FAULT                      = 11
} E22UplinkState;

// Explicit Network Role Flags (Stored in NVS / BLE Provisioned):
// Eliminates fuzzy string guessing (e.g. searching for "iPhone" or "Pixel").
// The user or Companion App (bar.f0o.omb) explicitly assigns the role flag.
typedef enum : uint8_t {
    WIFI_ROLE_UNKNOWN        = 0,
    WIFI_ROLE_PHONE_HOTSPOT  = 1, // Smartphone Mobile Hotspot (primary on-road uplink, throttled checks if roaming off)
    WIFI_ROLE_HOME_GARAGE    = 2, // Home / Garage stationary Wi-Fi (free broadband, preferred for stationary A-GPS & sync)
    WIFI_ROLE_HOTEL_GUEST    = 3  // Trusted stationary guest network
} WifiNetworkRole;

typedef struct {
    char ssid[33];
    char pass[65];
    WifiNetworkRole role;         // Explicit flag distinguishing Phone AP from Home/Stationary AP
    uint8_t priority;
    bool is_configured;
} WifiNetworkProfile_t;

typedef struct {
    char ssid[33];
    uint8_t bssid[6];
    int8_t rssi;
    uint8_t channel;
    char ip_addr[16];
    char gateway_addr[16];
    char primary_dns[16];
    char secondary_dns[16];
    uint32_t rx_bytes;
    uint32_t tx_bytes;
    uint32_t connected_duration_s;
    bool is_6ghz;
    bool using_fallback_home_wifi;
} E22UplinkStats;

typedef void (*E22UplinkStateCallback)(E22UplinkState new_state, const char* ip_addr, const char* gateway_addr);

#ifdef __cplusplus
}

class E22WifiUplinkManager {
public:
    static E22WifiUplinkManager& instance();

    bool init();
    void update(uint32_t delta_ms);

    // Power & SDIO Bus Management
    void set_power(bool enable);
    void trigger_hardware_reset();

    // Hotspot & Home Wi-Fi Profile Credentials (Configurable via App / BLE / NVM with explicit Role Flags)
    void set_hotspot_credentials(const char* ssid, const char* pass);
    void get_hotspot_ssid(char* out_ssid, size_t max_len) const;

    void set_home_wifi_credentials(const char* ssid, const char* pass);
    void get_home_wifi_ssid(char* out_ssid, size_t max_len) const;

    // Explicit Role-Flagged Profile Interface (NVS / BLE Provisioning)
    esp_err_t set_wifi_profile(const WifiNetworkProfile_t& profile);
    esp_err_t get_wifi_profile_by_role(WifiNetworkRole role, WifiNetworkProfile_t* out_profile) const;

    // Intelligent Fallback Cascade upon Ignition OFF (KL15 OFF)
    // 1. Tries Phone Hotspot. If connected, verifies cloud endpoint reachability.
    // 2. If phone has no cellular or unreachable, switches to Home/Garage Wi-Fi.
    // 3. Returns CLOUD_UPLINK_READY_* or CLOUD_UPLINK_OFFLINE.
    CloudUplinkState check_and_connect_for_sync(uint32_t timeout_ms = 4000);

    // Seamless Walk-Away Fallback & Disconnect Handling:
    // If connection to Phone AP is lost mid-sync (rider walks away with phone),
    // checks if a known Home / Garage Wi-Fi is reachable and switches to it.
    // If not reachable, returns CLOUD_UPLINK_OFFLINE so a Stop-Sync can be dispatched.
    CloudUplinkState try_fallback_to_home_wifi();

    // Status Queries & Telemetry
    bool is_connected() const;
    bool is_cloud_reachable() const;
    bool is_using_home_fallback() const { return m_using_home_fallback; }
    bool is_ride_in_progress() const { return m_ride_in_progress; }
    void set_ride_in_progress(bool in_progress) { m_ride_in_progress = in_progress; }
    E22UplinkState get_state() const;
    const char* get_ip_address() const;
    const char* get_gateway_address() const;
    const char* get_active_ssid() const;
    int8_t get_rssi() const;
    void get_stats(E22UplinkStats* out_stats) const;

    // Vehicle Dynamics & Ride-Departure Handover:
    // When stationary (Harley in garage/driveway idling in neutral), remains on Home Wi-Fi
    // for fast A-GPS & map downloads. Handover to Phone Hotspot is triggered upon true
    // ride departure (!neutral && speed >= 15 km/h for >3s, or Home RSSI < -85 dBm).
    void set_vehicle_dynamics(bool is_neutral, float speed_kmh);
    void trigger_handover_to_phone();

    // Smartphone Presence & Bluetooth Link Tracking:
    // If the phone is absent (Bluetooth disconnected / phone forgotten / battery flat),
    // scanning is suspended into dormant sleep (E22_STATE_OFFLINE_SUSPENDED) to prevent
    // pointless 30-second RF polling during a 4-hour ride.
    void notify_phone_bluetooth_state(bool is_connected);
    bool is_phone_bluetooth_connected() const { return m_phone_bt_connected; }

    // Dynamic Hotspot Announcement over Bluetooth (COMM_68):
    // When the smartphone companion app / OS triggers the mobile hotspot upon OMB BT link,
    // it explicitly announces its SSID, password, cellular status, and active state.
    void notify_phone_hotspot_announced(const char* ssid, const char* pass, bool has_cellular_data, bool hotspot_active);

    // lwIP Network Interface
    esp_netif_t* get_netif() const;

    // State change notification
    void set_state_callback(E22UplinkStateCallback cb);

    // Internal SDIO & IP Event handlers (called from SDIO RX task & ESP event loop)
    esp_err_t sdio_send_eth_frame(const void* buf, size_t len);
    void sdio_rx_task_loop();
    void handle_ip_event(int32_t event_id, void* event_data);

private:
    E22WifiUplinkManager();
    ~E22WifiUplinkManager() = default;
    E22WifiUplinkManager(const E22WifiUplinkManager&) = delete;
    E22WifiUplinkManager& operator=(const E22WifiUplinkManager&) = delete;

    bool init_sdio_bus();
    void deinit_sdio_bus();
    esp_err_t sdio_tx_packet(uint8_t pkt_type, const void* payload, uint16_t payload_len);
    esp_err_t send_connect_command(const char* ssid, const char* pass, bool prefer_5ghz, WifiNetworkRole role);
    esp_err_t send_disconnect_command();
    esp_err_t send_scan_command();
    bool probe_internet_tcp(uint32_t timeout_ms = 1200);
    void load_profiles_from_nvs();
    void advance_state_machine(uint32_t delta_ms);
    void notify_state_change(E22UplinkState new_state);

    E22UplinkState m_state;
    bool m_power_enabled;
    bool m_sdio_ready;
    bool m_sta_associated;
    bool m_has_dhcp_ip;
    bool m_internet_verified;
    uint32_t m_sdio_rx_byte_cnt;
    uint16_t m_sdio_tx_seq;
    uint8_t m_bssid[6];
    uint32_t m_rx_bytes;
    uint32_t m_tx_bytes;
    uint32_t m_state_timer_ms;
    uint32_t m_reconnect_backoff_ms;
    uint32_t m_offline_probe_interval_ms;   // Exponential backoff for offline scanning (2s -> 60s)
    uint32_t m_cellular_probe_interval_ms;  // Exponential backoff for cellular data check (2s -> 900s)
    uint32_t m_departure_confirm_timer_ms; // Debounce timer for ride departure (>3s in gear & >15 km/h)
    uint32_t m_stationary_pause_timer_ms;  // Stationary pause detection (neutral & 0 km/h) to wake dormant probes
    uint32_t m_connected_duration_s;
    uint32_t m_failed_probe_count;          // Counts consecutive failed scans to trigger dormant suspension
    uint32_t m_cellular_failed_checks;      // Counts failed internet probes when roaming is off

    // Ride & Dynamics Tracking
    bool m_is_neutral;
    float m_speed_kmh;
    bool m_ride_in_progress;
    bool m_has_cellular_data;
    bool m_phone_bt_connected;              // True when smartphone is paired and active via BLE / BT Classic

    // Primary: Phone Hotspot (5 GHz Wi-Fi 6 via ESP32-C5)
    char m_phone_ssid[33];
    char m_phone_pass[65];

    // Fallback: Home / Garage Wi-Fi
    char m_home_ssid[33];
    char m_home_pass[65];

    // Active network state
    bool m_using_home_fallback;
    char m_active_ssid[33];

    char m_ip_addr[16];
    char m_gateway_addr[16];
    char m_primary_dns[16];
    char m_secondary_dns[16];
    int8_t m_rssi;
    uint8_t m_channel;
    bool m_is_6ghz;

    esp_netif_t* m_netif;
    E22UplinkStateCallback m_state_callback;
};

using C5WifiUplinkManager = E22WifiUplinkManager;
#endif
