#include <cassert>
#include <cstdio>
#include "rotary_ui.h"
#include "studio_services.h"
#include "dial_logic.h"
using namespace WhiteUI;
using namespace RotaryUI;
int main(){
 static_assert(Controller::Dwell==1500&&Controller::Apply==2000&&Controller::Exit==8000,"timing");
 CalmInput::Gate g; assert(g.filter(12,UINT32_MAX-50,false)==1);assert(g.filter(-12,30,false)==0);assert(g.filter(-12,70,false)==-1);assert(g.filter(4,71,true)==4);assert(g.filter(4,72,false)==1);
 DialLogic d;assert(d.anglePerIncrement()==12);assert(d.profile(10)&&d.anglePerIncrement()==30);assert(d.profile(25)&&d.anglePerIncrement()==30);assert(d.profile(1));d.value=50;int clicks=0;assert(d.angle(359,clicks)&&clicks==0);assert(d.angle(10,clicks)&&clicks==0);assert(d.angle(11,clicks)&&clicks==1);
 Model m;Snapshot s;s.state=State::Confirmed;s.actual=s.desired=50;s.step=1;m.update(s,0);m.page=Page::Trend;Controller c;
 c.turn(m,c.filterClicks(m,12,100),100,true);assert(m.page==Page::Control&&c.armed);
 assert(c.filterClicks(m,1,200)==0);assert(c.at==200);c.motion(m,500);c.tick(m,1999,true,true);assert(!c.editing);c.tick(m,2000,true,true);assert(c.editing);
 c.turn(m,c.filterClicks(m,8,2200),2200,true);assert(c.option==1);c.motion(m,3000);assert(c.tick(m,4999,true,true).kind==Intent::None);auto r=c.tick(m,5000,true,true);assert(r.kind==Intent::Step&&r.value==10);assert(c.tick(m,5001,true,true).kind==Intent::None);
 c.cancel();m.page=Page::Guide;c.turn(m,c.filterClicks(m,1,6000),6000,true);assert(m.page==Page::Light);c.tick(m,7500,true,true);assert(c.brightnessMode());c.tick(m,15499,true,true);assert(c.brightnessMode());c.tick(m,15500,true,true);assert(!c.editing);
 Studio::DNA dna;dna.enabled=true;for(unsigned i=0;i<10000;++i){int v=dna.transform(1,1,i*30);assert(v>=1&&v<=2);}assert(dna.transform(-1,1,300000)==-1);
 puts("PASS: 1500/2000/8000 ms boundaries; raw-motion and suppressed-click dwell reset; one-step navigation; uint32 wrap; 12/30 degree increments; 10,000 DNA gain checks");
}
