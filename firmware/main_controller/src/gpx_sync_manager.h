#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "esp_err.h"
#include "usb_backbone_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t pending_tracks_count;
    uint32_t uploaded_tracks_count;
    uint32_t failed_tracks_count;
    uint32_t last_sync_timestamp;
    bool sync_in_progress;
    CloudUplinkState last_uplink_state;
} GpxSyncStats_t;

/**
 * @brief Initialize the Central Box GPX Sync Subsystem.
 * Registers USB backbone listeners for Cloud Uplink status and track results.
 */
esp_err_t gpx_sync_manager_init(void);

/**
 * @brief Trigger the post-ride GPX synchronization sequence upon KL15 OFF.
 * 1. Checks if any unuploaded .gpx tracks exist on MicroSD (/sdcard/tracks/).
 * 2. Requests uplink status from Front Node (TCU).
 * 3. If online, streams tracks one-by-one via USB backbone to Front Node.
 * 4. Front Node uploads to WebDAV and returns result.
 * 5. Central Box marks .uploaded ONLY upon OK. Aborts immediately on error.
 * @param timeout_ms Maximum total time allowed before aborting.
 */
esp_err_t gpx_sync_manager_execute_post_ride_sync(uint32_t timeout_ms);

/**
 * @brief Query current synchronization statistics.
 */
void gpx_sync_manager_get_stats(GpxSyncStats_t *out_stats);

#ifdef __cplusplus
}
#endif

