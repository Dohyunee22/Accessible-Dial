# Hardware platform and adaptive IoT roadmap

White & Blocks — software integration milestone, December 2026.

## Why two controllers?

A physical dial need not be tied to one output device. In the proposed architecture, the ESP32-S3 Sender is responsible for interaction, input validation, local services and presentation. A separate ESP32 Receiver is responsible for the connected output and its reported state. The sender can request a change without treating publication as proof of application. Local applications can advance independently of a remote lighting request.

The split also permits software testing in stages: pure logic, platform adapters, virtual transport and finally a supervised physical integration. The subsequent acceptance stage covers electrical compatibility, timing and network behavior.

## Hardware roles and evidence

| Hardware | Role | Evidence / boundary |
|---|---|---|
| AS5600 magnetic encoder | Converts dial movement to angle samples | `angle_input.h` decodes 12-bit values, checks sensor health and resets tracking after invalid or long-gap samples. Actual sampling behavior remains unverified. |
| ESP32-S3 | Input interpretation, local controller and circular display | Active Sender profile is documented in the [handover scope](../../hardware-handover/docs/HARDWARE_AND_SCOPE_KR.md). Current target build remains pending. |
| GC9A01 LCD | Presents the selected function, status and progress | `white_ui_view.h` projects semantic state; `white_ui_render.h` renders the physical display candidate. Host GFX mock is not a real screen. |
| ESP32 / Kepler-ESP A | Connected receiver, report generation and auxiliary feedback | Receiver code implements a brightness output path and state report; actual board compatibility and optical output require measurement. |
| IS31FL3731 | Secondary visual feedback | 9 × 8 logical matrix; 15 pattern modes. Bus readiness is not a measured pixel result. |
| Buzzer | Confirmation, directional cues, readback and sound exploration | Timed note sequences, priority and quiet policy; not speech synthesis. Actual audio is unmeasured. |
| Ambient sensor | Environmental data for contextual preferences | Relative ADC classification; not calibrated lux. Default physical configuration is disabled. |
| Active haptic assembly | Intended additional modality for tactile interaction | Not part of the active motor-free software candidate; separate supervised integration and validation remain pending. |

The project preserves a read-only `Handover::Observation` structure for diagnostics. Its page, mode, option, desired/applied values and availability fields express software state. It provides diagnostic visibility; physical control remains within the device adapter. The [handoff contract](../../hardware-handover/docs/HANDOFF_CONTRACT_KR.md) describes this distinction and the protocol scope.

## What adaptive means here

`ContextServices::Preferences` maintains separate dark and bright bands. A teaching action accepts only a valid band and a confirmed brightness in 0–100. The stored estimate uses a rounded running average with bounded history and an effective weighting capped at eight observations. An explicit preview records the band, value and time; it is invalidated after 30 seconds, a band change or a changed value. Application consumes the preview once and still follows the normal request/report mechanism. This is not a machine-learning training pipeline or continuous autonomous actuation.

`Studio::DNA` is a separate interaction policy: it adjusts bounded fine-mode response based on rapid same-direction clicks, with reversal and normal navigation kept separate. `Studio::Journal` records valid profiles and a previous confirmed state; a restore cannot complete on an unmatched brightness report. The current session Capsules and taught preferences are RAM-based. Existing supported settings and presets use the original persistent format; reboot behavior is documented in the [rotary manual](../../hardware-handover/docs/ROTARY_MANUAL_KR.md).

Environmental alerts and trend views depend on fresh samples; unavailable data must remain unavailable. The default physical ambient and recommendation flags are disabled. The virtual lab can exercise these paths with simulated readings, but that does not establish sensor accuracy.

## Expansion opportunities (proposed, not implemented)

| Application | What can be reused | What would need to be developed or validated |
|---|---|---|
| Study desk / workspace | Lighting profiles, focus timer, stopwatch, visual and audio feedback | Real ambient sensing, device capability discovery, measured response and user evaluation |
| Shared-room controls | Scene selection, explicit preview/approval, accessible state presentation | Authorized per-device requests, preference isolation and privacy controls |
| Equipment status console | Compact rotary navigation, status reporting, fault presentation | Read-only telemetry adapters and domain-specific state semantics; not machine safety control |
| Accessible smart-home interface | Common interaction vocabulary and confirmed-state model | User testing, accessibility evaluation, compatible device integration and secure transport |

A future multi-device architecture could represent each service through a capability contract (supported actions, limits, availability and state-report semantics) and retain the existing controller as a presentation layer. Device-specific safety and authorization must remain outside the generic UI state. Preferences should be inspectable and resettable, and automatic recommendations should remain separate from authorized commands. Reconnection should be made nonblocking before adding more concurrent services.

The existing `node_red_monitor_only.json` provides a read-only observation path in the candidate. Historical writable dashboard flows are not the active release's intended interface. The public web app remains an offline-style virtual demonstration; live browser-to-device control is not claimed.

## Next acceptance milestone

Before treating this as a deployable physical product, the project needs target compilation, supervised integration, actual sensor validity and display/audio evaluation, and measured communication response and repeatability. Report targets such as latency and success rate are goals, not achieved metrics. See the [acceptance record](../../hardware-handover/docs/ACCEPTANCE_KR.md) and [verification](VERIFICATION.md).
