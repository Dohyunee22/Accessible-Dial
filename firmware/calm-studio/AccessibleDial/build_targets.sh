#!/usr/bin/env bash
# Compile only; do not upload or operate hardware.
set -euo pipefail
cd "$(dirname "$0")"
if ! command -v pio >/dev/null 2>&1; then
  echo 'PlatformIO CLI not found; no target build performed.' >&2
  exit 127
fi
log_dir=$(mktemp -d "$PWD/target_build_logs.XXXXXX")
summary="$log_dir/summary.txt"
printf 'Compile-only results (not hardware tests)\n' > "$summary"
failed=0
for target in Receiver_v5:esp32dev Sender_v3:esp32s3 Sender_v3:esp32s3_sensor Sender_v3:esp32dev Sender_v3:esp32s3_sensor_lcd; do
  folder=${target%:*}; env=${target#*:}; log="$log_dir/${folder}_${env}.log"
  if pio run -d "$folder" -e "$env" > "$log" 2>&1; then
    printf '%s PASS\n' "$target" | tee -a "$summary"
  else
    rc=$?; failed=1
    printf '%s FAIL exit=%s\n' "$target" "$rc" | tee -a "$summary"
  fi
done
printf 'Logs: %s\n' "$log_dir"
exit "$failed"
