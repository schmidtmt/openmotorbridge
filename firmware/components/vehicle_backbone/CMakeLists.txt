set(backbone_reqs
    esp_timer
    driver
    esp_driver_gpio
    esp_driver_usb_serial_jtag
)
set(backbone_priv_reqs)

idf_build_get_property(proj_dir PROJECT_DIR)
set(omb_use_usb_host OFF)
set(omb_use_s31_tinyusb OFF)
if(proj_dir MATCHES "main_controller$")
    list(APPEND backbone_priv_reqs espressif__usb)
    set(omb_use_usb_host ON)
elseif(proj_dir MATCHES "front_node$")
    list(APPEND backbone_priv_reqs espressif__esp_tinyusb)
    set(omb_use_s31_tinyusb ON)
endif()

idf_component_register(
    SRCS
        "src/vehicle_backbone.cpp"
    INCLUDE_DIRS
        "include"
    REQUIRES
        ${backbone_reqs}
    PRIV_REQUIRES
        ${backbone_priv_reqs}
)

if(omb_use_usb_host)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE OMB_ENABLE_USB_OTG_HOST=1)
endif()
if(omb_use_s31_tinyusb)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE OMB_ENABLE_S31_TINYUSB_CDC=1)
endif()
