#include "pulse_counter.h"
#include "irq.h"

#if !defined(__ARM_ARCH_6M__)
#include <stdatomic.h>
#endif

/*
 * Test builds define UNIT_TEST, so the test can fire the interrupt
 * exactly between the read and the clear. On the target it is empty.
 */
#ifdef UNIT_TEST
void test_race_window(void);
#define RACE_WINDOW() test_race_window()
#else
#define RACE_WINDOW() ((void)0)
#endif

static volatile uint32_t pulses;

void pulse_isr(void)
{
    pulses++;
}

uint32_t read_and_clear_pulses_racy(void)
{
    uint32_t n = pulses;
    RACE_WINDOW();      /* an interrupt here increments pulses ... */
    pulses = 0u;        /* ... and this line throws that pulse away */
    return n;
}

uint32_t read_and_clear_pulses(void)
{
    uint32_t state = irq_save();    /* stays disabled if the caller had it disabled */
    uint32_t n = pulses;
    RACE_WINDOW();                  /* the interrupt now waits as pending ... */
    pulses = 0u;
    irq_restore(state);             /* ... and runs here, its pulse is kept */
    return n;
}

#if !defined(__ARM_ARCH_6M__)

static atomic_uint_least32_t pulses_atomic;

void pulse_isr_atomic(void)
{
    atomic_fetch_add_explicit(&pulses_atomic, 1u, memory_order_relaxed);
}

uint32_t read_and_clear_pulses_atomic(void)
{
    /* Read and clear in one indivisible step: there is no window at all. */
    uint32_t n = (uint32_t)atomic_exchange_explicit(&pulses_atomic, 0u, memory_order_relaxed);
    RACE_WINDOW();
    return n;
}

#endif
