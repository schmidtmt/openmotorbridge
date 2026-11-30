#include "radar_plausibility_tracker.h"
#include <string.h>

RadarPlausibilityTracker::RadarPlausibilityTracker()
    : m_ego_speed_mps(0.0f),
      m_cycle_time_ms(0),
      m_next_track_id(1),
      m_confirmed_count(0),
      m_max_threat(RADAR_THREAT_LVL_CLEAR),
      m_closest_dist_cm(9999),
      m_highest_speed_cms(0),
      m_bsd_left(false),
      m_bsd_right(false)
{
    memset(m_tracks, 0, sizeof(m_tracks));
    memset(m_track_updated, 0, sizeof(m_track_updated));
}

void RadarPlausibilityTracker::start_cycle(uint32_t now_ms, float ego_speed_mps) {
    m_cycle_time_ms = now_ms;
    m_ego_speed_mps = ego_speed_mps;
    memset(m_track_updated, 0, sizeof(m_track_updated));
}

int RadarPlausibilityTracker::find_best_track_association(float dist_long, float driver_lat, float vrel) {
    int best_idx = -1;
    float best_dist_sq = RADAR_TRACKER_GATE_RADIUS_M * RADAR_TRACKER_GATE_RADIUS_M;

    for (int i = 0; i < RADAR_TRACKER_MAX_TRACKS; i++) {
        if (!m_tracks[i].active || m_track_updated[i]) {
            continue;
        }

        // Kinematic Gating: Spatial distance gate
        float dx = dist_long - m_tracks[i].dist_long_m;
        float dy = driver_lat - m_tracks[i].driver_lat_m;
        float dist_sq = dx * dx + dy * dy;

        // Velocity Gating: Doppler velocity difference gate (|dv| < 12 m/s)
        float dv = fabsf(vrel - m_tracks[i].vrel_mps);

        if (dist_sq <= best_dist_sq && dv <= 12.0f) {
            best_dist_sq = dist_sq;
            best_idx = i;
        }
    }
    return best_idx;
}

int RadarPlausibilityTracker::allocate_free_track_slot() {
    // 1. Look for an inactive slot
    for (int i = 0; i < RADAR_TRACKER_MAX_TRACKS; i++) {
        if (!m_tracks[i].active) {
            return i;
        }
    }

    // 2. If full, find an unconfirmed track with the fewest hits
    int victim_idx = -1;
    uint8_t min_hits = 255;
    for (int i = 0; i < RADAR_TRACKER_MAX_TRACKS; i++) {
        if (!m_tracks[i].confirmed && m_tracks[i].hit_count < min_hits) {
            min_hits = m_tracks[i].hit_count;
            victim_idx = i;
        }
    }
    if (victim_idx >= 0) {
        return victim_idx;
    }

    // 3. Fallback: replace track with highest miss count
    uint8_t max_miss = 0;
    for (int i = 0; i < RADAR_TRACKER_MAX_TRACKS; i++) {
        if (m_tracks[i].miss_count > max_miss) {
            max_miss = m_tracks[i].miss_count;
            victim_idx = i;
        }
    }
    return (victim_idx >= 0) ? victim_idx : 0;
}

