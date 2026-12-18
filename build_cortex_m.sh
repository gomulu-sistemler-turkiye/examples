#!/bin/sh
# Compiles the target-side sources for Cortex-M0+, M3 and M4.
# Proves the code builds for real MCUs, not just on a PC.
#
#   ./build_cortex_m.sh                       # uses arm-none-eabi-gcc
#   CC=arm-none-eabi-gcc ./build_cortex_m.sh
set -eu

CC="${CC:-arm-none-eabi-gcc}"
CFLAGS="${CFLAGS:--std=c11 -Os -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror}"

cd "$(dirname "$0")"

SOURCES="
02-i2c-bus-recovery/i2c_bus_recovery.c
03-volatile-race/pulse_counter.c
07-watchdog-alive-flags/watchdog_monitor.c
09-byte-order/byte_order.c
12-tick-wraparound/blink.c
14-baud-error/avr_baud.c
"

for cpu in cortex-m0plus cortex-m3 cortex-m4; do
    echo "== $cpu"
    for src in $SOURCES; do
        $CC $CFLAGS -mcpu="$cpu" -mthumb -Icommon -c "$src" -o /dev/null
    done
done

echo "Cortex-M builds OK."
