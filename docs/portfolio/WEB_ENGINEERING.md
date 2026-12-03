# Web engineering — a firmware-derived virtual lab

The web application was designed as an interaction test environment, not a marketing-only landing page or a remote physical controller. The goal was to expose the same navigation and local-service behavior to a browser without having to implement an unrelated JavaScript state machine.

## Build pipeline

The [web project](../../hardware-handover/web/white-studio-minimal/README.md) contains the selected C++ headers, a virtual adapter in `source/bridge.cpp`, a static HTML template and `build.sh`. The build uses clang's wasm32 target, wasm-ld and a freestanding C++ environment. Feature flags select the same rotary, time, context, sonic and Blocks services used by the release. The source-first build emits `site/core.wasm` and copies the HTML template to `site/index.html`. The browser fetches WASM over HTTP and uses a relative URL for the original design board. Both generated files are ignored by Git; original media remain versioned build inputs. CI builds from C++ source, runs the Node suites and packages the complete static site for artifacts and tagged releases.

This allows the site to be deployed as static files on Netlify without a server-side controller. It does not use the full Arduino firmware or access an MQTT broker. The bridge supplies virtual time, link state, simulated ambient input, receiver reports and display/audio capability flags.

| Layer | Responsibility |
|---|---|
| Shared headers | State and interaction algorithms, time services, game logic and logical output patterns |
| `bridge.cpp` | Virtual platform adapter; exported state and input entry points |
| JavaScript | Browser input, virtual event/timing coordination, state presentation and audio playback |
| HTML / CSS / SVG | Responsive control interface, circular LCD visualization, matrix, game view and gallery |
| Static site | Built HTML, WASM, original board and two approved Studio Groove videos |

## Interaction and visual presentation

Dragging the virtual dial, mouse wheel, keyboard and the direction buttons produce rotary events. Sidebar shortcuts are an additional browser-only convenience and can be disabled for a rotation-first demonstration. The shortcut and action paths respect the ownership of an active clock or game. The UI exposes pending and confirmed virtual values separately and includes simulated fault and environmental scenarios. The system lab is useful for exploring guards without connecting equipment.

SVG is used for scalable visual presentation, with the controller supplying state and structured view metadata. Game cells and timing displays are rendered from the shared model. Browser audio uses logical note patterns; it is not a measurement of the physical buzzer. Brand films use the native video controls and are separate from functional feedback.

## Reproducible checks

The Node suites check freshly built standalone WASM. Browser tests exercise actual DOM interaction, width and video behavior. Recorded pre-migration verification rebuilt the earlier self-contained HTML and WASM; the current migration changes HTML packaging, not C++ behavior. These are three distinct checks: algorithm regression, browser presentation and build reproduction.

The public demo is available at [Accessible Dial White Studio](https://accessible-dial-white.netlify.app/). The [source template](../../hardware-handover/web/white-studio-minimal/source/index.template.html), [bridge](../../hardware-handover/web/white-studio-minimal/source/bridge.cpp), [build script](../../hardware-handover/web/white-studio-minimal/build.sh) and [test directory](../../hardware-handover/web/white-studio-minimal/tests/) provide reproducible evidence. See [verification](VERIFICATION.md) for commands and limitations.

## Source ownership

The build resolves 15 identical shared headers directly from maintained firmware sources through a temporary include directory. The two web-specific adapters are retained separately. See [source ownership](SOURCE_OWNERSHIP.md) for the maintenance boundary.
