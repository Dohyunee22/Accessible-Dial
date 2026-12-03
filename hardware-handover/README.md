# Accessible Dial — Persistent Time Edition

December 2026 · Hardware integration candidate

Independent Timer and Stopwatch screens follow Light in the rotary navigation sequence. Time remains visible while running, with MM:SS updates, bidirectional stop, retained results, natural countdown completion, and a 700 ms input guard.

- 15 LCD pages, 87 menu entries, 15 logical matrix patterns
- Timer: 5, 15, 25, 45 minutes; pause/stop, resume, reset
- Stopwatch: start, stop, resume, reset; existing 99-minute limit
- One active time tool at a time; legacy Activity routes share state
- Sender: `esp32s3_rotary_time`; Receiver: `esp32dev_rotary_handover`
- Host, WASM and Chromium validation passed; target compilation, physical verification and active haptic integration remain pending

## Resources

- [Start here](START_HERE_KR.md)
- [Rotary manual](docs/ROTARY_MANUAL_KR.md)
- [Hardware scope](docs/HARDWARE_AND_SCOPE_KR.md)
- [Integration contract](docs/HANDOFF_CONTRACT_KR.md)
- [Acceptance checklist](docs/ACCEPTANCE_KR.md)
- [Host validation](validation/TIME_HOST_RESULTS.txt)
- [Web core validation](validation/TIME_WASM_RESULTS.txt)
- [Browser validation](validation/TIME_BROWSER_RESULTS.txt)
- [Target build status](validation/TARGET_BUILD_STATUS.txt)
- [Web source](web/white-studio-minimal/)

This public distribution excludes internal reports, original archives and private reference copies. The web simulator is not a live hardware controller. Historical validation records describe their own versions.
