idf_component_register(
    SRCS
        "main.cpp"
        "radar_plausibility_tracker.cpp"
    INCLUDE_DIRS
        "."
    REQUIRES
        esp_timer
        driver
        esp_driver_gpio
        esp_driver_uart
        esp_wifi
        esp_event
        nvs_flash
        vehicle_backbone
    WHOLE_ARCHIVE
)

target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-missing-field-initializers -Wno-error=cpp)
