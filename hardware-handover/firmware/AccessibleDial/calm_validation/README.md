# Calm Studio — input policy candidate

Baseline: Creative Studio Master. Opt-in Sender profile `esp32s3_rotary_calm`; Receiver remains `esp32dev_rotary_studio` (unchanged wire protocol and firmware). All prior profiles remain available. No motor/haptic changes. No physical flashing or target build performed.

- Fine brightness 12° per 1% increment, coarse and navigation 30° per step.
- Menu navigation at most one step per 120 ms; excess clicks discarded, not queued. Motion refreshes dwell independently of accepted steps.
- Enter 1500 ms, apply 2000 ms, idle exit 8000 ms. Sound Sculpture remains 5000 ms. DNA cap 2× for step-1 brightness only.
- Input constants shared by the web WASM and firmware. Browser wheel, keyboard and pointer filtering are virtual adapters. Actual encoder response, haptics and device timing need supervised hardware verification.
- Existing UI renderer, assets, matrix and audio engine unchanged. Only Guide timing text varies with the new profile.

`bash calm_validation/run_checks.sh` runs the new policy test and the complete previous host regression suite. `HOST_RESULTS.txt` and `LEGACY_RESULTS.txt` record actual host runs. The web project separately exercises all 74 menu labels/routes and browser input tests. Historical reports are retained as historical records, not new target verification.
