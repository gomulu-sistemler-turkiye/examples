#ifndef IRQ_HOST_H
#define IRQ_HOST_H

#include <stdbool.h>

/*
 * Test-only model of one interrupt line on a PC.
 * It behaves like an NVIC pending bit: raised while interrupts are
 * disabled, the handler runs once interrupts are enabled again, and
 * several raises in the meantime collapse into a single call.
 */
typedef void (*irq_handler)(void);

void irq_host_attach(irq_handler handler); /* also resets the model */
void irq_host_raise(void);                 /* the peripheral requests an interrupt */
bool irq_host_enabled(void);

#endif /* IRQ_HOST_H */
