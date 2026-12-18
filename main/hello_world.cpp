#include "motor_driver.hpp"
#include <cstdio>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include <cmath>
#include "sdkconfig.h"
extern "C" void app_main(){
    printf("初始化电机\n");
    motor_driver drv(GPIO_NUM_13,GPIO_NUM_18,GPIO_NUM_17,GPIO_NUM_27);
    if (!drv.init())
    {
        printf("初始化失败\n");
        return;
    }
    printf("成功\n");
    drv.enable(true);
    printf("已拉高使能引脚\n");
    drv.setDuty(0.3f,0.0f,0.0f);
    float angle = 0.0f;      
    float speed = 0.1f;      // 虚拟旋转速度
    float v_amp = 0.1f;      // 电压幅值 (10% 占空比，防烧)

    while (1) {
        float duty_a = 0.5f + v_amp * sinf(angle);
        float duty_b = 0.5f + v_amp * sinf(angle - 2.0944f);
        float duty_c = 0.5f + v_amp * sinf(angle + 2.0944f);

        drv.setDuty(duty_a, duty_b, duty_c);

        angle += speed;
        if (angle > 6.28318f) angle -= 6.28318f;

        vTaskDelay(pdMS_TO_TICKS(10)); 
    }
    
}