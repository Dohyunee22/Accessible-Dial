# Accessible Dial — White Studio / Persistent Time Edition

2026-12-03 · 15 LCD pages · 87 menu labels · 15 logical matrix patterns · browser simulation only.

## Rotary time tools
Light → Timer → Stopwatch → Activity → existing screens. Rotate to browse, wait 1.5 s to enter, rotate to select, wait 2 s to execute. Timer choices: 5/15/25/45 minutes, Resume Timer, Reset Timer, Cancel. Stopwatch: Start/Resume, Reset, Cancel. The earlier Activity routes remain available; starting a clock there redirects to its main screen.

While running, the selected time screen stays visible and does not auto-home or blank. A validated turn in either direction stops the session; the remaining/elapsed value stays visible. After at least 700 ms without a further accepted rotation click, another turn returns to navigation. A natural countdown completion stays at 00:00 / COMPLETE. Stopwatch retains its previous 99-minute bound. Resume uses the held time; reset clears it. Only one foreground clock runs at a time. Timers are RAM-only and reset on browser reload. Optional direct web tools are retained, but the running/result view is automatically brought to Control and other tabs are disabled while locked.

LCD shows MM:SS; LED Matrix uses rounded-up remaining minutes or elapsed whole minutes while a time session owns the display. Local timing remains visible on virtual link loss; a failed sensor blocks rotation. No actual hardware or MQTT connection.

## Build & verify
`bash build.sh` (clang++ wasm32 + wasm-ld + Python 3). Prebuilt site includes the WASM inline and separately. Run `node tests/test_core.cjs`, `node tests/test_concept.cjs`, `node tests/test_handover.cjs`, `python3 tests/time_pages_browser.py` (Playwright/Chromium). `TIME_*_RESULTS.txt` are current checks; older scripts/logs are historical (previous page ordering and concurrent timer behavior). Deploy all contents of `site/` to the existing site. No physical measurements, target compilation or actual Netlify deployment verified here.

The recovered master and browser both use the same `time_session.h` bytes. Existing web adapter is still a simulation, not a target firmware binary. Earlier design gallery, UI assets, audio and sources preserved.
