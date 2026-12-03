#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
D=$(mktemp -d); trap 'rm -rf "$D"' EXIT
${CXX:-g++} -std=c++11 -Wall -Wextra -Werror -UNDEBUG -fsanitize=undefined -DDIAL_ROTARY_ONLY=1 -DDIAL_SONIC_UX=1 -DDIAL_ADAPTIVE_UX=1 -DDIAL_CONTEXT_UX=1 -DDIAL_STUDIO_UX=1 -DDIAL_CALM_UX=1 -I Sender_v3/include calm_validation/test_calm.cpp -o "$D/test"
"$D/test"
bash studio_validation/run_checks.sh
