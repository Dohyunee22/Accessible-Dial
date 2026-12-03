#!/usr/bin/env bash
# Host-only; no network, firmware upload, GPIO or motor control.
set -euo pipefail
cd "$(dirname "$0")"
(cd AccessibleDial && bash run_checks.sh)
(cd AccessibleDial_Haptic_Review && bash run.sh && python3 -B -E tools/compare_source.py ../AccessibleDial)
