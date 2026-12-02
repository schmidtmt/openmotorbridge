#include "group_split_rescue_engine.h"
#include "sx1262_lora_engine.h"
#include "audio_dsp_pipeline.h"
#include "omb_ch04_engines.h"

#include <stdio.h>
#include <string.h>
#include "esp_log.h"
#include "esp_timer.h"
#include "nvs_flash.h"
#include "nvs.h"

static const char *TAG = "GROUP_RESCUE";
#define NVS_GROUP_NAMESPACE "omb_group"

static OmbGroupLifecycleEngine s_engine;
static bool                    s_hfp_call_active = false;
static bool                    s_intercom_los_ok = true;
static uint64_t                s_last_contact_ms = 0;

static uint64_t now_ms(void) {
    return static_cast<uint64_t>(esp_timer_get_time() / 1000ULL);
}

static const char* bearing_to_compass(float b) {
    if (b >= 337.5f || b < 22.5f)  return "Nord";
    if (b >= 22.5f  && b < 67.5f)  return "Nord-Ost";
    if (b >= 67.5f  && b < 112.5f) return "Ost";
    if (b >= 112.5f && b < 157.5f) return "Sued-Ost";
    if (b >= 157.5f && b < 202.5f) return "Sued";
    if (b >= 202.5f && b < 247.5f) return "Sued-West";
    if (b >= 247.5f && b < 292.5f) return "West";
    return "Nord-West";
}

static GroupLifecycleState_t map_state(OmbLifecycleState st) {
    switch (st) {
        case OMB_LC_MICRO_CLUSTER:     return GROUP_LIFECYCLE_MICRO_CLUSTER;
        case OMB_LC_PRE_MERGE:         return GROUP_LIFECYCLE_PRE_MERGE;
        case OMB_LC_MACRO_ACTIVE:      return GROUP_LIFECYCLE_MACRO_ACTIVE;
        case OMB_LC_DOUBT_SPLIT:       return GROUP_LIFECYCLE_DOUBT_SPLIT;
        case OMB_LC_RESCUE_ESCALATION: return GROUP_LIFECYCLE_RESCUE_ESCALATION;
        case OMB_LC_GROUP_PAUSED:      return GROUP_LIFECYCLE_GROUP_PAUSED;
        case OMB_LC_PRE_DISPERSE:      return GROUP_LIFECYCLE_PRE_DISPERSE;
        case OMB_LC_GRACEFUL_LEFT:     return GROUP_LIFECYCLE_GROUP_LEFT;
        default:                       return GROUP_LIFECYCLE_STANDBY;
    }
}

static void dispatch_actions(const OmbLifecycleActions_t &act) {
    if (act.install_new_group_key && act.new_group_id != 0) {
        sx1262_lora_set_group_session(act.new_group_id, act.new_group_key);
    }
    if (act.tx_ch1_announce) {
        sx1262_lora_send_group_announce(&act.announce_pkt);
    }
    if (act.tx_ch1_join_req && act.join_target_group_id != 0) {
        sx1262_lora_request_group_join(act.join_target_group_id);
    }
    if (act.tx_ch2_radar) {
        sx1262_lora_send_group_radar(&act.radar_pkt);
    }
    if (act.tx_ch2_control) {
        sx1262_lora_send_group_control(&act.control_pkt);
    }
    if (act.tx_ch4_split_beacon) {
        sx1262_lora_send_split_rescue(&act.split_pkt);
    }
    if (act.trigger_local_chime) {
        // Strict Anti-TTS policy (Ch 04 §2.8): discrete local helmet dual-tone chime ONLY!
        audio_trigger_local_chime(act.chime_pattern);
    }
    if (act.request_nvs_persist) {
        group_split_persist_to_nvs();
    }
}

