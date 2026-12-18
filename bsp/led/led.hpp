#pragma once
#include "driver/gpio.h"
class led
{
private:
    gpio_num_t pin;
public:
    led(gpio_num_t pin): pin(pin){}
    void init();
    void toggle();
    void set(bool level);
};




