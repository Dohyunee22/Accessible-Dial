#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
root="$PWD"
build=$(mktemp -d)
trap 'rm -rf "$build"' EXIT
for pair in Receiver_v5:test_logic Receiver_v5:test_audio_feedback Receiver_v5:test_touch_confirm Receiver_v5:test_replay Receiver_v5:test_session_guard Receiver_v5:test_matrix_frame Sender_v3:test_state_contract Sender_v3:test_report_hardware Sender_v3:test_logic Sender_v3:test_angle_input Sender_v3:test_sample_guard Sender_v3:test_interface_state Sender_v3:test_serial_frame Receiver_v5:test_serial_frame; do
  folder=${pair%:*}; test=${pair#*:}
  "${CXX:-g++}" ${CXXFLAGS:-} -UNDEBUG -std=c++11 -Wall -Wextra -Werror -I"$folder/include" "$folder/tests/$test.cpp" -o "$build/test"
  "$build/test"
done
(cd Receiver_v5 && node tests/test_flow.js)
python3 -B -E tests/check_protocol.py
python3 -B -E tests/test_measure.py
python3 -B -E - "$root" <<'PY'
from pathlib import Path
import ast,sys
for p in Path(sys.argv[1]).rglob('*.py'):ast.parse(p.read_text(encoding='utf-8'),filename=str(p))
print('PASS: Python source syntax')
PY

python3 -B -E tests/test_review_events.py
