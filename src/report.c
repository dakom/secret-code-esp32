#include "report.h"
#include "esp_system.h"
#include "freertos/idf_additions.h"

static uint32_t lastDialSize = 0;
static uint32_t lastLightSize = 0;
static uint32_t lastTimerSize = 0;

void update_stack_report(stack_report_id id, TaskHandle_t taskHandle, uint32_t configuredSize) {

    const char *label;
    uint32_t *lastSize;

    switch (id) {
    case STACK_REPORT_DIAL:
        label = "Dial worker";
        lastSize = &lastDialSize;
        break;

    case STACK_REPORT_LIGHT:
        label = "Light worker";
        lastSize = &lastLightSize;
        break;

    case STACK_REPORT_TIMER:
        label = "Timer worker";
        lastSize = &lastTimerSize;
        break;

    default:
        esp_system_abort("Unknown stack report id");
        break;
    }

    // ESP-IDF reports the minimum free stack observed so far in bytes. Subtract
    // it from the allocation to estimate peak use; unexercised paths are not counted.
    UBaseType_t free_min = uxTaskGetStackHighWaterMark(taskHandle);
    uint32_t currentSize = (configuredSize - free_min);

    // Report only changes. Printing itself can increase a later high-water mark.
    if (currentSize != *lastSize) {
        *lastSize = currentSize;
        printf("%s peak observed stack usage: %lu bytes\n", label, (unsigned long)currentSize);
    }
}
