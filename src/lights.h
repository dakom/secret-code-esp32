#pragma once
#include <stdint.h>

typedef enum light_cmd_t : uint8_t {
    LIGHT_CMD_TOGGLE_BLINK
} light_cmd_t;

// Configure the LED and start the task that handles light commands.
void init_lights();
// Queue a command without waiting; it is dropped if the queue is full.
void dispatch_light_cmd(light_cmd_t light_cmd);
