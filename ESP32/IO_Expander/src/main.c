// PI4IOE5V9535 I/O expander over I2C
// Finds the expander on the bus, then runs a light pattern on its LEDs

#include "driver/i2c_master.h"
#include "esp_err.h"
#include <stdio.h>
#include <stdbool.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define SDA_PIN 21
#define SCL_PIN 22

#define ADDR_FIRST 0x20
#define ADDR_LAST  0x27
#define PROBE_TIMEOUT_MS 50
#define I2C_PORT_0 0
#define DEVICE_ADDR 0x22U
#define LED_COUNT 10
#define STEP_MS 100

static i2c_master_dev_handle_t expander_handler = NULL;

// One bit per expander pin, 1 = LED off. Remembers the LEDs between writes.
static uint16_t led_state = 0xFFFF;

// Turn one LED on or off (number: 1 to LED_COUNT), leaving the others alone
static void set_led(int number, bool on)
{
    if(number < 1 || number > LED_COUNT){
        return;
    }

    int bit = number - 1;

    if(on){
        led_state &= ~(1 << bit);   // LEDs are active-low: 0 = on
    } else {
        led_state |= (1 << bit);
    }

    // Register 0x02, then port 0 (low byte) and port 1 (high byte)
    uint8_t data[] = {0x02, led_state & 0xFF, led_state >> 8};
    ESP_ERROR_CHECK(i2c_master_transmit(expander_handler, data, sizeof(data), 100));
}

// One light runs from the first LED to the last and back
static void chase_pattern(void)
{
    for(int n = 1; n <= LED_COUNT; n++){
        set_led(n, true);
        vTaskDelay(pdMS_TO_TICKS(STEP_MS));
        set_led(n, false);
    }

    for(int n = LED_COUNT - 1; n > 1; n--){
        set_led(n, true);
        vTaskDelay(pdMS_TO_TICKS(STEP_MS));
        set_led(n, false);
    }
}

void app_main(void)
{
    // Bus settings
    i2c_master_bus_config_t bus_config = { 
        .i2c_port = I2C_PORT_0,
        .sda_io_num = SDA_PIN, 
        .scl_io_num = SCL_PIN,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true
        };

    // Create the bus
    i2c_master_bus_handle_t bus_handler = NULL;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, & bus_handler));
    
    // Scan the expander's 8 possible addresses

        uint32_t ack_counter = 0;

        for(int ADDR=ADDR_FIRST; ADDR<= ADDR_LAST; ADDR++){
            esp_err_t error = i2c_master_probe(bus_handler, ADDR, PROBE_TIMEOUT_MS);
            
            if(error == ESP_OK){
                printf("ACK Received : 0x%02X\n", ADDR);
                ack_counter++;
            }
        }

    // Nothing answered
        printf("%s", (ack_counter == 0) ? "None in the Bus!\n" : "");

    // Add the expander to the bus

    i2c_device_config_t io_expander = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = DEVICE_ADDR,
        .scl_speed_hz = 100000,
        .scl_wait_us = 0
    };

    esp_err_t err_expander = i2c_master_bus_add_device(bus_handler, &io_expander, &expander_handler);

    if(err_expander != ESP_OK){
        printf("Error Adding Device : %s\n", esp_err_to_name(err_expander));
        return;
    }

    // All LEDs off: 0xFF to output registers 0x02 and 0x03

    uint8_t arr[] = { 0x02, 0xFF, 0xFF};
    ESP_ERROR_CHECK(i2c_master_transmit(expander_handler, arr, sizeof(arr), 100));

    // All pins outputs: 0x00 to configuration registers 0x06 and 0x07
    uint8_t all_outputs[] = {0x06, 0x00, 0x00};
    ESP_ERROR_CHECK(i2c_master_transmit(expander_handler, all_outputs, sizeof(all_outputs), 100));


    // Run the pattern forever
    while(1){
        chase_pattern();
    }
}
