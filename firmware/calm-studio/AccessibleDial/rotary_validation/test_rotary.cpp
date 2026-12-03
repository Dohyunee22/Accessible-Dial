#include <cassert>
#include <initializer_list>
#include <climits>
#include "audio_feedback.h"
#include <cstdio>
#include <type_traits>
#include "rotary_ui.h"
#include "white_ui_view.h"
#include "matrix_extended.h"
#include "dial_logic.h"
#include "angle_input.h"
#include "sample_guard.h"
#include "replay.h"
#include "session_guard.h"
using namespace WhiteUI;
using namespace RotaryUI;
static_assert(std::is_trivially_copyable<Model>::value,"mailbox");
static_assert(int(MatrixExt::Mode::Count)==RotaryWire::Modes,"wire enum");
static Model fresh(uint32_t now){Model m;Snapshot s;s.state=State::Confirmed;s.actual=s.desired=75;s.step=1;s.recommendationEnabled=true;s.recommendation=10;s.ambientValid=true;s.classified=true;s.raw=2000;s.sampleId=1;snprintf(s.sensor,sizeof(s.sensor),"OK");snprintf(s.boot,sizeof(s.boot),"12345678");m.update(s,now);return m;}
static void enter(Controller& c,Model& m,Page p,uint32_t t){m.page=Page((int(p)+12)%13);c.cancel();assert(c.turn(m,1,t,true).kind==Intent::None);assert(m.page==p);assert(c.tick(m,t+1199,true,true).kind==Intent::None);assert(!c.editing);c.tick(m,t+1200,true,true);assert(c.editing);}
static Result select(Controller& c,Model& m,int option,uint32_t t,bool confirmed=true){int delta=option-c.option;if(!delta){c.turn(m,1,t,true);c.turn(m,-1,t+1,true);t++;}else c.turn(m,delta,t,true);assert(c.tick(m,t+1199,true,confirmed).kind==Intent::None);return c.tick(m,t+1200,true,confirmed);}
int main(){
 for(int i=0;i<13;i++){auto m=fresh(0);Controller c;for(int j=0;j<i;j++)c.turn(m,1,10+j,true);assert(int(m.page)==i);auto mx=c.matrix(m,1000,true);assert(mx.mode>=0&&mx.mode<15&&mx.value>=0&&mx.value<=100);auto f=MatrixExt::build(MatrixExt::Mode(mx.mode),mx.value);for(auto& row:f.pixels)for(auto v:row)assert(v<=MatrixExt::PixelCap);}
 puts("PASS: all 13 pages reachable; valid contextual matrix modes and bounded intensities");
 {auto m=fresh(0);Controller c;enter(c,m,Page::Light,100);auto a=c.turn(m,2,1500,true);assert(a.kind==Intent::Brightness&&a.value==2);DialLogic d;d.value=99;assert(d.move(a.value)==100);assert(c.tick(m,6499,true,true).kind==Intent::None&&c.editing);c.tick(m,6500,true,true);assert(!c.editing);}
 puts("PASS: brightness, endpoint clamp, inactivity exit");
 {auto m=fresh(0);Controller c;for(int i=0;i<3;i++){enter(c,m,Page::Control,10000*i+100);auto a=select(c,m,i,10000*i+1500);assert(a.kind==Intent::Step&&a.value==(i==0?1:i==1?10:25));}}
 puts("PASS: all 3 real step intents; no action on entry");
 {auto m=fresh(0);Controller c;enter(c,m,Page::Suggestion,100);auto a=select(c,m,1,1500);assert(a.kind==Intent::SuggestedStep&&a.value==10);enter(c,m,Page::Suggestion,5000);m.current.ambientValid=false;assert(select(c,m,1,6500).kind==Intent::None);}
 puts("PASS: suggestion approval and missing ambient rejection");
 {auto m=fresh(0);Controller c;for(int i=0;i<8;i++){enter(c,m,Page::Accessibility,10000*i+100);auto a=select(c,m,i,10000*i+1500);if(i==0)assert(a.kind==Intent::Readback);if(i>=1&&i<=3)assert(m.settings.theme==i-1);if(i==4)assert(!m.settings.large);if(i==5)assert(!m.settings.autoHome);if(i==6)assert(m.settings.idle);if(i==7)assert(m.saveRequested);}}
 puts("PASS: audio, 3 themes, large, auto-home, idle, persistence request");
 {auto m=fresh(0);Controller c;for(int i=0;i<3;i++){enter(c,m,Page::Favorites,10000*i+100);select(c,m,3+i,10000*i+1500);assert(m.settings.favorites[i]==75);enter(c,m,Page::Favorites,10000*i+4000);auto a=select(c,m,i,10000*i+5500);assert(a.kind==Intent::Preset&&a.value==75);}enter(c,m,Page::Favorites,40000);assert(select(c,m,0,41500,false).kind==Intent::None);}
 puts("PASS: 3 capture/recall slots, pending-state rejection");
 {auto m=fresh(0);Controller c;enter(c,m,Page::Network,100);assert(select(c,m,1,1500).kind==Intent::Sync);enter(c,m,Page::Guide,5000);assert(select(c,m,1,6500).kind==Intent::Readback);for(auto p:{Page::Trend,Page::Activity,Page::Performance}){m.stats.changes=33;enter(c,m,p,10000);select(c,m,1,11500);assert(m.stats.changes==0);}enter(c,m,Page::System,20000);m.settings.theme=2;select(c,m,2,21500);assert(m.settings.theme==0&&m.page==Page::Light);}
 puts("PASS: sync, guide readback, session reset, restore defaults");
 {auto m=fresh(0);Controller c;enter(c,m,Page::Control,100);c.turn(m,1,1500,true);assert(c.tick(m,2800,false,true).kind==Intent::None&&!c.editing);assert(c.tick(m,3000,true,true).kind==Intent::None);enter(c,m,Page::Control,4000);c.turn(m,1,5500,true);assert(c.tick(m,6700,true,false).kind==Intent::None);}
 puts("PASS: sensor/link cancellation and pending commit rejection");
 {auto m=fresh(0xfffff000u);Controller c;enter(c,m,Page::Control,0xffffff00u);auto a=select(c,m,2,0x500u);assert(a.kind==Intent::Step&&a.value==25);}
 puts("PASS: unsigned millis rollover in dwell/commit");
 {for(int i=0;i<15;i++)for(int v=0;v<=100;v++){int a=-1,b=-1;int code=RotaryWire::encode(i,v);assert(RotaryWire::decode(code,a,b)&&a==i&&b==v);assert(!audio::isConfirmation(code));}}
 puts("PASS: 1515 matrix wire combinations; no collision with audio commands");
 {int m=0,v=0;for(int n:{INT_MIN,-3515,-1999,-1000,-3,0,100,INT_MAX})assert(!RotaryWire::decode(n,m,v));assert(RotaryWire::encode(-1,100)==0&&RotaryWire::encode(15,0)==0&&RotaryWire::encode(0,101)==0);RotaryWire::Lease l;l.set(10,100,0xffffff00u);assert(l.fresh(0xffffff00u+2499u));assert(!l.fresh(0xffffff00u+2500u));l.clear();assert(!l.fresh(0));}
 puts("PASS: malformed wire data and lease expiration across wrap");
 {RotaryWire::Owner o;assert(!o.allow("dashboard",true,0));assert(!o.allow("dial_a",false,0));assert(o.allow("dial_a",true,0xffffff00u));assert(!o.allow("dial_b",true,0xffffff00u+4999u));assert(o.allow("dial_b",true,0xffffff00u+5000u));assert(!o.allow("dial_a",false,0xffffff00u+5001u));o.clear();assert(!o.allow("dial_b",false,1));}
 puts("PASS: owner interlock, foreign-source rejection, restart recovery and rollover");
 {MotionGuard g;assert(!g.moved(4093));assert(!g.moved(1));assert(g.moved(4));assert(!g.moved(5));g.clear();assert(!g.moved(4000));auto m=fresh(0);Controller c;enter(c,m,Page::Control,100);c.turn(m,1,1500,true);c.motion(m,2600);assert(c.tick(m,2700,true,true).kind==Intent::None);assert(c.tick(m,3800,true,true).kind==Intent::Step);}
 puts("PASS: raw motion postpones dwell; wrap and baseline handling");
 {auto m=fresh(0);Controller c;uint32_t seed=142857,now=0xffff0000u;for(int i=0;i<100000;i++){seed=1664525u*seed+1013904223u;now+=seed%67u;bool allowed=(seed%19u)!=0;bool confirmed=allowed&&(seed%11u)!=0;if(i%3==0)c.turn(m,int(seed%41u)-20,now,allowed);else c.tick(m,now,allowed,confirmed);auto mx=c.matrix(m,now,allowed);assert(unsigned(m.page)<unsigned(Page::Count));assert(m.settings.theme<=2&&mx.mode>=0&&mx.mode<15&&mx.value>=0&&mx.value<=100);if(c.editing){assert(c.option>=0&&c.option<Controller::count(c.target));}if(!allowed)assert(!c.editing&&!c.armed);}}
 puts("PASS: 100000 deterministic randomized events, state/option/output invariants");
 return 0;
}
