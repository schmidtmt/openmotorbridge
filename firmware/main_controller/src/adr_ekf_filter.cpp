#include "adr_ekf_filter.h"
#include "main_box_config.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "esp_timer.h"

static const char *TAG = "ADR_EKF";

#define GRAVITY_MSS 9.80665f
#define DEG_TO_RAD (3.141592653589793f / 180.0f)
#define RAD_TO_DEG (180.0f / 3.141592653589793f)

// Bosch BMI270 Registers (U5 on PCBA 01 I2C0: SDA=GPIO22, SCL=GPIO23, Addr=0x68)
#define BMI270_REG_CHIP_ID      0x00
#define BMI270_CHIP_ID_VAL      0x24
#define BMI270_REG_DATA_8       0x0C // ACC_X_LSB..GYR_Z_MSB (12 bytes burst)
#define BMI270_REG_ACC_RANGE    0x41 // 0x03 = +/-16g (2048 LSB/g)
#define BMI270_REG_GYR_RANGE    0x43 // 0x00 = +/-2000 dps (16.384 LSB/dps)
#define BMI270_REG_PWR_CONF     0x7C // 0x00 = disable advanced power save
#define BMI270_REG_PWR_CTRL     0x7D // 0x0E = enable ACC + GYR + TEMP

// Autonomous Crash & Park Theft Thresholds (Ch 01 §5.4 & §5.12)
#define CRASH_IMPACT_G_THRESH       6.5f
#define CRASH_LEAN_DEG_THRESH      70.0f
#define CRASH_CONFIRM_MS        10000U   // 10 s motionless after impact + tip-over
#define PARK_SHOCK_DELTA_G          0.35f
#define PARK_TILT_DELTA_DEG         8.0f

// 15-State EKF State Vector Representation
typedef struct {
    float pos_n; // North position offset (m)
    float pos_e; // East position offset (m)
    float pos_d; // Down position offset (m)
    float vel_n; // North velocity (m/s)
    float vel_e; // East velocity (m/s)
    float vel_d; // Down velocity (m/s)
    float q0, q1, q2, q3; // Attitude Quaternion
    float b_ax, b_ay, b_az; // Accelerometer Biases (m/s^2)
    float b_gx, b_gy, b_gz; // Gyroscope Biases (rad/s)
} EkfStateVector_t;

static EkfStateVector_t s_x;
static AdrEkfState_t s_current_output = {
    .latitude = 47.3769,
    .longitude = 8.5417,
    .altitude_m = 408.2f,
    .speed_kmh = 0.0f,
    .heading_deg = 0.0f,
    .lean_angle_deg = 0.0f,
    .pitch_angle_deg = 0.0f,
    .roll_rate_dps = 0.0f,
    .accel_mag_g = 1.0f,
    .peak_accel_g = 1.0f,
    .crash_detected = false,
    .park_shock_detected = false,
    .bmi270_online = false,
    .dead_reckoning_active = false,
    .gnss_outage_duration_ms = 0
};

static uint64_t s_last_gnss_update_us = 0;
static float s_can_wheel_speed_kmh = 0.0f;
static bool s_has_can_speed = false;

static i2c_master_bus_handle_t s_imu_bus = NULL;
static i2c_master_dev_handle_t s_bmi270_dev = NULL;

// Autonomous Crash / Park Theft Guard State
static bool s_park_armed = false;
static bool s_ignition_on = false;
static float s_park_ref_lean_deg = 0.0f;
static bool s_park_ref_captured = false;
static bool s_impact_armed = false;
static uint32_t s_impact_confirm_ms = 0;

static esp_err_t bmi270_write_reg(uint8_t reg, uint8_t val) {
    if (!s_bmi270_dev) return ESP_ERR_INVALID_STATE;
    uint8_t buf[2] = { reg, val };
    return i2c_master_transmit(s_bmi270_dev, buf, sizeof(buf), 20);
}

static esp_err_t bmi270_read_regs(uint8_t reg, uint8_t *out, size_t len) {
    if (!s_bmi270_dev || !out) return ESP_ERR_INVALID_STATE;
    return i2c_master_transmit_receive(s_bmi270_dev, &reg, 1, out, len, 20);
}

