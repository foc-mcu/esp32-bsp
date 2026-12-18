#include "wifi_mangage.hpp"
#include <stdio.h>
#include "esp_log.h"
#include "nvs_flash.h"
#include "esp_wifi.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "lwip/sockets.h"
static const char*TAG="WIFI_MGR";
wifi_mangage::wifi_mangage(const char*ssid,const char*password,uint16_t port):ssid_(ssid),password_(password),port_(port),server_sock_(-1),client_sock_(-1){}
wifi_mangage::~wifi_mangage(){
    if (client_sock_>=0) close(client_sock_);
    if(server_sock_>=0) close(server_sock_);
}
void wifi_mangage::init(){
    esp_err_t ret=nvs_flash_init();
    if (ret==ESP_ERR_NVS_NO_FREE_PAGES||ret==ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret=nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_ap();
    wifi_init_config_t cfg=WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    wifi_config_t wifi_config={};
    strcpy((char*)wifi_config.ap.ssid,ssid_);
    wifi_config.ap.ssid_len=strlen(ssid_);
    strcpy((char*)wifi_config.ap.password,password_);
    wifi_config.ap.max_connection=2;
    wifi_config.ap.authmode=WIFI_AUTH_WPA2_PSK;
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP,&wifi_config));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_LOGI(TAG,"wifi已开启：%s，密码：%s",ssid_,password_);
    startTcpServer();
}
void wifi_mangage::startTcpServer(){
    server_sock_=socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr_in ser_addr={};
    ser_addr.sin_family=AF_INET;
    ser_addr.sin_addr.s_addr=htonl(INADDR_ANY);
    ser_addr.sin_port=htons(port_);
    bind(server_sock_,(struct sockaddr*)&ser_addr,sizeof(ser_addr));
    listen(server_sock_,1);
    ESP_LOGI(TAG,"TCP 监听端口：%d",port_);
}
void wifi_mangage::waitForClient(){
    if (client_sock_<0)
    {
        struct sockaddr_in client_addr;
        socklen_t addr_len=sizeof(client_addr);
        client_sock_=accept(server_sock_,(struct sockaddr*)&client_addr,&addr_len);
        if (client_sock_>=0)
        {
            ESP_LOGI(TAG,"上位机已连接");
        }
        
    }
    
}
int wifi_mangage::receiveData(uint8_t* buffer,int max_len){
    if (client_sock_<0)
    {
        return  -1;
    }
    return recv(client_sock_,buffer,max_len,0);
}
int wifi_mangage::sendData(const uint8_t* data,int len){
    if(client_sock_<0)return -1;
    return send(client_sock_,data,len,0);
}