# ESP32-S3 Electronics Lab — reference handbook

A small static website that guides two projects:

1. **Physical Mastermind:** 88 WS2812B LEDs, rotary encoder, three physical buttons, AHCT125 buffer, Nano ESP32.
2. **Dual 3D magnetic sensors:** two TMAG5273 breakouts, Qwiic shield, eight-channel TCA9548A mux, Nano ESP32.

## Open the website

From the project root:

```bash
task reference          # then open http://localhost:8000
```

The pages also open directly from disk (`site/index.html`), but search only works when served.

## What's here

- `site/` — the handbook: plain HTML pages, `assets/site.css`, `assets/site.js`, and SVG diagrams in `assets/`. No build step; edit the HTML and SVG files by hand.
- `site/hardware/01-inventory.html` — the full parts list, with part numbers and store links.
- `AGENTS.md` — constraints and workflow instructions for coding agents.
- `PROJECT_STATUS.md` — durable milestone progress; edit it as work happens.
- `examples/mastermind_score.c` — portable, unit-testable scoring example.

Tell your coding agent: **"Read `reference/AGENTS.md`, `reference/PROJECT_STATUS.md`, and the next milestone in `reference/site/`, then inspect the actual code before modifying anything."**

## Editing the handbook

- To add a page, copy an existing one, then add it to the sidebar `<nav>` in **every** page (the sidebar is also what search and the previous/next links rely on).
- Search reads the pages live, so editing a page's text is all it takes to make it searchable.
- "Mark page complete" progress is stored in the browser only and does **not** update `PROJECT_STATUS.md`.

## Accuracy and scope

The inventory is compiled from the purchase orders and hardware on hand, not from a shipment invoice. Official component sources are in `site/reference/03-sources.html`. The flashing/simulation setup is treated as done; no general ESP32 install/debugging chapters are included. The magnetic project's final end use is not yet specified and is an explicit design gate.
