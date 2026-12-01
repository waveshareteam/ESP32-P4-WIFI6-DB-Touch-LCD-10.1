idf_component_register(SRCS "uart_echo_example_main.c"
                    PRIV_REQUIRES esp_board_manager esp_driver_uart
                    INCLUDE_DIRS ".")
