# White Studio

Browser simulator built from selected firmware C++ modules. Rotary input, receiver responses and sensor values are virtual.

## Run

Requires clang++ (wasm32), wasm-ld, Node.js 22 and Python 3.

```bash
bash build.sh
bash test.sh
python3 -m http.server 8000 --bind 127.0.0.1 --directory site
```

Open http://127.0.0.1:8000. Serve or deploy the full `site/` directory, not just the HTML file.

## Source

`source/index.template.html` contains the browser interface. `source/bridge.cpp` exposes the C++ state model. The build emits `site/index.html` and `site/core.wasm`; both are ignored by Git. Original media are in `site/assets/`.

`source/shared_headers.json` maps 15 common headers to the maintained firmware. The build uses a temporary include directory. The two web-specific headers, `context_services.h` and `sonic_wire.h`, remain in `source/include/`.

## Tests

`test.sh` runs five Node suites. For browser checks, use Playwright with Chromium installed (set `CHROMIUM_PATH` for a custom executable):

```bash
python3 tests/white_blocks_browser.py
python3 tests/media_check.py
```

The SIL workflow runs core and browser interaction checks and packages the static site. Historical browser logs and `SHA256SUMS` refer to earlier distributions. [Current verification records](../../../docs/portfolio/VERIFICATION.md) · [v1.1.0 ZIP](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/releases/tag/sil-v1.1.0)
