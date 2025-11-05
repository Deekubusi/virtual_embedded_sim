#ifndef LED_DRIVER_H
#define LED_DRIVER_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void led_init(int gpio_pin);
void led_on(void);
void led_off(void);
void led_blink(int times, int ms);
int  led_get_state(void);

#ifdef __cplusplus
}
#endif
#endif
