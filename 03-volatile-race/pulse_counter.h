#ifndef PULSE_COUNTER_H
#define PULSE_COUNTER_H

#include <stdint.h>

/* Called once per pulse, e.g. from an EXTI or timer capture interrupt. */
void pulse_isr(void);

/* BAD: volatile alone. Kept here only so the test can show the lost pulse. */
uint32_t read_and_clear_pulses_racy(void);

/* GOOD: read and clear inside a short critical section. Works on every Cortex-M. */
uint32_t read_and_clear_pulses(void);

#if !defined(__ARM_ARCH_6M__)
/* GOOD: lock-free C11 version. Needs LDREX/STREX, so Cortex-M3 and up;
 * Cortex-M0/M0+ (ARMv6-M) do not have them. */
void pulse_isr_atomic(void);
uint32_t read_and_clear_pulses_atomic(void);
#endif

#endif /* PULSE_COUNTER_H */
