#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <math.h>
#include "radar_mr20_protocol.h"

// =============================================================================
// OpenMotorBridge - Radar 2.0 Kinematic Plausibility & Gating Tracker Engine
// Implements ISO 17387 BSD Gating, M-out-of-N Confirmation & Ego-Motion Filter
// =============================================================================

#define RADAR_TRACKER_MAX_TRACKS      8
#define RADAR_TRACKER_CONFIRM_HITS    3     // M-out-of-N: 3 hits required to confirm track
#define RADAR_TRACKER_MAX_COAST_MISS  3     // Drop track after 3 missed cycles (~150 ms)
#define RADAR_TRACKER_GATE_RADIUS_M   3.5f  // Spatial gating window (max ~70 m/s delta @ 20 Hz)
#define RADAR_TRACKER_ALPHA_POS       0.65f // Alpha smoothing factor for distance coordinates
#define RADAR_TRACKER_ALPHA_VEL       0.50f // Alpha smoothing factor for Doppler velocity

typedef struct {
    uint8_t  track_id;            // Stable track identifier
    uint8_t  raw_sensor_id;       // Modul sensor ID
    bool     active;              // Track is currently populated
    bool     confirmed;           // Confirmed by M-out-of-N filter (>= 3 hits)
    uint8_t  hit_count;           // Number of consecutive cycles detected
    uint8_t  miss_count;          // Number of consecutive cycles missed (coasting)

    // Filtered / Smoothed Kinematics in Driver Perspective
    float    dist_long_m;         // Longitudinal distance straight ahead/behind
    float    driver_lat_m;        // Lateral distance: Negative = Left, Positive = Right
    float    dist_euclid_m;       // Euclidean straight-line distance
    float    vrel_mps;            // Relative Doppler speed (negative = approaching)
    float    azimuth_deg;         // Azimuth angle in degrees (-60°..+60°)
    int16_t  azimuth_cdeg;        // Centidegrees for protocol packing

    // Plausibility & Consistency Checks
    float    prev_dist_m;         // Distance at previous cycle
    uint32_t last_update_ms;      // Timestamp of last detection
    bool     doppler_consistent;  // True if measured Doppler matches position change
    bool     is_road_stationary;  // Matches -v_ego (e.g. guard rail, wall, parked vehicle)

    // Threat Assessment & BSD
    float    ttc_s;               // Time to collision in seconds
    uint8_t  threat_level;        // RADAR_THREAT_LVL_CLEAR, AMBER, RED
    bool     bsd_left;            // Active threat in left blind spot
    bool     bsd_right;           // Active threat in right blind spot
} RadarTrack_t;

class RadarPlausibilityTracker {
public:
    RadarPlausibilityTracker();

    /**
     * @brief Call at the start of a radar frame cycle (e.g. when 0x060A status arrives)
     * @param now_ms Current system timestamp in milliseconds
     * @param ego_speed_mps Current motorcycle ground speed in m/s (from CAN/GNSS)
     */
    void start_cycle(uint32_t now_ms, float ego_speed_mps = 0.0f);

    /**
     * @brief Ingests an incoming raw target candidate from 0x060B
     * @param raw_id Modul raw target ID
     * @param raw_dist_long_m Raw longitudinal distance (m)
     * @param raw_driver_lat_m Raw lateral distance in driver perspective (m)
     * @param raw_vrel_mps Raw Doppler relative speed in m/s (negative = approaching)
     * @param now_ms Current timestamp in milliseconds
     */
    void update_detection(uint8_t raw_id, float raw_dist_long_m, float raw_driver_lat_m,
                          float raw_vrel_mps, uint32_t now_ms);

    /**
     * @brief Call at the end of the frame cycle to update coasting and aggregate metrics
     */
    void end_cycle();

    // Accessors for confirmed tracks only
    uint8_t get_confirmed_target_count() const { return m_confirmed_count; }
    const RadarTrack_t* get_tracks() const { return m_tracks; }
    uint8_t get_max_threat() const { return m_max_threat; }
    uint16_t get_closest_dist_cm() const { return m_closest_dist_cm; }
    int16_t get_highest_closing_speed_cms() const { return m_highest_speed_cms; }
    bool is_bsd_left() const { return m_bsd_left; }
    bool is_bsd_right() const { return m_bsd_right; }

private:
    RadarTrack_t m_tracks[RADAR_TRACKER_MAX_TRACKS];
    bool         m_track_updated[RADAR_TRACKER_MAX_TRACKS];
    float        m_ego_speed_mps;
    uint32_t     m_cycle_time_ms;
    uint8_t      m_next_track_id;

    // Aggregate metrics across CONFIRMED tracks only
    uint8_t      m_confirmed_count;
    uint8_t      m_max_threat;
    uint16_t     m_closest_dist_cm;
    int16_t      m_highest_speed_cms;
    bool         m_bsd_left;
    bool         m_bsd_right;

    int find_best_track_association(float dist_long, float driver_lat, float vrel);
    int allocate_free_track_slot();
};

