#ifndef CHECK_H
#define CHECK_H

#include <stdio.h>
#include <stdlib.h>

/* Minimal test helper: counts checks, prints every failure, never stops early. */
static int check_count;
static int check_failures;

#define CHECK(cond)                                                    \
    do {                                                               \
        check_count++;                                                 \
        if (!(cond)) {                                                 \
            check_failures++;                                          \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);     \
        }                                                              \
    } while (0)

static int check_report(const char *name)
{
    printf("%s: %d checks, %d failed\n", name, check_count, check_failures);
    return check_failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

#endif /* CHECK_H */
