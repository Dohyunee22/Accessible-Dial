#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p site
# Reconstruct the original include layout from maintained firmware headers.
# Web-only adapters remain in source/include; no firmware copy is tracked here.
INC_DIR="$(mktemp -d)"
trap 'rm -rf "$INC_DIR"' EXIT
python3 - "$INC_DIR" <<'PY_HEADERS'
from pathlib import Path
import json, shutil, sys
web = Path.cwd()
root = web.parent.parent
out = Path(sys.argv[1])
for name, rel in json.loads((web / 'source/shared_headers.json').read_text()).items():
    shutil.copyfile(root / rel, out / name)
for header in (web / 'source/include').glob('*.h'):
    if (out / header.name).exists():
        raise SystemExit('Duplicate adapter: ' + header.name)
    shutil.copyfile(header, out / header.name)
PY_HEADERS
${CXX:-clang++} --target=wasm32 -O2 -std=c++11 -fno-exceptions -fno-rtti -fno-builtin -nostdlib -Isource/freestanding -I"$INC_DIR" -DDIAL_ROTARY_ONLY=1 -DDIAL_SONIC_UX=1 -DDIAL_ADAPTIVE_UX=1 -DDIAL_CONTEXT_UX=1 -DDIAL_STUDIO_UX=1 -DDIAL_CALM_UX=1 -DDIAL_FEATURES_UX=1 -DDIAL_TIME_PAGES=1 -DDIAL_BLOCKS_GAME=1 -DDIAL_HANDOVER_UX=1 -Wl,--no-entry -Wl,--export-all -Wl,--strip-all -o site/core.wasm source/bridge.cpp

cp source/index.template.html site/index.html
printf 'Built site/index.html and site/core.wasm (external assets).\n'
