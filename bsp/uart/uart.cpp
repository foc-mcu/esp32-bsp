#include "uart.hpp"
UartRx::UartRx():event_queue_(nullptr){};
bool UartRx::begin(){
    uart_config_t cfg={};
    cfg.baud_rate=UART_BAUD_RATE;
    cfg.data_bits=UART_DATA_8_BITS;
    cfg.flow_ctrl=UART_HW_FLOWCTRL_DISABLE;
    cfg.parity=UART_PARITY_DISABLE;
    cfg.source_clk=UART_SCLK_DEFAULT;
    cfg.stop_bits=UART_STOP_BITS_1;
    if (uart_param_config(UART_PORT_NUM,&cfg)!=ESP_OK)
    {
        return false;
    }
    if (uart_set_pin(UART_PORT_NUM,UART_TX_PIN,UART_RX_PIN,UART_PIN_NO_CHANGE,UART_PIN_NO_CHANGE)!=ESP_OK)
    {
        return false;
    }
    if (uart_driver_install(UART_PORT_NUM,UART_RX_BUF_SIZE,UART_TX_BUF_SIZE,UART_EVENT_QUEUE,&event_queue_,0)!=ESP_OK)
    {
        return false;
    }
    return true;
}
bool UartRx::read_frame(FrameData* out,uint32_t timeout_ms){
    uart_event_t evt;
    TickType_t ticks=(timeout_ms==0)?0:pdMS_TO_TICKS(timeout_ms);
    if (xQueueReceive(event_queue_,&evt,ticks)!=pdTRUE)
    {
        return false;
    }
    if (evt.type==UART_DATA)
    {
        uint8_t buf[128];
        int len=uart_read_bytes(UART_PORT_NUM,buf,sizeof(buf),0);
        if (len>0)
        {
            size_t n=parser.feed(buf,(size_t)len,out,1);
            return n>0;
        }
        
    }
    else if (evt.type==UART_FIFO_OVF||evt.type==UART_BUFFER_FULL)
    {
        uart_flush_input(UART_PORT_NUM);
        xQueueReset(event_queue_);
        parser.reset();
    }
    else if (evt.type==UART_PARITY_ERR||evt.type==UART_FRAME_ERR)
    {
        parser.reset();
    }
    return false;


}