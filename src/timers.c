#include "timers.h"
#include "config.h"
#include "freertos/idf_additions.h"
#include "lights.h"
#include "report.h"

// The dial sends intervals here; the timer task is the only owner of its countdown state.
static QueueHandle_t timerQueue = nullptr;
static TaskHandle_t taskHandle = nullptr;

static void timer_worker([[maybe_unused]] void *params) {
    uint32_t delay_ms;
    // The queue copies the interval and waits here until the first dial reading is ready.
    while (xQueueReceive(timerQueue, &delay_ms, portMAX_DELAY) != pdPASS) {
    }
    uint32_t new_delay_ms;
    // Until the first toggle, measure elapsed time from receiving the first interval.
    TickType_t last_toggle = xTaskGetTickCount();

    while (true) {
        // FreeRTOS waits are measured in ticks, not milliseconds. Avoid a zero-tick
        // busy loop if a future configuration requests less than one tick.
        TickType_t period = pdMS_TO_TICKS(delay_ms);
        if (period == 0) {
            period = 1;
        }
        // Measure from the last toggle, not from the most recent dial change. Unsigned
        // tick subtraction handles counter wrap as long as less than one full wrap passes.
        TickType_t elapsed = xTaskGetTickCount() - last_toggle;
        if (elapsed >= period) {
            // The interval has expired, or the dial shortened it below the time already
            // elapsed. Request one toggle now and start a full interval from this point.
            dispatch_light_cmd(LIGHT_CMD_TOGGLE_BLINK);
            last_toggle = xTaskGetTickCount();
        } else if (xQueueReceive(timerQueue, &new_delay_ms, period - elapsed) == pdPASS) {
            // The queue wakes us early when the dial sends an interval. Preserve
            // last_toggle: if 300 ms has elapsed and the new interval is 500 ms,
            // the next iteration waits roughly 200 ms. If it is 200 ms, it toggles.
            delay_ms = new_delay_ms;
        }
        // If the queue wait timed out, the next iteration sees an expired interval.
        // Tick resolution and task scheduling can make a toggle slightly late.

        update_stack_report(STACK_REPORT_TIMER, taskHandle, TIMER_WORKER_STACK_SIZE);
    }
}

void init_timers(void) {
    // A single slot keeps only the latest dial setting if updates arrive quickly.
    timerQueue = xQueueCreate(1, sizeof(uint32_t));
    configASSERT(timerQueue != nullptr);

    xTaskCreate(timer_worker, "TIMER_WORKER", TIMER_WORKER_STACK_SIZE, nullptr, tskIDLE_PRIORITY,
                &taskHandle);
    configASSERT(taskHandle);
}

void set_blink_delay(uint32_t delay_ms) {
    // Overwrite never waits for space in this one-item queue; sending also wakes
    // the timer task if it is waiting. The task, not the caller, updates its interval.
    BaseType_t result = xQueueOverwrite(timerQueue, &delay_ms);
    configASSERT(result == pdPASS);
}
