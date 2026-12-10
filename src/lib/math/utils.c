#include "lib/math/utils.h"

uint32_t divide_round(uint32_t numerator, uint32_t divisor) {
    return (uint32_t)(((uint64_t)numerator + divisor / 2) / divisor);
}

uint32_t ease_in(uint32_t amount, uint32_t max) {
    return (uint32_t)(((uint64_t)amount * amount + max / 2) / max);
}

uint32_t ease_out(uint32_t amount, uint32_t max) {
    return max - ease_in(max - amount, max);
}

uint32_t ease_in_out(uint32_t amount, uint32_t max) {
    if (amount <= max / 2) {
        return ease_in(amount * 2, max) / 2;
    } else {
        return max - ease_in((max - amount) * 2, max) / 2;
    }
}

uint32_t lerp(uint32_t from, uint32_t to, uint32_t amount, uint32_t amount_max) {
    uint32_t distance = to >= from ? to - from : from - to;

    uint32_t offset = (uint32_t)(((uint64_t)distance * amount + amount_max / 2) / amount_max);

    return to >= from ? from + offset : from - offset;
}

uint32_t clamp(uint32_t low, uint32_t high, uint32_t value) {
    return value <= low ? low : value >= high ? high : value;
}
