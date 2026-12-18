#include "byte_order.h"

void write_u16_be(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v >> 8);
    p[1] = (uint8_t)v;
}

void write_u32_be(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

uint16_t read_u16_be(const uint8_t *p)
{
    return (uint16_t)(((uint32_t)p[0] << 8) | (uint32_t)p[1]);
}

uint32_t read_u32_be(const uint8_t *p)
{
    /* Cast before shifting: p[0] would be promoted to int, and
     * 0x80 << 24 overflows a 32-bit int (undefined behaviour). */
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  |  (uint32_t)p[3];
}

/* Two's complement by hand: converting an out-of-range value to a
 * signed type is implementation-defined in C. */
static uint16_t int16_to_bits(int16_t v)
{
    return (v >= 0) ? (uint16_t)v : (uint16_t)((int32_t)v + 65536);
}

static int16_t int16_from_bits(uint16_t u)
{
    return (u <= 0x7FFFu) ? (int16_t)u : (int16_t)((int32_t)u - 65536);
}

size_t telemetry_encode(const struct telemetry *t, uint8_t *out)
{
    out[0] = t->type;
    write_u32_be(&out[1], t->timestamp_ms);
    write_u16_be(&out[5], int16_to_bits(t->temperature_cdeg));
    return TELEMETRY_WIRE_SIZE;
}

void telemetry_decode(const uint8_t *in, struct telemetry *t)
{
    t->type = in[0];
    t->timestamp_ms = read_u32_be(&in[1]);
    t->temperature_cdeg = int16_from_bits(read_u16_be(&in[5]));
}
