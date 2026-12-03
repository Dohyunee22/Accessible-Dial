#include <initializer_list>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <climits>
#include "context_services.h"
#include "adaptive_session.h"
#include "rotary_ui.h"
using namespace WhiteUI;
using namespace ContextServices;
using I=RotaryUI::Intent;
RotaryUI::Result choose(Page p,int option,bool confirmed=true){Model m;Snapshot s;s.state=State::Confirmed;s.actual=s.desired=50;s.step=1;m.update(s,0);m.page=Page((int(p)+int(Page::Count)-1)%int(Page::Count));RotaryUI::Controller ctrl;ctrl.turn(m,1,100,true);ctrl.tick(m,1300,true,confirmed);assert(ctrl.editing);ctrl.turn(m,option,1400,true);assert(ctrl.tick(m,2599,true,confirmed).kind==I::None);auto r=ctrl.tick(m,2600,true,confirmed);assert(ctrl.tick(m,2601,true,confirmed).kind==I::None);return r;}
int main(){
 assert(scene(-1)==-1&&scene(0)==25&&scene(1)==65&&scene(2)==85&&scene(3)==-1);
 for(int i=6;i<=8;i++){auto r=choose(Page::Favorites,i);assert(r.kind==I::Scene&&r.value==i-6);assert(choose(Page::Favorites,i,false).kind==I::None);}
 const I opts[]={I::Teach,I::Preview,I::ApplyContext,I::ClearContext};for(int i=2;i<6;i++){assert(choose(Page::Suggestion,i).kind==opts[i-2]);assert(choose(Page::Suggestion,i,false).kind==I::None);}
 assert(choose(Page::Activity,6).value==15&&choose(Page::Activity,7).value==45);assert(choose(Page::Activity,8).kind==I::StopwatchToggle&&choose(Page::Activity,9).kind==I::StopwatchStatus);assert(choose(Page::Activity,8,false).kind==I::None);puts("PASS: new menu dwell paths, one-shot execution and unconfirmed denial");
 Preferences p;assert(!p.teach(-1,30)&&!p.teach(0,101));assert(p.preview(0,0)==-1);assert(p.teach(0,20)&&p.teach(0,40)&&p.get(0)==30&&p.get(1)==-1);assert(p.teach(1,70)&&p.get(1)==70);assert(p.apply(0,1)==-1);assert(p.preview(0,UINT32_MAX-100)==30);assert(p.apply(0,100)==30&&p.apply(0,101)==-1);assert(p.preview(1,200)==70);assert(p.apply(0,201)==-1);assert(p.preview(1,1000)==70&&p.apply(1,31000)==-1);assert(p.preview(1,32000)==70);p.validate(-1,32001);assert(p.apply(1,32002)==-1);p.clear();assert(p.get(0)==-1&&p.get(1)==-1);puts("PASS: independent bands, missing input, explicit preview, consume once, mismatch, timeout, wrap and reset");
 for(int a=0;a<=100;a++){for(int b=0;b<=100;b++){Preferences q;assert(q.teach(0,a)&&q.teach(0,b));assert(q.get(0)==(a+b+1)/2);for(int k=0;k<10;k++)assert(q.teach(0,b));assert(q.get(0)>=0&&q.get(0)<=100&&q.bands[0].count==8);assert(q.get(1)==-1);assert(q.preview(0,0)==q.get(0));assert(q.apply(0,0)==q.get(0));}}
 puts("PASS: 10201 preference pair cases, bounded average and isolated bands");
 Adaptive::Focus f;Stopwatch w;for(int n:{5,15,25,45}){for(unsigned j=0;j<10000;j++){uint32_t t=j*7919u;assert(f.start(n,t));assert(f.minutes(t)==n);assert(!f.tick(t+uint32_t(n)*60000u-1));assert(f.tick(t+uint32_t(n)*60000u));assert(!f.tick(t+uint32_t(n)*60000u+1));w.toggle(t);assert(w.running);assert(w.minutes(t+60000u)==1);w.toggle(t+120000u);assert(!w.running&&w.minutes(t+180000u)==2);w.toggle(t);w.tick(t+Stopwatch::Limit);assert(!w.running&&w.minutes(t+Stopwatch::Limit+1)==99);}}puts("PASS: 40000 countdown and stopwatch transition cases, including wrap, stop, restart and saturation");
 for(int i=0;i<=100;i++){assert(strncmp(previewText(i),"PREVIEW ",8)==0);if(i<100)assert(strncmp(elapsedText(i),"ELAPSED ",8)==0);}puts("PASS: bounded static LCD notices");
 assert(classify(true,500,2000,true)==0&&classify(true,3500,2000,true)==1&&classify(true,2010,2000,true)==-1&&classify(false,500,2000,true)==-1);
 Model model;Snapshot snap;snap.state=State::Confirmed;snap.actual=snap.desired=50;snap.step=1;model.update(snap,0);model.page=Page::Favorites;model.contextKind=1;model.contextValue=65;auto frame=makeFrame(model);assert(!strcmp(frame.value,"65%")&&!strcmp(frame.subtitle,"SCENE PREVIEW"));model.page=Page::Suggestion;model.contextKind=2;model.contextValue=40;frame=makeFrame(model);assert(!strcmp(frame.value,"40%")&&!strcmp(frame.subtitle,"TAUGHT PREFERENCE"));model.page=Page::Activity;model.contextKind=4;model.contextValue=99;frame=makeFrame(model);assert(!strcmp(frame.value,"99 MIN")&&!strcmp(frame.subtitle,"STOPWATCH ELAPSED"));model.contextKind=3;model.contextValue=45;frame=makeFrame(model);assert(!strcmp(frame.value,"45 MIN")&&!strcmp(frame.subtitle,"FOCUS REMAINING"));puts("PASS: context classification deadband and existing frame semantic projection");

}
