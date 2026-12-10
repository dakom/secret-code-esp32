#pragma once

#include "freertos/idf_additions.h"
#include <stdint.h>

typedef enum stack_report_id : uint8_t {
    STACK_REPORT_TIMER,
    STACK_REPORT_LIGHT,
    STACK_REPORT_DIAL,
} stack_report_id;

// Print the task's estimated peak stack use when its high-water mark changes.
void update_stack_report(stack_report_id id, TaskHandle_t taskHandle, uint32_t configuredSize);
