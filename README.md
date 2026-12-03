# Accessible Dial

![Accessible Dial — White Studio / 2026](docs/portfolio/media/white-studio-banner.png)

**Adaptive rotary interface · Embedded systems · IoT · Human–computer interaction**

An accessibility-oriented software prototype for controlling lighting, time tools and local applications through one consistent rotary interface. Developed as a two-person course project; this portfolio documents the software and interface integration milestone.

**[Open the interactive demo](https://accessible-dial-white.netlify.app/)** · [Engineering case study](docs/portfolio/ENGINEERING_CASE_STUDY.md) · [Verification and reproduction](docs/portfolio/VERIFICATION.md) · [Contributions](CONTRIBUTIONS.md)

| 16 LCD pages | 89 menu labels | 15 matrix patterns | 20,000 virtual events |
|:---:|:---:|:---:|:---:|
| Interface coverage | Navigation coverage | Logical outputs | Deterministic input test |

> **Status — White & Blocks, 2026-12-03:** host- and browser-validated software integration candidate. ESP32 target compilation, physical testing and active haptic integration remain pending. The browser demo simulates hardware; it is not a live device controller.

## Engineering problem

A rotation-only interface must support multiple functions without confusing navigation with commands. The design separates requested and confirmed device state, preserves active local applications, and exposes unavailable or simulated states instead of presenting them as physical confirmation.

| Design decision | Engineering purpose |
|---|---|
| Shared C++ state machine | Consistent interaction across embedded and web implementations |
| Sender / Receiver separation | Separate input and presentation from remote output state |
| Request / confirmation distinction | Avoid presenting unacknowledged commands as applied |
| Local time and game state | Keep local applications independent of brightness commands |
| Explicit state and feedback | Support predictable navigation and failure visibility |

## Architecture

```mermaid
flowchart LR
    A[Rotary input] --> B[Input validation]
    B --> C[Interface controller]
    C --> D[Requested and reported state]
    C --> E[Local timer and Blocks]
    D --> F[Display view]
    D -->|MQTT request| G[Receiver logic]
    G -->|State report| D
    G --> H[Logical output and feedback]
    C -. Shared C++ modules .-> I[WebAssembly virtual lab]
```

Logical software architecture, not a verified physical deployment. See the [module map and trade-offs](docs/portfolio/ENGINEERING_CASE_STUDY.md).

## Implemented scope

| Area | Current software |
|---|---|
| Interaction | Rotary navigation, dwell selection and brightness adjustment |
| Accessibility | White boot theme; Dark and High Contrast alternatives; visual and sonic feedback |
| Personalization | Presets, contextual preference logic and guarded approval |
| Time tools | Persistent timer and stopwatch displays; bidirectional stop and retained results |
| Local application | Rotary-controlled Blocks; automatic fall, collision and line clearing |
| Connectivity | MQTT request, acknowledgement and state recovery logic |
| Browser | C++/WebAssembly simulation, sidebar shortcuts, directional controls and drag |

## Technical stack

C++ · ESP32-S3 / ESP32 · Arduino framework · PlatformIO · MQTT · WebAssembly · HTML/CSS/JavaScript · Node.js regression tests · Git / GitHub · Netlify

## Verification

| Recorded check | Result |
|---|---|
| Non-light menu routes | 88 reached, including guarded/rejected actions |
| Deterministic virtual input sequence | 20,000 events; bounds checked |
| Master manifest | 399/399 entries matched |
| Firmware preservation | 202/202 files matched prior candidate |
| Host and browser regression | Passed in recorded release checks |
| Web build reproducibility | HTML and WASM matched recorded release |
| Physical measurements | Pending |

These are software checks, not hardware success rates or measured response times. [Evidence and commands](docs/portfolio/VERIFICATION.md) · [Final verification record](hardware-handover/validation/FINAL_INDEPENDENT_VERIFICATION.txt)

## Try it locally

From the repository root, with Python 3:

```bash
python3 -m http.server 8000 --bind 127.0.0.1 --directory hardware-handover/web/white-studio-minimal/site
```

Open http://127.0.0.1:8000. Use the sidebar to select a page or left/right controls to reproduce rotary input. Stop the server with Ctrl+C. No physical device is connected.

## Design & brand identity

Bauhaus-inspired geometry, restrained color and a clear feedback hierarchy connect the visual identity to the rotary interaction model.

![Accessible Dial — Adaptive Multimodal IoT Interface](docs/portfolio/media/adaptive-multimodal-identity.png)

### White Edition — UI concept

![White Edition — original interface concept](docs/portfolio/media/white-edition-concept.png)

The concept board illustrates the intended interface language. Live software states can be explored in the [interactive virtual lab](https://accessible-dial-white.netlify.app/).

### Studio Groove — brand films

| Landscape · 16:9 | Portrait · 9:16 |
|:---:|:---:|
| [![Studio Groove landscape preview](docs/portfolio/media/studio-groove-landscape.jpg)](hardware-handover/web/white-studio-minimal/site/assets/media/studio-groove-16x9.mp4) | [![Studio Groove portrait preview](docs/portfolio/media/studio-groove-portrait.jpg)](hardware-handover/web/white-studio-minimal/site/assets/media/studio-groove-9x16.mp4) |
| [Open original MP4](hardware-handover/web/white-studio-minimal/site/assets/media/studio-groove-16x9.mp4) | [Open original MP4](hardware-handover/web/white-studio-minimal/site/assets/media/studio-groove-9x16.mp4) |

Original 10-second brand films. The previews are frames extracted from the existing videos; the films are not physical device demonstrations. For browser playback, open **Design Gallery** in the [live virtual lab](https://accessible-dial-white.netlify.app/).

## Contributions

**[@Dohyunee22](https://github.com/Dohyunee22) — Software & Interface Integration Lead**

Led the expanded product concept, requirements, system and interface design direction, software integration, web simulation, validation management, and documentation for the current milestone. The contribution record distinguishes responsibilities from exclusive source-code authorship and does not assign unfinished work as completed.

[Contribution scope and evidence](CONTRIBUTIONS.md)

## Repository map

| Path | Purpose |
|---|---|
| [hardware-handover/](hardware-handover/) | Current integration candidate and handover |
| [hardware-handover/firmware/](hardware-handover/firmware/) | Embedded software modules |
| [hardware-handover/web/white-studio-minimal/](hardware-handover/web/white-studio-minimal/) | Canonical web source and static build |
| [hardware-handover/validation/](hardware-handover/validation/) | Recorded verification evidence |
| [docs/portfolio/](docs/portfolio/) | Portfolio case study, verification and [milestone notes](docs/portfolio/DEVELOPMENT_MILESTONES.md) |

Earlier implementations remain in the repository and commit history. Historical counts refer to their own releases, not the current candidate.

## Remaining work

Target compilation, supervised physical validation, real communication latency and output performance measurements, active haptic integration, and accessibility evaluation with intended users. Synchronous MQTT reconnection can delay display updates; ambient sensing and recommendation are disabled by default. See [verification limits](docs/portfolio/VERIFICATION.md).
