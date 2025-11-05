#ifndef VIRTUAL_HW_H
#define VIRTUAL_HW_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>

void vh_gpio_set(int pin, int value);
int  vh_gpio_get(int pin);
void vh_uart_send(const char *data);
void vh_uart_receive_push(const char *data);
int  vh_uart_read_char(void);
void vh_timer_ms(int ms);
void vh_reset(void);

#ifdef __cplusplus
}
#endif

#endif
