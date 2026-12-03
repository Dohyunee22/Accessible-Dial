#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/firmware/AccessibleDial"
command -v pio >/dev/null || { echo 'PlatformIO CLI not found. No target build performed.' >&2; exit 1; }
(cd Sender_v3 && pio run -e esp32s3_rotary_handover)
(cd Receiver_v5 && pio run -e esp32dev_rotary_handover)
echo 'Target compilation passed; no upload, flashing or physical validation performed.'
