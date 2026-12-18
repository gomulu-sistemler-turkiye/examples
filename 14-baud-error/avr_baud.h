#ifndef AVR_BAUD_H
#define AVR_BAUD_H

#include <stdbool.h>
#include <stdint.h>

/*
 * AVR USART, asynchronous mode (e.g. ATmega328P):
 *   normal mode: baud = f_cpu / (16 * (UBRR + 1))
 *   U2X mode:    baud = f_cpu / (8  * (UBRR + 1))
 * UBRR is an integer, so most crystal / baud pairs leave an error.
 */
struct avr_baud {
    uint16_t ubrr;          /* value for UBRRn (12 bits) */
    bool     u2x;           /* double speed mode */
    uint32_t actual_baud;   /* rounded to the nearest integer */
    int32_t  error_ppm;     /* (actual - wanted) / wanted, parts per million */
};

/* Picks the nearest UBRR. Returns false if the baud rate is out of range. */
bool avr_baud_calc(uint32_t f_cpu, uint32_t baud, bool u2x, struct avr_baud *out);

#endif /* AVR_BAUD_H */
