#pragma once
#include "freertos/FreeRTOS.h"
#include "frame_parser.hpp"
#include "driver/gpio.h"
#include "driver/uart.h"
#include "freertos/queue.h"
#define UART_PORT_NUM UART_NUM_2
#define UART_TX_PIN GPIO_NUM_17
#define UART_RX_PIN GPIO_NUM_16
#define UART_BAUD_RATE 115200
#define UART_RX_BUF_SIZE 1024
#define UART_TX_BUF_SIZE 0
#define UART_EVENT_QUEUE 16  //队列长度，不是优先级
class UartRx
{
private:
    QueueHandle_t event_queue_;
    FrameParser parser;
public:
    UartRx();
    bool begin();
    bool read_frame(FrameData* out,uint32_t timeout_ms=0);
};

