# Accessible Dial

<!-- WHITE_BLOCKS_FINAL_START -->
## Latest release — White & Blocks / December 2026

16 LCD pages · 89 menu labels · 15 logical matrix patterns.

- White theme at boot; alternative accessibility themes retained.
- Independent persistent Timer and Stopwatch with bidirectional stop and retained results.
- Rotary-only Blocks mini-game (shared C++ logic).
- Web shortcuts enabled by default; left/right direction controls, touch drag, wheel and keyboard input.
- Original design board and two Studio Groove films only.
- Host and browser regression checks passed, including independent final verification. ESP32 target builds, physical validation and active haptics remain pending. Synchronous MQTT reconnection may temporarily delay display updates.

[Latest integration](hardware-handover/) · [Web sources](web/white-studio-minimal/) · [Host checks](hardware-handover/validation/WHITE_BLOCKS_FULL_HOST_RESULTS.txt) · [Browser checks](hardware-handover/validation/WHITE_BLOCKS_WEB_BROWSER_RESULTS.txt) · [Independent final verification](hardware-handover/validation/FINAL_INDEPENDENT_VERIFICATION.txt) · [Live demo](https://accessible-dial-white.netlify.app/)

Earlier sections describe historical releases.
<!-- WHITE_BLOCKS_FINAL_END -->


**Simple. Intuitive. Accessible.**

![Bauhaus UI Design Concept](web/design-reference.png)

![C++](https://img.shields.io/badge/C++-00599C?style=flat-square)
![ESP32](https://img.shields.io/badge/ESP32-191919?style=flat-square)
![WebAssembly](https://img.shields.io/badge/WebAssembly-654FF0?style=flat-square)
![PlatformIO](https://img.shields.io/badge/PlatformIO-F5822A?style=flat-square)
![MQTT](https://img.shields.io/badge/MQTT-660066?style=flat-square)
![Status](https://img.shields.io/badge/Status-Software_Prototype-234BBE?style=flat-square)

## Live Demonstration

[![Launch Live Demo](https://img.shields.io/badge/LAUNCH-LIVE_DEMO-234BBE?style=for-the-badge)](https://accessible-dial-white.netlify.app/)

[![Web Development](https://img.shields.io/badge/READ-WEB_ENGINEERING-191919?style=for-the-badge)](docs/WEB_DEVELOPMENT.md)

### Accessible Dial — Bauhaus White Edition

An interactive virtual laboratory powered by selected
original embedded C++ algorithms through WebAssembly.

| Feature | Description |
|---|---|
| Control | Interactive virtual rotary input |
| Hardware View | Original LCD framebuffer |
| Studio View | Scalable SVG interface |
| Design Gallery | Bauhaus visual concepts |
| System Lab | Simulated exception scenarios |
| LED Matrix | 15 logical display modes |
| LCD | 13 information pages |
| Engine validation | 1656 basic checks |
| View validation | 42 metadata cases |

### How the Demo Was Built

```mermaid
flowchart LR
    A[Original C++] --> B[Emscripten]
    B --> C[WebAssembly]
    C --> D[JavaScript]
    D --> E[Hardware View]
    D --> F[SVG Studio]
    E --> G[Netlify]
    F --> G
```

The virtual laboratory reuses selected original C++
modules instead of duplicating all firmware logic
in JavaScript.

The final Studio renderer uses structured C++ view
metadata to produce high-resolution SVG graphics.

**[Read the complete web development case study](docs/WEB_DEVELOPMENT.md)**

> Browser communication, sensors and physical outputs
> are simulated. Physical validation remains pending.

## 01. Project Overview

Accessible Dial is an accessibility-oriented embedded
systems project designed to explore intuitive rotary
control and multimodal feedback.

The project combines embedded C++ software,
communication state management, display algorithms,
audio feedback, and a WebAssembly virtual laboratory.

The design emphasizes clarity, predictability,
modularity, and reliable state representation.

### Project Information

| Category | Description |
|---|---|
| Project | Accessible Dial |
| Domain | Embedded Systems / HCI / IoT |
| Platform | ESP32 family |
| Development | C++, PlatformIO |
| Communication | MQTT-based architecture |
| Display | Circular LCD, 9 x 8 LED Matrix |
| Web Technology | WebAssembly, Emscripten, SVG |
| Visual Identity | Bauhaus White Edition |
| Team Size | 2 |
| My Responsibility | Software development |
| Milestone | December 2, 2026 |
| Status | Software prototype |

## 02. Engineering Objectives

- Provide predictable rotary input behavior.
- Separate requested and confirmed output states.
- Prevent stale sensor data from being treated as current.
- Provide clear communication and fault feedback.
- Maintain consistent behavior at boundary conditions.
- Support multiple visual and audio feedback modes.
- Enable software testing before physical integration.
- Reuse C++ algorithms in the browser environment.

## 03. System Architecture

```mermaid
flowchart TD
    A[Rotary Input] --> B[Dial Logic]
    B --> C[Requested State]
    C --> D[Communication Layer]
    D --> E[Reported State]
    E --> F[Display View Model]
    E --> G[LED Matrix Algorithms]
    E --> H[Audio Feedback]
    I[Ambient Data] --> F
    F --> J[Hardware Renderer]
    F --> K[View Metadata Bridge]
    K --> L[SVG Studio Renderer]
    J --> M[Hardware View]
    L --> N[Studio View]
    D --> O[Fault and State Management]
```

The diagram represents the logical software architecture,
including browser simulation and presentation layers.

[Detailed system architecture](docs/ARCHITECTURE.md)

## 04. Core Software Features

### Rotary Input

- Configurable 1%, 10%, and 25% control increments.
- Circular angle normalization.
- Direction and accumulated angle handling.
- Minimum and maximum value boundaries.
- Invalid input handling.

### LCD Interface

The LCD software supports 13 interface pages.

| No. | Page |
|---:|---|
| 1 | Light |
| 2 | Environment |
| 3 | Ambient Trend |
| 4 | Control Mode |
| 5 | Recommendation |
| 6 | Connection |
| 7 | Sensor Health |
| 8 | Accessibility |
| 9 | Favorites |
| 10 | Activity |
| 11 | Performance |
| 12 | System Information |
| 13 | Guide |

Additional capabilities include three visual themes,
settings persistence, CRC validation, idle behavior,
and session-aware display updates.

### LED Matrix

The software supports 15 matrix display modes.

| No. | Mode |
|---:|---|
| 1 | Bar |
| 2 | Light |
| 3 | Number |
| 4 | Ambient |
| 5 | Geometry |
| 6 | Circle |
| 7 | Diagonal |
| 8 | Night |
| 9 | Status |
| 10 | Left |
| 11 | Right |
| 12 | Notice |
| 13 | Standby |
| 14 | Diagnostic |
| 15 | Off |

The context-aware automatic selection policy is
an independently simulated experimental component.
It is not integrated into the active firmware.

### Audio Feedback

- Numeric readback using Morse digit rhythms.
- Change notification.
- Minimum and maximum endpoint notifications.
- Logical audio pattern generation.
- Busy-state and cooldown handling.

### State Management

The display model distinguishes:

| State | Meaning |
|---|---|
| Unavailable | No valid confirmed system state |
| Pending | Request awaiting confirmation |
| Confirmed | Matching requested and reported values |
| Simulation | Explicitly simulated state |

[Detailed algorithm documentation](docs/ALGORITHMS.md)

## 05. Bauhaus Design System

The visual design uses geometric forms, minimal typography,
and a restrained primary-color palette.

| Color | Purpose |
|---|---|
| Ivory | Primary background |
| Cobalt Blue | Control and information |
| Yellow | Attention and limits |
| Red | Fault and unavailable states |
| Green | Confirmation |

Status information is represented through text,
symbols, and color rather than color alone.

The original design concept is available in the image
at the top of this README and in the Design Gallery.

## 06. Firmware-Driven Web Simulation

The virtual laboratory reuses selected C++ algorithms
through a WebAssembly build.

```mermaid
flowchart LR
    A[C++ View Model] --> B[Original LCD Renderer]
    A --> C[View Metadata]
    B --> D[240 x 240 Framebuffer]
    C --> E[SVG Renderer]
    D --> F[Hardware View]
    E --> G[Studio View]
```

### Hardware View

Displays the native 240 x 240 firmware framebuffer.

### Studio View

Uses C++-generated display metadata with scalable
SVG typography, geometry, icons, and graphs.

### Design Gallery

Provides static Bauhaus interface concepts,
separate from live simulated system state.

### System Lab

Provides simulated sensor inputs, communication
faults, acknowledgment scenarios, and event logs.

## 07. Software Validation

| Verification | Recorded Result |
|---|---:|
| Master archive manifest | 947 / 947 |
| Master firmware build configurations | 5 / 5 |
| Master headers reused in WebAssembly | 9 |
| WebAssembly basic checks | 1,656 passed |
| View metadata cases | 42 passed |

The archive manifest count represents file integrity.
The firmware build results represent compilation.
The WebAssembly cases represent selected software
behavior, not physical reliability measurements.

These verification categories are intentionally
reported separately.

[Validation details](validation/VALIDATION.md)

[Test case breakdown](validation/TEST_CASES.md)

## 08. Engineering Decisions

- Separate requested and confirmed state.
- Preserve the original firmware rendering path.
- Share algorithms between firmware and web simulation.
- Separate experimental policies from active firmware.
- Maintain source integrity and reproducible test evidence.
- Separate software verification from physical validation.

[Engineering decisions and trade-offs](docs/ENGINEERING_DECISIONS.md)

## 09. My Contributions

**Role: Software Developer**

I was responsible for the software development
of the December 2, 2026 milestone, including:

- Software architecture and C++ algorithm development.
- LCD interface and display rendering.
- LED Matrix display algorithms.
- Audio feedback logic.
- Communication and state management.
- Exception handling and software validation.
- WebAssembly integration and browser simulation.
- Bauhaus-inspired web presentation and deployment.
- Technical documentation and source organization.

My teammate proposed the initial project concept
and was responsible for haptic feedback and
hardware control.

The development workflow included software implementation, build execution, and validation.

[Detailed contribution breakdown](CONTRIBUTIONS.md)

## 10. Repository Structure

| Directory | Contents |
|---|---|
| firmware/ | Selected embedded C++ modules |
| web/ | Bauhaus White Edition virtual lab |
| tests/ | WebAssembly regression test |
| tools/ | Browser C++ engine source |
| docs/ | Technical documentation |
| validation/ | Validation records and source hashes |

This repository is a selected software portfolio,
not a complete hardware-ready firmware distribution.

## 11. Run the Web Demo Locally

Requirements: Python 3 and a WebAssembly-compatible browser.

From the repository root:

```bash
python3 -m http.server 8000 --bind 127.0.0.1 --directory web
```

Open http://127.0.0.1:8000 in a browser.

To stop the local server, press Ctrl+C.

## 12. Run the Browser Engine Regression Test

Requirements: Node.js.

```bash
node tests/test_engine.cjs "$PWD/web/engine.js"
```

The published engine is supplied as a prebuilt
WebAssembly-enabled JavaScript module.

The original build additionally required Emscripten,
Arduino compatibility headers, and Adafruit GFX.
Those complete build dependencies are not bundled here.

## 13. Development History

[Development log](docs/DEVELOPMENT_LOG.md)

[Changelog](CHANGELOG.md)

## 14. Current Limitations

- Physical system validation remains pending.
- Haptic integration remains pending.
- Real MQTT latency and reliability are not established.
- Browser communication and sensor inputs are simulated.
- Full browser interaction regression remains pending.
- Experimental context-aware policy is not active firmware.

[Detailed limitations](docs/LIMITATIONS.md)

---

**Accessible Dial / Bauhaus White Edition**

Software prototype and technical portfolio.

<!-- CALM-STUDIO-RELEASE -->

## Latest Development — Calm Studio

**Accessible Dial — Adaptive Multimodal IoT Interface**

A rotary-only embedded interface combining
context awareness, adaptive interaction,
multimodal feedback and creative accessibility.

### Firmware

- [Complete embedded source](firmware/calm-studio/)
- [Calm Studio firmware documentation](firmware/calm-studio/CALM_README_FIRST.md)
- [Sender and Receiver](firmware/calm-studio/AccessibleDial/)
- [Haptic review](firmware/calm-studio/AccessibleDial_Haptic_Review/)

### Web Engineering

- [White Studio Minimal](web/white-studio-minimal/)
- [C++ and WebAssembly source](web/white-studio-minimal/source/)
- [Static deployment files](web/white-studio-minimal/site/)
- [Live virtual lab](https://accessible-dial-white.netlify.app/)

### Software Validation

- [Release documentation](release-notes/calm-studio/README.md)
- [Firmware host tests](release-notes/calm-studio/PUBLIC_HOST_RESULTS.txt)
- [Web core tests](release-notes/calm-studio/WEB_CORE_RESULTS.txt)

Host and browser-core validation completed.
ESP32 target compilation and physical hardware
integration remain pending.

The browser is a virtual lab, not a live hardware controller.

<!-- END-CALM-STUDIO-RELEASE -->

<!-- STUDIO-GROOVE-MEDIA -->
## Studio Groove — Brand Films

- [White Studio virtual lab](https://accessible-dial-white.netlify.app/) — Design Gallery
- [Landscape / 16:9](web/white-studio-minimal/site/assets/media/studio-groove-16x9.mp4)
- [Portrait / 9:16](web/white-studio-minimal/site/assets/media/studio-groove-9x16.mp4)
- [Web project](web/white-studio-minimal/README.md) · [Firmware release](release-notes/calm-studio/README.md)

Original brand films; not physical hardware demonstrations.
<!-- END-STUDIO-GROOVE-MEDIA -->

<!-- COMPLETE-RELEASE-INDEX -->
## Complete current release

- [Embedded firmware and validation](firmware/calm-studio/)
- [White Studio web source and deployment](web/white-studio-minimal/)
- [Release notes and checksums](release-notes/calm-studio/)
- [Virtual laboratory](https://accessible-dial-white.netlify.app/)

Host-validated release candidate; ESP32 target and physical validation remain pending.
<!-- END-COMPLETE-RELEASE-INDEX -->

<!-- CONCEPT-INTERFACE-RELEASE -->
## Concept Interface

- [Web project and design coverage](web/white-studio-minimal/README.md)
- [Concept verification](web/white-studio-minimal/tests/CONCEPT_RESULTS.txt)
- [Virtual lab](https://accessible-dial-white.netlify.app/)

Separate Stopwatch and Timer, grouped control navigation, and eight live virtual concept states. Existing physical firmware remains unchanged. Browser simulation only.
<!-- END-CONCEPT-INTERFACE-RELEASE -->

<!-- HARDWARE-FEATURES-CANDIDATE -->
## Hardware Features Candidate

- [Web project and design coverage](web/white-studio-minimal/README.md)
- [Concept verification](web/white-studio-minimal/tests/CONCEPT_RESULTS.txt)
- [Virtual lab](https://accessible-dial-white.netlify.app/)

Separate Stopwatch and Timer, grouped control navigation, and eight live virtual concept states. Feature candidate Sender/Receiver profiles added; see firmware/calm-studio/AccessibleDial/feature_validation/README.md. Target compile and physical tests pending. Browser simulation only.
<!-- END-HARDWARE-FEATURES-CANDIDATE -->

<!-- ROTARY-INTERFACE-RESTORED -->
## Rotary Interface — restored

- [Complete web project](web/white-studio-minimal/README.md)
- [Rotary browser regression](web/white-studio-minimal/tests/ROTARY_BROWSER_RESULTS.txt)
- [Hardware feature candidate](firmware/calm-studio/AccessibleDial/feature_validation/README.md)
- [Virtual lab](https://accessible-dial-white.netlify.app/)

Rotation-first browsing, dwell entry and application, Activity immediately after Light, shared Stopwatch/Timer state, and optional direct web shortcuts. Physical firmware unchanged from the hardware feature candidate; actual hardware verification pending.
<!-- END-ROTARY-INTERFACE-RESTORED -->

---

## Hardware Integration — December 2026

The latest Accessible Dial integration extends
the existing Calm Studio and Rotary Interface
architecture into a structured hardware
integration candidate.

| Engineering Domain | Implementation |
|---|---|
| Embedded Interface | ESP32-S3 / ESP32 |
| Interaction | Rotary-only state machine |
| Visual Interface | 13 LCD pages |
| Navigation | 77 menu entries |
| Matrix Feedback | 15 logical patterns |
| Communication | MQTT synchronization |
| Personalization | Context-aware preferences |
| Accessibility | Visual and sonic feedback |
| Validation | Automated host regression tests |

### Integration Resources

- [Hardware integration](hardware-handover/)
- [Hardware architecture](hardware-handover/docs/HARDWARE_AND_SCOPE_KR.md)
- [Rotary interface](hardware-handover/docs/ROTARY_MANUAL_KR.md)
- [Integration contract](hardware-handover/docs/HANDOFF_CONTRACT_KR.md)
- [Software validation](hardware-handover/validation/HOST_RESULTS.txt)
- [Brand media](hardware-handover/web/white-studio-minimal/site/assets/media/)

### Current Status

Software integration and host validation completed.

ESP32 target compilation, physical testing,
active haptic integration and final performance
measurements remain pending.

---

<!-- PERSISTENT_TIME_START -->
## Persistent Time Edition — December 2026

The latest Accessible Dial implementation introduces
independent Timer and Stopwatch screens accessible
directly through the rotary interface.

| Component | Current implementation |
|---|---|
| LCD interface | 15 pages |
| Rotary navigation | 87 menu entries |
| LED Matrix | 15 logical patterns |
| Timer | 5, 15, 25 and 45 minutes |
| Stopwatch | Start, stop, resume and reset |
| Active time display | Persistent MM:SS |
| Stop interaction | Bidirectional rotation |
| Input protection | 700 ms |
| State management | Unified rotary state machine |

### Validation

- 87 menu labels verified
- 86 non-Light menu routes checked
- 20,000 deterministic virtual input events
- Persistent time display and completion tests
- Bidirectional stop and retained result tests
- Chromium desktop and mobile verification

### Latest Resources

- [Hardware integration](hardware-handover/)
- [Rotary manual](hardware-handover/docs/ROTARY_MANUAL_KR.md)
- [Host validation](hardware-handover/validation/TIME_HOST_RESULTS.txt)
- [WebAssembly validation](hardware-handover/validation/TIME_WASM_RESULTS.txt)
- [Browser validation](hardware-handover/validation/TIME_BROWSER_RESULTS.txt)
- [Web application source](web/white-studio-minimal/)
- [Live demonstration](https://accessible-dial-white.netlify.app/)

### Development Status

Software integration and host validation completed.
Target compilation, physical verification and
active haptic integration remain pending.

<!-- PERSISTENT_TIME_END -->

---

<!-- PROJECT_OWNERSHIP_START -->

## Contributions & Project Ownership

### Project Initiator & Development Lead

**[@Dohyunee22](https://github.com/Dohyunee22)**

Responsible for the overall project direction,
system architecture, interface design,
development coordination, and software integration.

### Key Contributions

- Original Concept & Product Ideation
- System Architecture & Requirements Engineering
- Embedded Software Integration
- IoT Communication Architecture
- Adaptive Rotary Interface Design
- Human–Computer Interaction (HCI)
- Bauhaus-inspired UI/UX & Visual Identity
- Sonic Interaction & Feedback Design
- Web Simulation & Deployment Management
- Software Validation & Reliability Management
- Technical Documentation & Version Control
- Hardware Integration Planning

### Development Status

| Area | Status |
|---|---|
| Software Integration | Completed |
| Interactive Web Simulation | Completed |
| Software Regression Testing | Completed |
| Physical Hardware Integration | Pending |
| Active Haptic Control | Pending |

Additional contributors will be credited according
to their verified technical contributions.

<!-- PROJECT_OWNERSHIP_END -->
