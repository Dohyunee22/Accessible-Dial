# Test records

## Published SIL releases

| Revision | Result | Run |
|---|---|---|
| `f968ef5` | Main CI passed | [47151180970](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/runs/47151180970) |
| `sil-v1.0.0` | Build, browser tests and release passed | [47151883485](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/runs/47151883485) |
| `91d7308` | Core passed; browser Light ACK failed | [47153716800](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/runs/47153716800) |
| `63b2306` | Core passed; browser Timer navigation failed | [47155427561](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/runs/47155427561) |
| `1779d90` | Core and browser tests passed after virtual clock fix | [47157166640](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/runs/47157166640) |
| `sil-v1.1.0` | Build, browser tests and release passed | [47157536520](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/runs/47157536520) |

The last confirmed release includes a static ZIP and SHA-256 file. [Download v1.1.0](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/releases/tag/sil-v1.1.0). The offline angle replay workflow was added in `cb80216`; see [its current runs](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/workflows/angle-input-porting.yml) for results.

## Earlier White & Blocks checks

| Record | Scope |
|---|---|
| [Independent verification](../../hardware-handover/validation/FINAL_INDEPENDENT_VERIFICATION.txt) | 399/399 original manifest entries |
| [Firmware preservation](../../hardware-handover/validation/WHITE_BLOCKS_PRESERVATION.txt) | Source comparison |
| [Host checks](../../hardware-handover/validation/WHITE_BLOCKS_FULL_HOST_RESULTS.txt) | Logic and mock interfaces; 100,000 logical observations |
| [Core tests](../../hardware-handover/validation/WHITE_BLOCKS_WEB_CORE_RESULTS.txt) | 88 non-Light routes, 20,000 fixed-seed events |
| [Blocks tests](../../hardware-handover/validation/BLOCKS_HOST_RESULTS.txt) | 86,957 updates across 52 sessions |
| [Browser tests](../../hardware-handover/validation/WHITE_BLOCKS_WEB_BROWSER_RESULTS.txt) | Desktop/mobile input, app locks and media |
| [Target build status](../../hardware-handover/validation/TARGET_BUILD_STATUS.txt) | Current candidate target build not verified in the recorded release |

The counts describe software tests, not physical trials or a measured reliability rate. Route coverage includes rejected actions. The archive manifest records the earlier distribution; it is not a checksum for the current tree.

## Run the current checks

From the repository root:

```bash
cd hardware-handover/web/white-studio-minimal
bash build.sh
bash test.sh
```

Five Node suites run against the new WASM. See the [web README](../../hardware-handover/web/white-studio-minimal/README.md) for browser checks. For angle samples, see the [replay guide](../../tools/angle-input-porting/README.md).

## Verification stages

The SIL baseline covers deterministic logic and browser interaction. Target compilation, physical display/output measurement, communication latency, ambient sensing, active haptics and accessibility evaluation have separate acceptance criteria.

[Hardware demonstration evidence plan](HARDWARE_DEMO.md).

## Receiver bench milestone (2026-12-05)

Later operator logs confirm both target builds and partial USB-only Receiver testing at baseline `b8a3576`. This supersedes the earlier *build not verified* status for that later baseline only, without rewriting historical SIL release records. [Detailed evidence and limits](RECEIVER_HARDWARE_VALIDATION.md).
