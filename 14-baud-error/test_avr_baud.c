/* Host test: the numbers in the post, checked by calculation. */
#include <stdbool.h>
#include <stdint.h>

#include "avr_baud.h"
#include "check.h"

static void test_16mhz_115200(void)
{
    struct avr_baud r;

    CHECK(avr_baud_calc(16000000u, 115200u, false, &r));
    CHECK(r.ubrr == 8u);
    CHECK(r.actual_baud == 111111u);
    CHECK(r.error_ppm == -35494);           /* -3.5 % */

    CHECK(avr_baud_calc(16000000u, 115200u, true, &r));
    CHECK(r.ubrr == 16u);
    CHECK(r.actual_baud == 117647u);
    CHECK(r.error_ppm == 21242);            /* +2.1 %, what Arduino uses */
}

static void test_baud_rate_crystals(void)
{
    struct avr_baud r;

    CHECK(avr_baud_calc(14745600u, 115200u, false, &r));
    CHECK(r.ubrr == 7u);
    CHECK(r.error_ppm == 0);

    CHECK(avr_baud_calc(18432000u, 115200u, false, &r));
    CHECK(r.ubrr == 9u);
    CHECK(r.error_ppm == 0);
}

static void test_16mhz_9600(void)
{
    struct avr_baud r;

    CHECK(avr_baud_calc(16000000u, 9600u, false, &r));
    CHECK(r.ubrr == 103u);
    CHECK(r.actual_baud == 9615u);
    CHECK(r.error_ppm == 1603);             /* +0.16 %: harmless */
}

static void test_out_of_range(void)
{
    struct avr_baud r;

    CHECK(!avr_baud_calc(16000000u, 0u, false, &r));
    CHECK(!avr_baud_calc(16000000u, 4000000u, false, &r));  /* would need UBRR < 0 */
    CHECK(!avr_baud_calc(16000000u, 100u, false, &r));      /* UBRR above 4095 */
}

int main(void)
{
    test_16mhz_115200();
    test_baud_rate_crystals();
    test_16mhz_9600();
    test_out_of_range();
    return check_report("baud_error");
}
