idf_component_register(SRCS "rs485_example.c"
                    PRIV_REQUIRES esp_board_manager esp_driver_uart
                    INCLUDE_DIRS ".")
