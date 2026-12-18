/*
 * Host test. A simulated sensor holds SDA low in the middle of a read,
 * exactly what happens when the MCU resets during a transfer.
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "check.h"
#include "i2c_bus_recovery.h"

/* ---- two open-drain lines with pull-ups ---- */
static bool master_scl, master_sda;   /* true: released by the master */
static bool scl_shorted, sda_shorted; /* line tied to ground (fault injection) */
static bool scl_level, sda_level;
static unsigned int clock_pulses;     /* falling edges of SCL */
static unsigned long elapsed_us;

/* ---- the slave: a sensor sending a byte to the master ---- */
static struct {
    bool sending;
    uint8_t data;
    int bit;            /* 7..0: data bit on SDA, -1: ACK slot */
    bool acked;         /* master held SDA low in the ACK slot */
    unsigned int stops; /* STOP conditions seen */
} slave;

static bool slave_releases_sda(void)
{
    if (slave.sending && slave.bit >= 0)
        return ((slave.data >> slave.bit) & 1) != 0;
    return true;
}

static void bus_update(void)
{
    bool old_scl = scl_level;
    bool old_sda = sda_level;

    scl_level = master_scl && !scl_shorted;

    if (old_scl && !scl_level) {        /* SCL falling: the slave moves on */
        clock_pulses++;
        if (slave.sending) {
            if (slave.bit >= 0)
                slave.bit--;            /* next bit, or the ACK slot after bit 0 */
            else if (slave.acked)
                slave.bit = 7;          /* master asked for one more byte */
            else
                slave.sending = false;  /* NACK ends the read */
        }
    }

    sda_level = master_sda && slave_releases_sda() && !sda_shorted;

    if (!old_scl && scl_level && slave.sending && slave.bit < 0)
        slave.acked = !sda_level;       /* ACK is sampled on SCL rising */

    if (old_scl && scl_level && old_sda != sda_level) {
        /* SDA changed while SCL was high: START or STOP, slave goes idle */
        if (sda_level)
            slave.stops++;
        slave.sending = false;
        sda_level = master_sda && !sda_shorted;
    }
}

static void scl_write(bool high) { master_scl = high; bus_update(); }
static void sda_write(bool high) { master_sda = high; bus_update(); }
static bool scl_read(void) { return scl_level; }
static bool sda_read(void) { return sda_level; }
static void delay_us(unsigned int us) { elapsed_us += us; }

static const struct i2c_pins pins = { scl_write, sda_write, scl_read, sda_read, delay_us };

/* State right after the MCU reset: master pins released, slave mid-transfer. */
static void bus_reset(bool sending, uint8_t data, int bit, bool acked)
{
    master_scl = true;
    master_sda = true;
    scl_shorted = false;
    sda_shorted = false;
    clock_pulses = 0u;
    elapsed_us = 0u;
    slave.sending = sending;
    slave.data = data;
    slave.bit = bit;
    slave.acked = acked;
    slave.stops = 0u;
    scl_level = true;
    sda_level = slave_releases_sda();
}

static void test_idle_bus(void)
{
    bus_reset(false, 0u, 0, false);
    CHECK(i2c_bus_recovery(&pins) == I2C_RECOVERY_OK);
    CHECK(clock_pulses == 1u);
    CHECK(scl_level && sda_level);
}

/* Every byte value, every bit position the reset can hit, ACK slot included. */
static void test_every_stuck_position(void)
{
    unsigned int worst = 0u;
    int data, bit, acked;

    for (data = 0; data <= 0xFF; data++) {
        for (bit = 7; bit >= -1; bit--) {
            for (acked = 0; acked <= 1; acked++) {
                bus_reset(true, (uint8_t)data, bit, acked != 0);
                CHECK(i2c_bus_recovery(&pins) == I2C_RECOVERY_OK);
                CHECK(!slave.sending);
                CHECK(slave.stops >= 1u);
                CHECK(scl_level && sda_level);
                CHECK(clock_pulses <= 9u);
                if (clock_pulses > worst)
                    worst = clock_pulses;
            }
        }
    }
    printf("  worst case: %u clock pulses\n", worst);
    CHECK(worst == 9u);
}

static void test_sda_shorted(void)
{
    bus_reset(false, 0u, 0, false);
    sda_shorted = true;
    sda_level = false;
    CHECK(i2c_bus_recovery(&pins) == I2C_RECOVERY_SDA_STUCK);
    CHECK(clock_pulses == 9u);
}

static void test_scl_shorted(void)
{
    bus_reset(false, 0u, 0, false);
    scl_shorted = true;
    scl_level = false;
    CHECK(i2c_bus_recovery(&pins) == I2C_RECOVERY_SCL_STUCK);
    CHECK(elapsed_us <= 2000u);  /* gives up instead of hanging */
}

int main(void)
{
    test_idle_bus();
    test_every_stuck_position();
    test_sda_shorted();
    test_scl_shorted();
    return check_report("i2c_bus_recovery");
}
