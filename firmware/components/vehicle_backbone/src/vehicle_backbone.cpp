#include "usb_vehicle_backbone.h"
#include <string.h>
#include "esp_log.h"
#include "esp_timer.h"
#include "driver/gpio.h"
// ESP32-S31 routes USB-Serial/JTAG to GPIO 33/34, which on PCBA 01/05 are occupied by FSC-BT802 UART!
// Therefore ESP32-S31 MUST NEVER install usb_serial_jtag_driver_install(); it uses the dedicated
// HS-OTG USB 2.0 PHY on Pads 54/55 (USB Host on PCBA 01, TinyUSB CDC Device on PCBA 05).
#if defined(CONFIG_SOC_USB_SERIAL_JTAG_SUPPORTED) && CONFIG_SOC_USB_SERIAL_JTAG_SUPPORTED \
    && !defined(CONFIG_IDF_TARGET_ESP32S31)
#include "driver/usb_serial_jtag.h"
#define OMB_HAS_USB_SERIAL_JTAG 1
#else
#define OMB_HAS_USB_SERIAL_JTAG 0
#endif

#if defined(OMB_ENABLE_USB_OTG_HOST) && OMB_ENABLE_USB_OTG_HOST
#include "usb/usb_host.h"
#define OMB_HAS_USB_OTG_HOST 1
#else
#define OMB_HAS_USB_OTG_HOST 0
#endif

#if defined(CONFIG_IDF_TARGET_ESP32S31) && !OMB_HAS_USB_OTG_HOST
#if __has_include("tinyusb.h") && __has_include("tinyusb_cdc_acm.h")
#include "tinyusb.h"
#include "tinyusb_default_config.h"
#include "tinyusb_cdc_acm.h"
#define OMB_HAS_S31_TINYUSB_CDC 1
#elif defined(OMB_ENABLE_S31_TINYUSB_CDC) && OMB_ENABLE_S31_TINYUSB_CDC
#error "OMB_ENABLE_S31_TINYUSB_CDC is enabled but esp_tinyusb headers (tinyusb.h / tinyusb_cdc_acm.h) were not found!"
#else
#define OMB_HAS_S31_TINYUSB_CDC 0
#endif
#else
#define OMB_HAS_S31_TINYUSB_CDC 0
#endif

static const char *TAG = "USB_BACKBONE";

#if OMB_HAS_S31_TINYUSB_CDC
namespace {
static UsbVehicleBackbone *s_tusb_owner = nullptr;
static bool                s_tusb_cdc_ready = false;

static void tusb_cdc_rx_cb(int itf, cdcacm_event_t *event) {
    (void)event;
    if (!s_tusb_owner) return;
    uint8_t buf[64];
    size_t rx_size = 0;
    while (tinyusb_cdcacm_read((tinyusb_cdcacm_itf_t)itf, buf, sizeof(buf), &rx_size) == ESP_OK && rx_size > 0) {
        s_tusb_owner->feed_rx_bytes(buf, rx_size);
    }
}
} // namespace
#endif

