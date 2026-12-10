#pragma once

#include "lib/hardware/pins.h"
#include "soc/gpio_num.h"
#include <stddef.h>
#include <stdint.h>

// Time between LED toggles, not a complete on-and-off cycle.
constexpr uint16_t MIN_BLINK_SPEED_MS = 20;
constexpr uint16_t MAX_BLINK_SPEED_MS = 2000;

// Task stack sizes
constexpr size_t LIGHT_WORKER_STACK_SIZE = 1024;
constexpr size_t DIAL_WORKER_STACK_SIZE = 1536;
constexpr size_t TIMER_WORKER_STACK_SIZE = 1024;

// Ignore small changes in raw 12-bit ADC counts to reduce noise-driven updates.
static constexpr uint32_t ADC_CHANGE_THRESHOLD = 41;

// Poll the ADC this often
static constexpr uint32_t DIAL_READ_MS = 50;

// Pin assignments
static constexpr gpio_num_t PIN_LED = PIN_D13;
