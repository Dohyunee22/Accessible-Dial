# Accessible Dial

### Adaptive Interface Engineering · White & Blocks

**One interface. Multiple possibilities.**

An experimental embedded interaction system that brings together rotary control, accessible visual feedback, connected devices and functional product design.

[Interactive web demo](https://accessible-dial-white.netlify.app/) · [Latest integration](hardware-handover/) · [Independent verification](hardware-handover/validation/FINAL_INDEPENDENT_VERIFICATION.txt)

![Original White Edition design](hardware-handover/web/white-studio-minimal/site/assets/original-ui-board.png)

## Overview

Accessible Dial explores a unified, rotation-based interaction model for lighting, time services, personalization and local applications. The current release integrates an embedded software candidate with a browser-based virtual prototype. The browser simulates device behavior; it does not control physical hardware.

| Interface pages | Menu labels | Virtual test events |
|---:|---:|---:|
| 16 | 89 | 20,000 |

## Key features

| Area | Implementation |
|---|---|
| Interaction | Rotary navigation and continuous brightness adjustment |
| Accessibility | White at boot; Dark and High Contrast alternatives |
| Personalization | Preferences, presets and contextual services |
| Time services | Persistent timer and stopwatch; bidirectional stop |
| Local application | Rotary-controlled Blocks mini-game |
| Feedback | Visual and sonic interaction; 15 logical matrix patterns |
| Connectivity | MQTT command and state synchronization logic |
| Browser | C++/WebAssembly simulation, shortcuts, left/right controls, drag and keyboard |

## System architecture

```mermaid
flowchart TD
    A[Rotary Input] --> B[Input Processing]
    B --> C[Interface Controller]
    C --> D[State Management]
    D --> E[LCD Interface]
    D --> F[Time Services]
    D --> G[Blocks Engine]
    D --> H[Adaptive Services]
    D --> I[Communication Layer]
    I --> J[Receiver Controller]
    J --> K[Logical Output State]
    C -. Shared C++ Logic .-> L[WebAssembly Simulator]
```

The diagram represents the software architecture, not a verified electrical or physical deployment.

## Engineering

- Embedded systems: ESP32-S3/ESP32 firmware candidate, C++, modular state management and input validation.
- Connected systems: MQTT communication, command acknowledgement, duplicate-message protection, state synchronization and recovery logic.
- Interface engineering: context-dependent rotary navigation, persistent time-service screens, visual themes and sound feedback.
- Web engineering: shared C++ interaction logic, WebAssembly, responsive HTML/CSS/JavaScript and virtual device simulation.
- Reliability: host regression tests, browser tests, reproducible web builds and release-integrity checks.

## Software validation

| Verification area | Recorded result |
|---|---|
| Master integrity | 399/399 manifest entries matched |
| Firmware preservation | 202/202 files matched previous candidate |
| Non-light menu routes | 88 tested |
| Virtual input events | 20,000 tested |
| Host regression and browser checks | Passed |
| Web build reproducibility | Verified |
| ESP32 target builds and physical tests | Pending |

These are recorded software-level results, not physical reliability or measured device performance.

[Host checks](hardware-handover/validation/WHITE_BLOCKS_FULL_HOST_RESULTS.txt) · [Web core checks](hardware-handover/validation/WHITE_BLOCKS_WEB_CORE_RESULTS.txt) · [Browser checks](hardware-handover/validation/WHITE_BLOCKS_WEB_BROWSER_RESULTS.txt) · [Independent final verification](hardware-handover/validation/FINAL_INDEPENDENT_VERIFICATION.txt)

## Design language

Bauhaus-inspired geometric composition, primary-color accents, functional simplicity and coherent visual and sonic interaction.

### Design gallery

- [Original Design / White Edition](hardware-handover/web/white-studio-minimal/site/assets/original-ui-board.png)
- [Studio Groove — Landscape](hardware-handover/web/white-studio-minimal/site/assets/media/studio-groove-16x9.mp4)
- [Studio Groove — Portrait](hardware-handover/web/white-studio-minimal/site/assets/media/studio-groove-9x16.mp4)

## Contributions & project ownership

### Project Initiator & Development Lead

**[@Dohyunee22](https://github.com/Dohyunee22)**

Lead responsibility for project initiation, requirements definition, system and interface design direction, development coordination, integration and software validation management.

- Original concept and product ideation
- System architecture direction and requirements engineering
- Adaptive rotary interaction, accessibility and UI/UX direction
- Embedded software integration and IoT architecture direction
- Visual identity and sonic interaction direction
- Web simulation and deployment management
- Reliability and validation management
- Technical documentation, version control and release management
- Hardware integration planning

Additional contributors are credited according to their verified contributions. This section describes project leadership and responsibilities, not exclusive authorship of all source code.

## Repository structure

| Path | Purpose |
|---|---|
| [hardware-handover/](hardware-handover/) | Latest software integration candidate |
| [hardware-handover/firmware/](hardware-handover/firmware/) | Firmware and supporting modules |
| [hardware-handover/docs/](hardware-handover/docs/) | Technical documentation |
| [hardware-handover/validation/](hardware-handover/validation/) | Verification records |
| [web/white-studio-minimal/](web/white-studio-minimal/) | Web source and static application |

Earlier development stages remain in the repository history. For the current release, start with the [handover overview](hardware-handover/README.md).

## Development status

| Area | Status |
|---|---|
| Concept and requirements | Complete for current release |
| Software integration and rotary interface | Software candidate complete |
| Web simulation and regression tests | Complete for current release |
| ESP32 target compilation | Pending |
| Physical integration and measurements | Pending |
| Active haptic implementation | Pending |

The current release is a software-validated integration candidate. Physical operation, compatibility and communication performance require supervised bench validation. Synchronous MQTT reconnection may temporarily delay interface updates during connection failures.

---

**Accessible Dial** · Adaptive Systems · Embedded Engineering · Interaction Design
