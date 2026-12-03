"""Compile the exact new Sender action dispatcher against lightweight host adapters.
Does not claim Arduino, MQTT scheduling or physical output coverage."""
import pathlib, subprocess, tempfile, os
root=pathlib.Path(__file__).resolve().parents[1]
s=(root/'Sender_v3/src/main.cpp').read_text()
def function(signature):
    a=s.index(signature+'{'); b=s.index('{',a); depth=1; i=b+1
    while depth:
        if s[i]=='{': depth+=1
        elif s[i]=='}': depth-=1
        i+=1
    return s[a:i]
code=r'''
#include <cassert>
#include <cstdio>
#include <cstring>
#include "studio_services.h"
#include "rotary_ui.h"
#include "context_services.h"
#include "dial_logic.h"
#include "report_hardware.h"
#include "sonic_wire.h"
#include "handover_state.h"
uint32_t clockNow=0;uint32_t millis(){return clockNow;}
int actual=40,endpointQueued=-1;bool simulated=false;
ReportHardware::SensorHealth sensorHealth=ReportHardware::SensorHealth::Healthy;
struct {int raw=1000;} ambient;
int band=0;int contextBand(uint32_t){return band;}
WhiteUI::Model rotaryModel;RotaryUI::Controller rotary;DialLogic dial;
Studio::Journal studioJournal;Studio::DNA studioDNA;Studio::Sculpture studioArt;Studio::Pause studioPause;bool studioQuiet=false,studioRestoreCue=false;
Adaptive::Focus focus;ContextServices::Stopwatch stopwatch;
bool studioAudio=true;int policyLast=-1;Handover::Outputs receiverOutputs;void syncQuietPolicy(){}

int cueCount=0;Sonic::Cue lastCue=Sonic::Cue::Stop;
void sonicEvent(Sonic::Cue c){++cueCount;lastCue=c;}
'''
for sig in ['Studio::Profile studioProfile()', 'void studioLinkLost()', 'void studioComplete(int v)', 'void studioAction(int action,uint32_t now)']:
    code+='\n'+function(sig)+'\n'