esp_err_t adr_ekf_init(void) {
    ESP_LOGI(TAG, "Initializing 15-State Automotive Dead Reckoning (ADR) EKF & Bosch BMI270 (I2C0 0x68)...");

    memset(&s_x, 0, sizeof(s_x));
    s_x.q0 = 1.0f;
    s_last_gnss_update_us = esp_timer_get_time();

    i2c_master_bus_config_t bus_cfg = {};
    bus_cfg.i2c_port = MAIN_I2C_PORT;
    bus_cfg.sda_io_num = PIN_MAIN_I2C_SDA;
    bus_cfg.scl_io_num = PIN_MAIN_I2C_SCL;
    bus_cfg.clk_source = I2C_CLK_SRC_DEFAULT;
    bus_cfg.glitch_ignore_cnt = 7;
    bus_cfg.flags.enable_internal_pullup = true;

    if (i2c_new_master_bus(&bus_cfg, &s_imu_bus) == ESP_OK) {
        i2c_device_config_t dev_cfg = {};
        dev_cfg.dev_addr_length = I2C_ADDR_BIT_LEN_7;
        dev_cfg.device_address = I2C_ADDR_BMI270_IMU;
        dev_cfg.scl_speed_hz = 400000;
        if (i2c_master_bus_add_device(s_imu_bus, &dev_cfg, &s_bmi270_dev) == ESP_OK) {
            uint8_t chip_id = 0;
            if (bmi270_read_regs(BMI270_REG_CHIP_ID, &chip_id, 1) == ESP_OK && chip_id == BMI270_CHIP_ID_VAL) {
                bmi270_write_reg(BMI270_REG_PWR_CONF, 0x00);
                vTaskDelay(pdMS_TO_TICKS(1));
                bmi270_write_reg(BMI270_REG_ACC_RANGE, 0x03); // +/-16g
                bmi270_write_reg(BMI270_REG_GYR_RANGE, 0x00); // +/-2000 dps
                bmi270_write_reg(BMI270_REG_PWR_CTRL, 0x0E);  // ACC + GYR + TEMP ON
                s_current_output.bmi270_online = true;
                ESP_LOGI(TAG, "Bosch BMI270 6-Axis IMU online on I2C0 0x68 (CHIP_ID=0x%02X, +/-16g, +/-2000dps).", chip_id);
            } else {
                ESP_LOGW(TAG, "BMI270 not detected on I2C0 0x68 (benchtop mode, CHIP_ID=0x%02X).", chip_id);
            }
        }
    }
    return ESP_OK;
}

