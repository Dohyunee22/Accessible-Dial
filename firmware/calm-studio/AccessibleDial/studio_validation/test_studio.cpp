#include <cassert>
#include <cstdio>
#include <cstring>
#include <climits>
#include <initializer_list>
#include "studio_services.h"
#include "rotary_ui.h"
#include "white_ui_view.h"
#include "sonic_audio.h"
using namespace WhiteUI;
using I=RotaryUI::Intent;
using Ctrl=RotaryUI::Controller;
Snapshot snapshot(){Snapshot s;s.state=State::Confirmed;s.actual=s.desired=50;s.step=1;strcpy(s.sensor,"OK");return s;}
RotaryUI::Result select(Page page,int index,bool confirmed=true,Model* output=nullptr){
 Model m;m.update(snapshot(),0);m.settings.favorites[0]=10;m.settings.favorites[1]=20;m.settings.favorites[2]=30;m.page=Page((int(page)+int(Page::Count)-1)%int(Page::Count));
 Ctrl c;c.turn(m,1,100,true);assert(m.page==page&&c.armed);c.tick(m,1300,true,confirmed);assert(c.editing);
 // Reach even the initial option by reversing after a movement; no press needed.
 int delta=(index-c.option+Ctrl::count(page))%Ctrl::count(page);if(!delta){c.turn(m,1,1400,true);c.turn(m,-1,1500,true);}else c.turn(m,delta,1500,true);
 assert(c.option==index);assert(c.tick(m,2699,true,confirmed).kind==I::None);
 auto r=c.tick(m,2700,true,confirmed);assert(c.tick(m,2701,true,confirmed).kind==I::None);if(output)*output=m;return r;
}
Studio::Profile profile(int n){Studio::Profile p;p.brightness=n;p.step=n%2?1:10;p.theme=n%3;p.quiet=n%2;p.adaptive=n%2;p.ambient=n*40;return p;}
int main(){
 struct Menu {Page p;int n,id;};
 const Menu menus[]={{Page::Control,3,0},{Page::Control,4,1},{Page::Accessibility,8,2},{Page::Favorites,9,3},{Page::Favorites,10,4},{Page::Favorites,11,5},{Page::Favorites,12,6},{Page::Favorites,13,7},{Page::Trend,2,8},{Page::Performance,2,9},{Page::Activity,10,10},{Page::Guide,3,11},{Page::Guide,4,12},{Page::Guide,5,13},{Page::System,7,13},{Page::Activity,11,14},{Page::Trend,3,15},{Page::Trend,4,16}};
 for(auto a:menus){auto r=select(a.p,a.n);assert(r.kind==I::StudioAction&&r.value==a.id);assert(select(a.p,a.n,false).kind==I::None);}
 int options=0;for(int p=0;p<int(Page::Count);++p){auto page=Page(p);for(int n=0;n<Ctrl::count(page);++n){assert(strlen(Ctrl::label(page,n))<=20);++options;if(page!=Page::Light)select(page,n);}assert(!strcmp(Ctrl::label(page,-1),"INVALID OPTION"));assert(!strcmp(Ctrl::label(page,Ctrl::count(page)),"INVALID OPTION"));}
 printf("PASS: %d option labels, all %d non-Light option dwell paths, 18 studio routes with confirmed-state gate, one-shot selection\n",options,options-1);
 assert(select(Page::Control,5).kind==I::None&&select(Page::Accessibility,9).kind==I::None&&select(Page::Favorites,14).kind==I::None);
 {Model m;m.update(snapshot(),0);m.page=Page::Environment;Ctrl c;c.turn(m,1,100,true);c.tick(m,1300,true,true);c.turn(m,1,1500,true);m.message("SAVE FAILED",2000);assert(c.tick(m,2700,true,true).kind==I::None&&!c.editing);}
 puts("PASS: explicit cancel routes and storage failure prevents invisible dwell action");
 // Old actions still route in new profile. Read-only pages browse without an edit state.
 assert(select(Page::Control,0).kind==I::Step&&select(Page::Control,1).value==10&&select(Page::Control,2).value==25);
 assert(select(Page::Favorites,0).value==10&&select(Page::Favorites,1).value==20&&select(Page::Favorites,2).value==30);
 assert(select(Page::Favorites,6).kind==I::Scene&&select(Page::Favorites,8).value==2);
 assert(select(Page::Guide,1).kind==I::Readback&&select(Page::Guide,2).kind==I::Trout);
 assert(select(Page::Network,1).kind==I::Sync);
 assert(select(Page::Activity,2).value==5&&select(Page::Activity,3).value==25&&select(Page::Activity,6).value==15&&select(Page::Activity,7).value==45);
 assert(select(Page::Activity,4).kind==I::FocusCancel&&select(Page::Activity,5).kind==I::FocusStatus&&select(Page::Activity,8).kind==I::StopwatchToggle&&select(Page::Activity,9).kind==I::StopwatchStatus);
 assert(select(Page::System,5).kind==I::WatchToggle&&select(Page::System,6).kind==I::WatchStatus);
 Model local;select(Page::Accessibility,2,true,&local);assert(local.settings.theme==1);select(Page::Accessibility,3,true,&local);assert(local.settings.theme==2);select(Page::Accessibility,4,true,&local);assert(!local.settings.large);select(Page::Accessibility,7,true,&local);assert(local.saveRequested);select(Page::Favorites,3,true,&local);assert(local.settings.favorites[0]==50);select(Page::Accessibility,2,false,&local);assert(local.settings.theme==0);
 for(Page p:{Page::Environment,Page::Sensor}){Model info;info.update(snapshot(),0);info.page=Page(int(p)-1);Ctrl c;c.turn(info,1,10,true);assert(info.page==p&&!c.armed&&!c.editing);}
 puts("PASS: legacy control, presets, scenes, readback, sync, focus, stopwatch, environment watch, local settings and read-only pages remain reachable");
 for(int a=0;a<=100;++a)for(int b=0;b<=100;++b){Studio::Journal j;auto x=profile(a),y=profile(b);j.observe(x);assert(j.store(0,x));j.observe(y);assert(j.begin(0,y,UINT32_MAX-100));assert(!j.begin(0,y,0));Studio::Profile out;assert(j.complete(a,100,out)&&out.same(x));assert(!j.complete(a,101,out));j.observe(out);if(a!=b){assert(j.candidate(2).same(y));assert(j.begin(2,out,1000));assert(j.complete(b,2000,out)&&out.same(y));}j.resetLink();assert(!j.candidate(2).valid()&&j.candidate(0).same(x));assert(j.begin(0,y,2000));assert(!j.complete(a,5000,out));assert(j.begin(0,y,6000));assert(!j.complete((a+1)%101,6001,out));assert(j.begin(0,y,7000));j.abort();assert(!j.complete(a,7001,out));}
 puts("PASS: 10201 profile pairs, explicit restore, one-shot ACK, wrap, timeout, mismatch, abort, undo, retained capsule on link reset");
 Studio::Journal j;Studio::Profile out;assert(!j.store(-1,profile(1))&&!j.store(2,profile(1))&&!j.store(0,Studio::Profile{}));assert(!j.begin(2,profile(0),0));
 uint32_t x=123456789u;Studio::DNA dna;dna.enabled=true;for(unsigned k=0;k<100000;k++){x=x*1664525u+1013904223u;int clicks=int(x%31u)-15;int r=dna.transform(clicks,1,x);assert(r>=-12&&r<=12);assert(!clicks?r==0:clicks>0?r>0:r<0);assert(dna.pace()>=0&&dna.pace()<=100);}
 dna.reset();assert(dna.transform(1,1,UINT32_MAX-100)==1);assert(dna.transform(1,1,UINT32_MAX-50)==1);assert(dna.transform(1,1,0)==2);assert(dna.transform(1,1,50)==3);assert(dna.transform(-1,1,60)==-1);assert(dna.transform(2,10,70)==2);assert(dna.transform(2,25,80)==2);dna.enabled=false;assert(dna.transform(2,1,90)==2);puts("PASS: 100000 DNA input cases; signed bounded gain, reversal, step isolation and time wrap");
 Studio::Sculpture art;art.start(UINT32_MAX-100);assert(art.turn(-1,0)==7);assert(art.turn(9,100)==0);assert(!art.tick(5099,true));assert(art.tick(5100,true)&&!art.active);assert(art.turn(1,5101)==-1);art.start(0);assert(art.tick(1,false));
 for(int n=0;n<8;n++){auto c=Sonic::Cue(int(Sonic::Cue::Note0)+n);Sonic::Cue d=Sonic::Cue::Stop;assert(Sonic::decode(Sonic::encode(int(c)),d)&&d==c);auto p=Sonic::cue(c);assert(p.count==1&&p.notes[0].duration==100&&p.notes[0].hz>=523&&p.notes[0].hz<=1047);assert(Sonic::priority(c)==Sonic::Navigation);assert(strlen(Studio::noteName(n))==2);}
 assert(Sonic::cue(Sonic::Cue::Secret).count==96&&Sonic::priority(Sonic::Cue::Trout)==Sonic::Confirmation);assert(!Sonic::mayReplace(Sonic::Warning,Sonic::Navigation));assert(Studio::quietNavigation(true)&&!Studio::quietNavigation(false));assert(Studio::navigationInterval(true)==250&&Studio::navigationInterval(false)==100);puts("PASS: eight note wire and audio patterns, sound priority, idle exit, quiet policy and preserved secret/notification");
 for(unsigned i=0;i<20000;i++){uint32_t start=UINT32_MAX-i*7919u;Adaptive::Focus f;Studio::Pause p;assert(f.start(5,start));uint32_t t=start+10000u;assert(p.toggle(f,t)&&p.paused()&&!f.running&&p.remaining==290000);assert(!f.tick(t+500000u));assert(p.toggle(f,t+500000u)&&f.running&&!p.paused());assert(!f.tick(t+789999u));assert(f.tick(t+790000u));assert(!f.tick(t+790001u));}
 puts("PASS: 20000 paused/resumed timer paths across wrap, single completion after exact remaining interval");
 History h;assert(Studio::rhythm(h,true)==-1);h.observe(0,1);h.observe(2048,2);h.observe(4095,3);assert(Studio::rhythm(h,true)==100&&Studio::rhythm(h,false)==-1);auto p=profile(0);assert(Studio::echo(p,4095,true)==100&&Studio::echo(p,0,true)==0&&Studio::echo(p,0,false)==-1);p.ambient=-1;assert(Studio::echo(p,100,true)==-1);puts("PASS: ADC range and context echo, missing sensor/capsule guards");
 Model m;m.update(snapshot(),0);struct V{Page page;int kind,value;const char* label;};V frames[]={{Page::Favorites,6,65,"65%"},{Page::Trend,7,100,"100%"},{Page::Guide,8,8,"C6"},{Page::Performance,9,30,"30%"},{Page::Activity,10,5,"5 MIN"},{Page::Trend,11,10,"10%"}};for(auto a:frames){m.page=a.page;m.contextKind=a.kind;m.contextValue=a.value;auto f=makeView(m).frame;assert(!strcmp(f.value,a.label));}m.current.state=State::Unavailable;assert(!strcmp(makeView(m).frame.value,"NOT READY"));puts("PASS: semantic output through actual view projection and unavailable-state override");
}
