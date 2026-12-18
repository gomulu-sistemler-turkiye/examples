/* Target-side usage: toggle an LED every 500 ms, safe across the 49.7-day wrap. */
#include "tick_timer.h"

uint32_t board_millis(void);    /* HAL_GetTick() on STM32, millis() on Arduino */
void led_toggle(void);

void blink_task(void)           /* call from the main loop */
{
    static uint32_t last;
    uint32_t now = board_millis();

    if (tick_elapsed(now, last, 500u)) {
        last = now;
        led_toggle();
    }
}
