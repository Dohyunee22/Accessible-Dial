import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from review_events import classify, FAULTS, CATEGORIES

assert list(classify(['EVENT ACK_APPLIED\n', 'EVENT SIM_APPLIED\r\n', 'EVENT ENDPOINT', 'EVENT SYNCED', 'EVENT SENSOR_READY', 'EVENT SENSOR_LOST', 'EVENT FUTURE_EVENT', 'TX something EVENT ACK_APPLIED', 'EVENT ACK_APPLIED extra'])) == [(1,'ACK_APPLIED','applied'), (2,'SIM_APPLIED','simulated'), (3,'ENDPOINT','endpoint'), (4,'SYNCED','synchronized'), (5,'SENSOR_READY','sensor_ready'), (6,'SENSOR_LOST','fault'), (7,'FUTURE_EVENT','other')]
assert all(row[2] == 'fault' for row in classify('EVENT '+event for event in sorted(FAULTS)))
assert not (FAULTS & CATEGORIES.keys())
assert not list(classify(['', 'EVENT ', 'EVENT abc', 'EVENT A'*100]))
print('PASS: offline event log classification, simulation distinction, fault event coverage')

assert {'DISPLAY_TASK_FAILED','ENDPOINT_TX_FAILED'} <= FAULTS
assert not list(classify([' EVENT ACK_APPLIED','EVENT ACK_APPLIED ','EVENT ACK_APPLIED\t','EVENT ACK_APPLIED\r\r\n']))
print('PASS: diagnostic fault coverage and strict event framing')
