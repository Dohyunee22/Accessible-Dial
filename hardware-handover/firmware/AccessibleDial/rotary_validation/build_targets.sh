#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
command -v pio >/dev/null || { echo 'PlatformIO CLI required; no upload performed.' >&2; exit 1; }
(cd Sender_v3 && pio run -e esp32s3_rotary_integrated)
(cd Receiver_v5 && pio run -e esp32dev_rotary_integrated)
echo 'Target compilation succeeded. Physical testing remains required.'
