// ESP-NOW sender

#include "nvs_flash.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "esp_wifi.h"
#include "esp_now.h"
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// Replace with the MAC address your receiver prints at startup
const uint8_t RXR_MAC[6] = {0xE4,0x65,0xB8,0x00,0x00,0x00};
#define MAC_LEN 6       // 6 Bytes :> 48 Bits

void on_sent(const esp_now_send_info_t * tx_info, esp_now_send_status_t status_code){
    if(status_code == ESP_NOW_SEND_SUCCESS){
        printf("ESP_NOW SEND SUCCESS!\n");
    }
    else{
        printf("ESP_NOW SEND FAILED!\n");
    }
    return;
}

void app_main(void)
{
    // Flash storage settings enabled for WiFi configs storage 
    nvs_flash_init();

    //Create network interface layer
    esp_netif_init();

    // Init the WiFi Event loop
    esp_event_loop_create_default();
    
    // Initialising the Wifi driver
    wifi_init_config_t wifi_cfg = WIFI_INIT_CONFIG_DEFAULT();

    // Initialise the Wifi driver
    esp_wifi_init(&wifi_cfg);

    esp_wifi_set_mode(WIFI_MODE_STA);

    // Start wifi
    esp_wifi_start();

    // Lock the channel to One Frequency
    esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);

    // Register ESPNOW
    esp_now_init();

    esp_now_peer_info_t reciever = {0};

    // Filling the receiver details
    reciever.channel = 1;
    reciever.encrypt = false;
    reciever.ifidx = WIFI_IF_STA;
    memcpy(reciever.peer_addr, RXR_MAC, MAC_LEN);  

    // Add a Peer
    esp_now_add_peer(&reciever);

    esp_now_register_send_cb(on_sent);

    esp_now_send(RXR_MAC, (uint8_t *)"Hello\n", strlen("Hello\n"));
    vTaskDelay(pdMS_TO_TICKS(2000));

    uint16_t packet_cnt = 0;
    char char_buf[50];

    while(1){
        packet_cnt += 1;
        int dlen = snprintf(char_buf, (sizeof(char_buf)), "%d", packet_cnt);
        esp_now_send(RXR_MAC, (uint8_t*)char_buf, dlen);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
