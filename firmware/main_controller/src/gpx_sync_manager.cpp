#include "gpx_sync_manager.h"
#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "usb_vehicle_backbone.h"

static const char *TAG = "GPX_SYNC_MGR";

#define TRACKS_LOCAL_DIR    "/sdcard/tracks"
#define MAX_PENDING_TRACKS  32

static GpxSyncStats_t s_stats = {};
static SemaphoreHandle_t s_uplink_sem = NULL;
static SemaphoreHandle_t s_track_result_sem = NULL;

static UsbCloudUplinkStatusPkt s_latest_uplink_pkt = {};
static UsbGpxTrackResultPkt    s_latest_track_result = {};
static bool                    s_stop_sync_requested = false;

// Compact standard IEEE 802.3 CRC-32 calculation
static uint32_t calculate_crc32(const uint8_t *data, size_t len, uint32_t prev_crc) {
    uint32_t crc = ~prev_crc;
    while (len--) {
        crc ^= *data++;
        for (int k = 0; k < 8; k++) {
            crc = (crc >> 1) ^ (0xEDB88320 & (-(crc & 1)));
        }
    }
    return ~crc;
}

esp_err_t gpx_sync_manager_init(void) {
    ESP_LOGI(TAG, "Initializing Central Box GPX Sync Coordinator...");

    if (!s_uplink_sem) {
        s_uplink_sem = xSemaphoreCreateBinary();
    }
    if (!s_track_result_sem) {
        s_track_result_sem = xSemaphoreCreateBinary();
    }

    // Register backbone callbacks
    UsbVehicleBackbone::instance().set_cloud_uplink_status_callback(
        [](const UsbCloudUplinkStatusPkt &pkt, UsbNodeType source) {
            ESP_LOGI(TAG, "Received Cloud Uplink Status from Front Node (0x%02X): status=%d, RSSI=%d, SSID='%s'",
                     (unsigned int)source, (int)pkt.status, pkt.rssi_dbm, pkt.active_ssid);
            s_latest_uplink_pkt = pkt;
            s_stats.last_uplink_state = (CloudUplinkState)pkt.status;

            if (pkt.status == CLOUD_UPLINK_OFFLINE) {
                if (s_stats.sync_in_progress) {
                    ESP_LOGW(TAG, "⚡ [STOP SYNC] Front Node signaled CLOUD_UPLINK_OFFLINE! Rider walked away. Aborting sync immediately.");
                    s_stop_sync_requested = true;
                    // Immediately unblock waiting track semaphore so we don't stall
                    s_latest_track_result.result = GPX_RESULT_ERR_OFFLINE;
                    s_latest_track_result.http_status = 0;
                    if (s_track_result_sem) {
                        xSemaphoreGive(s_track_result_sem);
                    }
                }
            } else if (pkt.status == CLOUD_UPLINK_READY_GARAGE) {
                ESP_LOGI(TAG, "✓ Front Node switched uplink to Garage Wi-Fi '%s' (RSSI %d dBm). Sync continues.",
                         pkt.active_ssid, pkt.rssi_dbm);
                s_stop_sync_requested = false;
            }

            if (s_uplink_sem) {
                xSemaphoreGive(s_uplink_sem);
            }
        }
    );

    UsbVehicleBackbone::instance().set_gpx_track_result_callback(
        [](const UsbGpxTrackResultPkt &pkt, UsbNodeType source) {
            ESP_LOGI(TAG, "Received GPX Track Result from Front Node (0x%02X): file_id=0x%08lX, result=%d, HTTP=%u",
                     (unsigned int)source, (unsigned long)pkt.file_id, (int)pkt.result, pkt.http_status);
            s_latest_track_result = pkt;
            if (s_track_result_sem) {
                xSemaphoreGive(s_track_result_sem);
            }
        }
    );

    return ESP_OK;
}

void gpx_sync_manager_get_stats(GpxSyncStats_t *out_stats) {
    if (out_stats) {
        *out_stats = s_stats;
    }
}

