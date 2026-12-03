from pathlib import Path
import json,re
root=Path(__file__).resolve().parents[1]
r=(root/'Receiver_v5/src/main.cpp').read_text();s=(root/'Sender_v3/src/main.cpp').read_text()
required={'home/light/'+x for x in ('set','state','availability','error','query','sync','feedback')}
assert required<=set(re.findall(r'"(home/light/[a-z]+)"',r));assert required<=set(re.findall(r'"(home/light/[a-z]+)"',s))
for p in [(root/'Receiver_v5')/n for n in ('node_red_flow.json','node_red_lab_dashboard.json')]:
    a=json.loads(p.read_text());m={x['id']:x for x in a};topics={x.get('topic') for x in a}
    assert required-{'home/light/feedback'}<=topics
    assert m['mqttout']['retain']=='false' and m['queryout']['retain']=='false'
    assert m['mqttout']['topic']=='home/light/set' and m['syncin']['topic']=='home/light/sync'
for p in (root/'Receiver_v5/platformio.ini',root/'Sender_v3/platformio.ini'):
    t=p.read_text();assert 'espressif32@6.9.0' in t and 'ArduinoJson@6.21.5' in t and 'PubSubClient@2.8' in t
assert 'LED_CH[]={0,1,2}' in r and 'BUZZ_CH=4' in r
assert 'TOPIC_FEEDBACK,1' in r and 'endpointMatches(c.value,current.value)' in r
assert 'session_mismatch' in r and 'doc["boot"]=receiverBoot' in s and 'sequenceGuard.check' in r and 'connectionEpoch.fetch_add(1)' in r
for p in [(root/'Receiver_v5')/n for n in ('node_red_flow.json','node_red_lab_dashboard.json')]:
    a=json.loads(p.read_text());m={x['id']:x for x in a};assert 'boot:flow.get' in m['commandfn']['func'] and 'boot:flow.get' in m['virtual']['func']
assert "'boot':boot" in (root/'tools/measure_mqtt.py').read_text()
print('PASS: session contract static checks (receiver, sender, both flows and measurement client)')
print('PASS: seven common MQTT topic strings, two Flow topic/retain checks, pinned core/dependencies, PWM channel separation (static checks)')

assert 'd["age_ms"]=age' in r and 'd["boot"]=bootId' in r and 'doc["age_ms"]' in s and 'strcmp(token,receiverBoot)' in s
assert (root/'Sender_v3/include/serial_frame.h').read_bytes()==(root/'Receiver_v5/include/serial_frame.h').read_bytes()
print('PASS: ambient session/age contract and identical serial framing (static checks)')

assert not any(x in r for x in ("LEGACY_LEVEL_TOPIC", "TOPIC_LEVEL_SET", "serviceTouch", "stepPreset", "L1..L5"))
assert "TOUCH_CONFIRM_ENABLED && touchConfirm.update" in r and "touchRead(27)" in r
print("PASS: obsolete receiver control paths absent; opt-in touch readback only")

assert 'sendRequest(FEEDBACK_TOPIC,++seq,actual,"confirm")' in s and 'audio::confirmationMatches(c.value,current.value)' in r
print("PASS: confirmed-value readback contract (static checks)")

# The helper is unit-tested separately; this check only verifies wiring into the sender STATE branch.
state_branch=s.split('if(strcmp(topic,STATE)',1)[1].split('void network()',1)[0]
assert 'order==RevisionOrder::Same' in state_branch
assert 'consistentAppliedSync(revision,receiverRevision,v,actual,id,receiverAppliedSeq,who,receiverAppliedSource)' in state_branch
assert 'invalidate("STALE_SYNC")' in state_branch
print('PASS: sender equal-revision STATE conflict handling (static integration check)')

# Read-only monitor deliberately has no command/query producer.
monitor=json.loads((root/'Receiver_v5/node_red_monitor_only.json').read_text())
assert all(x['type'] in ('tab','mqtt-broker','mqtt in','debug') for x in monitor)
assert {x['topic'] for x in monitor if x['type']=='mqtt in'}=={'home/light/state','home/light/availability','home/light/sync','home/light/error','accessibledial/state/ambient'}
print('PASS: read-only monitor has no command or query producer')
