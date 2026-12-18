#include "avr_baud.h"

/* Integer division rounded to nearest; den > 0. */
static int64_t div_round(int64_t num, int64_t den)
{
    return (num >= 0) ? (num + den / 2) / den : -((-num + den / 2) / den);
}

bool avr_baud_calc(uint32_t f_cpu, uint32_t baud, bool u2x, struct avr_baud *out)
{
    const int64_t samples = u2x ? 8 : 16;   /* clock cycles per bit = samples * (UBRR + 1) */
    int64_t step;
    int64_t divisor;                        /* UBRR + 1 */

    if (baud == 0u)
        return false;

    step = samples * (int64_t)baud;
    divisor = div_round((int64_t)f_cpu, step);
    if (divisor < 1 || divisor > 4096)      /* UBRR has 12 bits */
        return false;

    out->ubrr = (uint16_t)(divisor - 1);
    out->u2x = u2x;
    out->actual_baud = (uint32_t)div_round((int64_t)f_cpu, samples * divisor);
    /* error = f_cpu / (step * divisor) - 1 */
    out->error_ppm = (int32_t)div_round(((int64_t)f_cpu - step * divisor) * 1000000, step * divisor);
    return true;
}