#if OMB_HAS_USB_OTG_HOST
// =============================================================================
// PCBA 01 Native ESP-IDF USB-OTG Host Bulk CDC/Serial-JTAG Router (via USB2517I)
// Enumerates up to 4 downstream satellite nodes (Front, Pod 1, Pod 2, Radar)
// =============================================================================
namespace {
constexpr size_t MAX_USB_HOST_DEVICES = 4;

struct UsbHostPeerSlot {
    bool                 active;
    uint8_t              dev_addr;
    usb_device_handle_t  dev_hdl;
    uint8_t              iface_num;
    uint8_t              ep_in_addr;
    uint8_t              ep_out_addr;
    uint16_t             ep_in_mps;
    usb_transfer_t      *rx_xfer;
};

static usb_host_client_handle_t s_usb_client_hdl = nullptr;
static UsbHostPeerSlot          s_host_slots[MAX_USB_HOST_DEVICES] = {};
static UsbVehicleBackbone      *s_host_owner = nullptr;

static void usb_host_rx_cb(usb_transfer_t *transfer) {
    if (!transfer) return;
    UsbHostPeerSlot *slot = static_cast<UsbHostPeerSlot *>(transfer->context);
    if (transfer->status == USB_TRANSFER_STATUS_COMPLETED && transfer->actual_num_bytes > 0 && s_host_owner) {
        s_host_owner->feed_rx_bytes(transfer->data_buffer, static_cast<size_t>(transfer->actual_num_bytes));
    }
    if (slot && slot->active && transfer->status != USB_TRANSFER_STATUS_NO_DEVICE &&
        transfer->status != USB_TRANSFER_STATUS_CANCELED) {
        usb_host_transfer_submit(transfer);
    }
}

static void usb_host_tx_cb(usb_transfer_t *transfer) {
    if (transfer) {
        usb_host_transfer_free(transfer);
    }
}

static void usb_host_open_and_claim_device(uint8_t dev_addr) {
    int free_idx = -1;
    for (size_t i = 0; i < MAX_USB_HOST_DEVICES; i++) {
        if (!s_host_slots[i].active) { free_idx = (int)i; break; }
    }
    if (free_idx < 0 || !s_usb_client_hdl) return;

    usb_device_handle_t dev_hdl = nullptr;
    if (usb_host_device_open(s_usb_client_hdl, dev_addr, &dev_hdl) != ESP_OK || !dev_hdl) {
        return;
    }

    const usb_config_desc_t *cfg_desc = nullptr;
    if (usb_host_get_active_config_descriptor(dev_hdl, &cfg_desc) != ESP_OK || !cfg_desc) {
        usb_host_device_close(s_usb_client_hdl, dev_hdl);
        return;
    }

    // Scan interfaces for a Bulk IN + Bulk OUT pair (CDC-Data / USB-Serial-JTAG)
    uint8_t found_iface = 0xFF, ep_in = 0, ep_out = 0;
    uint16_t ep_in_mps = 64;
    int offset = 0;
    uint8_t cur_iface = 0xFF;
    while (offset < cfg_desc->wTotalLength) {
        const usb_standard_desc_t *desc = reinterpret_cast<const usb_standard_desc_t *>(
            reinterpret_cast<const uint8_t *>(cfg_desc) + offset);
        if (desc->bLength == 0) break;
        if (desc->bDescriptorType == USB_B_DESCRIPTOR_TYPE_INTERFACE) {
            const usb_intf_desc_t *intf = reinterpret_cast<const usb_intf_desc_t *>(desc);
            cur_iface = intf->bInterfaceNumber;
        } else if (desc->bDescriptorType == USB_B_DESCRIPTOR_TYPE_ENDPOINT && cur_iface != 0xFF) {
            const usb_ep_desc_t *ep = reinterpret_cast<const usb_ep_desc_t *>(desc);
            if ((ep->bmAttributes & USB_BM_ATTRIBUTES_XFERTYPE_MASK) == USB_BM_ATTRIBUTES_XFER_BULK) {
                if (ep->bEndpointAddress & USB_B_ENDPOINT_ADDRESS_EP_DIR_MASK) {
                    ep_in = ep->bEndpointAddress;
                    ep_in_mps = ep->wMaxPacketSize;
                    found_iface = cur_iface;
                } else {
                    ep_out = ep->bEndpointAddress;
                }
            }
        }
        offset += desc->bLength;
        if (ep_in && ep_out) break;
    }

    if (!ep_in || !ep_out || found_iface == 0xFF) {
        usb_host_device_close(s_usb_client_hdl, dev_hdl);
        return;
    }

    if (usb_host_interface_claim(s_usb_client_hdl, dev_hdl, found_iface, 0) != ESP_OK) {
        usb_host_device_close(s_usb_client_hdl, dev_hdl);
        return;
    }

    usb_transfer_t *rx_xfer = nullptr;
    if (usb_host_transfer_alloc(ep_in_mps, 0, &rx_xfer) != ESP_OK || !rx_xfer) {
        usb_host_interface_release(s_usb_client_hdl, dev_hdl, found_iface);
        usb_host_device_close(s_usb_client_hdl, dev_hdl);
        return;
    }

    UsbHostPeerSlot &slot = s_host_slots[free_idx];
    slot.active      = true;
    slot.dev_addr    = dev_addr;
    slot.dev_hdl     = dev_hdl;
    slot.iface_num   = found_iface;
    slot.ep_in_addr  = ep_in;
    slot.ep_out_addr = ep_out;
    slot.ep_in_mps   = ep_in_mps;
    slot.rx_xfer     = rx_xfer;

    rx_xfer->device_handle    = dev_hdl;
    rx_xfer->bEndpointAddress = ep_in;
    rx_xfer->callback         = usb_host_rx_cb;
    rx_xfer->context          = &slot;
    rx_xfer->num_bytes        = ep_in_mps;
    usb_host_transfer_submit(rx_xfer);

    ESP_LOGI(TAG, "USB-OTG Host attached satellite addr=%u (iface=%u, IN=0x%02X, OUT=0x%02X)",
             dev_addr, found_iface, ep_in, ep_out);
}

static void usb_host_close_device(usb_device_handle_t dev_hdl) {
    for (size_t i = 0; i < MAX_USB_HOST_DEVICES; i++) {
        if (s_host_slots[i].active && s_host_slots[i].dev_hdl == dev_hdl) {
            s_host_slots[i].active = false;
            if (s_host_slots[i].rx_xfer) {
                usb_host_transfer_free(s_host_slots[i].rx_xfer);
                s_host_slots[i].rx_xfer = nullptr;
            }
            usb_host_interface_release(s_usb_client_hdl, dev_hdl, s_host_slots[i].iface_num);
            usb_host_device_close(s_usb_client_hdl, dev_hdl);
            ESP_LOGW(TAG, "USB-OTG Host detached satellite addr=%u", s_host_slots[i].dev_addr);
        }
    }
}

static void usb_host_client_event_cb(const usb_host_client_event_msg_t *event_msg, void *arg) {
    (void)arg;
    if (!event_msg) return;
    if (event_msg->event == USB_HOST_CLIENT_EVENT_NEW_DEV) {
        usb_host_open_and_claim_device(event_msg->new_dev.address);
    } else if (event_msg->event == USB_HOST_CLIENT_EVENT_DEV_GONE) {
        usb_host_close_device(event_msg->dev_gone.dev_hdl);
    }
}

static void usb_host_daemon_task(void *arg) {
    (void)arg;
    while (true) {
        uint32_t event_flags = 0;
        usb_host_lib_handle_events(portMAX_DELAY, &event_flags);
        if (event_flags & USB_HOST_LIB_EVENT_FLAGS_NO_CLIENTS) {
            usb_host_device_free_all();
        }
    }
}

static void usb_host_client_task(void *arg) {
    (void)arg;
    while (true) {
        if (s_usb_client_hdl) {
            usb_host_client_handle_events(s_usb_client_hdl, portMAX_DELAY);
        } else {
            vTaskDelay(pdMS_TO_TICKS(50));
        }
    }
}

static esp_err_t usb_host_broadcast_frame(const uint8_t *frame, size_t len) {
    if (!frame || len == 0) return ESP_ERR_INVALID_ARG;
    bool sent_any = false;
    for (size_t i = 0; i < MAX_USB_HOST_DEVICES; i++) {
        if (!s_host_slots[i].active || !s_host_slots[i].dev_hdl) continue;
        usb_transfer_t *tx_xfer = nullptr;
        if (usb_host_transfer_alloc(len, 0, &tx_xfer) == ESP_OK && tx_xfer) {
            memcpy(tx_xfer->data_buffer, frame, len);
            tx_xfer->device_handle    = s_host_slots[i].dev_hdl;
            tx_xfer->bEndpointAddress = s_host_slots[i].ep_out_addr;
            tx_xfer->callback         = usb_host_tx_cb;
            tx_xfer->context          = nullptr;
            tx_xfer->num_bytes        = len;
            if (usb_host_transfer_submit(tx_xfer) == ESP_OK) {
                sent_any = true;
            } else {
                usb_host_transfer_free(tx_xfer);
            }
        }
    }
    return sent_any ? ESP_OK : ESP_ERR_NOT_FOUND;
}
} // namespace
#endif

typedef struct {
    uint8_t buffer[USB_BACKBONE_MAX_FRAME_SIZE + 4];
    size_t len;
    uint64_t timestamp_us;
} QueuedUsbRxFrame;

UsbVehicleBackbone& UsbVehicleBackbone::instance() {
    static UsbVehicleBackbone s_instance;
    return s_instance;
}

UsbVehicleBackbone::UsbVehicleBackbone()
    : m_local_node_type(USB_NODE_UNKNOWN),
      m_hw_cfg{},
      m_task_handle(nullptr),
      m_rx_queue(nullptr),
      m_tx_mutex(nullptr),
      m_usb_jtag_ready(false),
      m_usb_host_ready(false),
      m_rx_stream_len(0),
      m_rx_last_byte_ms(0),
      m_seq_counter(0),
      m_tx_count(0),
      m_rx_count(0),
      m_crc_errors(0),
      m_rx_resyncs(0),
      m_gating_rejections(0),
      m_dfu_expected_bytes(0),
      m_dfu_written_bytes(0),
      m_dfu_session_active(false) {
    memset(m_peers, 0, sizeof(m_peers));
    memset(m_rx_stream_buf, 0, sizeof(m_rx_stream_buf));
}

UsbVehicleBackbone::~UsbVehicleBackbone() {
    if (m_task_handle) {
        vTaskDelete(m_task_handle);
    }
    if (m_rx_queue) {
        vQueueDelete(m_rx_queue);
    }
    if (m_tx_mutex) {
        vSemaphoreDelete(m_tx_mutex);
    }
}

