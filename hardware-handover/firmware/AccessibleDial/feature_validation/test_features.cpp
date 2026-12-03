#include "studio_services.h"
#include "context_services.h"
#include "rotary_ui.h"
#include "quiet_policy.h"
#include <cassert>
#include <cstdio>
int main(){
 ContextServices::Preferences p;assert(p.teach(0,60)&&p.teach(0,70)&&p.teach(0,80));assert(p.get(0)==70&&p.get(1)==-1&&p.bands[0].used==3);for(int i=0;i<10000;i++)assert(p.teach(1,i%101));assert(p.bands[1].used==8&&p.bands[1].count==8);assert(!p.teach(-1,50)&&!p.teach(0,101));assert(p.preview(0,100)==70&&p.apply(1,101)==-1);
 for(unsigned i=0;i<10000;i++){ContextServices::Stopwatch w;uint32_t t=UINT32_MAX-i;w.toggle(t);w.toggle(t+1234u);assert(w.elapsed(t+2000u)==1234);w.toggle(t+3000u);assert(w.elapsed(t+3766u)==2000);w.tick(t+3000u+ContextServices::Stopwatch::Limit);assert(w.held==ContextServices::Stopwatch::Limit&&!w.running);w.toggle(t+50000000u);assert(!w.running);}
 Studio::Journal j;Studio::Profile a;a.brightness=60;a.favorites[0]=20;a.audio=false;a.ambient=1000;Studio::Profile b=a;b.brightness=80;b.favorites[0]=55;b.audio=true;j.observe(a);assert(j.store(0,a));j.observe(b);assert(j.begin(0,b,100));Studio::Profile out;assert(j.complete(60,101,out)&&out.same(a)&&out.ambient==1000);j.observe(out);assert(j.candidate(2).same(b));
 WhiteUI::Model m;RotaryUI::Controller c;c.turn(m,1,100,true);assert(m.page==WhiteUI::Page::Activity);c.cancel();c.turn(m,-1,200,true);assert(m.page==WhiteUI::Page::Light);
 Studio::Sculpture art;art.start(0);for(int i=0;i<8;i++)assert(art.turn(1,100+i)==(i+1)%8);assert(art.tick(6000,true));
 for(int i=0;i<8;i++){auto m=QuietPolicy::select(true,i&1,i&2,i&4);assert(m==(i?QuietPolicy::Quiet:QuietPolicy::Normal));assert(QuietPolicy::select(false,i&1,i&2,i&4)==QuietPolicy::Mute);}
 for(int n=0;n<3;n++){auto m=QuietPolicy::Mode(n),out=QuietPolicy::Normal;auto c=QuietPolicy::encode(m);Sonic::Cue decoded;assert(Sonic::decode(Sonic::encode(int(c)),decoded)&&QuietPolicy::decode(decoded,out)&&out==m);QuietPolicy::Lease l;l.set(m,UINT32_MAX-5);assert(l.get(2993)==m&&l.get(2994)==QuietPolicy::Normal);l.clear();assert(l.get(0)==QuietPolicy::Normal);}
 assert(RotaryUI::Controller::count(WhiteUI::Page::Accessibility)==11);
 puts("PASS: audio policy encode/decode, priority selection, expiry across rollover");
 puts("PASS: feature profile navigation, 10000 stopwatch rollover/resume/limit cases, preference learning and ring buffer, preset recall/capsule, note cycling");
}
