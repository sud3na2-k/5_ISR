#include <stdio.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"

#define LED_GPIO    2
#define BUTTON_GPIO 4

static volatile int64_t led_start = 0;
static volatile int64_t press = 0;
static volatile bool waiting = false;

static void IRAM_ATTR button_isr_handler(void *arg)
{
    if (!waiting) return;
    press = esp_timer_get_time();
    waiting = false;
}

void app_main(void)
{
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);
    gpio_set_level(LED_GPIO, 0);

    gpio_set_direction(BUTTON_GPIO, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BUTTON_GPIO, GPIO_PULLUP_ONLY);
    gpio_set_intr_type(BUTTON_GPIO, GPIO_INTR_NEGEDGE);
    gpio_install_isr_service(0);
    gpio_isr_handler_add(BUTTON_GPIO, button_isr_handler, NULL);

    while (1) {
        
        vTaskDelay(pdMS_TO_TICKS(2000 + rand() % 3000));

        
        press = 0;
        led_start = esp_timer_get_time();
        waiting = true;
        gpio_set_level(LED_GPIO, 1);

        
        while (waiting) {
            vTaskDelay(pdMS_TO_TICKS(10));

            int64_t elapsed = esp_timer_get_time() - led_start;
            if (elapsed > 10000000) {  
                waiting = false;
                gpio_set_level(LED_GPIO, 0);
                printf("Te laat!\n");
                break;
            }
        }

        if (press != 0) {
            gpio_set_level(LED_GPIO, 0);
            int64_t reaction_ms = (press - led_start) / 1000;
            printf("Reactietijd: %lld ms\n", reaction_ms);
        }
    }
}