from pathlib import Path
p=Path(__file__).resolve().parents[1]
s=(p/'Sender_v3/src/main.cpp').read_text();r=(p/'Receiver_v5/src/main.cpp').read_text()
assert (p/'Sender_v3/include/rotary_wire.h').read_bytes()==(p/'Receiver_v5/include/rotary_wire.h').read_bytes()
assert 'rotary.turn(rotaryModel,clicks' in s and 'rotary.tick(rotaryModel,now,allowed,confirmed)' in s
assert 'angleInput.update(rotaryAngle' in s and 'rotaryMotion.moved(sample.raw)' in s
assert 'xQueueOverwrite(displayQueue,&rotaryModel)' in s and 'renderer.draw(lcd,copy,now)' in s
assert 'copy.tick(now)' in s and 'rotaryModel.settings.decode' in s
assert 'if(strcmp(s,"?")!=0){feedback("ROTARY_ONLY");return;}' in s
assert 'rotaryOwner.allow(c.source,c.value==-1,millis())' in r and 'rotaryLease.fresh(now)' in r
assert 'if(RotaryWire::decode(c.value,mode,level)){rotaryLease.set(mode,level,millis());rotaryMatrix(mode,level);return;}' in r
assert 'sequenceGuard.accept(c.source,c.seq);seen.remember(c,millis());' in r
assert 'if(!DIAL_ROTARY_ONLY && TOUCH_CONFIRM_ENABLED' in r
assert 'Serial.println("ROTARY_ONLY");return;' in r
assert 'd["event"]="matrix"' in s and 'd["event"]|"","matrix"' in r
assert 'if(pending||queryPending||dial.value!=actual)mx={11,100};' in s
assert 'DIAL_ROTARY_ONLY=1' in (p/'Sender_v3/platformio.ini').read_text() and 'DIAL_ROTARY_ONLY=1' in (p/'Receiver_v5/platformio.ini').read_text()
print('PASS: static active-firmware integration wiring, matching wire contract and exclusive-input profile')
