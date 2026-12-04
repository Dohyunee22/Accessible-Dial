#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
ROOT="$(cd ../.. && pwd)"
WEB="$ROOT/hardware-handover/web/white-studio-minimal"
SENDER="$ROOT/hardware-handover/firmware/AccessibleDial/Sender_v3/include"
bash build.sh
node tests/test_replay.cjs
TMP="$(mktemp -d)"; trap 'rm -rf "$TMP"' EXIT
"${HOST_CXX:-c++}" -std=c++11 -Wall -Wextra -Werror -DDIAL_CALM_UX=1 -Iinclude -I"$SENDER" tests/test_adapter.cpp -o "$TMP/test_adapter"
"$TMP/test_adapter"
mkdir -p "$TMP/site" "$TMP/tests"
cp .build/angle_replay.wasm "$TMP/site/core.wasm"
for name in test_core test_concept test_handover test_blocks_web test_ack_sequence; do
  cp "$WEB/tests/$name.cjs" "$TMP/tests/"
  node "$TMP/tests/$name.cjs"
done
node replay.cjs samples/synthetic_timer_raw12.csv raw12 normal > "$TMP/timer.csv"
diff -u samples/synthetic_timer_expected.csv "$TMP/timer.csv"
node replay.cjs samples/synthetic_wrap_degrees.csv degrees normal > "$TMP/wrap.csv"
diff -u samples/synthetic_wrap_expected.csv "$TMP/wrap.csv"
echo 'PASS: both synthetic CSV outputs match expected traces'