void RadarPlausibilityTracker::update_detection(uint8_t raw_id, float raw_dist_long_m,
                                                float raw_driver_lat_m, float raw_vrel_mps,
                                                uint32_t now_ms)
{
    int idx = find_best_track_association(raw_dist_long_m, raw_driver_lat_m, raw_vrel_mps);

    if (idx >= 0) {
        // --- Existing Track Update & Smoothing ---
        RadarTrack_t *t = &m_tracks[idx];
        if (t->hit_count < 20) t->hit_count++;
        t->miss_count = 0;

        // M-out-of-N Confirmation Gate (>= 3 consecutive cycles)
        if (t->hit_count >= RADAR_TRACKER_CONFIRM_HITS) {
            t->confirmed = true;
        }

        // Exponential Moving Average Smoothing
        t->dist_long_m  = RADAR_TRACKER_ALPHA_POS * raw_dist_long_m  + (1.0f - RADAR_TRACKER_ALPHA_POS) * t->dist_long_m;
        t->driver_lat_m = RADAR_TRACKER_ALPHA_POS * raw_driver_lat_m + (1.0f - RADAR_TRACKER_ALPHA_POS) * t->driver_lat_m;
        t->vrel_mps     = RADAR_TRACKER_ALPHA_VEL * raw_vrel_mps     + (1.0f - RADAR_TRACKER_ALPHA_VEL) * t->vrel_mps;

        // Polar coordinates
        t->dist_euclid_m = hypotf(t->dist_long_m, t->driver_lat_m);
        t->azimuth_deg   = atan2f(t->driver_lat_m, fmaxf(t->dist_long_m, 0.02f)) * (180.0f / (float)M_PI);
        t->azimuth_cdeg  = (int16_t)(t->azimuth_deg * 100.0f);

        // Doppler Consistency Check: Compare Doppler speed to position delta
        float dt_s = (float)(now_ms - t->last_update_ms) * 0.001f;
        if (dt_s >= 0.02f && dt_s <= 0.25f) {
            float delta_d = t->dist_euclid_m - t->prev_dist_m;
            float v_disp = delta_d / dt_s;
            t->doppler_consistent = (fabsf(t->vrel_mps - v_disp) < 8.0f);
        } else {
            t->doppler_consistent = true;
        }

        // Ego-Motion Filtering: Classify road-stationary infrastructure (guard rails, signs)
        if (m_ego_speed_mps > 2.5f) { // Moving faster than ~9 km/h
            // Stationary roadside objects have v_rel == -v_ego
            t->is_road_stationary = (fabsf(t->vrel_mps - (-m_ego_speed_mps)) < 2.5f);
        } else {
            // At standstill or very low speed, stationary objects have v_rel == 0
            t->is_road_stationary = (fabsf(t->vrel_mps) < 0.25f);
        }

        // Threat & TTC Calculation (Only evaluate if confirmed)
        if (t->confirmed && t->vrel_mps < -0.5f && t->dist_euclid_m > 0.1f) {
            t->ttc_s = t->dist_euclid_m / fabsf(t->vrel_mps);
            if (t->ttc_s < 1.5f || (t->dist_euclid_m < 25.0f && t->vrel_mps < -7.0f)) {
                t->threat_level = RADAR_THREAT_LVL_RED;
            } else if (t->ttc_s < 3.0f || (t->dist_euclid_m < 50.0f && t->vrel_mps < -4.0f)) {
                t->threat_level = RADAR_THREAT_LVL_AMBER;
            } else {
                t->threat_level = RADAR_THREAT_LVL_CLEAR;
            }
        } else {
            t->ttc_s = 99.9f;
            t->threat_level = RADAR_THREAT_LVL_CLEAR;
        }

        // Blind Spot Detection (BSD: < 15 m, outside +/- 3° center cone, NOT roadside stationary)
        if (t->confirmed && t->dist_euclid_m < 15.0f && !t->is_road_stationary) {
            t->bsd_left  = (t->azimuth_deg < -3.0f);
            t->bsd_right = (t->azimuth_deg >  3.0f);
        } else {
            t->bsd_left  = false;
            t->bsd_right = false;
        }

        t->prev_dist_m = t->dist_euclid_m;
        t->last_update_ms = now_ms;
        t->raw_sensor_id = raw_id;
        m_track_updated[idx] = true;

    } else {
        // --- Allocate New Candidate Track ---
        int slot = allocate_free_track_slot();
        RadarTrack_t *t = &m_tracks[slot];

        t->track_id      = m_next_track_id++;
        if (m_next_track_id == 0) m_next_track_id = 1;
        t->raw_sensor_id = raw_id;
        t->active        = true;
        t->confirmed     = false; // Must be confirmed over subsequent cycles!
        t->hit_count     = 1;
        t->miss_count    = 0;

        t->dist_long_m   = raw_dist_long_m;
        t->driver_lat_m  = raw_driver_lat_m;
        t->dist_euclid_m = hypotf(raw_dist_long_m, raw_driver_lat_m);
        t->vrel_mps      = raw_vrel_mps;
        t->azimuth_deg   = atan2f(raw_driver_lat_m, fmaxf(raw_dist_long_m, 0.02f)) * (180.0f / (float)M_PI);
        t->azimuth_cdeg  = (int16_t)(t->azimuth_deg * 100.0f);

        t->prev_dist_m        = t->dist_euclid_m;
        t->last_update_ms     = now_ms;
        t->doppler_consistent = true;
        t->is_road_stationary = (fabsf(raw_vrel_mps) < 0.25f);

        // Unconfirmed candidate tracks are silent and safe
        t->ttc_s        = 99.9f;
        t->threat_level = RADAR_THREAT_LVL_CLEAR;
        t->bsd_left     = false;
        t->bsd_right    = false;

        m_track_updated[slot] = true;
    }
}

void RadarPlausibilityTracker::end_cycle() {
    m_confirmed_count   = 0;
    m_max_threat        = RADAR_THREAT_LVL_CLEAR;
    m_closest_dist_cm   = 9999;
    m_highest_speed_cms = 0;
    m_bsd_left          = false;
    m_bsd_right         = false;

    for (int i = 0; i < RADAR_TRACKER_MAX_TRACKS; i++) {
        if (!m_tracks[i].active) {
            continue;
        }

        // Coasting & Drop-off: If track was not updated in this measurement cycle
        if (!m_track_updated[i]) {
            m_tracks[i].miss_count++;
            if (m_tracks[i].miss_count > RADAR_TRACKER_MAX_COAST_MISS) {
                // Drop dead track
                m_tracks[i].active    = false;
                m_tracks[i].confirmed = false;
                m_tracks[i].hit_count = 0;
                continue;
            }
        }

        // Aggregate across CONFIRMED tracks only
        if (m_tracks[i].confirmed) {
            m_confirmed_count++;

            if (m_tracks[i].threat_level > m_max_threat) {
                m_max_threat = m_tracks[i].threat_level;
            }

            uint16_t dist_cm = (uint16_t)(m_tracks[i].dist_euclid_m * 100.0f);
            if (dist_cm < m_closest_dist_cm) {
                m_closest_dist_cm = dist_cm;
            }

            int16_t spd_cms = (int16_t)(m_tracks[i].vrel_mps * 100.0f);
            if (spd_cms < m_highest_speed_cms) { // Negative = higher closing speed
                m_highest_speed_cms = spd_cms;
            }

            if (m_tracks[i].bsd_left)  m_bsd_left  = true;
            if (m_tracks[i].bsd_right) m_bsd_right = true;
        }
    }
}

