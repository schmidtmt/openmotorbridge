#pragma once

#include <stdint.h>
#include <stdbool.h>

typedef void (*keyfob_remote_cmd_cb_t)(uint8_t cmd, uint8_t param);

class KeyfobBle {
public:
    static KeyfobBle& instance();

    bool init();
    void start_advertising();
    void stop_advertising();
    bool is_connected() const;

    void set_remote_command_callback(keyfob_remote_cmd_cb_t cb);
    void notify_button_event(uint8_t button_id, bool long_press);
    void notify_battery_level(uint8_t battery_pct);
    void notify_alarm_state(bool is_armed);

    void update();

    // Internal NimBLE stack callbacks (called from NimBLE host task)
    void handle_host_sync(uint8_t own_addr_type);
    void handle_connect(uint16_t conn_handle);
    void handle_disconnect();
    void handle_remote_command(uint8_t cmd, uint8_t param);
    uint8_t get_battery_level() const { return m_battery_pct; }
    void get_status_snapshot(uint8_t out_4b[4]) const;

private:
    KeyfobBle();
    void start_advertising_internal();
    void push_status_notification();

    bool m_initialized;
    bool m_synced;
    bool m_adv_wanted;
    bool m_connected;
    bool m_is_armed;
    uint8_t m_battery_pct;
    uint8_t m_last_btn_id;
    bool m_last_btn_long;
    uint8_t m_own_addr_type;
    uint16_t m_conn_handle;
    keyfob_remote_cmd_cb_t m_cmd_cb;
};
