/*
 * Prints UBRR values and errors for common baud rates.
 * Usage: baud_table [f_cpu_hz]      (default 16000000)
 */
#include <stdio.h>
#include <stdlib.h>

#include "avr_baud.h"

static void print_mode(uint32_t f_cpu, uint32_t baud, bool u2x)
{
    struct avr_baud r;

    if (avr_baud_calc(f_cpu, baud, u2x, &r))
        printf("  UBRR %4u  %8lu  %+6.2f %%", (unsigned int)r.ubrr,
               (unsigned long)r.actual_baud, (double)r.error_ppm / 10000.0);
    else
        printf("  %-29s", "  out of range");
}

int main(int argc, char **argv)
{
    static const uint32_t bauds[] = { 9600u, 19200u, 38400u, 57600u, 115200u, 230400u, 250000u, 500000u, 1000000u };
    uint32_t f_cpu = 16000000u;
    size_t i;

    if (argc > 1)
        f_cpu = (uint32_t)strtoul(argv[1], NULL, 10);

    printf("f_cpu = %lu Hz\n\n", (unsigned long)f_cpu);
    printf("%8s  %-29s  %-29s\n", "baud", "normal mode", "U2X mode");
    for (i = 0; i < sizeof bauds / sizeof bauds[0]; i++) {
        printf("%8lu", (unsigned long)bauds[i]);
        print_mode(f_cpu, bauds[i], false);
        print_mode(f_cpu, bauds[i], true);
        printf("\n");
    }
    return 0;
}
