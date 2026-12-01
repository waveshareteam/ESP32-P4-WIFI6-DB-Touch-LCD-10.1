idf_component_register(SRCS "main.c" "app_video.c"
                       PRIV_INCLUDE_DIRS "."
                       PRIV_REQUIRES esp_board_manager esp_lvgl_adapter esp_driver_ppa esp_mm esp_timer)