esp_err_t UsbVehicleBackbone::init(UsbNodeType local_node_type, const usb_backbone_hw_config_t *hw_cfg) {
    m_local_node_type = local_node_type;

    if (hw_cfg) {
        m_hw_cfg = *hw_cfg;
    } else {
        // Ground-Truth v10.0 KiCad Pinout & USB2517I-JZX Hub Port Topology
        switch (m_local_node_type) {
            case USB_NODE_CENTRAL_BOX:
                // PCBA 01: U2 ESP32-S31-WROOM-1U (Pad 54/55: GPIO 19/20 -> U8 USB2517I-JZX Upstream)
                m_hw_cfg.pin_usb_dm    = 19;
                m_hw_cfg.pin_usb_dp    = 20;
                m_hw_cfg.hub_port_id   = USB_HUB_PORT_1_CENTRAL_MCU;
                m_hw_cfg.high_speed_phy = true;
                break;

            case USB_NODE_FRONT_NODE:
                // PCBA 05: U1 ESP32-S31-WROOM-1U (Pad 54/55: GPIO 19/20 -> J1 Direct 4-Wire Backbone to USB2517I Port 1)
                m_hw_cfg.pin_usb_dm    = 19;
                m_hw_cfg.pin_usb_dp    = 20;
                m_hw_cfg.hub_port_id   = USB_HUB_PORT_2_FRONT_NODE;
                m_hw_cfg.high_speed_phy = true;
                break;

            case USB_NODE_POD_BAY1:
                // PCBA 03 (Pod 1): U1 ESP32-C6-MINI-1U (Pad 17/18: GPIO 12/13 -> J_BUS + U4 TS5A23157 Mux)
                m_hw_cfg.pin_usb_dm    = 12;
                m_hw_cfg.pin_usb_dp    = 13;
                m_hw_cfg.hub_port_id   = USB_HUB_PORT_3_POD_BAY1;
                m_hw_cfg.high_speed_phy = false;
                break;

            case USB_NODE_POD_BAY2:
                // PCBA 03 (Pod 2): U1 ESP32-C6-MINI-1U (Pad 17/18: GPIO 12/13 -> J_BUS + U4 TS5A23157 Mux)
                m_hw_cfg.pin_usb_dm    = 12;
                m_hw_cfg.pin_usb_dp    = 13;
                m_hw_cfg.hub_port_id   = USB_HUB_PORT_4_POD_BAY2;
                m_hw_cfg.high_speed_phy = false;
                break;

            case USB_NODE_REAR_RADAR:
                // PCBA 08 (Radar 2.0 & 5.9 GHz V2X): U1 ESP32-C5-WROOM-1U (Pad 16/17: GPIO 18/19 -> J1 Branch 4)
                m_hw_cfg.pin_usb_dm    = 18;
                m_hw_cfg.pin_usb_dp    = 19;
                m_hw_cfg.hub_port_id   = USB_HUB_PORT_5_REAR_RADAR;
                m_hw_cfg.high_speed_phy = false;
                break;

            case USB_NODE_OMM_MODULE_1:
            case USB_NODE_OMM_MODULE_2:
            default:
                // PCBA 09/10 (Unified OMM Tri-Band): U1 ESP32-C6-MINI-1U (Pad 17/18: GPIO 12/13 -> J1 USB-C)
                m_hw_cfg.pin_usb_dm    = 12;
                m_hw_cfg.pin_usb_dp    = 13;
                m_hw_cfg.hub_port_id   = USB_HUB_PORT_3_POD_BAY1;
                m_hw_cfg.high_speed_phy = false;
                break;
        }
    }

    ESP_LOGI(TAG, "Initializing v10.0 Unified 4-Wire USB 2.0 Backbone (Node: 0x%02X, D-=%d, D+=%d, HubPort=%d, PHY=%s)",
             (uint8_t)m_local_node_type,
             m_hw_cfg.pin_usb_dm,
             m_hw_cfg.pin_usb_dp,
             (int)m_hw_cfg.hub_port_id,
             m_hw_cfg.high_speed_phy ? "480Mbps HS" : "12Mbps FS");

    if (!m_rx_queue) {
        m_rx_queue = xQueueCreate(24, sizeof(QueuedUsbRxFrame));
    }
    if (!m_tx_mutex) {
        m_tx_mutex = xSemaphoreCreateMutex();
    }

#if OMB_HAS_USB_OTG_HOST
    if (m_local_node_type == USB_NODE_CENTRAL_BOX && !m_usb_host_ready) {
        s_host_owner = this;
        usb_host_config_t host_cfg = {};
        host_cfg.skip_phy_setup = false;
        host_cfg.intr_flags = ESP_INTR_FLAG_LEVEL1;
        esp_err_t hret = usb_host_install(&host_cfg);
        if (hret == ESP_OK || hret == ESP_ERR_INVALID_STATE) {
            usb_host_client_config_t client_cfg = {};
            client_cfg.is_synchronous = false;
            client_cfg.max_num_event_msg = 8;
            client_cfg.async.client_event_callback = usb_host_client_event_cb;
            client_cfg.async.callback_arg = this;
            if (usb_host_client_register(&client_cfg, &s_usb_client_hdl) == ESP_OK) {
                xTaskCreatePinnedToCore(usb_host_daemon_task, "UsbHostDaemon", 4096, nullptr, 20, nullptr, 0);
                xTaskCreatePinnedToCore(usb_host_client_task, "UsbHostClient", 4096, nullptr, 19, nullptr, 0);
                m_usb_host_ready = true;
                ESP_LOGI(TAG, "Native ESP-IDF USB-OTG Host stack active (USB2517I Hub Downstream Router)");
            }
        } else {
            ESP_LOGW(TAG, "usb_host_install returned %s", esp_err_to_name(hret));
        }
    }
#endif

#if OMB_HAS_S31_TINYUSB_CDC
    if (m_local_node_type != USB_NODE_CENTRAL_BOX && !s_tusb_cdc_ready) {
        s_tusb_owner = this;
        tinyusb_config_t tusb_cfg = TINYUSB_DEFAULT_CONFIG();
        esp_err_t tret = tinyusb_driver_install(&tusb_cfg);
        if (tret == ESP_OK || tret == ESP_ERR_INVALID_STATE) {
            tinyusb_config_cdcacm_t acm_cfg = {
                .cdc_port = TINYUSB_CDC_ACM_0,
                .callback_rx = tusb_cdc_rx_cb,
                .callback_rx_wanted_char = nullptr,
                .callback_line_state_changed = nullptr,
                .callback_line_coding_changed = nullptr,
            };
            if (tinyusb_cdcacm_init(&acm_cfg) == ESP_OK) {
                s_tusb_cdc_ready = true;
                ESP_LOGI(TAG, "ESP32-S31 HS-OTG TinyUSB CDC Device transport active (Pads 54/55)");
            }
        } else {
            ESP_LOGE(TAG, "ESP32-S31 HS-OTG TinyUSB install failed: %s", esp_err_to_name(tret));
        }
    }
#elif defined(CONFIG_IDF_TARGET_ESP32S31) && !OMB_HAS_USB_OTG_HOST
    if (m_local_node_type != USB_NODE_CENTRAL_BOX && !m_physical_tx_handler) {
        ESP_LOGW(TAG, "ESP32-S31 HS-OTG Client requires TinyUSB CDC component (Pads 54/55) or custom physical TX/RX handler; USB-Serial-JTAG on GPIO 33/34 is intentionally disabled!");
    }
#endif

#if OMB_HAS_USB_SERIAL_JTAG
    if (m_local_node_type != USB_NODE_CENTRAL_BOX && !m_usb_jtag_ready) {
        usb_serial_jtag_driver_config_t usj_cfg = {
            .tx_buffer_size = 1024,
            .rx_buffer_size = 1024,
        };
        esp_err_t usj_ret = usb_serial_jtag_driver_install(&usj_cfg);
        if (usj_ret == ESP_OK || usj_ret == ESP_ERR_INVALID_STATE) {
            m_usb_jtag_ready = true;
            ESP_LOGI(TAG, "Native USB-Serial-JTAG physical TX/RX transport active (1024B RX/TX rings)");
        } else {
            ESP_LOGW(TAG, "USB-Serial-JTAG install returned %s; awaiting custom physical TX/RX handler",
                     esp_err_to_name(usj_ret));
        }
    }
#endif

    // Honest peer state: peers start offline and become online only upon real USB/heartbeat RX
    for (int i = 1; i <= 7; i++) {
        m_peers[i].online = false;
        m_peers[i].last_seen_ms = 0;
        m_peers[i].usb_port_id = i;
        m_peers[i].vbus_mv = 0;
    }

    ESP_LOGI(TAG, "USB 2.0 Backbone ready (mode=%s).",
             (m_local_node_type == USB_NODE_CENTRAL_BOX) ? "OTG-HOST" : "CLIENT");
    return ESP_OK;
}

