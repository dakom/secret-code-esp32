# AGENTS.md — local coding-agent contract

Read this before changing code for either project.

## Context

- Two **Arduino Nano ESP32 / ESP32-S3** boards are available.
- User has **ESP-IDF, flashing, and a working SimulIDE fork** already configured. Don't recreate the setup unless requested.
- User prefers **C**, hardware understanding, and maintaining their own **callback/timer/event** infrastructure. ESP-IDF/FreeRTOS exist underneath, but do not substitute an unrelated FreeRTOS-heavy architecture without justification.
- The **Mastermind** project is a tactile 10-attempt, 4-slot WS2812B board game with a rotary encoder and SET/CANCEL/SUBMIT buttons; use SN74AHCT125N for 3.3→5V LED data.
- The **magnetic project** is confirmed only as two TMAG5273 sensors over Qwiic mux; don't invent its eventual application.

## Before making edits

1. Inspect **actual repository files and build configuration**; the handbook does not contain the project source.
2. Read `PROJECT_STATUS.md` and the relevant step in `site/mastermind/` or `site/magnets/`.
3. Inspect the real hardware connection table and confirm whether the proposed GPIO assignments were adopted.
4. Check ESP-IDF API signatures against the **version installed in the user's repo**; docs may target another release.
5. State **expected behavior, acceptance test, and non-goals** for the next milestone.

## When implementing

- Keep small pure C modules host-testable.
- Keep hardware side effects behind explicit interfaces (input events, LED strip, I²C bus).
- Favor the user's existing callbacks, slotmaps, heap timers, and concurrency choices if sound.
- Avoid dynamic allocation in ISR paths and unbounded ISR work.
- Keep hardware pin numbers (actual GPIOs), electrical voltage assumptions, and bus addresses explicit.
- Do not silently edit the physical wiring design to match a convenient code default.
- Never power 5 V strips through ESP32 GPIO or 3V3.
- Build/tests are necessary but cannot certify power wiring; mark real-hardware-only checks as such.

## After implementing

1. Run/describe host tests and ESP-IDF build; say what was **actually** executed.
2. Report simulator observations separately from physical testing.
3. Update `PROJECT_STATUS.md`: current milestone, acceptance evidence, pin changes, next step.
4. The handbook in `site/` is hand-edited HTML with no build step. When adding a page, add it to the sidebar `<nav>` in every page.
5. Keep the README and handbook links working.