esp_err_t group_split_rescue_engine_init(void) {
    ESP_LOGI(TAG, "Initializing Chapter 04 Zero-Touch Group Lifecycle & CH4 Split-Rescue Engine (Anti-TTS)...");
    s_engine.init(LORA_NODE_VEHICLE_MOTORCYCLE, 0x0Fu);
    s_last_contact_ms = now_ms();
    group_split_restore_from_nvs();
    return ESP_OK;
}

void group_split_report_intercom_contact(bool is_contact_ok) {
    s_intercom_los_ok = is_contact_ok;
    if (is_contact_ok) {
        s_last_contact_ms = now_ms();
    }
}

void group_split_set_hfp_call_state(bool is_call_active) {
    s_hfp_call_active = is_call_active;
    ESP_LOGI(TAG, "Smartphone HFP Call %s", is_call_active ? "ACTIVE (Group Mic Muted)" : "ENDED");
}

void group_split_update(float speed_kmh, double lat, double lon, float heading_deg) {
    OmbLifecycleActions_t act = {};
    s_engine.update(now_ms(), lat, lon, speed_kmh, heading_deg, true, s_intercom_los_ok, &act);
    dispatch_actions(act);
}

void group_split_on_lora_announce(uint8_t peer_src_id, const OmbGroupAnnouncePayload_t *pkt) {
    if (!pkt) return;
    s_engine.on_rx_group_announce(peer_src_id, *pkt, now_ms());
}

void group_split_on_lora_radar(uint8_t peer_src_id, const OmbGroupRadarPayload_t *pkt) {
    if (!pkt) return;
    s_last_contact_ms = now_ms();
    s_engine.on_rx_group_radar(peer_src_id, *pkt, now_ms());
}

void group_split_on_lora_control(uint8_t peer_src_id, const OmbGroupControlPayload_t *pkt) {
    if (!pkt) return;
    s_engine.on_rx_group_control(peer_src_id, *pkt, now_ms());
}

void group_split_on_lora_split_rescue(uint8_t peer_src_id, const OmbSplitRescuePayload_t *pkt) {
    if (!pkt) return;
    s_engine.on_rx_split_rescue(peer_src_id, *pkt, now_ms());
    // Strict Anti-TTS: discrete local helmet chime ONLY — never inject TTS into mesh!
    audio_trigger_local_chime(3u);
    ESP_LOGW(TAG, "CH4 Split-Rescue RX from node 0x%02X (dist=%.2f km %s, speed=%u km/h, reason=%u)",
             peer_src_id, s_engine.lead_distance_km(),
             bearing_to_compass(s_engine.lead_bearing_deg()),
             (unsigned)pkt->speed_kmh, (unsigned)pkt->split_reason);
}

void group_split_on_ecdh_joined(uint16_t group_id, const uint8_t group_key[16]) {
    s_engine.on_ecdh_group_joined(group_id, group_key, now_ms());
}

OmbLoraChannelId group_split_select_lora_rx_channel(bool ignition_on) {
    return s_engine.select_rx_channel(now_ms(), ignition_on);
}

esp_err_t group_split_persist_to_nvs(void) {
    OmbGroupNvsSnapshot_t snap = {};
    uint32_t uptime_s = static_cast<uint32_t>(now_ms() / 1000ULL);
    s_engine.export_nvs_snapshot(uptime_s, &snap);

    nvs_handle_t nvs_h;
    esp_err_t err = nvs_open(NVS_GROUP_NAMESPACE, NVS_READWRITE, &nvs_h);
    if (err == ESP_OK) {
        nvs_set_blob(nvs_h, "snapshot", &snap, sizeof(snap));
        nvs_set_u16(nvs_h, "doubt_sec", snap.doubt_timeout_s);
        nvs_commit(nvs_h);
        nvs_close(nvs_h);
        ESP_LOGI(TAG, "Persisted 60-min Coffee-Break Group Snapshot (state=%u, gid=0x%04X, micro=%u)",
                 (unsigned)snap.lifecycle_state, (unsigned)snap.macro_group_id, (unsigned)snap.has_micro_layer);
    }
    return err;
}

