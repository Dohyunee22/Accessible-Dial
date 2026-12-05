# Accessible Dial

<img src="docs/portfolio/media/white-studio-banner.svg" alt="Accessible Dial — White Studio" width="360" />

ESP32-S3 · C++ · WebAssembly · MQTT

[![SIL build](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/workflows/portfolio-web-regression.yml/badge.svg?branch=main)](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/workflows/portfolio-web-regression.yml) [![Angle input tests](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/workflows/angle-input-porting.yml/badge.svg?branch=main)](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/workflows/angle-input-porting.yml)

## Overview

Accessible Dial is a rotary interface developed for an embedded systems course in 2026. A single dial navigates menus, adjusts connected-device settings and operates local applications. Input handling and output state are separated so the interaction logic can be tested before integrating physical peripherals.

The browser lab uses selected firmware C++ modules compiled to WebAssembly for software-in-the-loop (SIL) testing.

## Demo

<a href="https://accessible-dial-white.netlify.app/">
  <img src="docs/portfolio/media/sil-light-preview.png" alt="SIL demo: rotary controls, LCD and virtual brightness" width="680" />
</a>

[Open virtual lab](https://accessible-dial-white.netlify.app/) · [Download SIL v1.1.0](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/releases/tag/sil-v1.1.0) · [Design gallery](docs/portfolio/DESIGN_GALLERY.md)

*Source-built SIL screenshot. Rotate the dial to navigate, change brightness or use Timer, Stopwatch and Blocks.*

## Architecture

```mermaid
flowchart LR
    I[Rotary input] --> A[Input adapter]
    A --> C[C++ controller]
    C --> L[LCD / local services]
    C -->|MQTT request| R[Receiver]
    R -->|State report| C
    C -. Shared modules .-> W[WASM / SIL lab]
```

The diagram shows the firmware structure and its shared SIL model. The browser supplies virtual input, time and receiver reports.

## Implementation

- **Input ownership.** The active mode determines whether rotation browses pages, changes a value or controls a local application. Running timers and games consume their own input.
- **Request and report.** Requested brightness and confirmed brightness are separate states. A matching report updates the confirmed value; stale reports and link failures are handled by the state logic.
- **Shared controller.** The SIL build uses 15 common headers from the maintained firmware tree. An offline angle replay tool exercises the same UI model using timestamped CSV samples.

[Controller notes](docs/portfolio/ENGINEERING_CASE_STUDY.md) · [Firmware and source layout](docs/portfolio/SOURCE_OWNERSHIP.md) · [Angle replay](tools/angle-input-porting/README.md)

## Verification

| Check | Coverage at SIL v1.1.0 |
|---|---|
| Core regression | 5 suites; 20,000 fixed-seed virtual events |
| Menu navigation | 88 non-Light routes, including guarded actions |
| ACK boundary | 100 timer, stopwatch and game exit sequences |
| Chromium | Desktop and mobile interaction, app locks and virtual ACK |

[Release CI run](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/runs/47157536520) · [Test records](docs/portfolio/VERIFICATION.md)

The verified milestone is SIL v1.1.0. Target compilation and physical integration have separate acceptance criteria.

## Build & run

Requirements: clang++ with wasm32 support, wasm-ld, Node.js 22 and Python 3.

```bash
cd hardware-handover/web/white-studio-minimal
bash build.sh
bash test.sh
python3 -m http.server 8000 --bind 127.0.0.1 --directory site
```

Open http://127.0.0.1:8000. Generated HTML and WASM are kept out of Git; tagged SIL releases package the tested site with a SHA-256 checksum.

[Browser test setup](hardware-handover/web/white-studio-minimal/README.md) · [Hardware scope](docs/portfolio/HARDWARE_AND_ADAPTIVE_IOT.md) · [Source layout](docs/portfolio/SOURCE_OWNERSHIP.md)

## Project scope

Software and interface integration: interaction requirements, controller and browser integration, test coordination and release preparation. [Project responsibilities](CONTRIBUTIONS.md) · [Development history](docs/portfolio/DEVELOPMENT_MILESTONES.md)

## Receiver hardware validation (2026-12-05)

Both ESP32 targets compiled successfully. USB-only Receiver diagnostics reported 101/101 setting sweep, 50/50 repeated commands and 158/158 matrix status responses. Temporary audio audition completed three 29-pattern cycles. These are command-level results; full optical, acoustic and end-to-end hardware verification remains open. REAL CUBE is excluded; CdS is planned. [Evidence and limitations](docs/portfolio/RECEIVER_HARDWARE_VALIDATION.md) · [Diagnostic tools](tools/hardware-validation/README.md)
