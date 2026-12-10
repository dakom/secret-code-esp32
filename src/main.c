/*
 * Blinks the Arduino Nano ESP32's on-board LED at a speed controlled by a dial.
 *
 * The LED is wired to D13 on the board, which is GPIO48 on the ESP32-S3.
 */
#include "dials.h"
#include "lights.h"
#include "timers.h"

// ESP-IDF calls app_main() in its own FreeRTOS task once the chip is up.
void app_main(void) {
    // The timer sends commands to the light task, and the dial sends intervals to
    // the timer task, so initialize their queues before starting their producers.
    init_lights();
    init_timers();
    init_dials();
}
