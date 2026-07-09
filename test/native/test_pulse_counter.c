/*
 * Host-native unit test for pulse_counter_get_total().
 *
 * Build & run:
 *   gcc -Iinclude -o /tmp/test_pulse_counter test/native/test_pulse_counter.c src/pulse_counter.c
 *   /tmp/test_pulse_counter
 *
 * Exits 0 on success, non-zero (and prints a message) on the first
 * failing assertion.
 */

#include "pulse_counter.h"

#include <stdio.h>
#include <stdlib.h>

static int g_failures = 0;

#define CHECK_EQ(desc, expected, actual)                                          \
    do                                                                           \
    {                                                                            \
        uint32_t _exp = (uint32_t)(expected);                                    \
        uint32_t _act = (uint32_t)(actual);                                      \
        if (_exp != _act)                                                        \
        {                                                                        \
            fprintf(stderr, "FAIL: %s: expected %u, got %u\n", desc, _exp, _act); \
            g_failures++;                                                        \
        }                                                                        \
        else                                                                     \
        {                                                                        \
            printf("PASS: %s\n", desc);                                          \
        }                                                                        \
    } while (0)

int main(void)
{
    /* No overflow yet: total should equal raw hardware count. */
    CHECK_EQ("no overflow, mid-range raw count",
              123, pulse_counter_get_total(123, 0, 10000));

    CHECK_EQ("no overflow, raw count zero",
              0, pulse_counter_get_total(0, 0, 10000));

    /* Exactly one overflow: total should be high_limit + raw_count. */
    CHECK_EQ("single overflow",
              10000 + 42, pulse_counter_get_total(42, 1, 10000));

    /* Multiple overflows: this is where the (high_limit - 1) bug drifts. */
    CHECK_EQ("five overflows",
              5 * 10000 + 250, pulse_counter_get_total(250, 5, 10000));

    CHECK_EQ("hundred overflows, raw zero",
              100 * 10000, pulse_counter_get_total(0, 100, 10000));

    /* Different high limit value to make sure it's not hardcoded. */
    CHECK_EQ("different high limit",
              3 * 5000 + 17, pulse_counter_get_total(17, 3, 5000));

    /* Large overflow count to catch drift accumulating over time. */
    CHECK_EQ("large overflow count, no drift",
              (uint32_t)1000 * 10000 + 9999,
              pulse_counter_get_total(9999, 1000, 10000));

    if (g_failures != 0)
    {
        fprintf(stderr, "\n%d check(s) FAILED\n", g_failures);
        return 1;
    }

    printf("\nAll checks passed.\n");
    return 0;
}
