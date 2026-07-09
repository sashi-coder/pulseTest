#ifndef PULSE_COUNTER_H
#define PULSE_COUNTER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * Reconstruct the true 32-bit total pulse count from the PCNT hardware
     * state.
     *
     * The ESP32-S3 PCNT peripheral only holds a 16-bit signed count register
     * (`raw_count`) that is cleared every time it reaches the configured
     * high limit (`high_limit`, i.e. PCNT_H_LIM_VAL). Each time that limit
     * is hit, a PCNT_EVT_H_LIM interrupt fires and the firmware's ISR bumps
     * a software rollover counter (`overflow_count`).
     *
     * total = high_limit * overflow_count + raw_count
     *
     * @param raw_count      Current value of the PCNT hardware count
     *                        register (as read via pcnt_get_counter_value).
     * @param overflow_count Number of PCNT_EVT_H_LIM rollover events counted
     *                        so far by the overflow ISR.
     * @param high_limit     The configured PCNT_H_LIM_VAL (counter_h_lim).
     * @return               The reconstructed 32-bit total pulse count.
     */
    uint32_t pulse_counter_get_total(int16_t raw_count, uint32_t overflow_count, int16_t high_limit);

#ifdef __cplusplus
}
#endif

#endif // PULSE_COUNTER_H
