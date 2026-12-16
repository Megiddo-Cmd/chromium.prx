# Architecture Notes

## Phase 1 boundary

The plugin owns lifecycle, polling, state transitions, and a rendering surface. It does not assume access to undocumented NetFront internals. Browser detection therefore starts as a replaceable adapter and returns `BROWSER_UNKNOWN` until a PSP-side observation confirms a safe signal.

## Overlay boundary

`overlay.c` controls allocation and visibility. `compositor.c` owns pixel format and composition. Keeping these separate allows a future renderer to submit an RGB565 surface without coupling it to PSP thread or plugin lifecycle code.

## Chromium feasibility

Modern Chromium is not a realistic first payload for a 64MB Allegrex target. The next research gate is to measure the existing browser's memory and process behavior, then compare a minimal HTML/CSS renderer or selected Chromium components against the remaining budget. Blink, V8, Skia, and Chromium network code must not be described as ported until each has a reproducible PSP build and hardware test.

## Safety rules

- No Flash0 modification during development.
- No writes into browser-owned memory until a reversible test harness exists.
- All overlay resources are released before `module_stop` returns.
- Avoid blocking the VSH thread; work happens in a dedicated low-priority thread.
