# Accessible Dial

![Accessible Dial — White Studio / 2026](docs/portfolio/media/white-studio-banner.svg)

**Adaptive multimodal IoT interface — Embedded systems / HCI / Connected devices**

Accessible Dial began as a question about physical interaction: how much can a single rotary control do without adding more buttons? The project grew from a connected lighting dial into a software platform for contextual settings, time tools, local applications and multimodal feedback. The same interaction model is used in the ESP32 firmware candidate and its browser-based virtual lab.

This repository documents the software and interface integration of a two-person embedded systems course project. The focus is the transition from a product concept to a modular implementation that can be inspected, tested and handed over for physical integration.

[Open the interactive virtual lab](https://accessible-dial-white.netlify.app/) · [Engineering case study](docs/portfolio/ENGINEERING_CASE_STUDY.md) · [Hardware & adaptive IoT](docs/portfolio/HARDWARE_AND_ADAPTIVE_IOT.md) · [Verification](docs/portfolio/VERIFICATION.md) · [Contributions](CONTRIBUTIONS.md)

| 16 LCD pages | 89 menu labels | 15 matrix patterns | 20,000 virtual events |
|:---:|:---:|:---:|:---:|
| Interface coverage | Navigation coverage | Logical feedback | Deterministic regression |

**Release status — White & Blocks, December 2026:** host and browser software checks passed in the recorded release. ESP32 target compilation, physical integration, active haptics and measured device performance remain pending. The virtual lab does not connect to physical devices.

## 1. Project background

The initial lighting-control use case made a broader problem visible. Turning a knob should not have an ambiguous meaning: a turn may navigate a menu, change a setting, stop a clock or move a game piece. In a connected system, displaying a requested value as though it were already applied creates another source of confusion. Both problems become more important when the user relies on sound or limited visual information.

The design therefore uses a small interaction vocabulary and a context-dependent state machine. Local functions are separated from remote device commands, and requested values are distinguished from confirmed reports. Rather than treating the display as decoration, the interface presents the operational state of the system, including unavailable and simulated states.

## 2. Hardware as an interaction platform

The two-controller architecture makes the dial a reusable input and presentation unit rather than a switch tied to one lamp. The Sender handles the physical input and local interface; the Receiver represents a connected output node. This separation is the basis for extending the system to other compatible IoT services without redesigning the entire interaction model.

| Component | Role in the proposed physical system | Current scope |
|---|---|---|
| ESP32-S3 Sender | Read rotary input, manage interaction and local applications, render LCD state | Firmware candidate |
| AS5600 | 12-bit magnetic angle sensing and sensor-health checks | Sensor input path in source; physical verification pending |
| GC9A01 circular LCD | 240 × 240 local information and interaction display | View/rendering code and mock checks |
| ESP32 Receiver / Kepler-ESP A | Connected node for lighting and auxiliary feedback | PWM, MQTT and feedback logic in source |
| RGB LED | Demonstrate requested and reported brightness, 0–100% logical range | Physical output not measured |
| IS31FL3731 LED matrix | 9 × 8 secondary display for status and semantic patterns | 15 logical patterns |
| Buzzer | Direction, endpoint, confirmation, guidance and sound interaction | Pattern scheduling in firmware; sound not physically verified |
| Ambient light sensor | Relative environmental classification and contextual preferences | Sensor/recommendation disabled by default |
| BLDC / active haptic hardware | Potential tactile interaction layer alongside visual and sonic feedback | Separate pending work; not implemented in this active candidate |

The hardware-facing code and software-only controller are deliberately separated. This preserves a common interaction contract while leaving board compatibility and physical output validation to the next integration stage. The current build does not establish electrical compatibility or tactile performance. The original course hardware plan and implemented scope are compared in the [handover documentation](hardware-handover/docs/HARDWARE_AND_SCOPE_KR.md).

## 3. Architecture and module boundaries

```mermaid
flowchart LR
    A[AS5600 rotary input] --> B[Input validation and normalization]
    subgraph Sender[ESP32-S3 Sender]
      B --> C[Rotary state controller]
      C --> D[Local services and preferences]
      C --> E[Requested and reported state]
      D --> F[View model]
      E --> F
      F --> L[GC9A01 LCD]
    end
    E -->|MQTT SET and QUERY| R[ESP32 Receiver]
    R -->|STATE and SYNC| E
    R --> O[Logical LED output]
    R --> M[Matrix and audio feedback]
    C -. Shared C++ modules .-> W[WebAssembly virtual lab]
    D -. Shared services .-> W
```

The diagram describes the intended software-to-device architecture, not a measured physical data trace. The firmware is organized around distinct responsibilities:

| Layer | Representative source | Responsibility |
|---|---|---|
| Input | `angle_input.h`, `sample_guard.h`, `dial_logic.h`, `calm_input.h` | Valid samples, circular angle handling and bounded input |
| Interaction | `rotary_ui.h`, `white_ui_core.h` | Page, option, dwell and edit states; semantic actions |
| Local services | `time_session.h`, `adaptive_session.h`, `block_game.h` | Clock ownership, elapsed time and bounded game state |
| Personalization | `context_services.h`, `studio_services.h` | Environmental bands, taught preferences, profiles, recall and adaptive sensitivity |
| State contract | `state_contract.h`, `rotary_wire.h`, `session_guard.h`, `replay.h` | Message identity, confirmation, duplicate/stale checks |
| Presentation | `white_ui_view.h`, `white_ui_render.h`, `matrix_extended.h`, `sonic_audio.h` | Meaningful visual state and audio patterns |
| Platform integration | Sender/Receiver `src/main.cpp`, `handover_state.h` | Device-facing adapters, state coordination and read-only observations |
| Browser bridge | `source/bridge.cpp`, `source/index.template.html` | Virtual transport, exported controller state, web input and rendering |

Keeping algorithms in small C++ modules allows host tests to exercise them without an ESP32. The actual device-facing adapters remain in the two firmware projects. The browser uses selected shared headers rather than pretending to run the complete physical firmware. [Source-level module map and design decisions](docs/portfolio/ENGINEERING_CASE_STUDY.md).

## 4. Interaction and implemented functions

### One rotary input, several states

Turning the dial browses pages; dwelling enters a menu; further rotation chooses an option and a second dwell confirms it. The current physical interaction model uses 1.5-second entry and 2-second confirmation windows. Selection requires deliberate motion, and idle exit and invalid-input guards limit unintended actions. Rotation during a local application is consumed by that application before ordinary navigation or brightness logic.

| Area | Implementation |
|---|---|
| Light | 0–100% logical brightness; 1%, 10%, 25% increments; requested versus reported state |
| Environment / Sensor | Freshness and health checks; unavailable state rather than invented readings |
| Control / Suggestion | Opt-in Dial DNA sensitivity, taught contextual preferences, preview and approval |
| Favorites | Three presets, three scenes, two session Capsules and last confirmed state recall |
| Timer / Stopwatch | Dedicated persistent screens, stop in either direction, retained results, resume/reset |
| Blocks | 6 × 12 board, seven piece types, automatic fall, collision checks, line removal and score |
| Accessibility / Guide | White boot, Dark and High Contrast alternatives, large text, readback, quiet/audio settings and Sound Sculpture |
| Network / System | State refresh, fault feedback, receiver capability status, settings and home |
| Trend / Performance / Activity | Environmental history when available, interaction statistics and local session tools |

The 89 labels include cancellation, settings and status actions; they are not 89 independent applications. The complete 16-page navigation map is in the [rotary manual](hardware-handover/docs/ROTARY_MANUAL_KR.md).

### Local applications

Timer and Stopwatch share existing timing services but have their own display-ownership layer. An active clock is not displaced by auto-home or ordinary navigation. Either direction stops the session, and a subsequent turn after a quiet interval returns to browsing. A timer can count down from 5, 15, 25 or 45 minutes; the stopwatch accumulates elapsed time up to its existing limit. These are session-local clocks, not time records that survive a reboot.

Blocks explores whether the same physical input vocabulary can support a small interactive application. Turns move the active piece, a short rest rotates it once, and gravity advances the board. The game engine has no GPIO or network commands; its bounded array, collision tests and row removal are separate from lighting. The LCD renderer redraws changed cells rather than clearing the entire display on every update. Clock and game ownership are mutually exclusive.

### Visual and sonic feedback

The visual system uses a circular layout, text and symbols as well as color. White is restored on boot while alternative themes remain selectable. The 9 × 8 logical matrix supports brightness bars, numbers, directional, standby and status patterns. Audio is represented by timed note patterns with priority and quiet-policy handling; Sound Sculpture maps rotation to notes. The buzzer implementation is not a speech synthesizer or a player for the brand films. Real sound and display readability still need physical evaluation.

## 5. Connected state and reliability

The central design decision is to keep requested brightness separate from the Receiver's reported application state. A request moves the UI to pending; only a matching state report updates confirmation. The communication layer checks boot/session identity, sequence and revision information, rejects invalid or stale input, and resynchronizes after link loss. Capability reports distinguish unavailable matrix and audio paths from a healthy virtual state.

A profile restore is another example: local settings are committed only after the corresponding brightness report matches. A timeout or mismatch must not appear as a successful restoration. The existing MQTT publication path uses QoS 0; application-level acknowledgements and session checks are not guaranteed transport delivery or authentication. Synchronous reconnection may temporarily delay the UI loop, an important remaining integration risk.

[Integration contract](hardware-handover/docs/HANDOFF_CONTRACT_KR.md) · [Command sequence and trade-offs](docs/portfolio/ENGINEERING_CASE_STUDY.md)

## 6. From a connected dial to adaptive IoT

The current personalization is explicit, lightweight learning rather than a trained prediction model. Valid relative ambient readings are classified into two environmental bands. The user can teach the current confirmed brightness for a band; a bounded running average and recent sample history are maintained per band. A suggested preference is previewed before a second, explicit approval. A changed environment, expired preview or missing valid data prevents application. The preferences are session-local in this version.

Dial DNA is a separate form of adaptation: repeated rapid movement can increase sensitivity within bounded fine-adjustment mode, while menu navigation stays predictable. Presets and Capsules provide additional user-controlled context. These mechanisms share the same state model rather than introducing a second autonomous command path.

The longer-term opportunity is to make the dial a common front end for several low-risk connected services. A study desk could combine lighting profiles, time tools and environmental status; a shared room could offer explicit scene selection and accessible feedback; an equipment-status panel could expose read-only conditions and alarms. These are proposed applications, not completed device integrations. An expanded system would need validated sensor inputs, service-specific capabilities, authenticated connections, privacy-conscious local preference storage and explicit authorization for changes. The current Node-RED monitoring flow is observational only.

[Hardware use cases and adaptive IoT roadmap](docs/portfolio/HARDWARE_AND_ADAPTIVE_IOT.md)

## 7. How the web virtual lab was built

A visual mock-up alone could not establish whether the rotary interaction was consistent across all menus. The web implementation was therefore built around the C++ controller itself. Selected firmware headers and a virtual device bridge are compiled to WebAssembly using `clang++` and `wasm-ld`. The build script embeds the resulting WASM and the original concept board in the static HTML template; a standalone `core.wasm` is also retained for testing.

```mermaid
flowchart LR
    A[Shared C++ headers] --> B[bridge.cpp]
    B --> C[clang++ wasm32 and wasm-ld]
    C --> D[core.wasm]
    D --> E[JavaScript virtual transport and input]
    E --> F[SVG interface and matrix view]
    E --> G[Browser audio and game view]
    D --> H[Node regression suite]
    F --> I[Static Netlify demo]
```

The browser handles drag, wheel, keyboard, sidebar shortcuts and left/right buttons. Directional inputs flow through the virtual controller, while direct shortcuts are guarded by active-session ownership. JavaScript renders structured state as SVG and game cells, simulates acknowledgement and sensor conditions, and produces browser audio from logical patterns. No MQTT broker, real sensor or actuator is connected to the public site.

The separation is useful for rapid interaction testing, documenting edge cases and demonstrating behavior before access to the hardware. It also makes the web artifact reproducible: the release records show that regenerated HTML and WASM matched the delivered build. [Web engineering notes](docs/portfolio/WEB_ENGINEERING.md) · [Web source](hardware-handover/web/white-studio-minimal/README.md)

## 8. Testing and reproducibility

Testing was organized by layer, because a passing browser test cannot establish physical hardware behavior. Pure C++ host tests exercise state transitions, range limits, time wraparound and game logic. Mock adapters check selected real Sender dispatch functions and the LCD renderer API. Node.js tests run the committed WASM, and Chromium checks the interactive browser presentation on desktop and mobile.

| Recorded check | Result and interpretation |
|---|---|
| Navigation | 16 pages, 89 labels, 88 non-Light paths reached, including guarded/rejected actions |
| Virtual input | 20,000 fixed-seed events with state and pixel bounds checked |
| Blocks engine | 86,957 deterministic updates across 52 sessions; cell bounds and piece placement |
| Logical observations | 100,000 cases, including freshness and no false live confirmation |
| Timing / fault tests | Rollover, bidirectional stop, result retention, link/sensor failures, invalid responses |
| Renderer | Actual header compiled with a GFX test double; incremental updates and bounds |
| Browser | White boot, sidebar, buttons, timer and game locks, mobile width, video behavior |
| Release integrity | 399/399 manifest entries matched; 202 firmware files preserved versus preceding candidate |
| Reproducible web build | Recorded HTML and WASM byte matches |

The counts refer to different checks and may overlap across regression suites; they must not be added into a physical trial total or presented as a reliability percentage. See [verification and reproduction](docs/portfolio/VERIFICATION.md) and the [recorded final verification](hardware-handover/validation/FINAL_INDEPENDENT_VERIFICATION.txt).

### Run the virtual lab and regression tests

From the repository root, serve the static site locally:

```bash
python3 -m http.server 8000 --bind 127.0.0.1 --directory hardware-handover/web/white-studio-minimal/site
```

Open http://127.0.0.1:8000. The following independent commands check the committed WASM with Node.js:

```bash
cd hardware-handover/web/white-studio-minimal
node tests/test_core.cjs
node tests/test_concept.cjs
node tests/test_handover.cjs
node tests/test_blocks_web.cjs
```

The [CI definition](.github/workflows/portfolio-web-regression.yml) runs those four checks on GitHub when relevant files change. Hosted workflow status must be checked in Actions. It does not replace target compilation, browser checks or physical validation.

## 9. Design and brand identity

Bauhaus-inspired geometry and a restrained palette are used to communicate state without unnecessary decoration. The blue ring, yellow center and red accent form the visual identity; text and icons distinguish confirmation, environmental information and faults. The original concept is retained as a design reference, separate from the live virtual states.

![Accessible Dial — Adaptive Multimodal IoT Interface](docs/portfolio/media/adaptive-multimodal-identity.svg)

![White Edition — original interface concept](hardware-handover/web/white-studio-minimal/site/assets/original-ui-board.png)

[Asset provenance](docs/portfolio/ASSET_PROVENANCE.md). Both brand graphics use source-based SVG geometry; the UI board is the original release PNG, not a screenshot.

### Studio Groove — brand films

| Landscape · 16:9 | Portrait · 9:16 |
|:---:|:---:|
| [![Landscape preview](docs/portfolio/media/studio-groove-landscape.jpg)](hardware-handover/web/white-studio-minimal/site/assets/media/studio-groove-16x9.mp4) | [![Portrait preview](docs/portfolio/media/studio-groove-portrait.jpg)](hardware-handover/web/white-studio-minimal/site/assets/media/studio-groove-9x16.mp4) |
| [Original MP4](hardware-handover/web/white-studio-minimal/site/assets/media/studio-groove-16x9.mp4) | [Original MP4](hardware-handover/web/white-studio-minimal/site/assets/media/studio-groove-9x16.mp4) |

Two original brand films; not physical demonstrations. For playback, visit Design Gallery in the [virtual lab](https://accessible-dial-white.netlify.app/).

## 10. Development scope and repository

**[@Dohyunee22](https://github.com/Dohyunee22) — Software & Interface Integration Lead**

For the current milestone, the role includes the expanded product concept and requirements, architecture and interaction direction, software integration, web simulation, verification management and handover documentation. [Contribution scope and evidence](CONTRIBUTIONS.md) records responsibilities, rather than assigning exclusive source authorship or credit for unfinished hardware work.

| Resource | Purpose |
|---|---|
| [Current integration](hardware-handover/README.md) | Software handover and release entry point |
| [Firmware](hardware-handover/firmware/) | Embedded modules and host suites |
| [Web](hardware-handover/web/white-studio-minimal/) | Canonical C++ bridge, template, static build and tests |
| [Verification records](hardware-handover/validation/) | Test evidence and known limits |
| [Engineering case study](docs/portfolio/ENGINEERING_CASE_STUDY.md) | Decisions, source references and state sequence |
| [Hardware and adaptive IoT](docs/portfolio/HARDWARE_AND_ADAPTIVE_IOT.md) | Device roles and proposed next applications |
| [Development milestones](docs/portfolio/DEVELOPMENT_MILESTONES.md) | Calm Studio → hardware candidate → Persistent Time → White & Blocks |

## 11. Next milestone

The next stage is target compilation and supervised physical integration, followed by measured communication latency, repeatability, LCD readability, output verification and accessibility evaluation. Active haptic control remains separate pending work. Before expanding device coverage, the software also needs to address blocking reconnection, validate actual sensor capability and distinguish network authorization from the existing application-level state guards.

The objective is not to add more menus for their own sake. It is to make the same interaction contract useful across connected devices, with a clear distinction between what the user asks for, what the system reports and what has actually been measured.