esp_err_t group_split_restore_from_nvs(void) {
    nvs_handle_t nvs_h;
    esp_err_t err = nvs_open(NVS_GROUP_NAMESPACE, NVS_READONLY, &nvs_h);
    if (err != ESP_OK) return err;

    OmbGroupNvsSnapshot_t snap = {};
    size_t len = sizeof(snap);
    if (nvs_get_blob(nvs_h, "snapshot", &snap, &len) == ESP_OK && len == sizeof(snap)) {
        uint32_t uptime_s = static_cast<uint32_t>(now_ms() / 1000ULL);
        if (s_engine.restore_nvs_snapshot(snap, uptime_s)) {
            if (snap.macro_group_id != 0) {
                sx1262_lora_set_group_session(snap.macro_group_id, snap.macro_key);
            }
            ESP_LOGI(TAG, "Restored Group Session in < 50 ms (gid=0x%04X, state=%u)",
                     (unsigned)s_engine.active_group_id(), (unsigned)s_engine.state());
        }
    }
    nvs_close(nvs_h);
    return ESP_OK;
}

GroupStatus_t group_split_get_status(void) {
    uint64_t t = now_ms();
    GroupStatus_t st = {};
    st.lifecycle_state            = map_state(s_engine.state());
    st.rescue_level               = (s_engine.state() == OMB_LC_RESCUE_ESCALATION) ? RESCUE_LEVEL_2_LORA_CH4
                                  : (s_engine.state() == OMB_LC_DOUBT_SPLIT)       ? RESCUE_LEVEL_1_OMM_2G4
                                  : RESCUE_LEVEL_NONE;
    st.connected_members_count    = static_cast<uint32_t>(1u + s_engine.active_peer_count(t));
    st.time_since_last_contact_ms = static_cast<uint32_t>(t - s_last_contact_ms);
    st.lead_distance_km           = s_engine.lead_distance_km();
    st.lead_bearing_deg           = s_engine.lead_bearing_deg();
    st.hfp_call_active            = s_hfp_call_active;
    st.doubt_timer_active         = s_engine.doubt_timer_active();
    st.flyby_candidate_ready      = s_engine.flyby_candidate_ready();
    st.active_group_id            = s_engine.active_group_id();

    if (st.active_group_id != 0 && st.lead_distance_km > 0.0f) {
        snprintf(st.lead_guidance_text, sizeof(st.lead_guidance_text),
                 "Gruppe: %.1f km %s", st.lead_distance_km, bearing_to_compass(st.lead_bearing_deg));
    } else if (st.flyby_candidate_ready) {
        snprintf(st.lead_guidance_text, sizeof(st.lead_guidance_text), "Flyby-Gruppe erkannt (PTT = Join)");
    } else {
        snprintf(st.lead_guidance_text, sizeof(st.lead_guidance_text), "Keine Gruppe aktiv");
    }
    return st;
}

void group_split_set_doubt_timer_sec(uint16_t seconds) {
    s_engine.set_doubt_timeout_ms(static_cast<uint32_t>(seconds) * 1000u);
    ESP_LOGI(TAG, "Doubt-Timer configured: %u s", (unsigned)(s_engine.doubt_timeout_ms() / 1000u));
}

uint16_t group_split_get_doubt_timer_sec(void) {
    return static_cast<uint16_t>(s_engine.doubt_timeout_ms() / 1000u);
}

void group_split_update_lead_position(double lat, double lon) {
    OmbGroupRadarPayload_t r = {};
    r.lat_1e7 = static_cast<int32_t>(lat * 1e7);
    r.lon_1e7 = static_cast<int32_t>(lon * 1e7);
    s_engine.on_rx_group_radar(0xFEu, r, now_ms());
}

bool group_split_handle_human_loop_ptt(uint8_t click_type) {
    OmbLifecycleActions_t act = {};
    if (!s_engine.handle_human_ptt(click_type, now_ms(), &act)) {
        return false;
    }
    dispatch_actions(act);
    return true;
}
