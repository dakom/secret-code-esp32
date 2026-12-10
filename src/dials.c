#include "dials.h"
#include "config.h"
#include "esp_adc/adc_oneshot.h"
#include "freertos/idf_additions.h"
#include "hal/adc_types.h"
#include "lib/math/utils.h"
#include "report.h"
#include "timers.h"

// A 12-bit sample has 2^12 possible values, numbered 0 through 4095.
static constexpr uint32_t ADC_RAW_MAX = 4095;
static constexpr uint32_t ADC_SAMPLES_PER_READ = 8;

static adc_oneshot_unit_handle_t adc_handle;
static TaskHandle_t taskHandle = nullptr;

static uint32_t interpolate_delay(uint32_t sample) {
    // Map 0..4095 to the configured interval in milliseconds. A higher
    // reading gives a longer interval and therefore slower blinking.
    uint32_t delay_ms =
        lerp(MIN_BLINK_SPEED_MS, MAX_BLINK_SPEED_MS, ease_in(sample, ADC_RAW_MAX), ADC_RAW_MAX);

    return delay_ms;
}

static bool read_dial(uint32_t *sample) {
    uint32_t sum = 0;
    // Average a burst of samples to reduce noise without adding another poll interval.
    for (uint32_t i = 0; i < ADC_SAMPLES_PER_READ; ++i) {
        int raw;
        esp_err_t result = adc_oneshot_read(adc_handle, ADC_CHANNEL_0, &raw);
        if (result == ESP_ERR_TIMEOUT) {
            return false;
        }
        ESP_ERROR_CHECK(result);

        sum += raw < 0 ? 0 : clamp(0, ADC_RAW_MAX, (uint32_t)raw);
    }
    *sample = divide_round(sum, ADC_SAMPLES_PER_READ);
    return true;
}

static void dial_worker([[maybe_unused]] void *params) {
    uint32_t last_sample = 0;
    bool has_sample = false;

    while (true) {
        uint32_t sample;
        if (read_dial(&sample)) {
            // Compare with the last published sample so small movements can accumulate.
            uint32_t difference = (uint32_t)abs((int)sample - (int)last_sample);
            if (!has_sample || difference >= ADC_CHANGE_THRESHOLD) {
                set_blink_delay(interpolate_delay(sample));
                last_sample = sample;
                has_sample = true;
            }
        }

        update_stack_report(STACK_REPORT_DIAL, taskHandle, DIAL_WORKER_STACK_SIZE);

        // Yield the CPU between samples; the ADC read itself polls until it completes.
        vTaskDelay(pdMS_TO_TICKS(DIAL_READ_MS));
    }
}

void init_dials() {
    // Use ADC1 in normal mode; the ULP coprocessor is not controlling this ADC.
    adc_oneshot_unit_init_cfg_t init_config = {
        .unit_id = ADC_UNIT_1,
        .ulp_mode = ADC_ULP_MODE_DISABLE,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, &adc_handle));

    // Twelve bits match ADC_RAW_MAX above. Attenuation extends the input range;
    // it does not make the raw reading a calibrated voltage measurement.
    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH_12,
        .atten = ADC_ATTEN_DB_12,
    };
    // ADC1 channel 0 is GPIO1, the Nano ESP32's A0 pin.
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc_handle, ADC_CHANNEL_0, &config));

    xTaskCreate(dial_worker, "DIAL_WORKER", DIAL_WORKER_STACK_SIZE, nullptr, tskIDLE_PRIORITY,
                &taskHandle);
    configASSERT(taskHandle);
}