code+=r'''
int main(){
 dial.sync(actual);receiverOutputs.update(true,true,true,true);studioJournal.observe(studioProfile());
 studioAction(0,0);assert(studioDNA.enabled);studioAction(1,0);assert(!strcmp(rotaryModel.notice,"DIAL DNA ON"));
 studioAction(2,0);assert(studioQuiet);studioAction(3,0);assert(studioJournal.capsule[0].brightness==40);
 actual=80;dial.sync(80);rotaryModel.settings.theme=2;studioDNA.enabled=false;studioQuiet=false;studioJournal.observe(studioProfile());
 studioAction(5,0);assert(studioJournal.capsule[1].brightness==80);
 studioAction(4,0);assert(studioJournal.active&&dial.value==40&&actual==80&&rotaryModel.settings.theme==2&&!studioQuiet);
 studioAction(2,0);assert(!studioQuiet);clockNow=100;actual=40;studioComplete(actual);assert(!studioJournal.active&&rotaryModel.settings.theme==0&&studioDNA.enabled&&studioQuiet&&studioRestoreCue);studioRestoreCue=false;
 studioAction(7,clockNow);assert(studioJournal.active&&dial.value==80);clockNow=200;actual=80;studioComplete(actual);assert(rotaryModel.settings.theme==2&&!studioDNA.enabled&&!studioQuiet);
 studioAction(4,clockNow);assert(studioJournal.active);sensorHealth=ReportHardware::SensorHealth::Stale;clockNow=250;actual=40;studioComplete(actual);assert(!studioJournal.active&&rotaryModel.settings.theme==2&&!studioQuiet);sensorHealth=ReportHardware::SensorHealth::Healthy;
 studioAction(6,clockNow);assert(studioJournal.active);studioLinkLost();assert(!studioJournal.active&&!studioJournal.candidate(2).valid());studioComplete(80);assert(rotaryModel.settings.theme==2);
 band=-1;studioAction(8,clockNow);assert(lastCue==Sonic::Cue::Warning);studioAction(15,clockNow);assert(lastCue==Sonic::Cue::Warning);band=0;ambient.raw=1500;studioAction(15,clockNow);assert(!strcmp(rotaryModel.notice,"CAPSULE 1 ECHO"));studioAction(16,clockNow);assert(!strcmp(rotaryModel.notice,"CAPSULE 2 ECHO"));
 studioAction(9,clockNow);assert(!strcmp(rotaryModel.notice,"INTERACTION RHYTHM"));stopwatch.toggle(clockNow);studioAction(10,clockNow);assert(!stopwatch.running&&stopwatch.minutes(clockNow)==0);
 studioAction(11,clockNow);assert(studioArt.active&&lastCue==Sonic::Cue::Note0);studioArt.stop();studioAction(12,clockNow);assert(lastCue==Sonic::Cue::Trout);
 rotaryModel.page=WhiteUI::Page::Guide;studioAction(13,clockNow);assert(rotaryModel.page==WhiteUI::Page::Light&&rotary.armed);
 assert(focus.start(5,clockNow));studioAction(14,clockNow+100);assert(studioPause.paused());studioAction(14,clockNow+200);assert(focus.running&&!studioPause.paused());
 studioAction(18,clockNow);assert(!strcmp(rotaryModel.notice,"MATRIX BUS READY"));studioAction(19,clockNow);assert(!strcmp(rotaryModel.notice,"AUDIO REQUEST READY"));studioAction(17,clockNow);assert(!studioAudio&&!strcmp(rotaryModel.notice,"AUDIO MUTED"));studioAction(11,clockNow);assert(!studioArt.active&&!strcmp(rotaryModel.notice,"AUDIO MUTED"));studioAction(17,clockNow);assert(studioAudio);receiverOutputs.clear();studioAction(12,clockNow);assert(!strcmp(rotaryModel.notice,"AUDIO UNKNOWN"));receiverOutputs.update(true,false,false,false);studioAction(18,clockNow);assert(!strcmp(rotaryModel.notice,"MATRIX UNAVAILABLE"));studioAction(11,clockNow);assert(!studioArt.active&&!strcmp(rotaryModel.notice,"AUDIO UNAVAILABLE"));simulated=true;studioAction(12,clockNow);assert(!strcmp(rotaryModel.notice,"SIM / NO AUDIO"));
 puts("PASS: actual extracted Sender dispatcher, 20 action IDs, mock ACK, audio toggle and missing-capability rejection");
}
'''
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)/'actions.cpp';p.write_text(code)
    exe=pathlib.Path(d)/'actions'
    subprocess.run([os.environ.get('CXX','g++'),'-std=c++11','-Wall','-Wextra','-Werror','-UNDEBUG','-fsanitize=undefined','-DDIAL_ROTARY_ONLY=1','-DDIAL_SONIC_UX=1','-DDIAL_ADAPTIVE_UX=1','-DDIAL_CONTEXT_UX=1','-DDIAL_STUDIO_UX=1','-DDIAL_CALM_UX=1','-DDIAL_FEATURES_UX=1','-DDIAL_HANDOVER_UX=1','-I',str(root/'Sender_v3/include'),str(p),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
# Check live entry points and existing matching ACK guards remain in source.
assert 'if(identity&&id==pendingSeq)' in s and 'if(v!=inFlight)' in s
assert 'actual=v;pending=false;\n#if DIAL_STUDIO_UX\n   studioComplete(v);' in s
assert 'if(studioJournal.active)return;' in s and 'studioLinkLost();' in s
assert 'if(pending||queryPending||dial.value!=actual)mx={11,100};' in s
print('PASS: static matching ACK, single pending restore, failure and matrix-priority wiring')