esp_err_t gpx_sync_manager_execute_post_ride_sync(uint32_t timeout_ms) {
    ESP_LOGI(TAG, "⚡ KL15 OFF: Evaluating pending GPX tracks for Cloud Sync...");

    DIR *dir = opendir(TRACKS_LOCAL_DIR);
    if (!dir) {
        ESP_LOGW(TAG, "MicroSD tracks directory (%s) not found or not mounted.", TRACKS_LOCAL_DIR);
        return ESP_OK;
    }

    char pending_files[MAX_PENDING_TRACKS][64];
    size_t pending_count = 0;

    struct dirent *entry = NULL;
    while ((entry = readdir(dir)) != NULL && pending_count < MAX_PENDING_TRACKS) {
        size_t len = strlen(entry->d_name);
        if (len < 5 || strcmp(entry->d_name + len - 4, ".gpx") != 0) {
            continue;
        }

        char marker_path[320];
        snprintf(marker_path, sizeof(marker_path), "%s/%.240s.uploaded", TRACKS_LOCAL_DIR, entry->d_name);

        struct stat mst;
        if (stat(marker_path, &mst) == 0) {
            continue; // Already successfully synced and marked
        }

        strncpy(pending_files[pending_count], entry->d_name, sizeof(pending_files[0]) - 1);
        pending_files[pending_count][sizeof(pending_files[0]) - 1] = '\0';
        pending_count++;
    }
    closedir(dir);

    s_stats.pending_tracks_count = (uint32_t)pending_count;

    if (pending_count == 0) {
        ESP_LOGI(TAG, "✓ All recorded tracks already marked as .uploaded. No pending GPX files to sync.");
        return ESP_OK;
    }

    ESP_LOGI(TAG, "Found %zu unuploaded GPX track(s) on MicroSD. Checking Cloud Uplink with Front Node...", pending_count);

    // Clear semaphore
    if (s_uplink_sem) {
        xSemaphoreTake(s_uplink_sem, 0);
    }

    // Step 1: Send Wi-Fi Upload Trigger to Front Node (TCU)
    uint8_t trig_payload[1] = { 0x01 };
    UsbVehicleBackbone::instance().send_packet(USB_NODE_FRONT_NODE, USB_PKT_WIFI_UPLOAD_TRIGGER, trig_payload, sizeof(trig_payload));

    // Step 2: Wait for Front Node to check network cascade (Phone Hotspot -> Home/Garage Wi-Fi -> Offline)
    TickType_t wait_ticks = pdMS_TO_TICKS(5000);
    if (xSemaphoreTake(s_uplink_sem, wait_ticks) != pdTRUE) {
        ESP_LOGW(TAG, "Timeout waiting for Cloud Uplink status from Front Node. Preserving tracks for next ride.");
        return ESP_OK;
    }

    if (s_latest_uplink_pkt.status == CLOUD_UPLINK_OFFLINE) {
        ESP_LOGW(TAG, "⚡ Vehicle is in a dead zone or underground garage (OFFLINE). Preserving %zu unuploaded tracks on MicroSD.", pending_count);
        return ESP_OK;
    }

    ESP_LOGI(TAG, "✓ Cloud Uplink is READY via '%s' (RSSI %d dBm). Initiating sequential track push...",
             s_latest_uplink_pkt.active_ssid, s_latest_uplink_pkt.rssi_dbm);

    s_stop_sync_requested = false;
    s_stats.sync_in_progress = true;

    // Step 3: Sequential track-by-track push
    for (size_t i = 0; i < pending_count; i++) {
        if (s_stop_sync_requested) {
            ESP_LOGW(TAG, "⚡ Stop-Sync active (Rider walked away with phone, no alternative Wi-Fi). Preserving %zu track(s) on MicroSD.",
                     pending_count - i);
            break;
        }

        char local_path[320];
        snprintf(local_path, sizeof(local_path), "%s/%s", TRACKS_LOCAL_DIR, pending_files[i]);

        struct stat st;
        if (stat(local_path, &st) != 0 || st.st_size <= 0) {
            ESP_LOGW(TAG, "Skipping unreadable or empty track: %s", local_path);
            continue;
        }

        FILE *fp = fopen(local_path, "rb");
        if (!fp) {
            ESP_LOGE(TAG, "Failed to open track: %s", local_path);
            continue;
        }

        uint32_t file_size = (uint32_t)st.st_size;
        uint32_t file_id = (uint32_t)esp_timer_get_time();

        // 3a. Send Transfer Start
        UsbGpxTransferStartPkt start_pkt = {};
        start_pkt.file_id = file_id;
        start_pkt.file_size = file_size;
        strncpy(start_pkt.filename, pending_files[i], sizeof(start_pkt.filename) - 1);

        ESP_LOGI(TAG, "Pushing track [%zu/%zu]: '%s' (%lu bytes, ID 0x%08lX)...",
                 i + 1, pending_count, start_pkt.filename, (unsigned long)file_size, (unsigned long)file_id);

        UsbVehicleBackbone::instance().send_gpx_transfer_start(USB_NODE_FRONT_NODE, start_pkt);
        vTaskDelay(pdMS_TO_TICKS(5));

        // 3b. Stream chunks
        uint32_t running_crc = 0;
        uint16_t chunk_seq = 0;
        uint32_t total_sent = 0;
        uint8_t buffer[USB_GPX_CHUNK_SIZE];
        size_t bytes_read = 0;

        while ((bytes_read = fread(buffer, 1, sizeof(buffer), fp)) > 0) {
            running_crc = calculate_crc32(buffer, bytes_read, running_crc);

            UsbGpxDataChunkPkt chunk_pkt = {};
            chunk_pkt.file_id = file_id;
            chunk_pkt.chunk_seq = chunk_seq++;
            chunk_pkt.chunk_len = (uint16_t)bytes_read;
            memcpy(chunk_pkt.data, buffer, bytes_read);

            UsbVehicleBackbone::instance().send_gpx_data_chunk(USB_NODE_FRONT_NODE, chunk_pkt);
            total_sent += bytes_read;

            // Small delay to prevent queue congestion on USB endpoint
            vTaskDelay(pdMS_TO_TICKS(2));
        }
        fclose(fp);

        // 3c. Send Transfer End
        UsbGpxTransferEndPkt end_pkt = {};
        end_pkt.file_id = file_id;
        end_pkt.total_bytes = total_sent;
        end_pkt.crc32 = running_crc;

        if (s_track_result_sem) {
            xSemaphoreTake(s_track_result_sem, 0);
        }

        UsbVehicleBackbone::instance().send_gpx_transfer_end(USB_NODE_FRONT_NODE, end_pkt);

        // 3d. Wait for Front Node WebDAV upload result
        TickType_t track_timeout = pdMS_TO_TICKS(25000);
        if (xSemaphoreTake(s_track_result_sem, track_timeout) != pdTRUE) {
            ESP_LOGE(TAG, "Timeout waiting for upload confirmation for '%s'. Halting sync sequence.", pending_files[i]);
            s_stats.failed_tracks_count++;
            break; // Stop sync sequence; keep track unflagged
        }

        if (s_stop_sync_requested) {
            ESP_LOGW(TAG, "⚡ Stop-Sync received during upload of '%s' (Rider walked away). Preserving track on MicroSD.", pending_files[i]);
            s_stats.failed_tracks_count++;
            break;
        }

        if (s_latest_track_result.result != GPX_RESULT_OK) {
            ESP_LOGE(TAG, "✗ Front Node reported error (%d, HTTP %u) uploading '%s'. Halting sync.",
                     (int)s_latest_track_result.result, s_latest_track_result.http_status, pending_files[i]);
            s_stats.failed_tracks_count++;
            break; // Stop sequence; do NOT write .uploaded marker!
        }

        // 3e. Success: Mark file as uploaded!
        char marker_path[350];
        snprintf(marker_path, sizeof(marker_path), "%s.uploaded", local_path);
        FILE *mfp = fopen(marker_path, "w");
        if (mfp) {
            fprintf(mfp, "HTTP %u\nTIMESTAMP %lu\nBYTES %lu\n",
                    s_latest_track_result.http_status,
                    (unsigned long)(esp_timer_get_time() / 1000000),
                    (unsigned long)file_size);
            fclose(mfp);
            ESP_LOGI(TAG, "✓ Marked '%s.uploaded' on MicroSD (HTTP %u).", pending_files[i], s_latest_track_result.http_status);
        }

        s_stats.uploaded_tracks_count++;
        s_stats.last_sync_timestamp = (uint32_t)(esp_timer_get_time() / 1000000);
    }

    s_stats.sync_in_progress = false;
    ESP_LOGI(TAG, "Post-ride GPX sync completed: %lu uploaded, %lu failed, %lu remaining pending.",
             (unsigned long)s_stats.uploaded_tracks_count,
             (unsigned long)s_stats.failed_tracks_count,
             (unsigned long)(pending_count - s_stats.uploaded_tracks_count));

    return ESP_OK;
}

