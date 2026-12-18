#include <stdbool.h>

#include "irq.h"
#include "watchdog_monitor.h"

static volatile uint32_t alive_flags;

void task_alive(uint32_t bit)
{
    /* |= is a read-modify-write. Without the critical section an
     * interrupt reporting in between could lose its bit. */
    uint32_t state = irq_save();
    alive_flags |= bit;
    irq_restore(state);
}

void watchdog_service(void)
{
    bool all_alive;
    uint32_t state = irq_save();

    all_alive = (alive_flags & ALIVE_ALL) == ALIVE_ALL;
    if (all_alive)
        alive_flags = 0u;   /* the next feed needs a fresh report from every task */
    irq_restore(state);

    if (all_alive)
        watchdog_feed();
}
