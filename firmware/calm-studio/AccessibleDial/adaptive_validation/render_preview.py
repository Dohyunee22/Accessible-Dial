"""Render a soft sine-wave reference of the actual C++ pitch/duration data.
This is not a recording of the ESP32 buzzer or a new device audio backend.
"""
import collections, math, pathlib, struct, subprocess, tempfile, wave
p=pathlib.Path(__file__).resolve().parent
with tempfile.TemporaryDirectory() as tmp:
    exe=pathlib.Path(tmp)/'preview'
    subprocess.run(['c++','-std=c++11','-DDIAL_ADAPTIVE_UX=1','-I'+str(p.parent/'Receiver_v5/include'),str(p/'preview_notes.cpp'),'-o',str(exe)],check=True)
    lines=subprocess.check_output([str(exe)],text=True).splitlines()
notes=collections.defaultdict(list)
for line in lines:
    name,hz,ms=line.split(',');notes[name].append((int(hz),int(ms)))
rate=22050
out=p/'preview';out.mkdir(exist_ok=True)
def render(pattern):
    data=bytearray()
    for hz,ms in pattern:
        n=round(rate*ms/1000)
        for i in range(n):
            t=i/rate; envelope=min(1,t/.008,max(0,(n-1-i)/rate/.016))
            y=math.sin(2*math.pi*hz*t)*envelope if hz else 0
            data.extend(struct.pack('<h',round(7000*y)))
    return data
def save(name,data):
    with wave.open(str(out/(name+'.wav')),'wb') as w:
        w.setnchannels(1);w.setsampwidth(2);w.setframerate(rate);w.writeframes(data)
all_audio=bytearray()
for name,pattern in notes.items():
    data=render(pattern);save(name,data);all_audio.extend(data);all_audio.extend(b'\0'*(2*rate//2))
save('00_all_cues',all_audio)
