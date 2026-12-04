# Controller notes

The same dial has to browse pages, select options and adjust values. Treating every rotation as a brightness change would interfere with local apps. The controller handles input according to the current page and mode instead.

## Interaction

| Decision | Reason |
|---|---|
| Rotate to browse; dwell to select | Avoid extra physical buttons. Dwell adds a short delay. |
| Keep requested and applied values separate | Sending a request does not confirm receiver output. |
| Lock the active time or game page | Rotation stops a running clock or moves a block rather than navigating away. |
| Reuse selected firmware headers in the browser | Keep the interaction model consistent without simulating every peripheral. |

The timer and stopwatch retain the stopped result. Blocks uses a 6 × 12 board and seven piece types. Both services consume their own input before lighting logic can handle it. Actual LCD refresh rate is not measured; synchronous MQTT reconnection can delay updates.

## Code

| File | Role |
|---|---|
| [`rotary_ui.h`](../../hardware-handover/firmware/AccessibleDial/Sender_v3/include/rotary_ui.h) | Navigation and menu input |
| [`white_ui_core.h`](../../hardware-handover/firmware/AccessibleDial/Sender_v3/include/white_ui_core.h) | Interface state |
| [`time_session.h`](../../hardware-handover/firmware/AccessibleDial/Sender_v3/include/time_session.h) | Timer and stopwatch |
| [`block_game.h`](../../hardware-handover/firmware/AccessibleDial/Sender_v3/include/block_game.h) | Board and piece logic |
| [`white_ui_view.h`](../../hardware-handover/firmware/AccessibleDial/Sender_v3/include/white_ui_view.h) | Display model |
| [`state_contract.h`](../../hardware-handover/firmware/AccessibleDial/Sender_v3/include/state_contract.h) | Request/report state |
| [`session_guard.h`](../../hardware-handover/firmware/AccessibleDial/Receiver_v5/include/session_guard.h) | Session and sequence checks |
| [`bridge.cpp`](../../hardware-handover/web/white-studio-minimal/source/bridge.cpp) | Virtual device and WASM interface |

## Example: brightness request

```mermaid
sequenceDiagram
    participant U as Input
    participant S as Controller
    participant R as Receiver model
    U->>S: Change brightness
    S->>R: SET request
    Note over S: Show pending, keep previous applied value
    alt Matching report
        R-->>S: State report
        S->>S: Update applied value
    else Invalid or missing report
        S->>S: Pending or unavailable
    end
```

This illustrates the state logic, not a measured network trace. The publish path uses QoS 0; the application report is not proof of measured brightness or network authentication.

Angle tracking resets after invalid readings or a long sample gap. The [offline replay tool](../../tools/angle-input-porting/README.md) is available to check recorded angle data before integrating the actual sensor code.

See [test records](VERIFICATION.md) for coverage and [the handoff contract](../../hardware-handover/docs/HANDOFF_CONTRACT_KR.md) for the state definitions. Accessibility is a design goal, not a certification or user-study result.
