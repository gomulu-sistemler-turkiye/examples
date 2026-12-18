#include <stddef.h>

#include "irq.h"
#include "irq_host.h"

static uint32_t primask;    /* 0: interrupts enabled, 1: disabled (like PRIMASK) */
static bool pending;
static irq_handler handler;

static void run_pending(void)
{
    while (pending && primask == 0u) {
        pending = false;
        if (handler != NULL)
            handler();
    }
}

void irq_host_attach(irq_handler h)
{
    handler = h;
    pending = false;
    primask = 0u;
}

void irq_host_raise(void)
{
    pending = true;
    run_pending();
}

bool irq_host_enabled(void)
{
    return primask == 0u;
}

uint32_t irq_save(void)
{
    uint32_t old = primask;
    primask = 1u;
    return old;
}

void irq_restore(uint32_t state)
{
    primask = state;
    run_pending();
}
