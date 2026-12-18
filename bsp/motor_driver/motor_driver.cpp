#include "motor_driver.hpp"
#include "esp_log.h"
#include "driver/gpio.h"
#include "driver/mcpwm_prelude.h"
static const char *TAG="MOTOR_DRV";
motor_driver::motor_driver(gpio_num_t pin_a,gpio_num_t pin_b,gpio_num_t pin_c,gpio_num_t pin_en):_pin_a(pin_a),_pin_b(pin_b),_pin_c(pin_c),_pin_en(pin_en){}
void motor_driver::setDuty(float duty_a,float duty_b,float duty_c){
    if (duty_a<0)duty_a=0;
    if (duty_a>1)duty_a=1;
    if (duty_b<0)duty_b=0;
    if (duty_b>1)duty_b=1;
    if (duty_c<0)duty_c=0;
    if (duty_c>1)duty_c=1;
    uint32_t period_ticks=500;
    mcpwm_comparator_set_compare_value(_comparator[0],(uint32_t)(duty_a*period_ticks));
    mcpwm_comparator_set_compare_value(_comparator[1],(uint32_t)(duty_b*period_ticks));
    mcpwm_comparator_set_compare_value(_comparator[2],(uint32_t)(duty_c*period_ticks));
}
void motor_driver::enable(bool en){
    gpio_set_level(_pin_en,en?1:0);
}
motor_driver::~motor_driver(){}
bool motor_driver::init() {
    // ==========================================
    // 1. 先配置 EN 引脚（纯 GPIO 操作，最安全）
    // ==========================================
    gpio_reset_pin(_pin_en);
    gpio_set_direction(_pin_en, GPIO_MODE_OUTPUT);
    enable(false);

    // ==========================================
    // 2. 创建定时器 (MCPWM Timer)
    // ==========================================
    mcpwm_timer_config_t timer_config = {};
    timer_config.group_id = 0;
    timer_config.clk_src = MCPWM_TIMER_CLK_SRC_DEFAULT;
    timer_config.resolution_hz = 10000000; 
    timer_config.period_ticks = 500;       
    timer_config.count_mode = MCPWM_TIMER_COUNT_MODE_UP;
    timer_config.flags.allow_pd = 0; // 防止之前那个 back up 报错

    // 注意：这里是 mcpwm_new_timer，不是 enable
    if (mcpwm_new_timer(&timer_config, &_timer) != ESP_OK) {
        ESP_LOGE(TAG, "Timer create failed");
        return false;
    }

    // ==========================================
    // 3. 循环配置 Operator, Comparator, Generator
    // ==========================================
    gpio_num_t pins[3] = {_pin_a, _pin_b, _pin_c};
    for (int i = 0; i < 3; i++) {
        mcpwm_operator_config_t oper_config = {};
        oper_config.group_id = 0;
        if (mcpwm_new_operator(&oper_config, &_oper[i]) != ESP_OK) return false;
        
        mcpwm_operator_connect_timer(_oper[i], _timer);

        mcpwm_comparator_config_t comp_config = {};
        comp_config.flags.update_cmp_on_tez = true;
        if (mcpwm_new_comparator(_oper[i], &comp_config, &_comparator[i]) != ESP_OK) return false;

        mcpwm_generator_config_t gen_config = {};
        gen_config.gen_gpio_num = pins[i]; // 这里才会真正去占用你宏定义传进来的引脚
        if (mcpwm_new_generator(_oper[i], &gen_config, &_generator[i]) != ESP_OK) {
            ESP_LOGE(TAG, "Generator %d failed (GPIO conflict)", i);
            return false; // 如果这里报错，才是真冲突
        }
    if (mcpwm_new_generator(_oper[i], &gen_config, &_generator[i]) != ESP_OK) {
        return false;
    }
// 动作 1：当定时器从 0 开始向上计数时，把引脚拉高 (HIGH)
    mcpwm_generator_set_action_on_timer_event(_generator[i],MCPWM_GEN_TIMER_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, MCPWM_TIMER_EVENT_EMPTY, MCPWM_GEN_ACTION_HIGH));

    // 动作 2：当定时器计数值等于比较值 (Comparator) 时，把引脚拉低 (LOW)
    mcpwm_generator_set_action_on_compare_event(_generator[i],MCPWM_GEN_COMPARE_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, _comparator[i], MCPWM_GEN_ACTION_LOW));
// =========================================================

    mcpwm_comparator_set_compare_value(_comparator[i], 0);
            mcpwm_comparator_set_compare_value(_comparator[i], 0);
        }

    // ==========================================
    // 4. 使能并启动定时器 (极其关键，必须放在最后！)
    // ==========================================
    if (mcpwm_timer_enable(_timer) != ESP_OK) {
        ESP_LOGE(TAG, "Timer enable failed");
        return false;
    }
    
    mcpwm_timer_start_stop(_timer, MCPWM_TIMER_START_NO_STOP);

    ESP_LOGI(TAG, "Motor PWM Initialized at 20kHz");
    return true;
}