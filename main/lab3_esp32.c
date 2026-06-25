/*
ESP32 Port of ECE 231 Lab 3
Saksham Verma
Personal Project
Description: Program configures two push buttons on ESP32 GPIOs 4 and 5 as inputs, 
and a mini speaker on GPIO 18 using the LEDC PWM peripheral. It infinitely polls the buttons. 
Pressing button 0 plays a 100 Hz sound at 60% duty cycle for 5 seconds. 
Pressing button 1 plays a 1000 Hz sound at 70% duty cycle for 5 seconds.
*/

#include <stdio.h>
#include "sdkconfig.h" // Crucial for VS Code ESP-IDF IntelliSense
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/ledc.h"

// Hardware Pin Definitions
#define BTN0_GPIO 4
#define BTN1_GPIO 5
#define PWM_GPIO 18

// PWM Configuration Constants
#define LEDC_TIMER              LEDC_TIMER_0
#define LEDC_MODE               LEDC_LOW_SPEED_MODE
#define LEDC_CHANNEL            LEDC_CHANNEL_0
#define LEDC_DUTY_RES           LEDC_TIMER_8_BIT // Duty cycle resolution lowered to 8-bit (0-255) to support 1000Hz

// Duty Cycle calculations for 8-bit resolution
// 255 * 0.60 = 153
#define DUTY_60_PERCENT         153
// 255 * 0.70 = 178
#define DUTY_70_PERCENT         178

void configure_gpio_input(int gpio_num) {
    gpio_config_t io_conf = {};
    io_conf.intr_type = GPIO_INTR_DISABLE;        // Disable interrupt (we are polling)
    io_conf.mode = GPIO_MODE_INPUT;               // Set as Input
    io_conf.pin_bit_mask = (1ULL << gpio_num);    // Select the pin
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE; // Disable pull-down
    io_conf.pull_up_en = GPIO_PULLUP_ENABLE;      // Enable internal pull-up resistor
    gpio_config(&io_conf);
}

void configure_pwm(void) {
    // 1. Configure the LEDC Timer
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_MODE,
        .timer_num        = LEDC_TIMER,
        .duty_resolution  = LEDC_DUTY_RES,
        .freq_hz          = 100,  // Set default frequency to 100 Hz
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ledc_timer_config(&ledc_timer);

    // 2. Configure the LEDC Channel
    ledc_channel_config_t ledc_channel = {
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_CHANNEL,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = PWM_GPIO,
        .duty           = 0,      // Start with 0% duty cycle (Off)
        .hpoint         = 0
    };
    ledc_channel_config(&ledc_channel);
}

void play_pwm(uint32_t freq, uint32_t duty) {
    // Set frequency
    ledc_set_freq(LEDC_MODE, LEDC_TIMER, freq);
    // Set duty cycle
    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, duty);
    // Update the channel to apply changes
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL);
}

void stop_pwm(void) {
    // Set duty cycle to 0 to stop output
    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 0);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL);
}

void app_main(void) {
    printf("Configuring ESP32 pins...\n");
    
    // Configure buttons and PWM
    configure_gpio_input(BTN0_GPIO);
    configure_gpio_input(BTN1_GPIO);
    configure_pwm();

    printf("Starting polling loop...\n");

    // Infinite loop checking button states (Polling)
    while (1) {
        // Read Button 0 (Active Low due to internal pull-up)
        if (gpio_get_level(BTN0_GPIO) == 0) {
            printf("Button 0 (GPIO %d) pressed. Playing 100Hz 60%% DC for 5s.\n", BTN0_GPIO);
            
            play_pwm(100, DUTY_60_PERCENT);
            // Delay for 5 seconds using FreeRTOS ticks
            vTaskDelay(5000 / portTICK_PERIOD_MS); 
            
            stop_pwm();
            printf("Playback finished.\n");
        }
        // Read Button 1 (Active Low due to internal pull-up)
        else if (gpio_get_level(BTN1_GPIO) == 0) {
            printf("Button 1 (GPIO %d) pressed. Playing 1000Hz 70%% DC for 5s.\n", BTN1_GPIO);
            
            play_pwm(1000, DUTY_70_PERCENT);
            // Delay for 5 seconds using FreeRTOS ticks
            vTaskDelay(5000 / portTICK_PERIOD_MS); 
            
            stop_pwm();
            printf("Playback finished.\n");
        }
        
        // Small delay to prevent the polling task from triggering the FreeRTOS watchdog timer
        vTaskDelay(50 / portTICK_PERIOD_MS); 
    }
}