idf_component_register(SRCS "app.c" "gfx.c" "hw.c" "net.c" "miner.c" "mine.c" "cJSON.c"
                       INCLUDE_DIRS "."
                       REQUIRES esp_driver_i2c esp_driver_gpio esp_driver_rmt esp_driver_ledc esp_driver_tsens
                                esp_wifi esp_netif esp_event nvs_flash mbedtls esp_hal_security esp_timer heap lwip
                                fatfs sdmmc esp_driver_sdspi esp_driver_spi vfs)
# the hashing code is built for speed; the rest of the app stays small
set_source_files_properties(miner.c mine.c PROPERTIES COMPILE_OPTIONS "-O3")
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-misleading-indentation -Wno-format-truncation)
