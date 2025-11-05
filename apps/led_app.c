#include <stdio.h>
#include "../drivers/led_driver.h"
#include "../simulator/virtual_hw.h"

int main(void) {
    vh_reset();
    led_init(13);
    printf("[APP] Starting LED blink test\n");
    led_blink(3, 50);
    int s = led_get_state();
    printf("[APP] Final LED state = %d\n", s);
    if (s == 0) {
        printf("[APP] TEST PASS\n");
        return 0;
    } else {
        printf("[APP] TEST FAIL\n");
        return 2;
    }
}
