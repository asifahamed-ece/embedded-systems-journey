// ESP-NOW receiver

#include "nvs_flash.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "esp_wifi.h"
#include "esp_now.h"
#include "esp_mac.h"
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


void on_recv(const esp_now_recv_info_t * rx_info, const uint8_t *msg, int len){
    printf("From " MACSTR "\n", MAC2STR(rx_info->src_addr));
    printf("%.*s\n", len, (uint8_t *)msg);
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

    esp_now_register_recv_cb(on_recv);

    uint8_t my_mac[6];
    esp_wifi_get_mac(WIFI_IF_STA, my_mac);
    
    printf("Receiver MAC : " MACSTR "\n", MAC2STR(my_mac));
    printf("Receiver is ready to receive messages\n");
}
