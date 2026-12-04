# Accessible Dial

<img src="docs/portfolio/media/white-studio-banner.svg" alt="Accessible Dial — White Studio" width="320" />

[![SIL CI](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/workflows/portfolio-web-regression.yml/badge.svg?branch=main)](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/actions/workflows/portfolio-web-regression.yml) · [v1.1.0](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/releases/tag/sil-v1.1.0)

## Problem

One rotary input must navigate menus, operate local apps and control connected devices without conflicting commands. Accessible Dial uses a shared C++ state model and a WebAssembly software-in-the-loop (SIL) lab to verify interaction and request/report logic before hardware integration.

## Architecture

```mermaid
flowchart LR
    I[Rotary input] --> C[C++ state controller]
    C --> L[LCD / local apps]
    C -->|Request| R[Receiver]
    R -->|State report| C
    C -. Shared modules .-> W[WASM / SIL lab]
```

## Demo

<a href="https://accessible-dial-white.netlify.app/">
  <img src="docs/portfolio/media/sil-light-preview.png" alt="Accessible Dial SIL: rotary controls, LCD and virtual brightness" width="640" />
</a>

[Live virtual lab](https://accessible-dial-white.netlify.app/) · [Timer and Blocks screenshots](docs/portfolio/DESIGN_GALLERY.md) · [Verified release ZIP](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/releases/tag/sil-v1.1.0)

## Build & test

clang++ (wasm32), wasm-ld, Node.js 22, Python 3

```bash
cd hardware-handover/web/white-studio-minimal
bash build.sh && bash test.sh
python3 -m http.server 8000 --bind 127.0.0.1 --directory site
```

Open http://127.0.0.1:8000. v1.1.0: core and Chromium checks passed; physical integration is a separate verification stage.

[Design & source](docs/portfolio/ENGINEERING_CASE_STUDY.md) · [Verification](docs/portfolio/VERIFICATION.md) · [Source layout](docs/portfolio/SOURCE_OWNERSHIP.md) · [Project responsibilities](CONTRIBUTIONS.md)
