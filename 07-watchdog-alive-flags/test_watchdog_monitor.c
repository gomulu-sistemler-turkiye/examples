/* Host test: the watchdog is fed only while every task keeps reporting. */
#include <stdint.h>

#include "check.h"
#include "watchdog_monitor.h"

static unsigned int feeds;

void watchdog_feed(void)
{
    feeds++;
}

/* Start every test from a clean state: drain any old reports. */
static void reset(void)
{
    task_alive(ALIVE_ALL);
    watchdog_service();
    feeds = 0u;
}

static void test_all_tasks_report(void)
{
    reset();
    task_alive(ALIVE_ADC);
    task_alive(ALIVE_UART);
    task_alive(ALIVE_CAN);
    watchdog_service();
    CHECK(feeds == 1u);

    watchdog_service();            /* no new reports: no second feed */
    CHECK(feeds == 1u);
}

static void test_one_task_hangs(void)
{
    int round;

    reset();
    for (round = 0; round < 100; round++) {
        task_alive(ALIVE_ADC);     /* ADC and UART keep running ... */
        task_alive(ALIVE_UART);    /* ... CAN task is stuck */
        watchdog_service();
    }
    CHECK(feeds == 0u);            /* the watchdog will reset the device */
}

static void test_order_and_repeats_do_not_matter(void)
{
    reset();
    task_alive(ALIVE_UART);
    task_alive(ALIVE_UART);
    watchdog_service();
    CHECK(feeds == 0u);

    task_alive(ALIVE_CAN);
    task_alive(ALIVE_ADC);
    watchdog_service();
    CHECK(feeds == 1u);
}

static void test_every_feed_needs_fresh_reports(void)
{
    int round;

    reset();
    for (round = 0; round < 10; round++) {
        task_alive(ALIVE_ALL);
        watchdog_service();
    }
    CHECK(feeds == 10u);

    task_alive(ALIVE_ADC | ALIVE_CAN);
    watchdog_service();
    CHECK(feeds == 10u);
}

int main(void)
{
    test_all_tasks_report();
    test_one_task_hangs();
    test_order_and_repeats_do_not_matter();
    test_every_feed_needs_fresh_reports();
    return check_report("watchdog_alive_flags");
}
