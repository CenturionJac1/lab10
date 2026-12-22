/**
 * Copyright (c) 2022 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"

#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "pico/cyw43_arch.h"

#include "hello_dormant_GPIO.c"
#include "hello_sleep_alarms.c"

#pragma GCC optimize ("O0")

#define GPIO_PIN 15

#define INTERRUPT_PIN  14

void blink() {

    bool LED_OUT = false;

    while (1) {

        LED_OUT = !LED_OUT;
        gpio_put(GPIO_PIN, LED_OUT);
        sleep_ms(3000);
    }
}


void busy() {
    while(1) {
        uint32_t k;
        for (int i = 0; i < 30) {
            uint32_t j = 0;
            j = ((~j >> i) + 1) * 27644437;
            k = j;
        }
    }
}

void blink_thread(void *params)
{
    while (true) {
        gpio_put(GPIO_PIN, 1);                 // LED on
        vTaskDelay(pdMS_TO_TICKS(500));

        gpio_put(GPIO_PIN, 0);                 // LED off
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void gpio_irq_handler(uint gpio, uint32_t events)
{
    if (gpio == INTERRUPT_PIN) {
        gpio_xor_mask(1u << GPIO_PIN);  // Toggle LED pin
    }
}

int main( void )
{
    stdio_init_all();
    
    gpio_init(GPIO_PIN);
    gpio_set_dir(GPIO_PIN, GPIO_OUT);
    
    gpio_init(INTERRUPT_PIN);
    gpio_set_dir(INTERRUPT_PIN, GPIO_IN);
    gpio_pull_down(INTERRUPT_PIN);

    // xTaskCreate( blink_thread, "Blink",256,NULL,1,NULL);

    // blink();
    // vTaskStartScheduler();
    // busy()

    // gpio_set_irq_enabled_with_callback(INTERRUPT_PIN, GPIO_IRQ_EDGE_RISE, true, &gpio_irq_handler );
    // while (true) {
    //     __wfi();  // Wait for interrupt
    // }

    // main_sleep();
    main_dormant();

    return 0;
}