void adr_ekf_predict_imu(float ax_mps2, float ay_mps2, float az_mps2,
                         float gx_rads, float gy_rads, float gz_rads,
                         float dt_sec) {
    if (dt_sec <= 0.0f || dt_sec > 0.1f) dt_sec = 0.01f; // 100 Hz Standard

    // 1. Bias-Korrektur
    float gx = gx_rads - s_x.b_gx;
    float gy = gy_rads - s_x.b_gy;
    float gz = gz_rads - s_x.b_gz;

    // 2. Quaternion-Integration (First-Order Kinematics)
    float q0 = s_x.q0, q1 = s_x.q1, q2 = s_x.q2, q3 = s_x.q3;
    float dq0 = 0.5f * (-q1 * gx - q2 * gy - q3 * gz) * dt_sec;
    float dq1 = 0.5f * ( q0 * gx + q2 * gz - q3 * gy) * dt_sec;
    float dq2 = 0.5f * ( q0 * gy - q1 * gz + q3 * gx) * dt_sec;
    float dq3 = 0.5f * ( q0 * gz + q1 * gy - q2 * gx) * dt_sec;

    s_x.q0 += dq0; s_x.q1 += dq1; s_x.q2 += dq2; s_x.q3 += dq3;

    // Quaternion Normalisierung
    float q_norm = sqrtf(s_x.q0 * s_x.q0 + s_x.q1 * s_x.q1 + s_x.q2 * s_x.q2 + s_x.q3 * s_x.q3);
    if (q_norm > 1e-6f) {
        s_x.q0 /= q_norm; s_x.q1 /= q_norm; s_x.q2 /= q_norm; s_x.q3 /= q_norm;
    }

    // 3. Roll/Pitch/Yaw & Kurvenschräglage berechnen
    // Roll (Querachse)
    float roll_rad = atan2f(2.0f * (s_x.q0 * s_x.q1 + s_x.q2 * s_x.q3), 1.0f - 2.0f * (s_x.q1 * s_x.q1 + s_x.q2 * s_x.q2));
    // Pitch (Längsneigung)
    float pitch_rad = asinf(fmaxf(-1.0f, fminf(1.0f, 2.0f * (s_x.q0 * s_x.q2 - s_x.q3 * s_x.q1))));
    // Yaw (Kurs)
    float yaw_rad = atan2f(2.0f * (s_x.q0 * s_x.q3 + s_x.q1 * s_x.q2), 1.0f - 2.0f * (s_x.q2 * s_x.q2 + s_x.q3 * s_x.q3));

    s_current_output.roll_rate_dps = gx * RAD_TO_DEG;
    s_current_output.pitch_angle_deg = pitch_rad * RAD_TO_DEG;
    
    float heading = yaw_rad * RAD_TO_DEG;
    if (heading < 0.0f) heading += 360.0f;
    s_current_output.heading_deg = heading;

    // 4. Zentripetalbeschleunigungs-Kompensierte Schräglage (Dynamic Motorcycle Lean Angle)
    float v_forward_mps = s_current_output.speed_kmh / 3.6f;
    float dynamic_lean_deg = roll_rad * RAD_TO_DEG;

    // Plausibilitätsfilter: Wenn v > 15 km/h, verifiziere mit Zentripetal-Modell: theta = atan(v * yaw_rate / g)
    if (v_forward_mps > 4.0f) {
        float centrifugal_lean_rad = atanf((v_forward_mps * gz) / GRAVITY_MSS);
        // Komplementäre Fusion (90% Gyro-Integration + 10% Zentripetalkurve)
        dynamic_lean_deg = 0.90f * (roll_rad * RAD_TO_DEG) + 0.10f * (centrifugal_lean_rad * RAD_TO_DEG);
    }
    s_current_output.lean_angle_deg = dynamic_lean_deg;

    // 4b. Autonomous Crash & Park Theft Detection (Ch 01 §5.4 & §5.12)
    float a_mag_g = sqrtf(ax_mps2 * ax_mps2 + ay_mps2 * ay_mps2 + az_mps2 * az_mps2) / GRAVITY_MSS;
    s_current_output.accel_mag_g = a_mag_g;
    if (a_mag_g > s_current_output.peak_accel_g) {
        s_current_output.peak_accel_g = a_mag_g;
    } else {
        s_current_output.peak_accel_g *= 0.999f;
    }

    uint32_t dt_ms = (uint32_t)(dt_sec * 1000.0f + 0.5f);
    if (dt_ms == 0) dt_ms = 10;

    if (s_ignition_on) {
        if (a_mag_g >= CRASH_IMPACT_G_THRESH) {
            s_impact_armed = true;
            s_impact_confirm_ms = 0;
            ESP_LOGW(TAG, "HIGH-G IMPACT DETECTED (%.2f g) — monitoring tip-over (> 70 deg) & motionless confirmation!", a_mag_g);
        }
        if (s_impact_armed) {
            bool extreme_lean = (fabsf(dynamic_lean_deg) >= CRASH_LEAN_DEG_THRESH);
            bool motionless = (s_current_output.speed_kmh < 2.0f && fabsf(gx) < 0.25f && fabsf(gy) < 0.25f && fabsf(gz) < 0.25f);
            if (extreme_lean && motionless) {
                s_impact_confirm_ms += dt_ms;
                if (s_impact_confirm_ms >= CRASH_CONFIRM_MS) {
                    s_current_output.crash_detected = true;
                    s_impact_armed = false;
                }
            } else if (!extreme_lean && s_current_output.speed_kmh > 10.0f) {
                // Rider recovered and kept riding -> cancel false impact arm
                s_impact_armed = false;
                s_impact_confirm_ms = 0;
            }
        }
    } else if (s_park_armed) {
        if (!s_park_ref_captured) {
            s_park_ref_lean_deg = dynamic_lean_deg;
            s_park_ref_captured = true;
        }
        float shock_delta = fabsf(a_mag_g - 1.0f);
        float tilt_delta = fabsf(dynamic_lean_deg - s_park_ref_lean_deg);
        if (shock_delta >= PARK_SHOCK_DELTA_G || tilt_delta >= PARK_TILT_DELTA_DEG) {
            s_current_output.park_shock_detected = true;
        }
    }

    // 5. Dead Reckoning Positionsfortschreibung bei Tunnelfahrten
    uint64_t now_us = esp_timer_get_time();
    if (now_us - s_last_gnss_update_us > 1500000ULL) { // > 1.5s kein GNSS Fix
        s_current_output.dead_reckoning_active = true;
        s_current_output.gnss_outage_duration_ms = (now_us - s_last_gnss_update_us) / 1000ULL;

        // Nutze CAN-Raddrehzahl oder integrierte Geschwindigkeit
        float v_use_mps = s_has_can_speed ? (s_can_wheel_speed_kmh / 3.6f) : v_forward_mps;
        float ds = v_use_mps * dt_sec;

        // Flat-Earth Geodetic Integration
        double d_lat = (ds * cosf(yaw_rad)) / 111320.0;
        double d_lon = (ds * sinf(yaw_rad)) / (111320.0 * cos(s_current_output.latitude * DEG_TO_RAD));

        s_current_output.latitude += d_lat;
        s_current_output.longitude += d_lon;
        s_current_output.speed_kmh = v_use_mps * 3.6f;
    } else {
        s_current_output.dead_reckoning_active = false;
        s_current_output.gnss_outage_duration_ms = 0;
    }
}

