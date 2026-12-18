#ifndef TICK_TIMER_H
#define TICK_TIMER_H

#include <stdbool.h>
#include <stdint.h>

/*
 * True once 'interval' ticks have passed since 'start'.
 * Works across the wraparound of a 32-bit millisecond counter
 * (HAL_GetTick(), millis(): 2^32 ms is about 49.7 days), because
 * unsigned subtraction is done modulo 2^32. Two conditions: all three
 * values are uint32_t, and the interval is shorter than the wrap period.
 */
static inline bool tick_elapsed(uint32_t now, uint32_t start, uint32_t interval)
{
    return (uint32_t)(now - start) >= interval;
}

/*
 * Same idea for a 16-bit counter (for example a timer's CNT register).
 * Here the cast is essential: uint16_t operands are promoted to int,
 * so without it now - start becomes negative after the counter wraps.
 */
static inline bool tick16_elapsed(uint16_t now, uint16_t start, uint16_t interval)
{
    return (uint16_t)(now - start) >= interval;
}

/* BAD: breaks at the wraparound. Kept only so the test can show it. */
static inline bool tick_elapsed_broken(uint32_t now, uint32_t start, uint32_t interval)
{
    return now >= start + interval;
}

#endif /* TICK_TIMER_H */
