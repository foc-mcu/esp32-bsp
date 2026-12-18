#include "led.hpp"
void led::init(){
    gpio_config_t io_conf={};
    io_conf.pin_bit_mask=(1ULL<<pin);
    io_conf.mode=GPIO_MODE_OUTPUT;
    io_conf.pull_up_en=GPIO_PULLUP_DISABLE;
    io_conf.pull_down_en=GPIO_PULLDOWN_DISABLE;
    io_conf.intr_type=GPIO_INTR_DISABLE;
    gpio_config(&io_conf);
}
void led::toggle(){
    gpio_set_level(pin,!gpio_get_level(pin));
}
void led::set(bool level){
    gpio_set_level(pin,level ? 1:0);

}