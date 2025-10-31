/**
 * @file main.c
 * @brief Simple LED ON Example for ESP32-S3
 * 
 * This is a beginner-friendly example that simply turns ON an LED.
 * Perfect for students learning ESP32-S3 basics.
 * 
 * Hardware Setup:
 * - LED cathode connected to GPIO2
 * - LED anode connected to 10kΩ resistor
 * - 10kΩ resistor connected to 3.3V
 * - LED turns ON when GPIO2 is LOW
 * 
 * @author PGTechLabs GmbH
 * @date 2025
 */

#include <stdio.h>
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// Simple LED Configuration
#define LED_PIN   2          // GPIO pin for LED - Active Low
#define LED_PIN_1 42         // GPIO pin for second LED - Active High
/** 
 * @brief Main application
 */

 void delay_loop_ms(int time)
{
    volatile uint32_t i, j;

    for (j = 0; j < time; j++) {
        for (i = 0; i < 1200; i++) {
            __asm__ __volatile__("nop"); // Prevent compiler optimization
        }
    }
}
void app_main(void)
{
    printf("=== Simple LED Example ===\n");
    printf("ESP32-S3 Simple LED Control\n");
    printf("LED connected to GPIO%d\n", LED_PIN);
    printf("Starting.........\n\n");

    gpio_config_t config_struct = {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask = (1ULL << LED_PIN  | 1ULL << LED_PIN_1),
        .pull_down_en = 0,
        .pull_up_en = 0
    };
  gpio_config(&config_struct);
  
  while (1) {
        gpio_set_level(LED_PIN, 0); // LED ON active Low 
        printf("LED ON\n");
        delay_loop_ms(500);        

        gpio_set_level(LED_PIN, 1); // LED OFF active low
        printf("LED OFF\n");
        delay_loop_ms(500); 

        gpio_set_level(LED_PIN_1, 1); // LED ON active High 
        printf("LED ON\n");
        delay_loop_ms(500);        

        gpio_set_level(LED_PIN_1, 0); // LED OFF active High
        printf("LED OFF\n");
        delay_loop_ms(500);       
    }

}
