#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
ROOT="$(cd ../.. && pwd)"
WEB="$ROOT/hardware-handover/web/white-studio-minimal"
SENDER="$ROOT/hardware-handover/firmware/AccessibleDial/Sender_v3/include"
INC="$(mktemp -d)"
trap 'rm -rf "$INC"' EXIT
python3 - "$WEB" "$INC" "$SENDER" <<'PY'
import json, shutil, sys
from pathlib import Path
web, out, sender = map(Path,sys.argv[1:])
for name, rel in json.loads((web/'source/shared_headers.json').read_text()).items():
    shutil.copyfile(web.parent.parent/rel,out/name)
for header in (web/'source/include').glob('*.h'):
    if (out/header.name).exists(): raise SystemExit('Duplicate adapter: '+header.name)
    shutil.copyfile(header,out/header.name)
shutil.copyfile(sender/'angle_input.h',out/'angle_input.h')
PY
mkdir -p .build
"${CXX:-clang++}" --target=wasm32 -O2 -std=c++11 -fno-exceptions -fno-rtti -fno-builtin -nostdlib \
  -I"$WEB/source/freestanding" -Iinclude -I"$INC" -I"$WEB/source" \
  -DDIAL_ROTARY_ONLY=1 -DDIAL_SONIC_UX=1 -DDIAL_ADAPTIVE_UX=1 -DDIAL_CONTEXT_UX=1 -DDIAL_STUDIO_UX=1 -DDIAL_CALM_UX=1 -DDIAL_FEATURES_UX=1 -DDIAL_TIME_PAGES=1 -DDIAL_BLOCKS_GAME=1 -DDIAL_HANDOVER_UX=1 \
  -Wl,--no-entry -Wl,--export-all -Wl,--strip-all -o .build/angle_replay.wasm simulation/replay_bridge.cpp