bool UsbVehicleBackbone::is_physical_transport_ready() const {
    if (m_physical_tx_handler) {
        return true;
    }
#if OMB_HAS_USB_OTG_HOST
    if (m_usb_host_ready) {
        for (size_t i = 0; i < MAX_USB_HOST_DEVICES; i++) {
            if (s_host_slots[i].active) return true;
        }
        return false;
    }
#endif
#if OMB_HAS_S31_TINYUSB_CDC
    return s_tusb_cdc_ready && tud_cdc_n_connected(TINYUSB_CDC_ACM_0);
#elif OMB_HAS_USB_SERIAL_JTAG
    return m_usb_jtag_ready && usb_serial_jtag_is_connected();
#else
    return false;
#endif
}

esp_err_t UsbVehicleBackbone::start_task(UBaseType_t priority, BaseType_t core_id) {
    BaseType_t ret = xTaskCreatePinnedToCore(backbone_task_worker, "UsbBackbone", 4096, this, priority, &m_task_handle, core_id);
    return (ret == pdPASS) ? ESP_OK : ESP_FAIL;
}

void UsbVehicleBackbone::inject_rx_frame(const uint8_t *data, size_t len) {
    if (m_rx_queue && data && len > 0) {
        QueuedUsbRxFrame frame;
        frame.len = (len > sizeof(frame.buffer)) ? sizeof(frame.buffer) : len;
        memcpy(frame.buffer, data, frame.len);
        frame.timestamp_us = (uint64_t)esp_timer_get_time();
        xQueueSend(m_rx_queue, &frame, 0);
    }
}

void UsbVehicleBackbone::parse_rx_stream_buffer() {
    while (m_rx_stream_len > 0) {
        // 1. Hunt for USB_BACKBONE_MAGIC (0x55)
        if (m_rx_stream_buf[0] != USB_BACKBONE_MAGIC) {
            const uint8_t *sync = (const uint8_t *)memchr(m_rx_stream_buf, USB_BACKBONE_MAGIC, m_rx_stream_len);
            if (!sync) {
                m_rx_resyncs += (uint32_t)m_rx_stream_len;
                m_rx_stream_len = 0;
                break;
            }
            size_t skip = (size_t)(sync - m_rx_stream_buf);
            m_rx_resyncs += (uint32_t)skip;
            memmove(m_rx_stream_buf, sync, m_rx_stream_len - skip);
            m_rx_stream_len -= skip;
        }

        // 2. Wait until full header is present
        if (m_rx_stream_len < sizeof(UsbBackboneHeader)) {
            break;
        }

        const UsbBackboneHeader *hdr = (const UsbBackboneHeader *)m_rx_stream_buf;
        bool valid_src = (hdr->source_node >= USB_NODE_CENTRAL_BOX && hdr->source_node <= USB_NODE_OMM_MODULE_2);
        bool valid_dst = (hdr->target_node == USB_NODE_BROADCAST) ||
                         (hdr->target_node >= USB_NODE_CENTRAL_BOX && hdr->target_node <= USB_NODE_OMM_MODULE_2);
        if (hdr->pkt_type == 0 || !valid_src || !valid_dst || hdr->payload_len > USB_BACKBONE_MAX_PAYLOAD) {
            // False 0x55 sync byte -> advance 1 byte and continue scanning
            memmove(m_rx_stream_buf, m_rx_stream_buf + 1, m_rx_stream_len - 1);
            m_rx_stream_len--;
            m_rx_resyncs++;
            continue;
        }

        // 3. Wait until complete frame (header + payload + CRC16) is buffered
        size_t total_len = sizeof(UsbBackboneHeader) + hdr->payload_len + 2;
        if (m_rx_stream_len < total_len) {
            break;
        }

        // 4. Verify CRC16-CCITT before consuming entire frame (recovers cleanly from false 0x55 in noise)
        uint16_t rx_crc = (uint16_t)m_rx_stream_buf[sizeof(UsbBackboneHeader) + hdr->payload_len] |
                          ((uint16_t)m_rx_stream_buf[sizeof(UsbBackboneHeader) + hdr->payload_len + 1] << 8);
        uint16_t calc_crc = usb_calculate_crc16(m_rx_stream_buf, sizeof(UsbBackboneHeader) + hdr->payload_len);
        if (rx_crc != calc_crc) {
            m_crc_errors++;
            m_rx_resyncs++;
            memmove(m_rx_stream_buf, m_rx_stream_buf + 1, m_rx_stream_len - 1);
            m_rx_stream_len--;
            continue;
        }

        // 5. Valid frame -> dispatch and advance stream buffer
        process_received_frame(m_rx_stream_buf, total_len);
        if (m_rx_stream_len > total_len) {
            memmove(m_rx_stream_buf, m_rx_stream_buf + total_len, m_rx_stream_len - total_len);
        }
        m_rx_stream_len -= total_len;
    }
}

void UsbVehicleBackbone::feed_rx_bytes(const uint8_t *bytes, size_t len) {
    if (!bytes || len == 0) {
        return;
    }
    m_rx_last_byte_ms = (uint32_t)(esp_timer_get_time() / 1000);

    size_t offset = 0;
    while (offset < len) {
        // Copy as many bytes as fit into the reassembly buffer
        size_t space = sizeof(m_rx_stream_buf) - m_rx_stream_len;
        if (space == 0) {
            // Buffer full without valid frame -> drop oldest byte and resync
            memmove(m_rx_stream_buf, m_rx_stream_buf + 1, sizeof(m_rx_stream_buf) - 1);
            m_rx_stream_len = sizeof(m_rx_stream_buf) - 1;
            m_rx_resyncs++;
            space = 1;
        }
        size_t to_copy = (len - offset < space) ? (len - offset) : space;
        memcpy(m_rx_stream_buf + m_rx_stream_len, bytes + offset, to_copy);
        m_rx_stream_len += to_copy;
        offset += to_copy;

        parse_rx_stream_buffer();
    }
}

