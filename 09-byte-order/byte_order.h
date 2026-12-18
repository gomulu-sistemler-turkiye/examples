#ifndef BYTE_ORDER_H
#define BYTE_ORDER_H

#include <stddef.h>
#include <stdint.h>

/* Big-endian ("network order") helpers. They produce the same bytes on
 * every CPU, whatever its own byte order or alignment rules. */
void write_u16_be(uint8_t *p, uint16_t v);
void write_u32_be(uint8_t *p, uint32_t v);
uint16_t read_u16_be(const uint8_t *p);
uint32_t read_u32_be(const uint8_t *p);

/* Example packet. In memory the compiler may add padding; on the wire
 * it is always exactly 7 bytes:
 *   [0] type  [1..4] timestamp_ms  [5..6] temperature (0.01 degC, signed) */
struct telemetry {
    uint8_t  type;
    uint32_t timestamp_ms;
    int16_t  temperature_cdeg;
};

#define TELEMETRY_WIRE_SIZE 7u

size_t telemetry_encode(const struct telemetry *t, uint8_t *out); /* returns bytes written */
void telemetry_decode(const uint8_t *in, struct telemetry *t);

#endif /* BYTE_ORDER_H */
