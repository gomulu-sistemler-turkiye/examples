#include "i2c_bus_recovery.h"

#define RECOVERY_CLOCKS      9u
#define QUARTER_PERIOD_US    5u     /* 50 kHz clock; also covers tSU;STO (4 us) */
#define SCL_STRETCH_MAX_US   1000u  /* longest clock stretch we accept */

/* Release SCL and wait while a slave stretches the clock. */
static bool scl_release(const struct i2c_pins *pins)
{
    unsigned int waited_us = 0u;

    pins->scl_write(true);
    while (!pins->scl_read()) {
        if (waited_us >= SCL_STRETCH_MAX_US)
            return false;
        pins->delay_us(1u);
        waited_us++;
    }
    return true;
}

enum i2c_recovery_status i2c_bus_recovery(const struct i2c_pins *pins)
{
    unsigned int clock;

    /* Start from idle: both lines released. */
    pins->sda_write(true);
    if (!scl_release(pins))
        return I2C_RECOVERY_SCL_STUCK;
    pins->delay_us(QUARTER_PERIOD_US);

    for (clock = 0u; clock < RECOVERY_CLOCKS; clock++) {
        /* SCL low, then SDA low too. A slave that is still sending keeps
         * driving its own bit; open-drain lines cannot fight. */
        pins->scl_write(false);
        pins->delay_us(QUARTER_PERIOD_US);
        pins->sda_write(false);
        pins->delay_us(QUARTER_PERIOD_US);

        /* SCL high while SDA is low ... */
        if (!scl_release(pins))
            return I2C_RECOVERY_SCL_STUCK;
        pins->delay_us(QUARTER_PERIOD_US);

        /* ... then release SDA. If no slave holds it, SDA rises while
         * SCL is high: a STOP, and every slave goes back to idle. */
        pins->sda_write(true);
        pins->delay_us(QUARTER_PERIOD_US);
        if (pins->sda_read())
            return I2C_RECOVERY_OK;
    }
    return I2C_RECOVERY_SDA_STUCK;
}
