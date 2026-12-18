#pragma once
#include "driver/i2c_master.h"
#include "esp_err.h"
#include <cstdint>
class AS5600L
{
protected:
i2c_port_num_t _port;
gpio_num_t _sda_io;
gpio_num_t _scl_io;
i2c_master_bus_handle_t _bus_handle;
i2c_master_dev_handle_t _dev_handle;
static constexpr uint8_t AS5600L_ADDR=0x36;
static constexpr uint8_t REG_RAW_ANGLE_H=0x0C;
static constexpr float RESOLUTION=4096.0f;
public:
    AS5600L(i2c_port_num_t port,gpio_num_t sda_io,gpio_num_t scl_io);
    ~AS5600L();
    bool init();
    uint16_t readRawAngle();
    float readAngleDegrees();
};

