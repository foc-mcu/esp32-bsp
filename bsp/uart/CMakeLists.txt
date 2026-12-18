idf_component_register(SRCS "uart.cpp"
                       INCLUDE_DIRS "."
                       REQUIRES protocol esp_driver_gpio esp_driver_uart)