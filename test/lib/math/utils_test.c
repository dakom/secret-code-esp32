#include "lib/math/utils.h"
#include "test_helpers/assert.h"

int main(void) {
    TEST_ASSERT(divide_round(20, 8) == 3);
    TEST_ASSERT(divide_round(UINT32_MAX, 2) == 2147483648u);
    TEST_ASSERT(divide_round(UINT32_MAX, UINT32_MAX) == 1);

    TEST_ASSERT(ease_in(0, 4095) == 0);
    TEST_ASSERT(ease_in(2048, 4095) == 1024);
    TEST_ASSERT(ease_in(4095, 4095) == 4095);
    TEST_ASSERT(ease_in(UINT32_MAX, UINT32_MAX) == UINT32_MAX);
    TEST_ASSERT(ease_out(UINT32_MAX, UINT32_MAX) == UINT32_MAX);
    TEST_ASSERT(ease_in_out(UINT32_MAX, UINT32_MAX) == UINT32_MAX);

    TEST_ASSERT(lerp(20, 2000, 0, 4095) == 20);
    TEST_ASSERT(lerp(20, 2000, 1024, 4095) == 515);
    TEST_ASSERT(lerp(20, 2000, 4095, 4095) == 2000);
    TEST_ASSERT(lerp(UINT32_MAX, 0, UINT32_MAX, UINT32_MAX) == 0);
    return 0;
}
