#include <initializer_list>
#include <cassert>
#include <cstdio>
#include <climits>
#include "sonic_audio.h"
#include "rotary_ui.h"
#include "replay.h"
#include "session_guard.h"
using namespace Sonic;
int duration(const audio::Pattern& p){int total=0;assert(p.count>=0&&p.count<=audio::Capacity);for(int i=0;i<p.count;i++){assert(p.notes[i].duration>0&&p.notes[i].duration<=300);assert(!p.notes[i].hz||(p.notes[i].hz>=349&&p.notes[i].hz<=1047));total+=p.notes[i].duration;}return total;}
int main(){
 for(int i=-5000;i<=5000;i++){Cue c=Cue::Up;bool ok=decode(i,c);assert(ok==(i<=-4000&&i>=-4008));if(ok){assert(valid(int(c)));assert(encode(int(c))==i);int m=0,v=0;assert(!RotaryWire::decode(i,m,v));assert(!audio::isConfirmation(i));}}
 assert(encode(INT_MAX)==0&&encode(INT_MIN)==0);puts("PASS: disjoint wire code space and invalid values");
 for(int i=0;i<int(Cue::Count);i++){int t=duration(cue(Cue(i)));if(i==int(Cue::Stop))assert(t==0);else if(i==int(Cue::Trout))assert(t>1000&&t<2000);else assert(t>0&&t<=400);}
 assert(cue(Cue::Up).notes[0].hz<cue(Cue::Up).notes[2].hz);assert(cue(Cue::Down).notes[0].hz>cue(Cue::Down).notes[2].hz);puts("PASS: bounded distinct cue patterns, no unbounded music");
 for(int a=0;a<=100;a++){for(int b=0;b<=100;b++){auto p=brightness(a,b);assert((p.count==0)==(a==b));assert(duration(p)<=300);if(a!=b)assert((p.notes[2].hz>p.notes[0].hz)==(b>a));}}puts("PASS: all 10,201 brightness transitions");
 for(int a=1;a<=5;a++){for(int b=1;b<=5;b++){assert(mayReplace(a,b)==(a==1||b>=a));}}assert(!mayReplace(Readback,Music)&&!mayReplace(Warning,Navigation)&&mayReplace(Music,Navigation));puts("PASS: priority/preemption policy");
 Rate r;assert(r.allow(0xfffffff0u,100));assert(!r.allow(0x10u,100));assert(r.allow(0x54u,100));assert(!r.allow(0x55u,100));puts("PASS: rate limiter across millis wrap");
 ReplayCache cache;SessionGuard guard;Command c={encode(int(Cue::Trout)),100,"dial_test",1};guard.accept(c.source,c.seq);cache.remember(c,1000);assert(cache.classify(c,1001,50,0,"boot")==Replay::RepeatEvent);assert(guard.check(c.source,99)==SequenceResult::Stale);puts("PASS: duplicate decorative cue cannot replay through event cache");
 for(bool confirmed:{false,true}){WhiteUI::Model m;WhiteUI::Snapshot s;s.state=WhiteUI::State::Confirmed;s.actual=s.desired=50;s.step=1;m.update(s,0);m.page=WhiteUI::Page::System;RotaryUI::Controller ctrl;ctrl.turn(m,1,10,true);assert(m.page==WhiteUI::Page::Guide);ctrl.tick(m,1210,true,confirmed);assert(ctrl.editing);ctrl.turn(m,2,1300,true);assert(ctrl.tick(m,2499,true,confirmed).kind==RotaryUI::Intent::None);assert(ctrl.tick(m,2500,true,confirmed).kind==(confirmed?RotaryUI::Intent::Trout:RotaryUI::Intent::None));assert(ctrl.tick(m,2501,true,confirmed).kind==RotaryUI::Intent::None);}
 puts("PASS: rotary-only Easter egg, dwell, one-shot, confirmed state required");
}
