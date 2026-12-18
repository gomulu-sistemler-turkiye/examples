/*
 * Host test. The interrupt is fired deterministically inside the
 * read-modify-write window, the one-in-a-million case that is so hard
 * to catch on real hardware.
 */
#include <stdbool.h>
#include <stdint.h>

#include "check.h"
#include "irq.h"
#include "irq_host.h"
#include "pulse_counter.h"

static bool fire_in_window;

void test_race_window(void)
{
    if (fire_in_window) {
        fire_in_window = false;
        irq_host_raise();
    }
}

/* 3 pulses, then a 4th one arrives exactly inside the window. */
static uint32_t count_with_race(void (*isr)(void), uint32_t (*read_and_clear)(void))
{
    uint32_t total;

    irq_host_attach(isr);
    read_and_clear();                 /* start from zero */
    irq_host_raise();
    irq_host_raise();
    irq_host_raise();

    fire_in_window = true;
    total = read_and_clear();
    total += read_and_clear();        /* whatever arrived meanwhile */
    return total;
}

static void test_racy_version_loses_a_pulse(void)
{
    CHECK(count_with_race(pulse_isr, read_and_clear_pulses_racy) == 3u);
}

static void test_critical_section_keeps_every_pulse(void)
{
    CHECK(count_with_race(pulse_isr, read_and_clear_pulses) == 4u);
}

static void test_caller_with_interrupts_already_off(void)
{
    uint32_t state;
    uint32_t total;

    irq_host_attach(pulse_isr);
    read_and_clear_pulses();
    irq_host_raise();

    state = irq_save();               /* caller is already in a critical section */
    fire_in_window = true;
    total = read_and_clear_pulses();
    CHECK(!irq_host_enabled());       /* must not enable interrupts behind our back */
    irq_restore(state);

    total += read_and_clear_pulses();
    CHECK(total == 2u);
}

#if !defined(__ARM_ARCH_6M__)
static void test_atomic_version_keeps_every_pulse(void)
{
    CHECK(count_with_race(pulse_isr_atomic, read_and_clear_pulses_atomic) == 4u);
}
#endif

int main(void)
{
    test_racy_version_loses_a_pulse();
    test_critical_section_keeps_every_pulse();
    test_caller_with_interrupts_already_off();
#if !defined(__ARM_ARCH_6M__)
    test_atomic_version_keeps_every_pulse();
#endif
    return check_report("volatile_race");
}
