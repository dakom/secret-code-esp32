#pragma once

#include <stdint.h>

// Start the timer task. It waits for the dial to publish its first interval.
void init_timers(void);

// Publish the latest interval and wake the timer task to recalculate its countdown.
void set_blink_delay(uint32_t delay_ms);
