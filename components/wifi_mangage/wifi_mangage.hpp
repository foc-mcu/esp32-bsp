#pragma once
#include <stdint.h>
class wifi_mangage
{
private:
    const char* ssid_;
    const char* password_;
    uint16_t port_;
    int server_sock_;
    int client_sock_;
    void startTcpServer();
public:
    wifi_mangage(const char*ssid,const char*password,uint16_t port);
    ~wifi_mangage();
    void waitForClient();
    int receiveData(uint8_t* buffer,int max_len);
    void init();
    int sendData(const uint8_t* data,int len);
};

