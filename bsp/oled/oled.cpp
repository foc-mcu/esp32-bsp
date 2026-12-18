#include "oled.hpp"
#include <string.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
oled::oled(int sclk,int mosi,int cs,int dc,int res):_sclk(sclk),_mosi(mosi),_cs(cs),_dc(dc),_res(res),_spi(nullptr){}
void oled::init(){
    gpio_config_t io_conf={};
    io_conf.pin_bit_mask=(1ULL<<_res)|(1ULL<<_dc);
    io_conf.mode=GPIO_MODE_OUTPUT;
    io_conf.pull_down_en=GPIO_PULLDOWN_DISABLE;
    io_conf.pull_up_en=GPIO_PULLUP_DISABLE;
    io_conf.intr_type=GPIO_INTR_DISABLE;
    gpio_config(&io_conf);
    gpio_set_level((gpio_num_t)_res,0);
    vTaskDelay(pdMS_TO_TICKS(20));
    gpio_set_level((gpio_num_t)_res,1);
    vTaskDelay(pdMS_TO_TICKS(20));
    spi_bus_config_t buscfg={};
    buscfg.mosi_io_num=_mosi;
    buscfg.miso_io_num=-1;
    buscfg.sclk_io_num=_sclk;
    buscfg.quadhd_io_num=-1;
    buscfg.quadwp_io_num=-1;
    spi_bus_initialize(SPI2_HOST,&buscfg,SPI_DMA_CH_AUTO);
    spi_device_interface_config_t dev={};
    dev.mode=0;
    dev.clock_speed_hz=10*1000*1000;
    dev.spics_io_num=_cs;
    dev.queue_size=7;
    spi_bus_add_device(SPI2_HOST,&dev,&_spi);
    write_cmd(0xAE);
    write_cmd(0x20);
    write_cmd(0x00);
    write_cmd(0xB0);
    write_cmd(0xC8);
    write_cmd(0x00);
    write_cmd(0x10);
    write_cmd(0x40);
    write_cmd(0x81);
    write_cmd(0xFF);
    write_cmd(0xA1);
    write_cmd(0xA6);
    write_cmd(0xA8);
    write_cmd(0x3F);
    write_cmd(0xA4);
    write_cmd(0xD3);
    write_cmd(0x00);
    write_cmd(0xD5);
    write_cmd(0xF0);
    write_cmd(0xD9);
    write_cmd(0x22);
    write_cmd(0xDA);
    write_cmd(0x12);
    write_cmd(0xDB);
    write_cmd(0x20);
    write_cmd(0x8D);
    write_cmd(0x14);
    write_cmd(0xAF);
    printf("oled init done.\n");
    for (uint8_t i = 0; i < 8; i++)
    {
        write_cmd(0xB0);
        write_cmd(0x00);
        write_cmd(0x10);
        for (uint8_t j = 0; j < 128; i++)
        {
            write_data(0x00);
        }
        
    }
    
}
void oled::write_cmd(uint8_t cmd){
    gpio_set_level((gpio_num_t)_dc,0);
    spi_transaction_t t_cmd={};
    t_cmd.length=8;
    t_cmd.tx_buffer=&cmd;
    spi_device_transmit(_spi,&t_cmd);

}
void oled::write_data(uint8_t data){
    gpio_set_level((gpio_num_t)_dc,1);
    spi_transaction_t t_data={};
    t_data.length=8;
    t_data.tx_buffer=&data;
    spi_device_transmit(_spi,&t_data);
}
void oled::show_status(uint16_t voltage_mv,int16_t temp_c){
    printf("%u mv,%d c\n",voltage_mv,temp_c);
}