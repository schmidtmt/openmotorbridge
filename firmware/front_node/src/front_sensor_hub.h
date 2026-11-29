#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "vehicle_backbone_types.h"

class FrontSensorHub {
public:
    static FrontSensorHub& instance();

    esp_err_t init();

    // Periodic sensor read (called at 10 Hz)
    void update();

    // Populate consolidated 10 Hz UWB telemetry packet
    void populate_telemetry(UwbFrontTelemetryPkt& pkt);

    // Inject u-blox AssistNow A-GPS UBX-MGA packet via Qwiic I2C (0x42)
    esp_err_t inject_assistnow_mga(const uint8_t* mga_data, size_t len);

    bool has_gnss_fix() const { return m_gnss_fix_type >= 3; }
    uint8_t get_gnss_fix_type() const { return m_gnss_fix_type; }
    uint8_t get_satellites_used() const { return m_satellites_used; }
    int16_t get_temperature_c_100() const { return m_temp_c_100; }
    uint32_t get_ambient_lux() const { return m_ambient_lux; }
    uint32_t get_baro_pressure_pa() const { return m_baro_pressure_pa; }
    float get_speed_kmh() const { return (float)m_speed_kph_100 / 100.0f; }
    int32_t get_latitude_1e7() const { return m_latitude_1e7; }
    int32_t get_longitude_1e7() const { return m_longitude_1e7; }
    bool get_last_known_position(double* out_lat, double* out_lon) const;
    uint32_t get_utc_epoch_s() const { return m_utc_epoch_s; }
    uint16_t get_utc_ms() const { return m_utc_ms; }
    bool is_time_valid() const { return m_time_valid; }

private:
    FrontSensorHub();
    ~FrontSensorHub() = default;

    esp_err_t init_i2c();
    void poll_ublox_gnss();
    void poll_tmp117_temp();
    void poll_opt3001_lux();
    void poll_bmp390_baro();

    bool m_i2c_initialized;

    // Latest GNSS state
    int32_t  m_latitude_1e7;
    int32_t  m_longitude_1e7;
    int32_t  m_altitude_mm;
    uint16_t m_speed_kph_100;
    uint16_t m_heading_deg_100;
    uint8_t  m_satellites_used;
    uint8_t  m_gnss_fix_type;
    uint32_t m_utc_epoch_s;
    uint16_t m_utc_ms;
    bool     m_time_valid;

    // Environmental sensors
    int16_t  m_temp_c_100;
    uint32_t m_ambient_lux;
    uint32_t m_baro_pressure_pa;

    // Bosch BMP390 Calibration Parameters (NVM 0x31..0x45)
    struct Bmp390Calib {
        double par_t1;
        double par_t2;
        double par_t3;
        double par_p1;
        double par_p2;
        double par_p3;
        double par_p4;
        double par_p5;
        double par_p6;
        double par_p7;
        double par_p8;
        double par_p9;
        double par_p10;
        double par_p11;
        bool   valid;
    } m_bmp_calib;
};
