# Accessible Dial — White Studio / Concept Interface

Browser-only, firmware-core-driven virtual laboratory. This edition preserves the original gallery board, both Studio Groove MP4 films, original logos and footer. It adds a concept-aligned web presentation and a direct navigation adapter to the existing C++/WASM state. The physical Sender/Receiver firmware and original Master archives are unchanged.

## Run
Open `site/index.html` or serve `site/` with `python3 -m http.server 8000 --directory site`. Deploy the entire site folder, including assets/media. No backend, actual hardware, motor or MQTT connection. The browser starts with a virtual applied 75% and synthetic ADC 1000 (dark). System Lab can disable the mock sensor or simulate communication and angle-sensor faults. ADC is not lux.

## Navigation
Top-level Control, Stopwatch, Timer, Design Gallery and System Lab. Control groups 12 pages under Control, Personal and Diagnostics. Light: rotate the dial, use arrow keys, wheel, or +/- buttons. Other pages: direct selection or rotate to browse; explicit action buttons execute a single guarded command. The original 13-page, 74-menu firmware rotary API remains for compatibility/testing but is not a duplicate browser menu. No physical controller is attached. The new browser navigation intentionally differs from the physical rotary-only dwell controller.

- **Light:** actual confirmed virtual value, pending ACK, 0/100% limits, original LED matrix; no optimistic application.
- **Environment:** dark/bright/unclassified or missing ADC; recommendation applies a step only with valid context.
- **Control mode:** 1/10/25% and opt-in Dial DNA; fine adjustment uses 12° and coarse 30°; wheel threshold 100 normalized pixels, navigation gate 120 ms, dead zone 25%, held-key repeat suppressed.
- **Recommend:** explicit step application; teach/preview/apply/clear brightness preference, not automatic actuation.
- **Connection / Sensor / System:** virtual transport status, diagnostics, configuration. Link or sensor failure displays a red warning and rejects control actions. Save stores only the original settings payload if browser storage permits it.
- **Accessibility / Audio:** white/dark/high contrast, large text, quiet mode; Morse brightness readback, signature cue, original melody, Sound Sculpture. Browser audio permission button is separate from firmware cue actions. No speech synthesis.
- **Profiles:** three stored brightness presets, three fixed scenes, two full profile capsules, previous profile restore; no independent duplicate brightness state.
- **History / Performance:** ADC history, ambient rhythm, capsule comparison, interaction rhythm and shared session reset.
- **Stopwatch:** separate main tab; elapsed time measured to 0.1 s, pause/resume accumulates elapsed time, explicit reset, 99-minute maximum.
- **Timer:** separate main tab; 5/15/25/45 min, seconds countdown, pause/resume, reset, completion status. Browser time tools share the C++ session clock and continue across tabs, independent of virtual link. Reload resets session-only state. Sound alerts can be delayed or suppressed by browser permissions, link or existing cue policy; visible timer completion does not depend on audio.

## Concept coverage
`tests/CONCEPT_RESULTS.txt` documents checks for all eight board states. Circle, warm ivory, original color palette, warning triangle, waveform, Wi-Fi and gold maximum ring are SVG approximations of the board, not pixel-identical TFT renders. Confirmed and synced labels refer only to the simulated Receiver.

## Build and verification
`bash build.sh` requires clang++ with wasm32 and wasm-ld, Python 3. `node tests/test_core.cjs` checks the original rotary API and 20,000 random events. `node tests/test_concept.cjs` checks new direct actions, guards, exact time semantics and context. `python3 tests/browser_check.py` requires Playwright/Chromium and tests all eight concept states, controls, time tools, responsive layout. `python3 tests/media_check.py` checks both original MP4s. Earlier footer/header/media reports record earlier releases, not new validation. All physical firmware source and shared headers remain unchanged; browser bridge and WASM updated. ESP32 target build, real hardware, actual deployed URL, persistence across reload, sound audibility and other browsers were not verified in this environment.

## Feature detail integration
Preference Learning shows actual recent observations and incremental recommendation. Profiles show saved brightness, theme, audio, sensitivity, ADC and presets. Audio shows the actual policy and active sculpture note; mute and exit are connected to WASM. All virtual, session-only unless explicitly saved by existing settings path. See `tests/FEATURE_RESULTS.txt`.
