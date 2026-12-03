# Bauhaus Sonic Identity — rotary-only audio profile

Additive audio UX revision of Master Rotary Integrated. The existing visual renderers, matrix patterns, sensor pins, PWM outputs, haptic files and legacy firmware environments remain unchanged. Both devices must use the new paired environments:

- Sender `esp32s3_rotary_sonic`
- Receiver `esp32dev_rotary_sonic`

Audio event names and IDs are shared by byte-identical `sonic_wire.h` headers. Feedback events use the existing MQTT owner/session/replay checks. No independent server control, new motor code, external sound file playback, or UI button is introduced. Audio is best effort: an audio event is not an acknowledgement of successful remote output. Receiver brightness feedback is based on the actual applied change, not an unconfirmed target.

## Sound grammar

- Navigation: ascending/descending two-note cue; option selection short single tone.
- Enter: rising pair; confirmed local action: rising triad; cancellation: descending pair.
- Error/blocked local action: lower two-note cue, rate-limited.
- Actual brightness change: directional cue; endpoints have longer distinct cues.
- Exact readback: existing Morse digit implementation intentionally retained for explicit accessibility readback. It is not the default change cue.
- Guide: rotate to Guide, stop for 1.2 s, rotate from Cancel to SECRET MELODY, stop for 1.2 s. Requires confirmed state. A short monophonic adaptation of Schubert's Die Forelle D.550 vocal opening (transposed from D-flat to C, simplified rhythm) plays once, about 1.5 s. Source: public-domain Mutopia edition, https://www.mutopiaproject.org/cgibin/piece-info.cgi?id=502 and https://www.mutopiaproject.org/ftp/SchubertF/D550/forelle/forelle-a4.pdf . No recording is copied.

Raw-angle movement requests decorative playback stop; the next functional cue or applied brightness also preempts it. Receiver stops decoration on an expired matrix lease or disconnected session. Best effort MQTT may drop events; immediate interruption at the physical buzzer is not guaranteed. Functional cues are prioritized over decorative melody, and warning/readback have higher priority. Playback uses the existing nonblocking scheduler, bounded note array and unsigned timer arithmetic; no extra tasks or delay loops. Transient navigation sounds are rate-limited to 100 ms; warning events to 500 ms.

## Verification

`bash sonic_validation/run_checks.sh` runs new C++ host checks and previous rotary/UI/matrix regression suites. `bash sonic_validation/build_targets.sh` compiles the two new PlatformIO targets without uploading. Host results are in HOST_RESULTS.txt. ESP32 target builds and physical buzzer/sensor/latency validation are still pending; a passive buzzer does not reproduce a piano or marimba timbre. Files in preview/ are synthesized sine-wave references from the actual C++ frequencies/durations, not hardware recordings.

Bench acceptance: verify actual pitch output and audible distinction; rapid rotation and repeated menu selection; stop decorative melody on resumed rotation; reject duplicate or stale events; check actual applied brightness vs requested brightness; disconnect/reconnect; confirm exact readback remains accessible. Verify the unchanged visual UI, matrix and lighting output concurrently. Treat this build as a candidate until paired target compilation and supervised hardware validation are complete.
