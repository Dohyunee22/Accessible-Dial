#include <initializer_list>
#include <cassert>
#include <cstring>
#include <cstdio>
#include <type_traits>
#include "time_session.h"
#include "white_ui_view.h"
using namespace WhiteUI;using namespace RotaryUI;
struct Fixture {
 Model m;Controller c;Adaptive::Focus f;Studio::Pause p;ContextServices::Stopwatch w;Adaptive::Alerts a;TimeUI::Session time;
 uint32_t t=0;Fixture(){m.settings.autoHome=true;m.settings.idle=true;sync();}
 void sync(State s=State::Confirmed){Snapshot v;v.state=s;v.actual=v.desired=75;v.step=1;strcpy(v.sensor,"OK");m.update(v,t);}
 void tick(uint32_t dt){t+=dt;auto state=m.current.state;m.tick(t);sync(state);if(f.tick(t))a.add(Adaptive::Alerts::FocusDone,t);w.tick(t);time.update(m,c,f,p,w,t);}
 void start(int min){assert(f.start(min,t));tick(0);}
 bool turn(int sign,bool browse=true){bool stopped=false;auto old=m.page;auto consumed=time.turn(m,c,f,p,w,a,t,browse,stopped);if(!consumed)c.turn(m,sign,t,browse);if(stopped){assert(consumed&&old==m.page&&!f.running&&!w.running);}return consumed;}
 void expect(const char* value,const char* sub,const char* foot){auto v=makeView(m);assert(!strcmp(v.frame.value,value));assert(!strcmp(v.frame.subtitle,sub));assert(!strcmp(v.frame.footer,foot));assert(!m.blank(t));}
};
int main(){static_assert(std::is_trivially_copyable<Model>::value,"queue copy");assert(int(Page::Count)==15);int count=0;for(int i=0;i<int(Page::Count);i++)count+=Controller::count(Page(i));assert(count==87);
 {Fixture z;z.c.turn(z.m,1,0,true);assert(z.m.page==Page::Timer);z.c.tick(z.m,1500,true,true);z.c.turn(z.m,1,1600,true);assert(z.c.tick(z.m,3599,true,true).kind==Intent::None);auto r=z.c.tick(z.m,3600,true,true);assert(r.kind==Intent::FocusStart&&r.value==5);z.t=3600;z.start(r.value);z.expect("05:00","RUNNING","TURN L/R TO STOP");z.tick(61001);z.expect("03:59","RUNNING","TURN L/R TO STOP");assert(z.c.matrix(z.m,z.t,true).mode==2);z.sync(State::Unavailable);z.tick(1000);z.expect("03:58","RUNNING","TURN L/R TO STOP");assert(!strcmp(makeView(z.m).frame.detail,"LOCAL TIME / LINK LOST"));assert(z.turn(-1,false));z.expect("03:58","STOPPED","TURN TO BROWSE");z.tick(10000);z.expect("03:58","STOPPED","TURN TO BROWSE");assert(z.turn(1,false));z.sync();z.tick(699);assert(z.turn(1));z.tick(700);assert(!z.turn(1));assert(z.m.page==Page::Stopwatch);assert(z.time.resume(z.f,z.p,z.t));z.tick(0);z.expect("03:58","RUNNING","TURN L/R TO STOP");z.tick(z.f.span);z.expect("00:00","COMPLETE","TURN TO BROWSE");z.tick(60001);z.expect("00:00","COMPLETE","TURN TO BROWSE");assert(!z.turn(-1));assert(z.m.page==Page::Light);}
 {Fixture z;z.w.toggle(z.t);z.tick(0);z.expect("00:00","RUNNING","TURN L/R TO STOP");z.tick(61012);z.expect("01:01","RUNNING","TURN L/R TO STOP");assert(z.turn(1));z.expect("01:01","STOPPED","TURN TO BROWSE");z.tick(1000);assert(!z.turn(-1));assert(z.m.page==Page::Timer);z.w.toggle(z.t);z.tick(0);z.tick(1010);z.expect("01:02","RUNNING","TURN L/R TO STOP");z.tick(ContextServices::Stopwatch::Limit);z.expect("99:00","LIMIT REACHED","TURN TO BROWSE");}
 {Fixture z;z.t=UINT32_MAX-2000;z.sync();z.start(5);z.tick(10000);z.expect("04:50","RUNNING","TURN L/R TO STOP");assert(z.turn(1));z.tick(2000);assert(!z.turn(-1));assert(z.m.page==Page::Light);}
 for(int direction:{-1,1})for(int duration:{5,15,25,45}){Fixture z;z.start(duration);z.tick(15789);auto before=z.m.timeSeconds;assert(z.turn(direction));assert(z.m.timeSeconds==before);for(int i=0;i<30;i++){z.tick(100);assert(z.turn(direction));}z.tick(700);assert(!z.turn(direction));assert(!z.m.timeLocked);}
 puts("PASS: 15 pages / 87 labels; real shared Timer/Stopwatch service, dwell start, 61s/long holds, link-loss local display and stop, both turn directions, burst guard, resume, completion and 99m limit, uint32 wrap");
}
