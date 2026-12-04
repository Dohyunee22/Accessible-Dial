# Browser simulator

The virtual lab uses the C++ interaction model instead of a separate JavaScript implementation of the same rules. It can run as a static site. The browser does not run the full Arduino firmware or connect to a real device.

## Files

- [`source/bridge.cpp`](../../hardware-handover/web/white-studio-minimal/source/bridge.cpp): virtual time, receiver reports and exported WASM functions.
- [`source/index.template.html`](../../hardware-handover/web/white-studio-minimal/source/index.template.html): browser controls, SVG display, matrix, audio and gallery.
- [`build.sh`](../../hardware-handover/web/white-studio-minimal/build.sh): builds `site/core.wasm` and copies the HTML template to `site/index.html`.
- [`tests/`](../../hardware-handover/web/white-studio-minimal/tests/): Node and browser tests.

The build reads 15 common headers from the maintained firmware tree. `context_services.h` and `sonic_wire.h` remain web-specific. See [source layout](SOURCE_OWNERSHIP.md).

## Input and display

Drag the dial, use the mouse wheel, keyboard or direction buttons. Sidebar shortcuts are optional browser controls. An active timer or game blocks unrelated shortcuts. Virtual requested and confirmed brightness are displayed separately. Audio is synthesized in the browser and does not measure a physical buzzer.

## Build and tests

See the [web README](../../hardware-handover/web/white-studio-minimal/README.md) for commands. The build uses clang/wasm-ld; generated HTML and WASM are ignored by Git. The static site is packaged by CI and published for tagged SIL releases. The Netlify [live demo](https://accessible-dial-white.netlify.app/) has a separate deployment process.

[Verification records](VERIFICATION.md)
