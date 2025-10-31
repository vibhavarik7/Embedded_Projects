/**
 * @file main.c
 * @brief Simple Button Press Detection for ESP32-S3
 * 
 * This is a beginner-friendly example that detects button presses.
 * Perfect for students learning ESP32-S3 input basics.
 * 
 * Hardware Setup:
 * - Button one terminal connected to GPIO1
 * - Button other terminal connected to GND
 * - 10kΩ resistor connected between GPIO1 and 3.3V (external pull-up)
 * - Button press pulls GPIO1 to GND
 * 
 * @author PGTechLabs GmbH
 * @date 2025
 */

#include <stdio.h>
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// Simple Button Configuration
#define BUTTON_PIN    1           // GPIO pin for button
#define LED_PIN 2


/**
 * @brief Main application
 */
void app_main(void)
{
    printf("=== Simple Button Example ===\n");
    printf("ESP32-S3 Button Press Detection\n");
    printf("Button connected to GPIO%d\n", BUTTON_PIN);
    printf("Starting...\n\n");

    gpio_config_t config_button = {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_INPUT,
        .pin_bit_mask = ( 1ULL << BUTTON_PIN ),
        .pull_down_en = 0,
        .pull_up_en = 0
    };
    gpio_config(&config_button);
     gpio_config_t config_led = {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask = ( 1ULL << LED_PIN ),
        .pull_down_en = 0,
        .pull_up_en = 0
    };
  gpio_config(&config_led);

int prevStatus = 0;

while(1) {
  
    int getStatus = gpio_get_level(BUTTON_PIN); 

    if (getStatus == 1 && prevStatus == 0) {
      gpio_set_level(LED_PIN, 1);
      printf("Button is pressed, value -> %d\n LED ON \n", getStatus);
        
    }
    else if (getStatus == 0 && prevStatus == 1) {
      gpio_set_level(LED_PIN, 0);
      printf("Button is not pressed, value -> %d\n LED OFF\n", getStatus);
        
    }
    prevStatus = getStatus;
    for(volatile int i=0; i < 65000; i++); // debouncing
  }
}
