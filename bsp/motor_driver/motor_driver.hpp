#pragma once
#include "driver/mcpwm_prelude.h"
#include "driver/gpio.h"
class motor_driver
{
protected:
gpio_num_t _pin_a,_pin_b,_pin_c,_pin_en;
mcpwm_timer_handle_t _timer;
mcpwm_oper_handle_t _oper[3];
mcpwm_cmpr_handle_t _comparator[3];
mcpwm_gen_handle_t _generator[3];
public:
    motor_driver(gpio_num_t pin_a,gpio_num_t pin_b,gpio_num_t pin_c,gpio_num_t pin_en);
    ~motor_driver();
    bool init();
    void setDuty(float duty_a,float duty_b,float duty_c);
    void enable(bool en);
};


