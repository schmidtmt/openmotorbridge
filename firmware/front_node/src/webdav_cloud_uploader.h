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
    char server_url[128]; // e.g. "https://cloud.example.com/remote.php/dav/files/user/omb_tracks/"
    char username[64];
    char password[64];
    char target_dir[64];
} WebdavCloudConfig_t;

#ifdef __cplusplus
}

class WebdavCloudUploader {
public:
    static WebdavCloudUploader& instance();

    esp_err_t init();
    void set_config(const WebdavCloudConfig_t *cfg);
    const WebdavCloudConfig_t& get_config() const { return m_config; }

    /**
     * @brief Triggered upon KL15 OFF (Ignition OFF) notification from Central Box.
     * Evaluates uplink cascade (Phone Hotspot -> Home/Garage Wi-Fi -> Offline)
     * and reports status back to Central Box via USB_PKT_CLOUD_UPLINK_STATUS.
     */
    void handle_ignition_off_sync_trigger();

    /**
     * @brief Dispatched when Central Box initiates a track transfer.
     */
    void on_gpx_transfer_start(const UsbGpxTransferStartPkt &start_pkt, UsbNodeType source);

    /**
     * @brief Dispatched when a data chunk arrives over the USB backbone.
     */
    void on_gpx_data_chunk(const UsbGpxDataChunkPkt &chunk_pkt, UsbNodeType source);

    /**
     * @brief Dispatched when the track transfer finishes; triggers WebDAV PUT.
     */
    void on_gpx_transfer_end(const UsbGpxTransferEndPkt &end_pkt, UsbNodeType source);

    bool is_transfer_in_progress() const { return m_transfer_active; }

private:
    WebdavCloudUploader();
    ~WebdavCloudUploader() = default;
    WebdavCloudUploader(const WebdavCloudUploader&) = delete;
    WebdavCloudUploader& operator=(const WebdavCloudUploader&) = delete;

    esp_err_t execute_webdav_put(const char *filename, const uint8_t *data, size_t len, uint16_t *out_http_status);

    WebdavCloudConfig_t m_config;
    bool m_transfer_active;
    uint32_t m_current_file_id;
    uint32_t m_expected_size;
    uint32_t m_received_bytes;
    uint16_t m_expected_seq;
    char m_current_filename[48];

    // GPX staging buffer in PSRAM / heap
    uint8_t *m_rx_buffer;
    size_t m_rx_buffer_capacity;
};
#endif

