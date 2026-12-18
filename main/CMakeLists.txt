idf_component_register(SRCS "hello_world.cpp"
                    INCLUDE_DIRS "."
                    REQUIRES led oled uart protocol wifi_mangage AS5600L motor_driver)