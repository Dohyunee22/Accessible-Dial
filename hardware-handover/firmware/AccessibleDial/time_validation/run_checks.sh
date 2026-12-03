#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
D=$(mktemp -d);trap 'rm -rf "$D"' EXIT
${CXX:-g++} -std=c++11 -Wall -Wextra -Werror -UNDEBUG -fsanitize=undefined -DDIAL_ROTARY_ONLY=1 -DDIAL_SONIC_UX=1 -DDIAL_ADAPTIVE_UX=1 -DDIAL_CONTEXT_UX=1 -DDIAL_STUDIO_UX=1 -DDIAL_CALM_UX=1 -DDIAL_FEATURES_UX=1 -DDIAL_HANDOVER_UX=1 -DDIAL_TIME_PAGES=1 -I Sender_v3/include -I Receiver_v5/include time_validation/test_time.cpp -o "$D/test"
"$D/test"

${CXX:-g++} -std=c++11 -Wall -Wextra -Werror -UNDEBUG -fsanitize=undefined -DDIAL_ROTARY_ONLY=1 -DDIAL_SONIC_UX=1 -DDIAL_ADAPTIVE_UX=1 -DDIAL_CONTEXT_UX=1 -DDIAL_STUDIO_UX=1 -DDIAL_CALM_UX=1 -DDIAL_FEATURES_UX=1 -DDIAL_HANDOVER_UX=1 -DDIAL_TIME_PAGES=1 -I Sender_v3/include -I Receiver_v5/include time_validation/test_routes.cpp -o "$D/routes"
"$D/routes"
