# Accessible Dial — Rotary-only firmware integration

## Scope and preservation
This edition adds two opt-in firmware profiles to the existing Master Hardened source, without replacing the existing Bauhaus renderer or any artwork, matrix patterns, audio algorithms, angle decoder, PWM mapping, report pin definitions, configuration defaults, haptic review, historical assets or legacy firmware profiles. The only visual-layer edits are conditional functional instruction strings in the existing frame/view text builders. The 240×240 geometry, typography, glyphs, palettes and three themes remain intact. This is a firmware integration candidate, not hardware-validated final firmware.

New profiles:
- Sender: `esp32s3_rotary_integrated` (existing AS5600 + GC9A01A profile)
- Receiver: `esp32dev_rotary_integrated` (existing Kepler LED/PWM/audio/matrix profile)

Both must be built for the integration; do not mix one integrated firmware with one legacy firmware. No motor output, driver, torque control, pin assignment or power configuration is added or modified. The existing Master is AS5600-based; MT6701 or other sensors require separate validation. Do not infer motor functionality from this code.

## Rotation-only state machine

The Sender loop is the sole owner of the integrated UI model, menu, and control intents. The LCD task receives copies of the model via a single overwrite mailbox and uses the original renderer. If the producer stalls, the LCD copy expires under the original 1.2 s freshness guard. The Receiver loop remains the sole hardware-output owner. MQTT remains the original transport between the two boards, not a separate control UI. The integrated Sender accepts only `?` diagnostics over serial. The integrated Receiver accepts only `?` over serial, disables touch readback and binds to the first `dial_...` query owner in its current connection session. Non-dial dashboard commands are rejected. All existing legacy files and profiles remain available; they are not rotary-only.

| Action | Operation |
|---|---|
| Browse | clockwise next page / counterclockwise previous page, about 30 degrees per menu detent |
| Enter | stop for 1.2 seconds after rotating to an actionable page |
| Select | rotate to option; LCD footer displays selected action |
| Commit | stop for 1.2 seconds after an explicit option movement; no commit on entry alone |
| Light edit | once entered, rotation changes actual requested brightness using original selected step and existing ACK pipeline |
| Exit | 5 seconds of no motion while editing Light or without selecting an option |
| Sleep wake | first full detent wakes existing idle screen without changing brightness |
| Fault | missing/stale sensor, sample gap or unavailable link cancels the menu; output remains at last applied value |

Six raw angle counts of accumulated movement postpone the dwell even when no full detent is reached. Dwell, movement threshold and inactivity times are provisional usability parameters, not hardware measurements. To enter Light from the initial Light page, browse away then back and stop; the initial state is navigation to prevent accidental brightness edits. Read-only Environment and Sensor screens need no edit mode. The original unavailable/pending priority screens override normal page display during faults or unconfirmed writes. Reconnection is automatic.

## 13 pages and outputs

| Existing page | Actual firmware behavior | Automatic matrix context |
|---|---|---|
| Light | Adjust real brightness via validated Sender SET / Receiver apply and ACK; exact current state in LCD | Original applied-brightness bar |
| Environment | Fresh relative ADC from Receiver, no fabricated lux | Existing Ambient pattern, ADC availability guard |
| Trend | Existing bounded ambient history; explicit session clear | Existing Ambient pattern (latest sample; history remains on LCD) |
| Control | Apply 1%, 10%, 25% adjustment step | Numeric selected applied step |
| Suggestion | Explicit approval of fresh enabled ambient recommendation; reject changed or unavailable recommendation | Numeric recommendation / notice |
| Network | Current link/state; explicit resynchronization while connected | Status |
| Sensor | Real angle sensor health, I2C/magnet/stale faults | Diagnostic / notice |
| Accessibility | Exact value audio request; White/Dark/Contrast; large, auto-home, idle; save settings | Original theme-associated pattern |
| Favorites | Three actual confirmed brightness captures and recalls through normal SET/ACK path; explicit save persists | Stored preset number / empty notice |
| Activity | Observed confirmed brightness changes, average; reset session | Count, saturated at 100 |
| Performance | Existing observed UI settle time (not MQTT RTT); reset session | Observation present / unavailable notice |
| System | Uptime/theme; save, restore defaults in RAM, idle, auto-home | Existing light pattern, driven by applied brightness |
| Guide | Actual rotary instructions and exact-value audio request | Guide/direction context |

All fifteen original matrix render modes remain unchanged. The integration uses original patterns as context indicators; the matrix is not a separate configuration interface. Direction arrows follow rotation; pending/fault notice takes precedence; inactive display uses Standby, and at zero brightness inactive display is Off. Context numbers are explicitly not PWM brightness values. ADC in the matrix is locally sampled at the Receiver; the LCD receives its transmitted sample and may lag. The matrix context is sent on the original feedback topic with a distinct validated matrix event, sequence/session checks and a 2.5 s lease, and falls back to status when no fresh context is received. This is best-effort delivery, not a verified matrix ACK or optical proof. Brightness keeps its original separate acknowledged contract. A 5 s idle-owner timeout permits recovery after Sender restart. Source binding is not cryptographic authentication; production broker access controls must limit publishing to the authorized dial and Receiver. Do not use an exposed/untrusted broker.

## Validation boundaries
Run `bash rotary_validation/run_checks.sh` from `AccessibleDial/` (requires g++, Node.js and Python). `HOST_RESULTS.txt` contains results from the current revision, including 14 new test groups, 100,000 randomized state events, 1,515 wire-code combinations, original regression checks, legacy UI/matrix and hardening tests. The static wiring test is not target compilation. `TARGET_BUILD_STATUS.txt` records the missing toolchain. Run `bash rotary_validation/build_targets.sh` in an existing PlatformIO environment to compile both new profiles; this script does not upload or configure hardware. Existing Master validation files are historical and not evidence for the new profile.

The supplied original configurations have blank Wi-Fi SSID and disabled ambient sampling/recommendation. These settings remain unchanged intentionally. With blank SSID the Sender remains isolated simulation; real inter-board communication, ADC and recommendation require existing authorized local network and validated sensor configuration. No secret credentials are included. No hardware, actual LCD timing/legibility, optical LED, audio delivery, motor/haptic feedback, reconnect duration, or real NVS flash endurance was verified. Run bench acceptance tests with approved low-voltage equipment under appropriate supervision, before treating this as deployment-ready.
