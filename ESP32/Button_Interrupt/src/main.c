// Button interrupt: GPIO 17 to GND, internal pull-up
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"  // To use the Freertos functions : vTaskDelay()
#include "freertos/task.h"
#include "esp_attr.h"   // to use IRAM_ATTR (Put the Func in Fast Internal RAM)
#include "esp_timer.h"

#define BTN 17U
#define LED 42U
#define HIGH 1
#define LOW 0
#define DEBOUNCE_US 50000

static volatile uint32_t press_cnt = 0;
static uint64_t last_edge = 0;

static void IRAM_ATTR btn_handler(void *args){
    uint64_t now = esp_timer_get_time();
    if(gpio_get_level(BTN) == LOW){
        gpio_set_level(LED, HIGH);
        if (now - last_edge > DEBOUNCE_US){
            press_cnt++;
        }
    }
    else{
        gpio_set_level(LED, LOW);
    }
    last_edge = now;
}

void app_main(void)
{   // Button init
    gpio_set_direction(BTN, GPIO_MODE_INPUT);
    gpio_pullup_en(BTN);
    gpio_set_intr_type(BTN, GPIO_INTR_ANYEDGE);
    gpio_install_isr_service(0);
    gpio_isr_handler_add(BTN, btn_handler, NULL);

    // LED Init
    gpio_set_direction(LED, GPIO_MODE_OUTPUT);
    printf("LED & BTN Ready!\n\n");

    uint32_t last_cnt = 0;  // Last count we printed
    while(1){
        // Print only when the interrupt has changed the count
        if(press_cnt != last_cnt){
            last_cnt = press_cnt;
            printf("BTN PRESSED! Count: %lu\n", last_cnt);
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
