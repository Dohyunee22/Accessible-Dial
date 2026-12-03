#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
D=$(mktemp -d);trap 'rm -rf "$D"' EXIT
${CXX:-g++} -std=c++11 -Wall -Wextra -Werror -UNDEBUG -fsanitize=undefined -DDIAL_ROTARY_ONLY=1 -DDIAL_SONIC_UX=1 -DDIAL_ADAPTIVE_UX=1 -DDIAL_CONTEXT_UX=1 -I Sender_v3/include consistency_validation/test_context.cpp -o "$D/test"
"$D/test"
bash adaptive_validation/run_checks.sh
echo 'PASS: context host suite and historical regression; no target or physical verification'
