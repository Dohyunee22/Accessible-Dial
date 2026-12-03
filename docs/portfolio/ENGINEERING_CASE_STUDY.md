# Engineering case study — Accessible Dial

**White & Blocks · software integration candidate · 2026-12-03**

## Problem and design constraints

The project uses a single rotary input as an alternative to multi-button navigation. Software-in-the-loop separates the controller from peripheral and transport adapters so deterministic interaction and fault scenarios can be exercised ahead of target integration. The software must distinguish browsing, selecting, editing and active local applications, keep pending device state distinct from confirmation, and present failures without implying a successful physical action. Accessibility is a design objective; user testing and accessibility compliance have not been established.

## Architecture and trade-offs

| Decision | Reason | Trade-off / limitation |
|---|---|---|
| Rotary-first navigation and dwell selection | Reduce separate physical controls | Dwell adds time and requires clear mode feedback |
| Separate desired and applied values | A transmitted request is not proof of receiver application | Requires explicit pending, matching report and recovery logic |
| Local time session | Keep the active clock visible and prevent accidental page changes | Rotation is consumed as stop before ordinary navigation |
| Local Blocks engine | Reuse the existing input vocabulary without mixing it with lighting commands | Six-column board and dwell rotation are simplified game mechanics |
| Shared C++ modules in WebAssembly | Reduce divergent browser and firmware interaction logic | Browser peripherals and network are still simulated |
| Incremental display updates for Blocks | Avoid unnecessary redraws | Actual LCD refresh rate has not been measured |
| Keep earlier communication contract | Minimize compatibility changes across releases | Synchronous MQTT reconnection can delay updates |

## Module map

All paths below refer to the current `hardware-handover/` candidate.

| Module | Responsibility |
|---|---|
| [rotary_ui.h](../../hardware-handover/firmware/AccessibleDial/Sender_v3/include/rotary_ui.h) | Navigation and semantic input state |
| [white_ui_core.h](../../hardware-handover/firmware/AccessibleDial/Sender_v3/include/white_ui_core.h) | Interface model and control logic |
| [time_session.h](../../hardware-handover/firmware/AccessibleDial/Sender_v3/include/time_session.h) | Local timer/stopwatch session and input ownership |
| [block_game.h](../../hardware-handover/firmware/AccessibleDial/Sender_v3/include/block_game.h) | Bounded local board, piece motion, collision and clearing |
| [white_ui_view.h](../../hardware-handover/firmware/AccessibleDial/Sender_v3/include/white_ui_view.h) | Display projection |
| [state_contract.h](../../hardware-handover/firmware/AccessibleDial/Sender_v3/include/state_contract.h) | Report and state identity logic |
| [session_guard.h](../../hardware-handover/firmware/AccessibleDial/Receiver_v5/include/session_guard.h) | Receiver session/sequence checks |
| [bridge.cpp](../../hardware-handover/web/white-studio-minimal/source/bridge.cpp) | WebAssembly interface and virtual device bridge |

## Example: command confirmation

```mermaid
sequenceDiagram
    participant U as Virtual input
    participant S as Interface model
    participant R as Simulated receiver
    U->>S: Request new brightness
    S->>S: Show pending, retain confirmed value
    S->>R: SET request
    alt Matching state report
        R-->>S: Report applied value
        S->>S: Update confirmed state
    else Missing or invalid report
        S->>S: Remain pending or unavailable
    end
```

This is a logical example, not a measured packet trace. An application-level confirmation is not proof of measured light intensity. Session/sequence guards are not network authentication. The existing publish path uses QoS 0, so an end-to-end QoS 1 guarantee is not claimed.

## Example: persistent time and Blocks

The timer and stopwatch retain display ownership during execution and retain results after stop. Rotation in either direction stops an active clock; the following navigation is separated by a quiet interval. Blocks uses a bounded 6 × 12 board and seven piece types; left/right movement, rest-to-rotate and automatic fall form a rotation-first interaction. Local application inputs are consumed before ordinary brightness handling. The software checks mutual exclusion and state bounds.

## Engineering outcome

The candidate exposes 16 pages, 89 menu labels and 15 logical matrix patterns. Host and browser verification cover navigation, request/confirmation behavior, failure guards, local applications and reproducible web output. The 20,000-event deterministic test is an invariant check, not a field reliability measure.

See [verification](VERIFICATION.md) and [original integration contract](../../hardware-handover/docs/HANDOFF_CONTRACT_KR.md) for evidence and remaining limitations.

## Implementation details that matter during integration

The input layer resets angle tracking when the sensor reading is unhealthy or a sample gap exceeds the configured window. This avoids inferring rotation through unavailable data. The interaction controller consumes navigation, dwell and edit intents rather than assigning every encoder movement to brightness. The time and game services take ownership of inputs while active and retain their result states. The game module is bounded and does not depend on GPIO or MQTT.

The presentation layer translates model state into semantic views before drawing. The receiver independently handles its logical output and reports capability status. The handover observation is diagnostic only. These separations make it possible to test the same algorithms in C++ host suites and the browser without conflating virtual output with physical output.

For a hardware-focused explanation, see [hardware and adaptive IoT](HARDWARE_AND_ADAPTIVE_IOT.md). The [web engineering notes](WEB_ENGINEERING.md) explain the freestanding WASM build and browser adapter.
