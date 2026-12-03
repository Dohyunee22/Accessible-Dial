"""Offline diagnostic log classifier. No serial, GPIO, MQTT or motor outputs."""
import argparse
import csv
from collections import Counter
import re

CATEGORIES = {
    'ACK_APPLIED': 'applied', 'SIM_APPLIED': 'simulated',
    'ENDPOINT': 'endpoint', 'SYNCED': 'synchronized',
    'SENSOR_READY': 'sensor_ready',
}
FAULTS = frozenset('SENSOR_LOST SENSOR_SAMPLE_TIMEOUT SAMPLE_GAP_REBASE SENSOR_TASK_FAILED LINK_LOST RECEIVER_OFFLINE ACK_TIMEOUT_SYNC_REQUIRED LATE_ACK ACK_VALUE_MISMATCH CONCURRENT_STATE_SYNC_REQUIRED STALE_SYNC SYNC_TIMEOUT LATE_SYNC QUERY_FAILED PUBLISH_FAILED REJECTED_SYNC_REQUIRED RECEIVER_REBOOT_SYNC_REQUIRED SUBSCRIBE_FAILED MQTT_BUFFER_FAILED DISPLAY_TASK_FAILED ENDPOINT_TX_FAILED'.split())
EVENT = re.compile(r'^EVENT ([A-Z][A-Z0-9_]{0,63})$')


def classify(lines):
    for number, line in enumerate(lines, 1):
        match = EVENT.fullmatch(line[:-2] if line.endswith("\r\n") else line[:-1] if line.endswith(("\r","\n")) else line)
        if match:
            event = match.group(1)
            yield number, event, 'fault' if event in FAULTS else CATEGORIES.get(event, 'other')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('log')
    parser.add_argument('--output', required=True)
    args = parser.parse_args()
    from pathlib import Path
    if Path(args.log).resolve() == Path(args.output).resolve():
        parser.error('input and output must be different files')
    counts = Counter()
    with open(args.log, encoding='utf-8', errors='replace') as source, open(args.output, 'x', encoding='utf-8', newline='') as target:
        writer = csv.writer(target)
        writer.writerow(('line', 'event', 'category'))
        for row in classify(source):
            writer.writerow(row)
            counts[row[2]] += 1
    print('Observed diagnostic events only (not a hardware test):', dict(sorted(counts.items())))

if __name__ == '__main__':
    main()
