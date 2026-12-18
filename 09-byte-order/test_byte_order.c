/* Host test: explicit byte layout, round trips, and the 1 -> 16777216 bug. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "byte_order.h"
#include "check.h"

static void test_layout(void)
{
    uint8_t b[4];

    write_u32_be(b, 1u);
    CHECK(b[0] == 0x00 && b[1] == 0x00 && b[2] == 0x00 && b[3] == 0x01);

    write_u32_be(b, 0x12345678u);
    CHECK(b[0] == 0x12 && b[1] == 0x34 && b[2] == 0x56 && b[3] == 0x78);

    write_u16_be(b, 0xBEEFu);
    CHECK(b[0] == 0xBE && b[1] == 0xEF);

    b[0] = 0x80; b[1] = 0x00; b[2] = 0x00; b[3] = 0x01;   /* top bit set */
    CHECK(read_u32_be(b) == 0x80000001u);
}

static void test_round_trip(void)
{
    static const uint32_t values[] = { 0u, 1u, 255u, 256u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu };
    uint8_t b[4];
    size_t i;

    for (i = 0; i < sizeof values / sizeof values[0]; i++) {
        write_u32_be(b, values[i]);
        CHECK(read_u32_be(b) == values[i]);
    }
}

/* The bug from the post: sending the raw bytes of a uint32_t. */
static void test_raw_memcpy_bug(void)
{
    uint32_t value = 1u;
    uint8_t raw[4];
    const uint16_t probe = 1u;
    int little_endian = *(const uint8_t *)&probe == 1;

    memcpy(raw, &value, sizeof raw);            /* what uart_send(&value, 4) puts on the wire */
    if (little_endian) {
        CHECK(read_u32_be(raw) == 16777216u);   /* the receiver reads 16777216, not 1 */
    } else {
        CHECK(read_u32_be(raw) == 1u);
    }
}

static void test_telemetry_packet(void)
{
    static const int16_t temps[] = { 2345, -1234, 0, -1, INT16_MIN, INT16_MAX };
    struct telemetry in, out;
    uint8_t wire[TELEMETRY_WIRE_SIZE];
    size_t i;

    printf("  sizeof(struct telemetry) on this machine: %u, on the wire: %u\n",
           (unsigned int)sizeof(struct telemetry), (unsigned int)TELEMETRY_WIRE_SIZE);

    in.type = 0x21;
    in.timestamp_ms = 0x01020304u;
    in.temperature_cdeg = -1234;                 /* -12.34 degC = 0xFB2E */
    CHECK(telemetry_encode(&in, wire) == TELEMETRY_WIRE_SIZE);
    CHECK(wire[0] == 0x21);
    CHECK(wire[1] == 0x01 && wire[2] == 0x02 && wire[3] == 0x03 && wire[4] == 0x04);
    CHECK(wire[5] == 0xFB && wire[6] == 0x2E);

    for (i = 0; i < sizeof temps / sizeof temps[0]; i++) {
        in.temperature_cdeg = temps[i];
        telemetry_encode(&in, wire);
        telemetry_decode(wire, &out);
        CHECK(out.type == in.type);
        CHECK(out.timestamp_ms == in.timestamp_ms);
        CHECK(out.temperature_cdeg == in.temperature_cdeg);
    }
}

int main(void)
{
    test_layout();
    test_round_trip();
    test_raw_memcpy_bug();
    test_telemetry_packet();
    return check_report("byte_order");
}
