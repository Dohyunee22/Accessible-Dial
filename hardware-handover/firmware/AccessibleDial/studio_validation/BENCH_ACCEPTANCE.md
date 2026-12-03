# Integration acceptance checklist — not yet executed

Use approved classroom test equipment under qualified supervision. This candidate does not add or modify motor drive or haptic hardware. Verify only after both paired target profiles compile. Do not infer target stability from host tests.

| Case | Expected result |
|---|---|
| Browse all 13 pages and every action using rotation only | No button/dashboard needed; labels legible, cancel works; no unintended actuator request |
| Slow, fast, reversed turns, 0/100 boundary | Bounded output, precision on reversal, no menu acceleration |
| Capsule restore, matching ACK | Light and local profile apply in order; pending until receiver confirmation |
| Lost ACK, duplicate/stale ACK, reboot, sensor gap | No local restore commit on uncertain command; state resync; no automatic repeat/rollback |
| Recall after settings change; link reset | Previous confirmed profile restores only on request; link reset invalidates recall |
| Both timers, pause/resume, completion | Countdown independent of stopwatch; completion once; correct numeric units |
| Competing warnings, readback, notification and music | Existing priorities preserved; no decorative playback overrides essential feedback |
| Sound Sculpture, idle exit, interrupted network | Note ordinal matches selection; no brightness changes; fallback status on link loss |
| Ambient unavailable vs valid fresh samples | No fabricated value; valid history range and capsule comparison agree with test data |
| Long session, repeated dwell, reconnect, rapid movement | No duplicate action, unexpected reset, stale output or queue/resource exhaustion |
| Existing visual and audio regression | White/Dark/Contrast unchanged; all original pages and patterns present; inspect actual display and matrix |

Record observed versus expected outcomes, actual latency, any mismatch, and environment/profile versions. No claim of release readiness until target and supervised physical tests pass.
