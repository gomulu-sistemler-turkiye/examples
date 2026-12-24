#ifndef I2C_BUS_RECOVERY_H
#define I2C_BUS_RECOVERY_H

#include <stdbool.h>

/*
 * Pin access supplied by the board. Configure both pins as open-drain
 * GPIO outputs first: "high" releases the line (the pull-up takes it
 * high), "low" drives it low. Reads must return the real pin level.
 */
struct i2c_pins {
    void (*scl_write)(bool high);
    void (*sda_write)(bool high);
    bool (*scl_read)(void);
    bool (*sda_read)(void);
    void (*delay_us)(unsigned int us);
};

enum i2c_recovery_status {
    I2C_RECOVERY_OK = 0,    /* SDA released and a STOP was generated */
    I2C_RECOVERY_SCL_STUCK, /* SCL stays low: endless clock stretching or a short */
    I2C_RECOVERY_SDA_STUCK  /* SDA still low after 9 clocks: reset or power-cycle the slave */
};

/*
 * I2C "bus clear" (NXP UM10204, "Bus clear" section). Call it at start-up,
 * before the I2C peripheral is initialised.
 *
 * Gives up to 9 clock pulses. SDA follows SCL a quarter cycle later, so
 * every pulse ends with a STOP attempt; the function returns as soon as
 * a STOP gets through. At least one pulse is always given, because a
 * slave that is sending a 1 bit leaves SDA high and the bus only looks free.
 */
enum i2c_recovery_status i2c_bus_recovery(const struct i2c_pins *pins);

#endif /* I2C_BUS_RECOVERY_H */