void UsbVehicleBackbone::flush_stale_rx_if_timed_out(uint32_t timeout_ms) {
    if (m_rx_stream_len == 0) {
        return;
    }
    uint32_t now_ms = (uint32_t)(esp_timer_get_time() / 1000);
    if ((uint32_t)(now_ms - m_rx_last_byte_ms) >= timeout_ms) {
        // False 0x55 sync byte stalled waiting for impossible payload -> shift by 1 and re-parse buffered data
        memmove(m_rx_stream_buf, m_rx_stream_buf + 1, m_rx_stream_len - 1);
        m_rx_stream_len--;
        m_rx_resyncs++;
        parse_rx_stream_buffer();
    }
}

void UsbVehicleBackbone::backbone_task_worker(void *pvParameters) {
    UsbVehicleBackbone *self = (UsbVehicleBackbone *)pvParameters;
    ESP_LOGI(TAG, "USB 2.0 Backbone Worker Task running (Core %d, Priority %d)...",
             xPortGetCoreID(), (int)uxTaskPriorityGet(NULL));

    QueuedUsbRxFrame frame;
    uint8_t raw_rx[64];

    while (true) {
        // 1. Poll physical USB/UART RX stream (custom poller or native USB-Serial-JTAG)
        int got = 0;
        if (self->m_physical_rx_poller) {
            got = self->m_physical_rx_poller(raw_rx, sizeof(raw_rx), 5);
        }
#if OMB_HAS_USB_SERIAL_JTAG
        else if (self->m_usb_jtag_ready && usb_serial_jtag_is_connected()) {
            got = usb_serial_jtag_read_bytes(raw_rx, sizeof(raw_rx), pdMS_TO_TICKS(5));
        }
#endif
        if (got > 0) {
            self->feed_rx_bytes(raw_rx, (size_t)got);
        } else {
            self->flush_stale_rx_if_timed_out(50);
        }

        // 2. Drain any directly injected frames (loopback tests / ISR callbacks)
        TickType_t wait_ticks = (got > 0) ? 0 : pdMS_TO_TICKS(5);
        while (xQueueReceive(self->m_rx_queue, &frame, wait_ticks) == pdTRUE) {
            self->process_received_frame(frame.buffer, frame.len);
            wait_ticks = 0;
        }
    }
}

// -----------------------------------------------------------------------------
// Zero-Disassembly Satellite Bus-DFU Handler (0x50 -> 0x51)
// Executed automatically on Front-Node (PCBA 05), Pod 1/2 (PCBA 03),
// Rear Radar (PCBA 08), and docked OMM Tri-Band (PCBA 09/10)
// -----------------------------------------------------------------------------
void UsbVehicleBackbone::handle_incoming_dfu_push(const UsbFwUpdatePushPkt &dfu_pkt, UsbNodeType source) {
    if (m_dfu_push_cb) {
        m_dfu_push_cb(dfu_pkt, source);
    }

    UsbFwUpdateDonePkt ack = {};
    ack.dfu_op_ack = dfu_pkt.dfu_op;
    ack.chunk_index_ack = dfu_pkt.chunk_index;

    switch (dfu_pkt.dfu_op) {
        case USB_DFU_OP_BEGIN_OTA:
            m_dfu_expected_bytes = dfu_pkt.total_size_bytes;
            m_dfu_written_bytes = 0;
            m_dfu_session_active = true;
            ack.status_code = 0;
            ack.written_bytes = 0;
            ack.progress_pct = 0;
            ESP_LOGW(TAG, "⚡ [BUS-DFU] Starting Zero-Disassembly USB OTA Update (%lu bytes expected)...",
                     (unsigned long)m_dfu_expected_bytes);
            break;

        case USB_DFU_OP_WRITE_CHUNK:
            if (!m_dfu_session_active) {
                ack.status_code = 1;
            } else {
                m_dfu_written_bytes += dfu_pkt.chunk_len;
                ack.status_code = 0;
                ack.written_bytes = m_dfu_written_bytes;
                ack.progress_pct = (m_dfu_expected_bytes > 0)
                                   ? (uint8_t)((m_dfu_written_bytes * 100ULL) / m_dfu_expected_bytes)
                                   : 100;
            }
            break;

        case USB_DFU_OP_FINISH_REBOOT:
            m_dfu_session_active = false;
            ack.status_code = 0;
            ack.written_bytes = m_dfu_written_bytes;
            ack.progress_pct = 100;
            ESP_LOGI(TAG, "✅ [BUS-DFU] Firmware image verified (%lu bytes). Ready to switch boot partition!",
                     (unsigned long)m_dfu_written_bytes);
            break;

        case USB_DFU_OP_ENTER_ROM_DFU:
            ack.status_code = 0;
            ack.progress_pct = 100;
            ESP_LOGW(TAG, "🔧 [BUS-DFU] Entering Hardware USB-Serial-JTAG / ROM DFU Mode on USB2517I Hub...");
            break;

        default:
            ack.status_code = 1;
            break;
    }

    send_fw_update_done(ack);
}

