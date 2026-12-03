idf_component_register(
    SRCS
        "main.cpp"
    INCLUDE_DIRS
        "."
    REQUIRES
        esp_driver_sdio
        esp_driver_gpio
        esp_wifi
        esp_event
        nvs_flash
        esp_timer
        c5_sdio_link
    WHOLE_ARCHIVE
)

target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-missing-field-initializers -Wno-error=cpp)
