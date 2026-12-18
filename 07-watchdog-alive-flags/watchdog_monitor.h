#ifndef WATCHDOG_MONITOR_H
#define WATCHDOG_MONITOR_H

#include <stdint.h>

/* One bit per task that must prove it is still doing its job. */
#define ALIVE_ADC   (1u << 0)
#define ALIVE_UART  (1u << 1)
#define ALIVE_CAN   (1u << 2)
#define ALIVE_ALL   (ALIVE_ADC | ALIVE_UART | ALIVE_CAN)

/* Each task calls this after finishing one full cycle of its work.
 * Safe to call from tasks and from interrupts. */
void task_alive(uint32_t bit);

/* Call periodically (main loop, low-priority task or a timer interrupt).
 * Feeds the watchdog only when every task has reported since the last feed. */
void watchdog_service(void);

/* Supplied by the board, e.g. on STM32: IWDG->KR = 0xAAAA; */
void watchdog_feed(void);

#endif /* WATCHDOG_MONITOR_H */
