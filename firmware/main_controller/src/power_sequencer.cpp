#include "power_sequencer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"

static const char *TAG = "PWR_SEQ_V10";

static PowerSupervisorDiag_t s_diag = {
    .stage = POWER_STAGE_STANDBY,
    .kl15_ignition_on = false,
    .benchtop_usb_only_mode = false,
    .branch1_front_enabled = false,
    .branch2_pod1_enabled = false,
    .branch3_pod2_enabled = false,
    .branch4_radar_enabled = false,
    .lipo_temp_c = 24.5f,
    .jeita_charge_permitted = true
};

static void set_branch_gpio(gpio_num_t pin, bool enable) {
    if (pin != GPIO_NUM_NC) {
        gpio_set_level(pin, enable ? 1 : 0);
    }
}

esp_err_t power_sequencer_init(void) {
    ESP_LOGI(TAG, "Initializing v10.1 Quad Automotive Smart Switch Power Sequencer (U12 TI TPS4H160-Q1)...");
    ESP_LOGI(TAG, "  KL15=%d | BAT_SENSE=%d | BAT_NTC=%d | KL30=%d | SW_EN=[%d,%d,%d,%d]",
             PIN_MAIN_KL15_SENSE, PIN_MAIN_BAT_SENSE_ADC, PIN_MAIN_BAT_NTC_ADC, PIN_MAIN_KL30_SENSE_ADC,
             PIN_MAIN_SW_FRONT_EN, PIN_MAIN_SW_POD1_EN, PIN_MAIN_SW_POD2_EN, PIN_MAIN_SW_RADAR_EN);

    // Digital KL15 Ignition Sense (U2 Pad 5 = GPIO 3)
    gpio_config_t kl15_cfg = {
        .pin_bit_mask = (1ULL << PIN_MAIN_KL15_SENSE),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&kl15_cfg);

    // U12 TI TPS4H160-Q1 IN1..IN4 Branch Control GPIOs (start OFF to prevent boot inrush)
    gpio_config_t sw_cfg = {
        .pin_bit_mask = (1ULL << PIN_MAIN_SW_FRONT_EN) | (1ULL << PIN_MAIN_SW_POD1_EN) |
                        (1ULL << PIN_MAIN_SW_POD2_EN)  | (1ULL << PIN_MAIN_SW_RADAR_EN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&sw_cfg);
    set_branch_gpio(PIN_MAIN_SW_FRONT_EN, false);
    set_branch_gpio(PIN_MAIN_SW_POD1_EN,  false);
    set_branch_gpio(PIN_MAIN_SW_POD2_EN,  false);
    set_branch_gpio(PIN_MAIN_SW_RADAR_EN, false);

    s_diag.stage = POWER_STAGE_STANDBY;
    return ESP_OK;
}

void power_sequencer_trigger_boot(void) {
    ESP_LOGI(TAG, "Starting v10.1 Staggered Inrush Power-On Sequence (TPS4H160-Q1 IN1..IN4):");

    // Stage 1 (T = 0 ms): Branch 1 (VBUS_FRONT 5.0 A -> PCBA 05)
    s_diag.stage = POWER_STAGE_CORE_BOOT;
    s_diag.branch1_front_enabled = true;
    set_branch_gpio(PIN_MAIN_SW_FRONT_EN, true);
    ESP_LOGI(TAG, "  [T = 0 ms]   Stage 1: Branch 1 (VBUS_FRONT 5.0A -> PCBA 05) ON.");

    vTaskDelay(pdMS_TO_TICKS(200));

    // Stage 2 (T = 200 ms): Branch 2 (VBUS_POD1 2.5 A -> PCBA 03 Bay 1)
    s_diag.stage = POWER_STAGE_BAY1;
    s_diag.branch2_pod1_enabled = true;
    set_branch_gpio(PIN_MAIN_SW_POD1_EN, true);
    ESP_LOGI(TAG, "  [T = 200 ms] Stage 2: Branch 2 (VBUS_POD1 2.5A -> Pod 1) ON.");

    vTaskDelay(pdMS_TO_TICKS(150));

    // Stage 3 (T = 350 ms): Branch 3 (VBUS_POD2 2.5 A -> PCBA 03 Bay 2)
    s_diag.stage = POWER_STAGE_BAY2;
    s_diag.branch3_pod2_enabled = true;
    set_branch_gpio(PIN_MAIN_SW_POD2_EN, true);
    ESP_LOGI(TAG, "  [T = 350 ms] Stage 3: Branch 3 (VBUS_POD2 2.5A -> Pod 2) ON.");

    vTaskDelay(pdMS_TO_TICKS(150));

    // Stage 4 (T = 500 ms): Branch 4 (VBUS_RADAR 1.5 A -> PCBA 08 Radar + 5.9 GHz V2X)
    s_diag.stage = POWER_STAGE_RADAR;
    s_diag.branch4_radar_enabled = true;
    set_branch_gpio(PIN_MAIN_SW_RADAR_EN, true);
    ESP_LOGI(TAG, "  [T = 500 ms] Stage 4: Branch 4 (VBUS_RADAR 1.5A -> PCBA 08) ON.");

    s_diag.stage = POWER_STAGE_FULL_OPERATIONAL;
    ESP_LOGI(TAG, "All 4 TPS4H160-Q1 Vehicle Branches powered & sequenced.");
}

void power_sequencer_trigger_shutdown(void) {
    ESP_LOGI(TAG, "Initiating Staggered Power-Down Sequence (TPS4H160-Q1 IN4..IN1 -> Deep-Sleep Sentry)...");

    s_diag.branch4_radar_enabled = false;
    set_branch_gpio(PIN_MAIN_SW_RADAR_EN, false);
    vTaskDelay(pdMS_TO_TICKS(50));

    s_diag.branch3_pod2_enabled = false;
    set_branch_gpio(PIN_MAIN_SW_POD2_EN, false);
    vTaskDelay(pdMS_TO_TICKS(50));

    s_diag.branch2_pod1_enabled = false;
    set_branch_gpio(PIN_MAIN_SW_POD1_EN, false);
    vTaskDelay(pdMS_TO_TICKS(50));

    s_diag.branch1_front_enabled = false;
    set_branch_gpio(PIN_MAIN_SW_FRONT_EN, false);
    s_diag.stage = POWER_STAGE_STANDBY;
    ESP_LOGI(TAG, "All 4 Satellite VBUS rails disabled. U2 (ESP32-S31), U10 (SX1262) & U5 (BMI270) remain on UPS rail.");
}

PowerSequenceStage_t power_sequencer_get_stage(void) {
    return s_diag.stage;
}

bool power_sequencer_is_fully_powered(void) {
    return (s_diag.stage == POWER_STAGE_FULL_OPERATIONAL || s_diag.stage == POWER_STAGE_BENCHTOP_DFU);
}

void power_sequencer_set_front_power(bool enable) {
    s_diag.branch1_front_enabled = enable;
    set_branch_gpio(PIN_MAIN_SW_FRONT_EN, enable);
    ESP_LOGI(TAG, "TPS4H160-Q1 CH1 (VBUS_FRONT 5.0A): %s", enable ? "ENABLED" : "DISABLED");
}

void power_sequencer_set_bay1_power(bool enable) {
    s_diag.branch2_pod1_enabled = enable;
    set_branch_gpio(PIN_MAIN_SW_POD1_EN, enable);
    ESP_LOGI(TAG, "TPS4H160-Q1 CH2 (VBUS_POD1 2.5A): %s", enable ? "ENABLED" : "DISABLED");
}

void power_sequencer_set_bay2_power(bool enable) {
    s_diag.branch3_pod2_enabled = enable;
    set_branch_gpio(PIN_MAIN_SW_POD2_EN, enable);
    ESP_LOGI(TAG, "TPS4H160-Q1 CH3 (VBUS_POD2 2.5A): %s", enable ? "ENABLED" : "DISABLED");
}

void power_sequencer_set_radar_power(bool enable) {
    s_diag.branch4_radar_enabled = enable;
    set_branch_gpio(PIN_MAIN_SW_RADAR_EN, enable);
    ESP_LOGI(TAG, "TPS4H160-Q1 CH4 (VBUS_RADAR 1.5A): %s", enable ? "ENABLED" : "DISABLED");
}

void power_sequencer_update_telemetry(float v_ign_volts, float v_bat_volts, float ntc_temp_c) {
    s_diag.lipo_temp_c = ntc_temp_c;
    s_diag.kl15_ignition_on = (v_ign_volts >= 9.0f);

    // Benchtop USB-only mode detection (J3 5V USB-C without 12V bike rail AND without 1S LiPo UPS attached):
    // A valid 1S LiPo UPS is 3.0..4.2 V — NEVER compare 1S LiPo against 6.0 V, or Park Sentry Deep Sleep is locked out!
    bool usb_only = (v_ign_volts < 6.0f && v_bat_volts < 2.5f);
    if (usb_only != s_diag.benchtop_usb_only_mode) {
        s_diag.benchtop_usb_only_mode = usb_only;
        if (usb_only) {
            s_diag.stage = POWER_STAGE_BENCHTOP_DFU;
            ESP_LOGW(TAG, "[LM66100 DUAL-POWER] 5V USB-C Service/Benchtop Mode on J3 (no 12V & no LiPo UPS).");
        }
    }

    // JEITA Thermal Protection for BQ24075 LiPo Charger (0 C .. +45 C)
    bool charge_ok = (ntc_temp_c >= MAIN_LIPO_JEITA_MIN_TEMP_C && ntc_temp_c <= MAIN_LIPO_JEITA_MAX_TEMP_C);
    if (charge_ok != s_diag.jeita_charge_permitted) {
        s_diag.jeita_charge_permitted = charge_ok;
        if (!charge_ok) {
            ESP_LOGE(TAG, "[JEITA ALERT] LiPo NTC Temperature (%.1f C) outside [0..45 C]!", ntc_temp_c);
        } else {
            ESP_LOGI(TAG, "[JEITA OK] LiPo NTC Temperature (%.1f C) within safe window.", ntc_temp_c);
        }
    }
}

PowerSupervisorDiag_t power_sequencer_get_diagnostics(void) {
    return s_diag;
}
