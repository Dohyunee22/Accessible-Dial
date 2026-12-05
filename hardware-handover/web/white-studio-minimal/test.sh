#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
for test in test_core test_concept test_handover test_blocks_web test_ack_sequence test_bench; do
  node "tests/$test.cjs"
done
