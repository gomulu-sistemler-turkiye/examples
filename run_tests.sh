#!/bin/sh
# Builds and runs every example test on the host.
#
#   ./run_tests.sh                 # uses cc
#   CC=clang ./run_tests.sh
#   CFLAGS="-O0 -g" ./run_tests.sh
set -eu

CC="${CC:-cc}"
CFLAGS="${CFLAGS:--std=c11 -O2 -g -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror}"
OUT="${OUT:-build}"

EXE=""
case "$(uname -s)" in
    MINGW* | MSYS* | CYGWIN*) EXE=".exe" ;;
esac

cd "$(dirname "$0")"
mkdir -p "$OUT"

# build <name> <sources...>: compile, then run the test
build() {
    name="$1"
    shift
    echo "== $name"
    # CC and CFLAGS are left unquoted on purpose: they may hold several words.
    $CC $CFLAGS -DUNIT_TEST -Icommon "$@" -o "$OUT/$name$EXE"
    "./$OUT/$name$EXE"
}

build i2c_bus_recovery \
    02-i2c-bus-recovery/i2c_bus_recovery.c 02-i2c-bus-recovery/test_i2c_bus_recovery.c

build volatile_race \
    03-volatile-race/pulse_counter.c 03-volatile-race/test_pulse_counter.c common/irq_host.c

build watchdog_alive_flags \
    07-watchdog-alive-flags/watchdog_monitor.c 07-watchdog-alive-flags/test_watchdog_monitor.c common/irq_host.c

build byte_order \
    09-byte-order/byte_order.c 09-byte-order/test_byte_order.c

build tick_wraparound \
    12-tick-wraparound/test_tick_timer.c -I12-tick-wraparound

build baud_error \
    14-baud-error/avr_baud.c 14-baud-error/test_avr_baud.c

echo "== baud_table (tool)"
$CC $CFLAGS 14-baud-error/avr_baud.c 14-baud-error/baud_table.c -o "$OUT/baud_table$EXE"
"./$OUT/baud_table$EXE" 16000000

echo
echo "All tests passed."
