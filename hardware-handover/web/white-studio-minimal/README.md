# White Studio — SIL web application

Selected embedded C++ modules are compiled for WebAssembly and exercised through a virtual platform adapter. The browser supplies virtual rotary input, a simulated receiver and simulated sensor state. The static site is served over HTTP; it is not a live device connection.

## Build and run

Requirements: clang++ with wasm32 support, wasm-ld, Node.js 22, Python 3. From this directory:

```bash
bash build.sh
bash test.sh
python3 -m http.server 8000 --bind 127.0.0.1 --directory site
```

Open http://127.0.0.1:8000. `source/index.template.html` is the maintained HTML/CSS/JS source; the build produces `site/index.html` and `site/core.wasm`. The template fetches WASM and references original assets by relative URL. `site/assets/` contains versioned input media; the original board and two Studio Groove films remain unchanged. Generated HTML and WASM are excluded from Git. The CI workflow builds from source and packages the complete static site for download or tag-based release. Serve or deploy the whole `site/` directory, not individual files.

Current browser checks (Playwright with Chromium; set `CHROMIUM_PATH` if using a custom executable):

```bash
python3 tests/white_blocks_browser.py
python3 tests/media_check.py
```

Earlier browser scripts and `SHA256SUMS` document the pre-migration release, including its self-contained HTML. Current regression checks use the freshly built module. The original physical firmware source remains unchanged.

## Shared source ownership

`source/shared_headers.json` maps 15 common headers to the maintained Sender/Receiver firmware paths. The build stages those files in a temporary include directory, preserving include resolution. Two web-specific adapters remain in `source/include/`: `context_services.h` and `sonic_wire.h`. The firmware sources themselves are unchanged. Historical manifests describe their original snapshots, not this source layout.
