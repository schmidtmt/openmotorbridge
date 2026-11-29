#pragma once

#include "gpx_sync_manager.h"

#ifdef __cplusplus
extern "C" {
#endif

// Legacy backward-compatibility wrapper for WebDAV uploader calls on Central Box
static inline esp_err_t webdav_uploader_init(void) {
    return gpx_sync_manager_init();
}

static inline esp_err_t webdav_execute_post_ride_garage_sync(uint32_t timeout_ms) {
    return gpx_sync_manager_execute_post_ride_sync(timeout_ms);
}

#ifdef __cplusplus
}
#endif
