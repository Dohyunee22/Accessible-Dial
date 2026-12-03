#include <cassert>
#include <cstdio>
#include <cstring>
#include <climits>
#include "adaptive_session.h"
#include "rotary_ui.h"
#include "sonic_audio.h"
#include "replay.h"
#include "session_guard.h"
using namespace Adaptive;
using namespace WhiteUI;
int duration(const audio::Pattern& p){int sum=0;for(int i=0;i<p.count;i++){assert(p.notes[i].duration>0);assert(!p.notes[i].hz||(p.notes[i].hz>=349&&p.notes[i].hz<=1047));sum+=p.notes[i].duration;}return sum;}
RotaryUI::Result choose(Page p,int option,bool confirmed=true){Model m;Snapshot s;s.state=State::Confirmed;s.actual=s.desired=50;s.step=1;m.update(s,0);m.page=Page((int(p)+int(Page::Count)-1)%int(Page::Count));RotaryUI::Controller ctrl;ctrl.turn(m,1,100,true);assert(m.page==p);ctrl.tick(m,1300,true,confirmed);assert(ctrl.editing);ctrl.turn(m,option,1400,true);assert(ctrl.tick(m,2599,true,confirmed).kind==RotaryUI::Intent::None);auto out=ctrl.tick(m,2600,true,confirmed);assert(ctrl.tick(m,2601,true,confirmed).kind==RotaryUI::Intent::None);return out;}
int main(){
 Focus f;assert(!f.start(1,0));assert(f.start(5,UINT32_MAX-100));uint32_t start=f.started;assert(f.minutes(start)==5);assert(f.minutes(start+60000u)==4);assert(!f.tick(start+299999u));assert(f.minutes(start+299999u)==1);assert(f.tick(start+300000u));assert(f.finished&&!f.running&&!f.tick(start+300001u));assert(f.start(25,500));assert(f.minutes(500)==25);f.cancel();assert(!f.running&&!f.finished&&!f.tick(1600000));puts("PASS: timer limits, wrap, completion once, restart and cancel");
 for(int t=5;t<=25;t+=20){for(unsigned j=0;j<100000;++j){uint32_t now=j*7919u;assert(f.start(t,now));assert(!f.tick(now+uint32_t(t)*60000u-1));assert(f.tick(now+uint32_t(t)*60000u));assert(!f.tick(now+uint32_t(t)*60000u+1));}}puts("PASS: 200000 timer transitions across time values");
 AmbientWatch w;assert(!w.observe(true,500,1,0,2000,true));w.set(true);
 assert(!w.observe(true,500,1,0,2000,true));assert(!w.observe(true,500,1,6000,2000,true));assert(!w.observe(true,500,2,6001,2000,true));assert(!w.observe(true,500,3,6002,2000,true));assert(w.baseline&&w.baseDark);
 assert(!w.observe(true,2020,4,7000,2000,true));assert(!w.observe(true,3500,5,8000,2000,true));assert(!w.observe(true,3500,6,10000,2000,true));assert(w.observe(true,3500,7,13000,2000,true));assert(!w.baseDark);
 assert(!w.observe(true,500,8,14000,2000,true));assert(!w.observe(true,500,9,16000,2000,true));assert(!w.observe(true,500,10,19000,2000,true));assert(w.baseDark); // cooldown suppresses repeat
 assert(!w.observe(false,-1,11,20000,2000,true));assert(!w.baseline);assert(!w.observe(true,3500,12,21000,2000,true));assert(!w.observe(true,3500,13,24000,2000,true));assert(!w.observe(true,3500,14,26000,2000,true));assert(w.baseline&&!w.baseDark);
 assert(!w.observe(true,500,15,74000,2000,true));assert(!w.observe(true,500,16,76000,2000,true));assert(w.observe(true,500,17,79000,2000,true));w.set(false);assert(!w.observe(true,3500,18,80000,2000,true));puts("PASS: opt-in ambient deadband, distinct samples, debounce, cooldown and stale reset");
 w.set(true);assert(!w.observe(true,3500,1,UINT32_MAX-2000,2000,false));assert(!w.observe(true,3500,2,1000,2000,false));assert(!w.observe(true,3500,3,4000,2000,false));assert(w.baseDark);assert(!w.observe(true,500,4,5000,2000,false));assert(!w.observe(true,500,5,7000,2000,false));assert(w.observe(true,500,6,10000,2000,false));assert(!w.observe(true,500,7,11000,0,false));assert(!w.baseline);puts("PASS: reversed polarity, wrap and invalid threshold");
 Alerts a;a.add(Alerts::FocusDone,UINT32_MAX-100);a.add(Alerts::AmbientChanged,UINT32_MAX-100);assert(a.take(100,false)==-1);assert(a.take(100,true)==Alerts::FocusDone);assert(a.take(200,true)==-1);assert(a.take(2600,true)==Alerts::AmbientChanged);assert(a.take(5200,true)==-1);a.add(Alerts::FocusDone,6000);assert(a.take(66000,true)==-1);a.add(Alerts::AmbientChanged,67000);a.clear(Alerts::AmbientChanged);assert(a.take(70000,true)==-1);puts("PASS: bounded alerts, one shot, cooldown and expiry");
 using I=RotaryUI::Intent;assert(choose(Page::Activity,2).kind==I::FocusStart&&choose(Page::Activity,2).value==5);assert(choose(Page::Activity,3).value==25);assert(choose(Page::Activity,4).kind==I::FocusCancel);assert(choose(Page::Activity,5).kind==I::FocusStatus);assert(choose(Page::System,5).kind==I::WatchToggle);assert(choose(Page::System,6).kind==I::WatchStatus);assert(choose(Page::Activity,3,false).kind==I::None);assert(choose(Page::System,5,false).kind==I::None);assert(choose(Page::Guide,2).kind==I::Trout);puts("PASS: actual rotary dwell paths for focus, ambient and secret; unconfirmed blocks");
 using namespace Sonic;assert(duration(cue(Cue::Trout))>1000&&duration(cue(Cue::Trout))<2000);auto melody=cue(Cue::Secret);assert(melody.count==96&&melody.count<=audio::Capacity);int ms=duration(melody);assert(ms>=20000&&ms<=30000);assert(priority(Cue::Secret)==Music&&priority(Cue::Trout)==Confirmation);assert(mayReplace(Music,Confirmation)&&!mayReplace(Warning,Confirmation)&&!mayReplace(Readback,Confirmation));for(int i=-5000;i<=5000;++i){Cue c;bool ok=decode(i,c);assert(ok==(i<=-4000&&i>=-4009));if(ok){int m,v;assert(!RotaryWire::decode(i,m,v));assert(!audio::isConfirmation(i));assert(encode(int(c))==i);}}assert(encode(INT_MIN)==0&&encode(INT_MAX)==0);puts("PASS: separate notification and 24-second bounded secret, priority and wire disjointness");
 for(int n=0;n<=100;++n){auto p=audio::exact(n);assert(p.count<=32&&p.count>0);}puts("PASS: original exact readback patterns remain within original capacity");
}
