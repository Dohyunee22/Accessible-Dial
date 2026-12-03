# Accessible Dial — White Studio / White & Blocks

2026-12-03 · 16 LCD pages · 89 menu labels · 15 logical matrix patterns · browser simulation only.

## Web input
The left sidebar and action shortcuts are enabled by default. Left/right direction buttons, drag, wheel and keyboard input all feed the same virtual rotary controller. The optional shortcut checkbox preserves a rotary-only demonstration. Time tools and Blocks retain ownership of the display while running or holding results; a turn stops a clock and a subsequent turn after 700 ms reopens navigation. Blocks moves left/right, rotates once after 650 ms of rest, exits after eight seconds without motion. White is applied after loading saved settings at initialization. Existing brightness, accessibility, profiles and diagnostic tools remain. No actual hardware, network or motor control.

## Gallery
Original design board, Studio Groove landscape (16:9), Studio Groove portrait (9:16). Other promotional films removed; original approved assets unchanged. Functional firmware sound cues are separate.

## Build and verify
`bash build.sh` (clang++ wasm32 + wasm-ld + Python 3). Prebuilt files in `site/`; embedded WASM matches standalone. Run `node tests/test_core.cjs`, `node tests/test_concept.cjs`, `node tests/test_handover.cjs`, `node tests/test_blocks_web.cjs`, `python3 tests/white_blocks_browser.py`, `python3 tests/media_check.py` (Playwright/Chromium). `WHITE_BLOCKS_WEB_*` and `ASSET_PRESERVATION.txt` are the latest checks; earlier scripts and logs document older releases. Deploy contents of `site/` only to existing Netlify site. No live deployment or physical target verification performed here.
