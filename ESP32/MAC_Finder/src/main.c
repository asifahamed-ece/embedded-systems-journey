/*
 * ESP32 MAC address finder
 * Framework: ESP-IDF via PlatformIO
 *
 * Goal: print the chip's MAC addresses on the serial monitor.
 * Docs: https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/system/misc_system_api.html#mac-address
 */

/* ================================================================
 * 1. INCLUDES
 * ================================================================ */
#include <stdint.h>  // uint8_t
#include <stdio.h>   // printf
#include "esp_err.h" // esp_err_t, ESP_OK, esp_err_to_name
#include "esp_mac.h" // esp_read_mac, esp_mac_type_t

/* ================================================================
 * 2. HELPER
 * ================================================================ */

/* Read one MAC address and print its type and value (AA:BB:CC:DD:EE:FF) */
static void print_mac(const char *name, esp_mac_type_t type)
{
    // 6-byte buffer for the MAC address
    uint8_t mac[6] = {0};

    // Read the MAC for this interface into the buffer
    esp_err_t init_mac = esp_read_mac(mac, type);

    // Stop if the read failed
    if (init_mac != ESP_OK)
    {
        printf("MAC Read Failed!, Code:%s\n", (esp_err_to_name(init_mac)));
        return;
    }
    else
    {
        printf("MAC Read Successful!, Code: %s\n", (esp_err_to_name(init_mac)));
    }

    // Print the bytes as hex, separated by colons
    printf("MAC Type : %s\n", name);
    printf("MAC Address: ");
    for (int i = 0; i < 6; i++)
    {
        printf("%02X", mac[i]);
        printf((i < 5) ? ":" : "");
    }
    printf("\n");
}

/* ================================================================
 * 3. MAIN
 * ================================================================ */
void app_main(void)
{
    // Print each interface: base +0 (STA), +1 (AP), +2 (BT), +3 (ETH)
    print_mac("Wi-Fi STA", ESP_MAC_WIFI_STA);
    print_mac("BASE", ESP_MAC_BASE);
    print_mac("WiFi Soft_AP", ESP_MAC_WIFI_SOFTAP);
    print_mac("Bluetooth", ESP_MAC_BT);
    print_mac("Ethernet", ESP_MAC_ETH);
}

// MAC Address for the ESP32 Wroom DevKit : E4:65:B8:XX:XX:XX
// MAC Address for EdgeHax ESP32 S3 Pro   : 94:A9:90:XX:XX:XX
