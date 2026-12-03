#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
D=$(mktemp -d); trap 'rm -rf "$D"' EXIT
${CXX:-g++} -std=c++11 -Wall -Wextra -Werror -UNDEBUG -fsanitize=undefined -DDIAL_ROTARY_ONLY=1 -DDIAL_SONIC_UX=1 -DDIAL_ADAPTIVE_UX=1 -DDIAL_CONTEXT_UX=1 -DDIAL_STUDIO_UX=1 -DDIAL_CALM_UX=1 -DDIAL_FEATURES_UX=1 -DDIAL_HANDOVER_UX=1 -I Sender_v3/include -I Receiver_v5/include handover_validation/test_handover.cpp -o "$D/test"
"$D/test"
python3 handover_validation/check_actions.py
cmp Sender_v3/include/sonic_wire.h Receiver_v5/include/sonic_wire.h
cmp Sender_v3/include/rotary_wire.h Receiver_v5/include/rotary_wire.h
cmp Sender_v3/include/quiet_policy.h Receiver_v5/include/quiet_policy.h
bash feature_validation/run_checks.sh
bash calm_validation/run_checks.sh
