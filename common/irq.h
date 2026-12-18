#ifndef IRQ_H
#define IRQ_H

#include <stdint.h>

/*
 * irq_save() disables interrupts and returns the previous state.
 * irq_restore() puts back exactly that state.
 *
 * Restoring the saved state (instead of blindly enabling interrupts)
 * keeps the critical section safe when the caller already had
 * interrupts disabled.
 */

#if defined(__ARM_ARCH_PROFILE) && (__ARM_ARCH_PROFILE == 'M')

/* Cortex-M: PRIMASK = 1 masks every interrupt with configurable priority. */
static inline uint32_t irq_save(void)
{
    uint32_t primask;
    __asm volatile ("mrs %0, primask\n\tcpsid i" : "=r" (primask) : : "memory");
    return primask;
}

static inline void irq_restore(uint32_t primask)
{
    __asm volatile ("msr primask, %0" : : "r" (primask) : "memory");
}

#else

/* Host build: implemented by irq_host.c, a simulated interrupt line for tests. */
uint32_t irq_save(void);
void irq_restore(uint32_t state);

#endif

#endif /* IRQ_H */
