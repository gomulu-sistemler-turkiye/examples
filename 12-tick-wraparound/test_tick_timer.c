/*
 * Host test. No need to wait 49.7 days: start the tick counter a few
 * seconds before it wraps, as the post suggests.
 */
#include <stdint.h>
#include <stdio.h>

#include "check.h"
#include "tick_timer.h"

/* Blink every 500 ms for 10 s, starting 4.096 s before the wrap. */
static void test_blink_across_wraparound(void)
{
    uint32_t now = 0xFFFFF000u;
    uint32_t last = now;
    unsigned int toggles = 0u;
    unsigned int bad_gaps = 0u;
    int ms;

    for (ms = 0; ms < 10000; ms++) {
        now++;
        if (tick_elapsed(now, last, 500u)) {
            if ((uint32_t)(now - last) != 500u)
                bad_gaps++;
            last = now;
            toggles++;
        }
    }
    CHECK(toggles == 20u);
    CHECK(bad_gaps == 0u);
}

/* Failure 1: start + interval overflows, the timer fires too early. */
static void test_broken_fires_early(void)
{
    uint32_t start = 0xFFFFFF00u;   /* start + 500 wraps to 0xF4 */
    uint32_t now = start + 1u;      /* only 1 ms later */

    CHECK(tick_elapsed_broken(now, start, 500u));   /* fires 499 ms early */
    CHECK(!tick_elapsed(now, start, 500u));
}

/* Failure 2: the loop polls every 20 ms and steps over the deadline
 * exactly when the counter wraps. The broken check stays false for
 * almost 49.7 days. */
static void test_broken_misses_deadline(void)
{
    uint32_t start = 0xFFFFFE00u;   /* deadline: 0xFFFFFFF4 */
    uint32_t before = 0xFFFFFFF0u;  /* last poll before the wrap */
    uint32_t after = before + 20u;  /* next poll: 0x00000004 */

    CHECK(!tick_elapsed_broken(before, start, 500u));
    CHECK(!tick_elapsed_broken(after, start, 500u));        /* missed */
    CHECK(!tick_elapsed_broken(0x7FFFFFFFu, start, 500u));  /* still waiting after ~24.9 days */
    CHECK(tick_elapsed(after, start, 500u));                /* correct: 516 ms passed */
}

static void test_16bit_counter(void)
{
    uint16_t start = 0xFFF0u;
    uint16_t now = 0x0010u;         /* 32 ticks later, after the wrap */

    CHECK(tick16_elapsed(now, start, 20u));
    CHECK(!tick16_elapsed(now, start, 40u));
    CHECK(!((now - start) >= 20));  /* without the cast: 16 - 65520 = -65504 */
}

int main(void)
{
    test_blink_across_wraparound();
    test_broken_fires_early();
    test_broken_misses_deadline();
    test_16bit_counter();
    return check_report("tick_wraparound");
}
