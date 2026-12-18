#pragma once
#include <stdint.h>
#include "driver/spi_master.h"
#include "driver/gpio.h"
class oled
{
private:
   int _sclk,_mosi,_cs,_dc,_res;
    spi_device_handle_t _spi;
    void draw_string(uint8_t x,uint8_t y,const char* str);
public:
    oled(int sclk,int mosi,int cs,int dc,int res);
    void init();
    void show_status(uint16_t voltage_mv,int16_t temp_c);
    void write_cmd(uint8_t cmd);
    void write_data(uint8_t data);
};
 