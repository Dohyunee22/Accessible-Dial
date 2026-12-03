#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
D=$(mktemp -d);trap 'rm -rf "$D"' EXIT
FLAGS=(-std=c++11 -Wall -Wextra -Werror -UNDEBUG -fsanitize=undefined -DDIAL_ROTARY_ONLY=1 -DDIAL_SONIC_UX=1 -DDIAL_ADAPTIVE_UX=1 -DDIAL_CONTEXT_UX=1 -DDIAL_STUDIO_UX=1 -DDIAL_CALM_UX=1 -DDIAL_FEATURES_UX=1 -DDIAL_HANDOVER_UX=1 -DDIAL_TIME_PAGES=1 -DDIAL_BLOCKS_GAME=1 -I Sender_v3/include -I Receiver_v5/include)
for t in test_blocks test_routes; do
 ${CXX:-g++} "${FLAGS[@]}" "blocks_validation/$t.cpp" -o "$D/$t"
 "$D/$t"
done
${CXX:-g++} "${FLAGS[@]}" -I blocks_validation/gfx_stub blocks_validation/test_renderer.cpp -o "$D/renderer"
"$D/renderer"
