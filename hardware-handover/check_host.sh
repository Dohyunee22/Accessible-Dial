#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/firmware/AccessibleDial"
bash handover_validation/run_checks.sh

bash time_validation/run_checks.sh

bash blocks_validation/run_checks.sh
