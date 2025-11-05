#include "virtual_hw.h"
#include <map>
#include <queue>
#include <string>
#include <cstdio>
#include <cstring>

static std::map<int,int> gpio_state;
static std::queue<char> uart_rx;

extern "C" {

void vh_gpio_set(int pin, int value) {
    gpio_state[pin] = (value?1:0);
    std::printf("[VHW] GPIO %d = %d\n", pin, gpio_state[pin]);
}

int vh_gpio_get(int pin) {
    int v = 0;
    auto it = gpio_state.find(pin);
    if (it!=gpio_state.end()) v = it->second;
    std::printf("[VHW] GPIO %d read -> %d\n", pin, v);
    return v;
}

void vh_uart_send(const char *data) {
    if (!data) return;
    std::printf("[VHW] UART TX: %s\n", data);
}

void vh_uart_receive_push(const char *data) {
    if (!data) return;
    for (size_t i=0;i<strlen(data);++i) uart_rx.push(data[i]);
    std::printf("[VHW] UART RX pushed: %s\n", data);
}

int vh_uart_read_char(void) {
    if (uart_rx.empty()) return -1;
    char c = uart_rx.front(); uart_rx.pop();
    std::printf("[VHW] UART RX read: %c\n", c);
    return (int)(unsigned char)c;
}

void vh_timer_ms(int ms) {
    std::printf("[VHW] TIMER wait %d ms\n", ms);
}

void vh_reset(void) {
    gpio_state.clear();
    while (!uart_rx.empty()) uart_rx.pop();
    std::printf("[VHW] RESET simulator state\n");
}

}
