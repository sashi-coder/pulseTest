#include "pulse_counter.h"

uint32_t pulse_counter_get_total(int16_t raw_count, uint32_t overflow_count, int16_t high_limit)
{
    /* Each overflow event means the hardware counter reached `high_limit`
     * pulses and was reset to zero, so every rollover is worth exactly
     * `high_limit` pulses, plus whatever the hardware register currently
     * holds since the last reset. */
    return (uint32_t)high_limit * overflow_count + (uint32_t)raw_count;
}
