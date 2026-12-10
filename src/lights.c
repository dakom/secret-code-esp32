#include "lights.h"
#include "config.h"
#include "freertos/idf_additions.h"
#include "report.h"

static QueueHandle_t lightQueue = nullptr;

static bool light_on = false;
static TaskHandle_t taskHandle = nullptr;

static void light_worker([[maybe_unused]] void *params) {
    light_cmd_t cmd;

    while (true) {
        // Sleep until a command arrives. Only this task changes light_on and the pin.
        if (xQueueReceive(lightQueue, &cmd, portMAX_DELAY) == pdPASS) {
            switch (cmd) {
            case LIGHT_CMD_TOGGLE_BLINK:
                light_on = !light_on;
                ESP_ERROR_CHECK(gpio_set_level(PIN_LED, light_on));
                break;
            default:
                break;
            }
        }

        update_stack_report(STACK_REPORT_LIGHT, taskHandle, LIGHT_WORKER_STACK_SIZE);
    }
}

void init_lights() {
    // D13 is GPIO48 on the Nano ESP32; configure it before accepting commands.
    ESP_ERROR_CHECK(gpio_reset_pin(PIN_LED));
    ESP_ERROR_CHECK(gpio_set_level(PIN_LED, light_on));
    ESP_ERROR_CHECK(gpio_set_direction(PIN_LED, GPIO_MODE_OUTPUT));

    lightQueue = xQueueCreate(10, sizeof(light_cmd_t));
    if (lightQueue == 0) {
        esp_system_abort("Failed to create lightQueue");
    }

    xTaskCreate(light_worker, "LIGHT_WORKER", LIGHT_WORKER_STACK_SIZE, nullptr, tskIDLE_PRIORITY,
                &taskHandle);
    configASSERT(taskHandle);
}

void dispatch_light_cmd(light_cmd_t light_cmd) {
    // Do not block the caller. A command is currently dropped if the queue is full.
    BaseType_t result = xQueueSend(lightQueue, &light_cmd, 0);
    if (result != pdPASS) { /* queue full */
    }
}
