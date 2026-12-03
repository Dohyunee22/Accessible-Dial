#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
build=$(mktemp -d)
trap 'rm -rf "$build"' EXIT
cxx=${CXX:-g++}
flags=(-std=c++11 -Wall -Wextra -Werror -UNDEBUG -fsanitize=undefined -I Sender_v3/include -I Receiver_v5/include)
"$cxx" "${flags[@]}" -DDIAL_ROTARY_ONLY=1 rotary_validation/test_rotary.cpp -o "$build/test"
"$build/test"
python3 -B -E rotary_validation/check_wiring.py
bash run_checks.sh
for f in white_ui_tests/*.cpp; do
 "$cxx" "${flags[@]}" "$f" -o "$build/test"
 "$build/test"
done
"$cxx" "${flags[@]}" -I ../CONTEXT_POLICY_PENDING ../HARDENING/test_hardening.cpp -o "$build/test"
"$build/test"
echo 'PASS: complete selected host regression suite; NOT a target build or physical test'
