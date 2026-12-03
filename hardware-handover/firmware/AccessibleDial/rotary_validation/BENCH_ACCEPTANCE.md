# Target/bench acceptance — pending

All rows must be executed on the actual paired boards after both integrated target builds succeed. Keep the original Master available for rollback. These are verification criteria, not recorded passes.

| ID | Test | Required observation |
|---|---|---|
| B01 | Compile both profiles | No errors, record toolchain and binary hashes |
| B02 | Browse 13 pages in both directions | Same original Bauhaus visuals, no unrequested PWM change |
| B03 | Enter and leave Light, all steps and endpoints | Exact requested/acknowledged values, no delayed reversal or overflow |
| B04 | Small and slow rotation near dwell threshold | No unintended menu commit; tune threshold against measured noise |
| B05 | Three preset slots and restore/save | Confirmed capture only, correct recall, correct reboot persistence |
| B06 | White/Dark/Contrast, large, idle, auto-home | Existing design preserved and expected behavior |
| B07 | Fresh, disabled, expired ambient data | No recommendation without valid approved input |
| B08 | Sensor dropout and invalid samples | Cancel menu, no replay or phantom change on recovery |
| B09 | MQTT disconnect/reconnect and restart either board | No stale intent; new sync before accepting output changes |
| B10 | Pending, delayed, duplicate, conflicting command | Original session/sequence/ACK guards, latest acknowledged state |
| B11 | Context packet loss and delayed matrix redraw | Lease fallback, no false actual-value assertion |
| B12 | Legacy serial, dashboard, touch input | No mutation in rotary-only profiles; read-only diagnostic remains |
| B13 | Repeated rotation and queue saturation | Bounded queues, no unintended commit, no watchdog reset |
| B14 | Audio exact readback | Matches confirmed brightness; no claim from publish alone |
| B15 | Original display/framebuffer comparison | All 13 pages and 3 themes preserve artwork and layout; only action text changes |
