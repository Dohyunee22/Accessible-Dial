# Verification and reproducibility

## Recorded evidence for White & Blocks

| Test level | Evidence | Interpretation |
|---|---|---|
| Archive integrity | [Final verification](../../hardware-handover/validation/FINAL_INDEPENDENT_VERIFICATION.txt) | 399/399 manifest entries; not a functional test |
| Source preservation | [Preservation](../../hardware-handover/validation/WHITE_BLOCKS_PRESERVATION.txt) | Previously verified firmware files retained |
| Host tests | [Host results](../../hardware-handover/validation/WHITE_BLOCKS_FULL_HOST_RESULTS.txt) | Logic and mock interfaces, not a target build |
| WASM tests | [Core results](../../hardware-handover/validation/WHITE_BLOCKS_WEB_CORE_RESULTS.txt) | 88 menu routes and 20,000 deterministic events, among other checks |
| Browser tests | [Browser results](../../hardware-handover/validation/WHITE_BLOCKS_WEB_BROWSER_RESULTS.txt) | Interaction and presentation in Chromium |
| Target build | [Target status](../../hardware-handover/validation/TARGET_BUILD_STATUS.txt) | Not performed for this release |

## Reproduce the pure web-core checks

With Node.js installed, from the repository root:

```bash
cd hardware-handover/web/white-studio-minimal
node tests/test_core.cjs
node tests/test_concept.cjs
node tests/test_handover.cjs
node tests/test_blocks_web.cjs
```

These tests load the checked-in `site/core.wasm`. They check navigation, logical ACK behavior, preferences, timer/stopwatch state, fault gates, game rules and bounded outputs. The 20,000-event sequence uses a fixed seed; it does not represent 20,000 physical trials. All four scripts were also rerun on the public release archive during this portfolio documentation update and passed.

## Additional reproduction paths

- The [web README](../../hardware-handover/web/white-studio-minimal/README.md) specifies the clang++/wasm-ld/Python build and Playwright/Chromium checks.
- The [host check entry point](../../hardware-handover/check_host.sh) invokes the historical and current host suites; use its documented prerequisites. This portfolio update reran the web-core suite, not a fresh complete host run.
- The repository's `portfolio-web-regression` workflow runs only the four Node checks on committed WASM. Its GitHub-hosted result is pending until the workflow actually runs. It does not establish source rebuild equivalence, target compilation or hardware safety.

## Open validation items

| Item | What remains unknown |
|---|---|
| ESP32 target build | Compatibility of the current profiles with the installed toolchain |
| Physical LCD and output | Refresh rate, readability, actual output behavior |
| Connectivity | Real response times and repeatability; synchronous reconnection impact |
| Ambient sensing | Sensor capability and recommendation behavior in the actual configuration (disabled by default) |
| Accessibility | Usability and accessibility outcomes with intended users |
| Active haptic integration | Independent supervised physical verification |

No physical success percentage, safety certification, or field performance claim is made. Do not interpret the mock tests or a green CI result as physical deployment approval.

## Representative invariants

| Check | Assertion and evidence |
|---|---|
| Route coverage | All 88 non-Light paths are reached; guarded and rejected actions are counted as paths, not successful actuation. |
| Game engine | 86,957 deterministic updates in 52 sessions; valid piece placement and bounded cells, rotation, clearing and clock wrap. [Blocks log](../../hardware-handover/validation/BLOCKS_HOST_RESULTS.txt) |
| State observations | 100,000 logical observations cover freshness and absence of false live-confirmed states. [Host log](../../hardware-handover/validation/WHITE_BLOCKS_FULL_HOST_RESULTS.txt) |
| Physical display adapter | Actual renderer header compiled with a mock GFX API; checks bounds, incremental update and exit redraw. Not a target build. |
| Media and interaction | Desktop/mobile browser input, active session guards, video controls and mutual pause. [Browser log](../../hardware-handover/validation/WHITE_BLOCKS_WEB_BROWSER_RESULTS.txt) |

For this documentation revision, the attached master was extracted, all 399 manifest entries were checked and the four committed WASM test scripts were rerun successfully. No new hardware or browser run was performed in this revision. Counts from different suites are not additive.
