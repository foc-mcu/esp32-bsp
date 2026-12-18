#include "AS5600L.hpp"
#include "esp_log.h"
static const char *TAG="AS5600_DRV";
AS5600L::AS5600L(i2c_port_num_t port,gpio_num_t sda_io,gpio_num_t scl_io):_port(port),_sda_io(sda_io),_scl_io(scl_io),_bus_handle(nullptr),_dev_handle(nullptr){}
bool AS5600L::init(){
    i2c_master_bus_config_t bus_config={};
    bus_config.clk_source=I2C_CLK_SRC_DEFAULT;
    bus_config.i2c_port=_port;//改用动态读取更加灵活
    bus_config.sda_io_num=_sda_io;
    bus_config.scl_io_num=_scl_io;
    bus_config.glitch_ignore_cnt=7;//防御性
    bus_config.flags.enable_internal_pullup=true;//结构体内部定义结构体，少见
    if (i2c_new_master_bus(&bus_config,&_bus_handle)!=ESP_OK)
    {
        ESP_LOGE(TAG,"I2C Bus Init Failed");
        return false;
    }
    i2c_device_config_t dev_config={};
    dev_config.dev_addr_length=I2C_ADDR_BIT_LEN_7;
    dev_config.device_address=AS5600L_ADDR;
    dev_config.scl_speed_hz=400000;
    if (i2c_master_bus_add_device(_bus_handle,&dev_config,&_dev_handle)!=ESP_OK)
    {
        ESP_LOGE(TAG,"Add AS5600 Device Failed");
        return false;
    }
    ESP_LOGI(TAG,"AS5600 Initialized Successfully");
    return true;
}
uint16_t AS5600L::readRawAngle(){
    uint8_t reg=REG_RAW_ANGLE_H;
    uint8_t data[2]={0};
    if (i2c_master_transmit_receive(_dev_handle,&reg,1,data,2,100)==ESP_OK)
    {
        return ((data[0]&0x0F)<<8)|data[1];
    }
    return 0xFFFF;
}
float AS5600L::readAngleDegrees(){
    uint16_t raw=readRawAngle();
    if (raw==0xFFFF) return -1.0f;
    return (raw*360.0f)/RESOLUTION;
}
AS5600L::~AS5600L(){
    if (_dev_handle) i2c_master_bus_rm_device(_dev_handle);
    if (_bus_handle) i2c_del_master_bus(_bus_handle);
}