# Software Test Cases

## WebAssembly Basic Self-Test

| Category | Cases |
|---|---:|
| LCD pages across three themes | 39 |
| Matrix modes across 101 brightness values | 1515 |
| Numeric audio patterns | 101 |
| Rotary movement basic case | 1 |
| Total | 1656 |

The LCD checks include view selection and
nonuniform framebuffer output.

The matrix checks include logical pixel bounds.

The audio checks verify nonempty logical patterns.

These are basic coverage checks, not a complete
pixel-level or end-to-end browser regression.

## View Metadata Tests

| Category | Cases |
|---|---:|
| LCD pages and themes | 39 |
| Pending state | 1 |
| Unavailable state | 1 |
| Simulation state | 1 |
| Total | 42 |

## Master Hardening Scenarios

Recorded coverage includes:

- Conflicting duplicate ambient sample.
- Out-of-order ambient sample.
- Duplicate sample freshness handling.
- Ambient timestamp rollover.
- Disabled recommendation behavior.
- Recovery after snapshot expiration.
- Incorrect confirmation value.
- Timeout and delayed confirmation.
- Connection loss and recovery.
- Expired transient context.

## Additional Browser Acceptance Tests

These manual checks remain to be documented:

- Rotary drag and keyboard input.
- Theme changes across all pages.
- Studio and Hardware View switching.
- Mobile responsive layout.
- Audio activation and cancellation.
- Fault injection controls.
- Browser settings restoration.

## Physical Validation

Physical integration and actual communication
measurements remain pending.
