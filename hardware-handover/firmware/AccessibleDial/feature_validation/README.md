# Hardware feature integration (candidate, not target-qualified)

New paired profiles: Sender `esp32s3_rotary_features`, Receiver `esp32dev_rotary_features`.
Existing AS5600/GC9A01 input and display, Receiver RGB LED/matrix/ADC/touch/buzzer and MQTT paths are retained. No new motor driver or torque/FOC output is added. MT6701 is not an AS5600 substitute without a dedicated validated driver. The report's 2804 BLDC/MS8313 power-stage work remains outside this release; haptic review remains virtual.

- Preference: explicit confirmed sample teaching, separate bright/dark bands, bounded eight-sample display history; rounded incremental mean. No automatic brightness change. RAM session.
- Capsule/Recall: brightness, theme, sensitivity, quiet/audio request, favorites and ambient metadata. Brightness restoration follows existing ACK gate; ambient is metadata, not a sensor override. RAM session; no reboot persistence for capsules/preferences.
- Quiet: sender policy uses normal/quiet/mute, refreshes at 1 s when available; receiver expires policy at 3 s and returns to normal. Existing validated sonic event channel/owner/replay gate used. No extra brightness command. Receiver mutes incoming sounds when muted, suppresses ordinary remote brightness and navigation cues when quiet; explicit confirmation/readback/alerts may still play in quiet. Policy is best-effort, not ACK-confirmed; pairing both new profiles is required. Verify network failure, policy expiration, receiver local sound, and actual buzzer with supervised bench testing.
- Activity: adjacent to Light in new physical browse order; existing combined Activity menu retains separate focus/watch operations, not yet separate physical top-level pages. Stopwatch resumes elapsed time, caps at 99 minutes. Physical display retains minute-level projection.
- Sound Sculpture: existing eight-note C5–C6 path and matrix mapping retained. No sampled audio or motor output.

Host tests: `bash feature_validation/run_checks.sh`, historical regression: `bash calm_validation/run_checks.sh`. These do not compile Arduino hardware main.cpp. PlatformIO unavailable in build environment; target build, hardware I/O and paired MQTT timing remain unverified. Do not flash as a validated release. Use supervised bench validation before hardware use.
