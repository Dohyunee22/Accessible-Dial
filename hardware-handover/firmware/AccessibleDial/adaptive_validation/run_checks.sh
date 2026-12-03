#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
D=$(mktemp -d);trap 'rm -rf "$D"' EXIT
${CXX:-g++} -std=c++11 -Wall -Wextra -Werror -UNDEBUG -fsanitize=undefined -DDIAL_ROTARY_ONLY=1 -DDIAL_SONIC_UX=1 -DDIAL_ADAPTIVE_UX=1 -I Sender_v3/include -I Receiver_v5/include adaptive_validation/test_adaptive.cpp -o "$D/test"
"$D/test"
cmp Sender_v3/include/sonic_wire.h Receiver_v5/include/sonic_wire.h
bash sonic_validation/run_checks.sh
echo 'PASS: adaptive host checks and historical regression; not ESP32 target or physical verification'
