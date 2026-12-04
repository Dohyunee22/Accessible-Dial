# Hardware and context features

The Sender handles the dial, display model and local applications. The Receiver handles connected output and reports its state. The browser runs a virtual version of this arrangement, without a real MQTT connection.

## Hardware scope

| Part | Intended role / current status |
|---|---|
| ESP32-S3 Sender | Input, interface and local services; target compilation is a separate acceptance stage. |
| ESP32 Receiver | Connected output and state reports; physical output measurement is a separate acceptance stage. |
| AS5600 | Encoder candidate; actual sensor configuration and sampling need confirmation. |
| GC9A01 | Circular LCD; renderer has host mock checks, not physical display measurements. |
| IS31FL3731 | Matrix feedback, 9 × 8 logical layout and 15 patterns. |
| Buzzer | Timed note patterns and confirmation cues; actual audio not measured. |
| Ambient sensor | Relative ADC bands, not calibrated lux; disabled by default. |
| Active haptics | Separate physical integration work; not part of the current motor-free candidate. |

See [handover scope](../../hardware-handover/docs/HARDWARE_AND_SCOPE_KR.md) and [state contract](../../hardware-handover/docs/HANDOFF_CONTRACT_KR.md) for the original technical details. `Handover::Observation` is read-only diagnostic data.

## Context features

`ContextServices::Preferences` stores separate estimates for dark and bright conditions. A teaching action uses valid ambient data and confirmed brightness. The estimate is a bounded running average (effective weight at most eight observations). Applying a preference requires a preview, which expires after 30 seconds or a change in context. The usual request/report logic still applies.

`Studio::DNA` adjusts fine-mode response to repeated same-direction clicks. `Studio::Journal` stores session profiles and a previous confirmed state. A restore requires a matching report. These session features are RAM-based; existing supported settings use the original persistent format.

This is rule-based behavior, not a trained ML model. The web demo uses simulated ambient readings. The candidate includes a read-only Node-RED monitor; historical writable flows are not the current interface.

## Target acceptance

Target acceptance covers sensor accuracy, response time, multi-device authorization and accessibility evaluation. The current scope is interface logic for connected devices, not safety-critical equipment control. See the [acceptance notes](../../hardware-handover/docs/ACCEPTANCE_KR.md) and [verification](VERIFICATION.md).
