# esp32-secret-code

Secret Code: a tactile code-breaking board game on an Arduino Nano ESP32 (ESP32-S3), written in
C23 with ESP-IDF. Players pick colours with a rotary encoder and three buttons, and 88 WS2812B
LEDs show ten rows of guesses and their scores. There's no screen. It uses no Arduino IDE or
Arduino libraries and runs on a real board or in [our SimulIDE fork](https://github.com/dakom/SimulIDE-dev).

## Status and plan

The game is planned, not built yet. The firmware here is still the starter it was copied from,
[esp32-simple-blink](https://github.com/dakom/esp32-simple-blink) (a dial-controlled blinking
LED, described below), so every tool already works: build, unit tests, QEMU, SimulIDE,
flashing, monitoring and GDB on the board. It is replaced milestone by milestone.

The plan lives in [`reference/`](reference/README.md), a small handbook (`task reference`, then
open http://localhost:8000): the parts list, power safety, the pin plan, and milestones M1–M6
from input controls to the finished enclosure, each with an acceptance test.
[`reference/PROJECT_STATUS.md`](reference/PROJECT_STATUS.md) records progress, and coding agents
should read [`reference/AGENTS.md`](reference/AGENTS.md) first.

## The starter firmware

The dial sets the time between LED toggles from 20 ms at the fast end to 2 seconds at the slow
end. A complete on/off cycle takes two toggles. At startup, the LED stays off until the timer
has a valid dial reading and one interval has elapsed. The first blink shows the firmware is ready.

### How it works

| Part | How |
| --- | --- |
| Startup | `app_main()` starts the light, timer and dial tasks in that order. The timer waits for its first interval on a FreeRTOS queue. |
| Dial | `dials.c` polls A0 (GPIO1, ADC1 channel 0) roughly every 50 ms. It averages eight 12-bit readings and publishes a change of at least 41 counts from the last published average. If a conversion times out, the task discards that batch and retries on the next poll. |
| Blink speed | `ease_in()` squares the normalized ADC reading and `lerp()` maps it to 20–2000 ms. The curve gives more of the dial's travel to smaller changes at the fast end. |
| Timer | `timers.c` keeps the latest interval in a one-slot queue. When the dial moves, it recalculates the wait using the time already elapsed since the last toggle. Timing follows the FreeRTOS tick. |
| LED | `lights.c` waits for toggle commands and drives D13 (GPIO48), which also controls the onboard **L** LED. |
| Serial | ESP-IDF boot logs and changes in each task's measured peak stack usage go to UART0 and USB Serial/JTAG. |

### Circuit

<a href="simulide-screenshot.png">
  <img src="simulide-screenshot.png" width="360"
       alt="Nano ESP32 in SimulIDE with an 11 kΩ potentiometer across 3V3 and GND, its wiper on A0, and an external LED in series with a 100 Ω resistor from D13 to GND">
</a>

*Click the image to see it full size.*

- **Dial.** Connect the potentiometer's outer pins to **3V3** and **GND**, and its middle pin
  (the wiper) to **A0**. The simulation uses an 11 kΩ potentiometer. Swapping the outer
  connections reverses the direction of the dial.
- **External LED.** The onboard **L** LED already blinks. To match the external LED in the
  simulation, connect D13 through the 100 Ω resistor to the LED's anode (+) and connect its
  cathode (−) to GND. With the simulated LED's 2.4 V forward voltage, the resistor sets the
  current to about 9 mA at 3.3 V. Choose the resistor for the LED you use.

## Requirements

Tested on macOS (Apple silicon) with [Homebrew](https://brew.sh/):

```sh
brew install cmake ninja go-task watchexec

# ESP-IDF itself, its ESP32-S3 compiler, and Espressif's QEMU (about 2 GB in all)
mkdir -p ~/esp && cd ~/esp
git clone --depth 1 --branch v6.1.1 --recursive --shallow-submodules https://github.com/espressif/esp-idf.git
cd esp-idf
./install.sh esp32s3
python3 tools/idf_tools.py install qemu-xtensa
```

Then check it with `task setup`. If ESP-IDF lives somewhere other than `~/esp/esp-idf`, set
`IDF_PATH`. You don't need to run ESP-IDF's `export.sh` yourself: every task loads it for that one
command (see `scripts/idf.sh`).

`task test` and `task fmt` also need Xcode, for its bundled `clang` and `clang-format`.

## Usage

| Command           | What it does                                                    |
| ----------------- | --------------------------------------------------------------- |
| `task`            | List the available tasks                                        |
| `task setup`      | Check that ESP-IDF and QEMU are installed                       |
| `task build`      | Compile to `build/release/secret-code.bin`                      |
| `task debug`      | Debug build in `build/debug/`                                   |
| `task dev`        | Rebuild whenever a source file changes                          |
| `task qemu`       | Build, then run it in QEMU in this terminal (quit: Ctrl-A, X)   |
| `task flash`      | Build and upload to a Nano ESP32 over USB (`MODE=debug` for the debug build) |
| `task monitor`    | Serial monitor in the terminal, crashes decoded (quit: Ctrl-])  |
| `task flash:monitor` | `task flash`, then `task monitor`                            |
| `task gdb`        | Upload the debug build and debug it on the board with GDB       |
| `task test`       | Run the unit tests in `test/` on your Mac                       |
| `task test:watch` | Re-run the unit tests whenever a source file changes            |
| `task test -- name` | Run only the tests whose path contains `name` (works with `test:watch` too) |
| `task fmt`        | Format the C sources and tests                                  |
| `task reference`  | Serve the project handbook in `reference/` at http://localhost:8000 |
| `task clean`      | Delete everything generated: builds, Task's cache, editor setup |

The first build compiles all of ESP-IDF's code it needs, which takes a minute or two. After that,
only what changed is rebuilt.

### Unit tests

Unit tests run on the Mac and cover code that can run outside ESP-IDF and FreeRTOS.
`test/lib/math/utils_test.c` checks the blink-speed mapping and integer rounding at the edges
of the supported range. Each test is a small program with its own
`main()`, linked with every file in `src/lib/` that doesn't include an ESP-IDF or FreeRTOS header
(`driver/`, `freertos/`, `esp_...`, `hal/`, `soc/`, `rom/`). The linker drops whatever a test
doesn't use. Code shared between tests goes in `test/test_helpers/`
(`#include "test_helpers/assert.h"`).

### Configuration

| Where | What | Examples |
| --- | --- | --- |
| `src/config.h` | App settings | `PIN_LED`, `MIN_BLINK_SPEED_MS`, `MAX_BLINK_SPEED_MS`, `DIAL_READ_MS` |
| `Taskfile.yml` | Settings for the chip, the build and the tools | `CPU_MHZ`, `FLASH_SIZE`, `CFLAGS_COMMON`, `ICOUNT_SHIFT` |

ESP-IDF keeps its own settings in a file called `sdkconfig`. Here, `task build` writes one per
mode (`build/<mode>/sdkconfig`) from the Taskfile settings, so `Taskfile.yml` stays the one place
to change them. If you change a setting, the next build starts that mode's `sdkconfig` over.

When `src/` uses another part of ESP-IDF (for example I2C), add its component to `REQUIRES` in
`cmake/app/CMakeLists.txt`.

### In QEMU

```sh
task qemu
```

This merges the release bootloader, partition table and app into one 16 MB flash image, then
starts Espressif's QEMU with UART0 in the terminal. Use it to inspect early boot output. This
firmware needs ADC and GPIO emulation for the dial and LED, so use the SimulIDE fork or the
hardware to check blinking. [Espressif QEMU feature list](https://github.com/espressif/esp-toolchain-docs/blob/main/qemu/README.md)

### In SimulIDE

Stock SimulIDE doesn't have the ESP32-S3. [Our fork](https://github.com/dakom/SimulIDE-dev) adds
it: it runs the real firmware in Espressif's QEMU, in step with the circuit, and connects the
chip's GPIO, UART, PWM, I2C, SPI and ADC to the parts around it. Build it as its README describes,
including its bundled QEMU (`tools/qemu/build-qemu.sh`); its
[ESP32 notes](https://github.com/dakom/SimulIDE-dev/blob/master/docs/plans/esp32/README.md)
explain how it works and its limits.

```sh
task build
```

Open `circuit/secret-code.sim2` (still the starter's circuit) in SimulIDE and press the power button. Turn the potentiometer
to change the blink rate. The external LED and the board's **L** LED share D13. To see the boot
and stack reports, right-click the board and open **Esp32S3-1 → Open Serial Monitor → UART0**.

The circuit loads the firmware from `build/release/flash_args` (the board's **Firmware**
property, set with right-click → **Esp32S3-1** → **Load firmware**). That's a short text file
ESP-IDF writes, listing which file goes where in flash: the bootloader at 0x0, the partition
table at 0x8000, and the app at 0x10000. SimulIDE combines them itself, so it always runs the
latest `task build`, with no extra step. Run the circuit again after a build to load the new
firmware.

### On a real board

Wire the dial as shown in [Circuit](#circuit), then plug the board in over USB.

```sh
task flash
```

The Nano ESP32 has no USB-to-serial chip: the ESP32-S3 talks USB itself, and shows up as
`/dev/cu.usbmodem…`. `task flash` uses the first one it finds. Name the port if there are several:

```sh
ls /dev/cu.*
task flash ESP_PORT=/dev/cu.xxx
```

For the first ESP-IDF flash, enter download mode by connecting **B1** to **GND**, pressing
**RST**, and removing the jumper. Then run `task flash`. Subsequent flashes can usually enter
download mode over USB. Flashing this project replaces Arduino's bootloader.
[Arduino's bootloader recovery instructions](https://support.arduino.cc/hc/en-us/articles/9810414060188-Reset-the-Arduino-bootloader-on-the-Nano-ESP32)

After flashing, watch for the first blink of the onboard **L** LED, then turn the dial to check
that the rate changes. Run `task monitor` to see the boot and stack reports. Quit with Ctrl-].
`task flash:monitor` does both in one go.

### Debugging on the board

One USB cable does everything: the ESP32-S3's USB port is a serial port **and** a JTAG debugger
at once, so there's no debug probe to buy or wire.

**Serial output and crashes.** `task monitor` resets the board and shows everything from the
first ROM line on. When the firmware crashes (panic, failed `ESP_ERROR_CHECK`, assert, stack
overflow, watchdog), it prints a backtrace and reboots, and the monitor turns each address into
a function and `file:line`. It reads the symbols of whichever build `task flash` last uploaded
(recorded in `build/flashed-mode`); `MODE=...` overrides that.

**Stepping through code.** `task gdb` uploads the debug build (`MODE=release` for the release
build), starts OpenOCD on the built-in JTAG, and opens GDB, which resets the chip and stops at
`app_main()`. The debug build is optimized for debugging (`-Og`), so variables and lines match the
source far better than in the size-optimized release build. Then, for example:

```text
break lights.c:20        stop when the LED task gets there
continue                 run (Ctrl-C pauses the chip wherever it is)
bt                       where are we, and how did we get here
print light_on           read a variable (`info locals` for all of them)
next / step / finish     line by line, into a call, out of a call
watch some_global        stop when it changes
freertos task            every FreeRTOS task: state, priority, stack used and free
thread 3                 switch to another task (`info threads` lists them)
quit                     detach and leave the board running
```

The chip has 2 hardware breakpoints and 2 watchpoints, and code in flash can only use hardware
breakpoints, so GDB will refuse a third. Breakpoints pause both cores, but not the hardware:
timers, PWM and peripherals carry on, so timing-sensitive code can behave differently while
paused. With GDB attached, a crash stops in GDB at the faulting line instead of rebooting.
OpenOCD's log is in `build/<mode>/openocd.log` if GDB can't connect; the usual cause is another
program (such as `task monitor`) holding the USB port. Quit it first.

**Without USB.** The firmware also prints to UART0, which is the Nano's **TX** (D1) and **RX** (D0)
pins. A 3.3 V USB-serial adapter there (TX→RX, RX→TX, GND→GND) still shows output when the USB
port is busy or the firmware has broken USB. The USB serial output is one-way, so firmware that
needs typed input should read it from UART0.

## Layout

| Path | Contents |
| --- | --- |
| `src/main.c` | Starts the workers in dependency order |
| `src/config.h` | Pin assignment, timings and task stack sizes |
| `src/dials.*` | ADC sampling and blink-speed mapping |
| `src/timers.*` | Blink countdown and updates from the dial |
| `src/lights.*` | D13 output and the toggle command queue |
| `src/report.*` | Task stack diagnostics |
| `src/lib/` | Nano ESP32 pin map and integer math helpers |
| `test/` | Unit tests that run on the Mac, at the same paths as the code they test |
| `circuit/` | SimulIDE circuit: the Nano ESP32 running `build/release/flash_args` |
| `simulide-screenshot.png` | Wiring diagram from the simulator |
| `CMakeLists.txt` | ESP-IDF project file (run through `task`, not by hand) |
| `cmake/app/CMakeLists.txt` | Build file for our code, kept out of `src/` |
| `scripts/idf.sh` | Runs one command with ESP-IDF's tools on PATH |
| `scripts/gdb.sh` | Starts OpenOCD and GDB for `task gdb` |
| `reference/` | Handbook for the Mastermind and magnetic-sensor projects (static HTML; `task reference`) |
| `Taskfile.yml` | Build, test, run, upload and monitor commands, and their settings |
| `.clang-format`, `.zed/` | Code style and [Zed](https://zed.dev/) settings |

`.clangd` and `compile_commands.json` are generated by `task build` (or `task clangd` after a
build), because they contain paths specific to your machine. compile_commands.json takes ESP-IDF's
defines and include folders for each file in `src/`, and `.clangd` makes the editor's clang read
`src/` like the ESP32's gcc does and `test/` like the Mac's clang.

## References

- [Arduino Nano ESP32 docs, pinout and datasheet](https://docs.arduino.cc/hardware/nano-esp32/)
- [ESP32-S3 datasheet and technical reference manual](https://www.espressif.com/en/support/documents/technical-documents)
- [ESP-IDF programming guide (ESP32-S3)](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/)
- [Espressif QEMU: supported ESP32-S3 features](https://github.com/espressif/esp-toolchain-docs/blob/main/qemu/README.md)
- [Our SimulIDE fork, with the ESP32-S3 and Nano ESP32](https://github.com/dakom/SimulIDE-dev)

## License

[MIT](LICENSE)
