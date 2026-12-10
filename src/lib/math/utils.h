#pragma once
/**
 * @file utils.h
 * @brief Small integer math helpers that avoid floating-point arithmetic.
 */

#include <stdint.h>

/**
 * @brief numerator / divisor, rounded to the nearest whole number.
 *
 * Plain integer division always rounds down; adding half the divisor first
 * rounds to the nearest instead.
 *
 * @pre divisor > 0.
 */
uint32_t divide_round(uint32_t numerator, uint32_t divisor);

/**
 * @brief Linear interpolation: the point `amount / amount_max` of the way from `from` to `to`.
 *
 * amount 0 gives `from`, amount == amount_max gives `to`, and anything between is that
 * fraction of the way across (rounded to the nearest). `to` may be less than `from`: the
 * result then goes down as amount goes up.
 *
 * The fraction is two integers rather than a float, so there's no floating point:
 * e.g. lerp(15, 1000, adc_reading, 1023).
 *
 * @pre amount <= amount_max and amount_max > 0.
 */
uint32_t lerp(uint32_t from, uint32_t to, uint32_t amount, uint32_t amount_max);

/** Return value constrained to the inclusive range [low, high]; low must not exceed high. */
uint32_t clamp(uint32_t low, uint32_t high, uint32_t value);

// Easing helpers for lerp. Require amount <= max and max > 0.
uint32_t ease_in(uint32_t amount, uint32_t max);

uint32_t ease_out(uint32_t amount, uint32_t max);

uint32_t ease_in_out(uint32_t amount, uint32_t max);
