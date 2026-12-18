idf_component_register(
                    SRCS "motor_driver.cpp"
                    REQUIRES esp_driver_mcpwm esp_driver_gpio
                    INCLUDE_DIRS ".")