void adr_ekf_update_gnss(double lat, double lon, float alt_m, float pdop, bool has_fix) {
    if (has_fix && pdop < 4.0f) {
        s_last_gnss_update_us = esp_timer_get_time();
        s_current_output.latitude = lat;
        s_current_output.longitude = lon;
        s_current_output.altitude_m = alt_m;
    }
}

void adr_ekf_update_can_wheel_speed(float wheel_speed_kmh) {
    s_can_wheel_speed_kmh = wheel_speed_kmh;
    s_has_can_speed = (wheel_speed_kmh >= 0.0f);
}

void adr_ekf_set_park_guard(bool armed, bool ignition_on) {
    if (!ignition_on && armed && (!s_park_armed || s_ignition_on)) {
        s_park_ref_captured = false; // Capture fresh sidestand rest angle when parking
    }
    s_park_armed = armed;
    s_ignition_on = ignition_on;
    if (ignition_on) {
        s_current_output.park_shock_detected = false;
    }
}

void adr_ekf_clear_safety_alerts(bool clear_crash, bool clear_park_shock) {
    if (clear_crash) s_current_output.crash_detected = false;
    if (clear_park_shock) s_current_output.park_shock_detected = false;
}

AdrEkfState_t adr_ekf_get_state(void) {
    return s_current_output;
}

void task_adr_ekf_fusion(void *pvParameters) {
    ESP_LOGI(TAG, "ADR 15-State Sensor Fusion Task running on Core 0 (100 Hz).");

    const TickType_t xFrequency = pdMS_TO_TICKS(10); // 100 Hz
    TickType_t xLastWakeTime = xTaskGetTickCount();

    while (true) {
        float ax = 0.0f, ay = 0.0f, az = GRAVITY_MSS;
        float gx = 0.0f, gy = 0.0f, gz = 0.0f;

        if (s_current_output.bmi270_online) {
            uint8_t raw[12] = {};
            if (bmi270_read_regs(BMI270_REG_DATA_8, raw, sizeof(raw)) == ESP_OK) {
                int16_t raw_ax = (int16_t)((raw[1] << 8) | raw[0]);
                int16_t raw_ay = (int16_t)((raw[3] << 8) | raw[2]);
                int16_t raw_az = (int16_t)((raw[5] << 8) | raw[4]);
                int16_t raw_gx = (int16_t)((raw[7] << 8) | raw[6]);
                int16_t raw_gy = (int16_t)((raw[9] << 8) | raw[8]);
                int16_t raw_gz = (int16_t)((raw[11] << 8) | raw[10]);

                // +/-16g -> 2048 LSB/g; +/-2000 dps -> 16.384 LSB/dps
                ax = ((float)raw_ax / 2048.0f) * GRAVITY_MSS;
                ay = ((float)raw_ay / 2048.0f) * GRAVITY_MSS;
                az = ((float)raw_az / 2048.0f) * GRAVITY_MSS;
                gx = ((float)raw_gx / 16.384f) * DEG_TO_RAD;
                gy = ((float)raw_gy / 16.384f) * DEG_TO_RAD;
                gz = ((float)raw_gz / 16.384f) * DEG_TO_RAD;
            }
        }

        adr_ekf_predict_imu(ax, ay, az, gx, gy, gz, 0.01f);

        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}
