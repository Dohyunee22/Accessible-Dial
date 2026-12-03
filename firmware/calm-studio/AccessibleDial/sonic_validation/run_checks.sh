#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
build=$(mktemp -d)
trap 'rm -rf "$build"' EXIT
cxx=${CXX:-g++}
flags=(-std=c++11 -Wall -Wextra -Werror -UNDEBUG -fsanitize=undefined -I Sender_v3/include -I Receiver_v5/include)
"$cxx" "${flags[@]}" -DDIAL_ROTARY_ONLY=1 -DDIAL_SONIC_UX=1 sonic_validation/test_sonic.cpp -o "$build/test"
"$build/test"
"$cxx" "${flags[@]}" -DDIAL_ROTARY_ONLY=1 -DDIAL_SONIC_UX=1 rotary_validation/test_rotary.cpp -o "$build/rotary"
"$build/rotary"
cmp Sender_v3/include/sonic_wire.h Receiver_v5/include/sonic_wire.h
bash rotary_validation/run_checks.sh