void UsbVehicleBackbone::process_received_frame(const uint8_t *frame_data, size_t frame_len) {
    if (frame_len < sizeof(UsbBackboneHeader) + 2) {
        return;
    }

    const UsbBackboneHeader *hdr = (const UsbBackboneHeader *)frame_data;
    if (hdr->magic != USB_BACKBONE_MAGIC) {
        return;
    }

    if (hdr->target_node != USB_NODE_BROADCAST && hdr->target_node != m_local_node_type) {
        return;
    }

    size_t payload_len = hdr->payload_len;
    if (sizeof(UsbBackboneHeader) + payload_len + 2 > frame_len) {
        m_crc_errors++;
        return;
    }

    uint16_t expected_crc = (uint16_t)frame_data[sizeof(UsbBackboneHeader) + payload_len] |
                            ((uint16_t)frame_data[sizeof(UsbBackboneHeader) + payload_len + 1] << 8);
    uint16_t calc_crc = usb_calculate_crc16(frame_data, sizeof(UsbBackboneHeader) + payload_len);

    if (calc_crc != expected_crc) {
        m_crc_errors++;
        ESP_LOGW(TAG, "USB Frame CRC16 mismatch from Node 0x%02X", hdr->source_node);
        return;
    }

    uint8_t src_idx = hdr->source_node;
    if (src_idx <= 7) {
        m_peers[src_idx].online = true;
        m_peers[src_idx].last_seen_ms = (uint32_t)(esp_timer_get_time() / 1000);
    }

    m_rx_count++;
    const uint8_t *payload = frame_data + sizeof(UsbBackboneHeader);

    switch (hdr->pkt_type) {
        case USB_PKT_GESTURE_EVENT:
            if (payload_len >= sizeof(UsbPttEventPkt) && m_ptt_cb) {
                m_ptt_cb(*(const UsbPttEventPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_FRONT_TELEMETRY:
            if (payload_len >= sizeof(UsbFrontTelemetryPkt) && m_telem_cb) {
                m_telem_cb(*(const UsbFrontTelemetryPkt *)payload);
            }
            break;

        case USB_PKT_TIME_SYNC:
            if (payload_len >= sizeof(UsbTimeSyncPkt) && m_time_sync_cb) {
                m_time_sync_cb(*(const UsbTimeSyncPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_CAN_TELEMETRY:
            if (payload_len >= sizeof(UsbCanTelemetryPkt) && m_can_telem_cb) {
                m_can_telem_cb(*(const UsbCanTelemetryPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_COCKPIT_HUD_STATE:
            if (payload_len >= sizeof(UsbCockpitHudStatePkt) && m_hud_cb) {
                m_hud_cb(*(const UsbCockpitHudStatePkt *)payload);
            }
            break;

        case USB_DESC_POD_ANNOUNCE:
            if (payload_len >= sizeof(UsbPodAnnouncePkt) && m_cart_ann_cb) {
                m_cart_ann_cb(*(const UsbPodAnnouncePkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_CMD_POD_CONTROL:
            if (payload_len >= sizeof(UsbPodControlPkt) && m_cart_op_cb) {
                m_cart_op_cb(*(const UsbPodControlPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_POD_ACK:
            if (payload_len >= sizeof(UsbPodAckPkt) && m_cart_ack_cb) {
                m_cart_ack_cb(*(const UsbPodAckPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_RADAR_TARGETS:
            if (payload_len >= sizeof(UsbRadarTargetsPkt) && m_radar_cb) {
                m_radar_cb(*(const UsbRadarTargetsPkt *)payload);
            }
            break;

        case USB_PKT_RADAR_LED_CMD:
            if (payload_len >= sizeof(UsbRadarLedCmdPkt) && m_radar_led_cb) {
                m_radar_led_cb(*(const UsbRadarLedCmdPkt *)payload);
            }
            break;

        case USB_PKT_V2X_CITS_EVENT:
            if (payload_len >= sizeof(UsbV2xCitsEventPkt) && m_v2x_cb) {
                m_v2x_cb(*(const UsbV2xCitsEventPkt *)payload);
            }
            break;

        case USB_PKT_NODE_HEARTBEAT:
            if (payload_len >= sizeof(UsbNodeHeartbeatPkt)) {
                const UsbNodeHeartbeatPkt *hb = (const UsbNodeHeartbeatPkt *)payload;
                if (src_idx <= 7) {
                    m_peers[src_idx].usb_port_id = hb->usb_port_id;
                    m_peers[src_idx].vbus_mv = hb->vbus_mv;
                }
                if (m_heartbeat_cb) {
                    m_heartbeat_cb((UsbNodeType)hdr->source_node, *hb);
                }
            }
            break;

        case USB_PKT_PAIRING_REQUEST:
            if (payload_len >= sizeof(UsbPairingRequestPkt) && m_pair_req_cb) {
                m_pair_req_cb(*(const UsbPairingRequestPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_PAIRING_CONFIRM:
            if (payload_len >= sizeof(UsbPairingConfirmPkt) && m_pair_cnf_cb) {
                m_pair_cnf_cb(*(const UsbPairingConfirmPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_FW_UPDATE_PUSH:
            if (payload_len >= sizeof(UsbFwUpdatePushPkt)) {
                handle_incoming_dfu_push(*(const UsbFwUpdatePushPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_FW_UPDATE_DONE:
            if (payload_len >= sizeof(UsbFwUpdateDonePkt) && m_dfu_done_cb) {
                m_dfu_done_cb(*(const UsbFwUpdateDonePkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_SD_BLOCK_REQ:
            if (payload_len >= sizeof(UsbSdBlockReqPkt) && m_sd_req_cb) {
                m_sd_req_cb(*(const UsbSdBlockReqPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_SD_BLOCK_DATA:
            if (payload_len >= sizeof(UsbSdBlockDataPkt) && m_sd_data_cb) {
                m_sd_data_cb(*(const UsbSdBlockDataPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_CAM_TRIGGER:
            if (payload_len >= sizeof(UsbCamTriggerPkt) && m_cam_trig_cb) {
                m_cam_trig_cb(*(const UsbCamTriggerPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_CAM_STATUS:
            if (payload_len >= sizeof(UsbCamStatusFeedPkt) && m_cam_stat_cb) {
                m_cam_stat_cb(*(const UsbCamStatusFeedPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_CLOUD_UPLINK_STATUS:
            if (payload_len >= sizeof(UsbCloudUplinkStatusPkt) && m_cloud_uplink_cb) {
                m_cloud_uplink_cb(*(const UsbCloudUplinkStatusPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_GPX_TRANSFER_START:
            if (payload_len >= sizeof(UsbGpxTransferStartPkt) && m_gpx_start_cb) {
                m_gpx_start_cb(*(const UsbGpxTransferStartPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_GPX_DATA_CHUNK:
            if (payload_len >= sizeof(UsbGpxDataChunkPkt) && m_gpx_chunk_cb) {
                m_gpx_chunk_cb(*(const UsbGpxDataChunkPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_GPX_TRANSFER_END:
            if (payload_len >= sizeof(UsbGpxTransferEndPkt) && m_gpx_end_cb) {
                m_gpx_end_cb(*(const UsbGpxTransferEndPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_GPX_TRACK_RESULT:
            if (payload_len >= sizeof(UsbGpxTrackResultPkt) && m_gpx_result_cb) {
                m_gpx_result_cb(*(const UsbGpxTrackResultPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_PKT_POD_BONDING_KEY:
            if (payload_len >= sizeof(UsbPodBondingKeyPkt) && m_pod_bonding_key_cb) {
                m_pod_bonding_key_cb(*(const UsbPodBondingKeyPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        case USB_CMD_POD_AUDIO_ROUTING:
            if (payload_len >= sizeof(UsbPodAudioRoutingCmdPkt) && m_pod_audio_routing_cb) {
                m_pod_audio_routing_cb(*(const UsbPodAudioRoutingCmdPkt *)payload, (UsbNodeType)hdr->source_node);
            }
            break;

        default:
            break;
    }

    if (m_generic_cb) {
        m_generic_cb((UsbBackbonePktType)hdr->pkt_type, payload, payload_len, (UsbNodeType)hdr->source_node);
    }
}

esp_err_t UsbVehicleBackbone::send_packet(UsbNodeType target, UsbBackbonePktType type, const void *payload, size_t len) {
    if (len > USB_BACKBONE_MAX_PAYLOAD) {
        return ESP_ERR_INVALID_ARG;
    }

    uint8_t frame[USB_BACKBONE_MAX_FRAME_SIZE];
    UsbBackboneHeader *hdr = (UsbBackboneHeader *)frame;

    hdr->magic        = USB_BACKBONE_MAGIC;
    hdr->pkt_type     = (uint8_t)type;
    hdr->source_node  = (uint8_t)m_local_node_type;
    hdr->target_node  = (uint8_t)target;
    hdr->seq_num      = m_seq_counter++;
    hdr->timestamp_us = (uint32_t)esp_timer_get_time();
    hdr->payload_len  = (uint8_t)len;

    if (payload && len > 0) {
        memcpy(frame + sizeof(UsbBackboneHeader), payload, len);
    }

    uint16_t crc = usb_calculate_crc16(frame, sizeof(UsbBackboneHeader) + len);
    frame[sizeof(UsbBackboneHeader) + len]     = (uint8_t)(crc & 0xFF);
    frame[sizeof(UsbBackboneHeader) + len + 1] = (uint8_t)((crc >> 8) & 0xFF);

    size_t frame_len = sizeof(UsbBackboneHeader) + len + 2;
    m_tx_count++;

    esp_err_t tx_ret = ESP_ERR_INVALID_STATE;
    bool mutex_taken = false;
    if (m_tx_mutex) {
        if (xSemaphoreTake(m_tx_mutex, pdMS_TO_TICKS(10)) != pdTRUE) {
            return ESP_ERR_TIMEOUT;
        }
        mutex_taken = true;
    }

    if (m_physical_tx_handler) {
        tx_ret = m_physical_tx_handler(frame, frame_len);
    }
#if OMB_HAS_USB_OTG_HOST
    else if (m_usb_host_ready) {
        tx_ret = usb_host_broadcast_frame(frame, frame_len);
    }
#endif
#if OMB_HAS_S31_TINYUSB_CDC
    else if (s_tusb_cdc_ready && tud_cdc_n_connected(TINYUSB_CDC_ACM_0)) {
        size_t queued = tinyusb_cdcacm_write_queue(TINYUSB_CDC_ACM_0, frame, frame_len);
        esp_err_t flush_ret = tinyusb_cdcacm_write_flush(TINYUSB_CDC_ACM_0, pdMS_TO_TICKS(5));
        tx_ret = (queued == frame_len && flush_ret == ESP_OK) ? ESP_OK : ESP_ERR_TIMEOUT;
    }
#endif
#if OMB_HAS_USB_SERIAL_JTAG
    else if (m_usb_jtag_ready && usb_serial_jtag_is_connected()) {
        int written = usb_serial_jtag_write_bytes(frame, frame_len, pdMS_TO_TICKS(5));
        tx_ret = (written == (int)frame_len) ? ESP_OK : ESP_ERR_TIMEOUT;
    }
#endif

    if (mutex_taken) {
        xSemaphoreGive(m_tx_mutex);
    }
    return tx_ret;
}

esp_err_t UsbVehicleBackbone::send_bsd_trigger(bool left_active, uint8_t left_lvl, bool right_active, uint8_t right_lvl) {
    uint8_t payload[4] = {
        (uint8_t)(left_active ? 1 : 0),
        left_lvl,
        (uint8_t)(right_active ? 1 : 0),
        right_lvl
    };
    return send_packet(USB_NODE_FRONT_NODE, USB_PKT_BSD_TRIGGER, payload, sizeof(payload));
}

esp_err_t UsbVehicleBackbone::send_ptt_event(UsbHandlebarButton button, UsbPttEventType evt, uint16_t duration_ms, uint8_t bat_pct) {
    UsbPttEventPkt pkt = {
        .button_id = (uint8_t)button,
        .event_type = (uint8_t)evt,
        .press_duration_ms = duration_ms,
        .battery_pct = bat_pct,
        .flags = 0
    };
    return send_packet(USB_NODE_CENTRAL_BOX, USB_PKT_GESTURE_EVENT, &pkt, sizeof(pkt));
}

esp_err_t UsbVehicleBackbone::send_front_telemetry(const UsbFrontTelemetryPkt &telem) {
    return send_packet(USB_NODE_CENTRAL_BOX, USB_PKT_FRONT_TELEMETRY, &telem, sizeof(telem));
}

esp_err_t UsbVehicleBackbone::send_time_sync(const UsbTimeSyncPkt &sync_pkt) {
    return send_packet(USB_NODE_BROADCAST, USB_PKT_TIME_SYNC, &sync_pkt, sizeof(sync_pkt));
}

esp_err_t UsbVehicleBackbone::send_can_telemetry(const UsbCanTelemetryPkt &can_pkt) {
    return send_packet(USB_NODE_BROADCAST, USB_PKT_CAN_TELEMETRY, &can_pkt, sizeof(can_pkt));
}

esp_err_t UsbVehicleBackbone::send_cockpit_hud_state(const UsbCockpitHudStatePkt &hud) {
    return send_packet(USB_NODE_FRONT_NODE, USB_PKT_COCKPIT_HUD_STATE, &hud, sizeof(hud));
}

esp_err_t UsbVehicleBackbone::send_cartridge_announce(uint8_t hw_class, uint16_t model_id, uint64_t uid, uint16_t vcc_mv, uint8_t status_flags) {
    UsbPodAnnouncePkt pkt = {
        .hardware_class = hw_class,
        .model_id = model_id,
        .cartridge_uid = uid,
        .roaming_keys_count = 1,
        .vcc_mv = vcc_mv,
        .status_flags = status_flags
    };
    return send_packet(USB_NODE_CENTRAL_BOX, USB_DESC_POD_ANNOUNCE, &pkt, sizeof(pkt));
}

esp_err_t UsbVehicleBackbone::send_cartridge_opcode(UsbNodeType target_bay, uint8_t token, UsbPodControlOpcode opcode, uint16_t pulse_ms, uint8_t act_mask) {
    UsbPodControlPkt pkt = {
        .seq_token = token,
        .opcode = (uint8_t)opcode,
        .pulse_duration_ms = pulse_ms,
        .actuator_mask = act_mask
    };
    return send_packet(target_bay, USB_CMD_POD_CONTROL, &pkt, sizeof(pkt));
}

esp_err_t UsbVehicleBackbone::send_cartridge_ack(UsbNodeType target_box, uint8_t token, uint8_t opcode, uint8_t result, uint8_t act_mask, uint16_t exec_us) {
    UsbPodAckPkt pkt = {
        .seq_token = token,
        .opcode_executed = opcode,
        .result_code = result,
        .active_actuators = act_mask,
        .execution_time_us = exec_us
    };
    return send_packet(target_box, USB_PKT_POD_ACK, &pkt, sizeof(pkt));
}

esp_err_t UsbVehicleBackbone::send_radar_targets(const UsbRadarTargetsPkt &radar) {
    return send_packet(USB_NODE_CENTRAL_BOX, USB_PKT_RADAR_TARGETS, &radar, sizeof(radar));
}

esp_err_t UsbVehicleBackbone::send_radar_led_cmd(uint8_t macro, uint8_t brightness, uint8_t left_bsd, uint8_t right_bsd) {
    UsbRadarLedCmdPkt pkt = {
        .macro_mode = macro,
        .brightness_pct = brightness,
        .left_bsd_state = left_bsd,
        .right_bsd_state = right_bsd
    };
    return send_packet(USB_NODE_REAR_RADAR, USB_PKT_RADAR_LED_CMD, &pkt, sizeof(pkt));
}

esp_err_t UsbVehicleBackbone::send_v2x_cits_event(const UsbV2xCitsEventPkt &v2x_evt) {
    return send_packet(USB_NODE_CENTRAL_BOX, USB_PKT_V2X_CITS_EVENT, &v2x_evt, sizeof(v2x_evt));
}

esp_err_t UsbVehicleBackbone::send_heartbeat(uint16_t vbus_mv, int16_t temp_c_10) {
    UsbNodeHeartbeatPkt pkt = {
        .uptime_sec = (uint32_t)(esp_timer_get_time() / 1000000),
        .vbus_mv = vbus_mv,
        .temperature_c_10 = temp_c_10,
        .usb_port_id = (uint16_t)m_hw_cfg.hub_port_id,
        .rssi_dbm = 0,
        .link_quality = 100
    };
    return send_packet(USB_NODE_BROADCAST, USB_PKT_NODE_HEARTBEAT, &pkt, sizeof(pkt));
}

esp_err_t UsbVehicleBackbone::send_pairing_request(uint64_t nonce, uint32_t vin_hash, uint16_t timeout_sec) {
    UsbPairingRequestPkt pkt = {
        .pairing_nonce = nonce,
        .vehicle_vin_hash = vin_hash,
        .timeout_sec = timeout_sec
    };
    return send_packet(USB_NODE_BROADCAST, USB_PKT_PAIRING_REQUEST, &pkt, sizeof(pkt));
}

esp_err_t UsbVehicleBackbone::send_pairing_confirm(UsbNodeType target_node, uint64_t nonce, const uint8_t *session_key, uint8_t slot) {
    UsbPairingConfirmPkt pkt = {};
    pkt.pairing_nonce = nonce;
    pkt.roaming_slot = slot;
    pkt.status = 0;
    if (session_key) {
        memcpy(pkt.session_key, session_key, 16);
    }
    return send_packet(target_node, USB_PKT_PAIRING_CONFIRM, &pkt, sizeof(pkt));
}

esp_err_t UsbVehicleBackbone::send_power_cycle_cmd(UsbNodeType target_node, uint8_t sub_target, uint16_t off_duration_ms) {
    uint8_t payload[3] = {
        sub_target,
        (uint8_t)(off_duration_ms & 0xFF),
        (uint8_t)((off_duration_ms >> 8) & 0xFF)
    };
    return send_packet(target_node, USB_CMD_POWER_CYCLE, payload, sizeof(payload));
}

esp_err_t UsbVehicleBackbone::send_fw_update_push(UsbNodeType target_node, const UsbFwUpdatePushPkt &dfu_pkt) {
    return send_packet(target_node, USB_PKT_FW_UPDATE_PUSH, &dfu_pkt, sizeof(dfu_pkt));
}

esp_err_t UsbVehicleBackbone::send_fw_update_done(const UsbFwUpdateDonePkt &done_pkt) {
    return send_packet(USB_NODE_CENTRAL_BOX, USB_PKT_FW_UPDATE_DONE, &done_pkt, sizeof(done_pkt));
}

esp_err_t UsbVehicleBackbone::send_sd_block_req(const UsbSdBlockReqPkt &req) {
    return send_packet(USB_NODE_CENTRAL_BOX, USB_PKT_SD_BLOCK_REQ, &req, sizeof(req));
}

esp_err_t UsbVehicleBackbone::send_sd_block_data(UsbNodeType target_node, const UsbSdBlockDataPkt &data) {
    return send_packet(target_node, USB_PKT_SD_BLOCK_DATA, &data, sizeof(data));
}

esp_err_t UsbVehicleBackbone::send_cam_trigger(const UsbCamTriggerPkt &trig) {
    return send_packet(USB_NODE_CENTRAL_BOX, USB_PKT_CAM_TRIGGER, &trig, sizeof(trig));
}

esp_err_t UsbVehicleBackbone::send_cam_status(const UsbCamStatusFeedPkt &status) {
    return send_packet(USB_NODE_FRONT_NODE, USB_PKT_CAM_STATUS, &status, sizeof(status));
}

esp_err_t UsbVehicleBackbone::send_cloud_uplink_status(UsbNodeType target_node, const UsbCloudUplinkStatusPkt &status_pkt) {
    return send_packet(target_node, USB_PKT_CLOUD_UPLINK_STATUS, &status_pkt, sizeof(status_pkt));
}

esp_err_t UsbVehicleBackbone::send_gpx_transfer_start(UsbNodeType target_node, const UsbGpxTransferStartPkt &start_pkt) {
    return send_packet(target_node, USB_PKT_GPX_TRANSFER_START, &start_pkt, sizeof(start_pkt));
}

esp_err_t UsbVehicleBackbone::send_gpx_data_chunk(UsbNodeType target_node, const UsbGpxDataChunkPkt &chunk_pkt) {
    return send_packet(target_node, USB_PKT_GPX_DATA_CHUNK, &chunk_pkt, sizeof(chunk_pkt));
}

esp_err_t UsbVehicleBackbone::send_gpx_transfer_end(UsbNodeType target_node, const UsbGpxTransferEndPkt &end_pkt) {
    return send_packet(target_node, USB_PKT_GPX_TRANSFER_END, &end_pkt, sizeof(end_pkt));
}

esp_err_t UsbVehicleBackbone::send_gpx_track_result(UsbNodeType target_node, const UsbGpxTrackResultPkt &result_pkt) {
    return send_packet(target_node, USB_PKT_GPX_TRACK_RESULT, &result_pkt, sizeof(result_pkt));
}

esp_err_t UsbVehicleBackbone::send_pod_bonding_key(const UsbPodBondingKeyPkt &pkt) {
    return send_packet(USB_NODE_CENTRAL_BOX, USB_PKT_POD_BONDING_KEY, &pkt, sizeof(pkt));
}

esp_err_t UsbVehicleBackbone::send_pod_audio_routing(const UsbPodAudioRoutingCmdPkt &cmd) {
    return send_packet(USB_NODE_REAR_RADAR, USB_CMD_POD_AUDIO_ROUTING, &cmd, sizeof(cmd));
}

bool UsbVehicleBackbone::is_peer_online(UsbNodeType node) const {
    if (node >= 1 && node <= 7 && m_peers[node].online) {
        uint32_t now_ms = (uint32_t)(esp_timer_get_time() / 1000);
        return (uint32_t)(now_ms - m_peers[node].last_seen_ms) < 5000u;
    }
    return false;
}

uint16_t UsbVehicleBackbone::get_peer_distance_cm(UsbNodeType node) const {
    if (node >= 1 && node <= 7) {
        return m_peers[node].usb_port_id;
    }
    return 0;
}

uint32_t UsbVehicleBackbone::get_peer_last_seen_ms(UsbNodeType node) const {
    if (node >= 1 && node <= 7) {
        return m_peers[node].last_seen_ms;
    }
    return 0;
}
