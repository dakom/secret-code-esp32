# PROJECT_STATUS.md

This file is intended to be edited by you and local coding agents. The website's browser-local progress marks **do not** automatically update it.

## Workspace baseline

- [x] Nano ESP32 toolchain configured (reported by user, Dec 10, 2026)
- [x] Flashing firmware works (reported by user)
- [x] SimulIDE works with user's fork (reported by user)
- [x] Firmware renamed to secret-code; blink starter kept until M1 replaces it
- [x] Serial monitor with crash decoding, and GDB over the built-in USB JTAG, tested on the board (`task monitor`, `task gdb`)
- [ ] Physical parts check against `site/hardware/01-inventory.html`
- [ ] Power-breakout voltage/polarity measured

## Mastermind

- [ ] M1 — Rotary encoder and three buttons
- [ ] M2 — Four WS2812B test pixels through AHCT125
- [ ] M3 — 88-pixel chain and safe power distribution
- [ ] M4 — Pure C Mastermind scoring and state machine
- [ ] M5 — Fully playable two-player game
- [ ] M6 — Physical enclosure and finishing

## Magnetic field lab

- [ ] G1 — Single TMAG5273 I²C read
- [ ] G2 — Both sensors via TCA9548A mux
- [ ] G3 — Calibration, timestamps, and repeatable traces
- [ ] G4 — Final application defined and tested

## Actual GPIO decisions (update on first wiring)

Mastermind proposed: encoder GPIO5,6; SET/CANCEL/SUBMIT GPIO7,8,9; LED data GPIO18.
Magnetic proposed: SDA GPIO11, SCL GPIO12; mux address 0x70; sensors 0x35 on CH0/CH1.

## Test / experiment log

| Date | Project | Milestone | What was physically tested | Evidence / next action |
|---|---|---|---|---|
| 2026-12-10 | Setup | Baseline | User reports successful flashing and SimulIDE operation | Start inventory / choose first milestone |
| 2026-12-10 | Setup | Debug tooling | Flashed debug and release builds over USB; GDB stopped at app_main, hit a breakpoint in light_worker, listed FreeRTOS tasks; monitor decoded boot addresses | Inventory check, then M1 |

## Open questions

- Which final **Mastermind palette**, blank policy, and feedback-color meanings?
- Which exact **physical strip cut layout** and case size?
- What should the **magnetic-sensor project** ultimately measure/do?
- Verify the power-bank model/output capability from the actual label before connecting the LED branch.
