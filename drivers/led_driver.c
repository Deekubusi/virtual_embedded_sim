#include "led_driver.h"
#include "../simulator/virtual_hw.h"
#include <stdio.h>

static int led_pin = -1;
static int led_state = 0;

void led_init(int gpio_pin) {
    led_pin = gpio_pin;
    vh_gpio_set(led_pin, 0);
    led_state = 0;
}

void led_on(void) {
    if (led_pin < 0) return;
    vh_gpio_set(led_pin, 1);
    led_state = 1;
    printf("[DRV] LED on (pin %d)\n", led_pin);
}

void led_off(void) {
    if (led_pin < 0) return;
    vh_gpio_set(led_pin, 0);
    led_state = 0;
    printf("[DRV] LED off (pin %d)\n", led_pin);
}

void led_blink(int times, int ms) {
    for (int i=0;i<times;i++) {
        led_on();
        vh_timer_ms(ms);
        led_off();
        vh_timer_ms(ms);
    }
}

int led_get_state(void) {
    return led_state;
}
