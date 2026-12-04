# Accessible Dial

![Accessible Dial — White Studio](docs/portfolio/media/white-studio-banner.svg)

**Embedded C++ / Software-in-the-Loop / Adaptive IoT**

[![SIL build and regression](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/workflows/portfolio-web-regression.yml/badge.svg?branch=main)](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/workflows/portfolio-web-regression.yml) · [Verified SIL v1.1.0](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/releases/tag/sil-v1.1.0)

[Live virtual lab](https://accessible-dial-white.netlify.app/) · [Engineering case study](docs/portfolio/ENGINEERING_CASE_STUDY.md) · [Hardware and adaptive IoT](docs/portfolio/HARDWARE_AND_ADAPTIVE_IOT.md) · [Verification](docs/portfolio/VERIFICATION.md) · [Releases](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/releases)

## Problem

A single rotary control must distinguish navigation, local applications and connected-device commands. A transmitted request is not the same as confirmed output. Accessible Dial separates the C++ interaction and state logic from platform adapters so these behaviors can be exercised through software-in-the-loop (SIL) before physical integration. The ESP32-S3 Sender owns interaction and display state; an ESP32 Receiver represents connected output and reports its state.

## System architecture

```mermaid
flowchart LR
    I[Rotary input] --> A[Input adapter]
    A --> C[C++ state controller]
    C --> L[Local services and LCD view]
    C --> S[Request and report contract]
    S -->|MQTT request| R[Receiver output adapter]
    R -->|State report| S
    V[Virtual time, input and receiver] --> W[WebAssembly SIL adapter]
    C -. Shared modules .-> W
    W --> B[Browser virtual lab]
```

The same selected C++ modules drive the firmware candidate and the browser SIL model. Tests exercise bounds, duplicate/stale messages, confirmation semantics, local input ownership and fault recovery without depending on physical peripherals.

| 20,000 virtual input events | 88 non-light routes | 16 LCD pages / 89 menu labels |
|---:|---:|---:|
| Deterministic regression | Navigation coverage | Interface scope |

## Demo

[Open the interactive virtual lab](https://accessible-dial-white.netlify.app/). The live site demonstrates simulated input, state reports and faults; it is served separately from the physical device. [Design and original films](docs/portfolio/DESIGN_GALLERY.md).

## Build and test

Requires clang++ (wasm32), wasm-ld, Node.js 22 and Python 3. From the repository root:

```bash
cd hardware-handover/web/white-studio-minimal
bash build.sh
bash test.sh
python3 -m http.server 8000 --bind 127.0.0.1 --directory site
```

Open http://127.0.0.1:8000. CI builds the WASM from source, executes the five suites, and packages the static site. Tagged `sil-*` revisions publish the verified bundle to Releases. [Web build details](docs/portfolio/WEB_ENGINEERING.md) · [Test evidence](docs/portfolio/VERIFICATION.md).

## Angle input porting support

[Offline angle replay and integration guide](tools/angle-input-porting/README.md) — recorded angle samples → shared C++ UI model → virtual state and ACK. A separate [porting regression workflow](.github/workflows/angle-input-porting.yml) builds from the maintained sources and checks replay, native input logic and existing core regressions. No physical actuator control or target integration claim.

**Current milestone:** SIL and host logic validation; next stage is supervised target build and physical integration. [Source and handover](hardware-handover/) · [Contribution scope](CONTRIBUTIONS.md) · [Development milestones](docs/portfolio/DEVELOPMENT_MILESTONES.md) · [Source ownership](docs/portfolio/SOURCE_OWNERSHIP.md).
