#include "interface_state.h"
#include "config.h"
#include <cassert>
#include <iostream>
int main(){
 using S=InterfaceState;
 assert(interfaceState(true,false,false,false,50,50)==S::Simulation);
 assert(interfaceState(false,false,false,false,50,50)==S::Unavailable);
 assert(interfaceState(false,true,true,false,50,50)==S::Pending);
 assert(interfaceState(false,true,false,true,50,50)==S::Pending);
 assert(interfaceState(false,true,false,false,51,50)==S::Pending);
 assert(interfaceState(false,true,false,false,50,50)==S::Confirmed);
 AmbientRecommendation a;
 assert(a.suggested(0,true,2000,true)==0);
 assert(!a.observe(-1,0,0,0)&&!a.observe(4096,0,0,0));
 assert(!a.observe(1000,100,10,1001));
 assert(a.observe(1000,100,10,500));
 assert(!a.observe(3000,101,10,0)); // duplicate
 assert(!a.observe(3000,102,9,0)); // out of order
 assert(a.suggested(100,false,2000,true)==0);
 assert(a.suggested(100,true,2000,true)==10);
 assert(a.suggested(100,true,2000,false)==1);
 assert(a.suggested(2600,true,2000,true)==10);
 assert(a.suggested(2601,true,2000,true)==0);
 assert(a.suggested(100,true,-1,true)==0);
 a.clear();assert(a.observe(3000,0xfffffff0u,0xfffffff0u,0));
 assert(a.observe(3000,4,4,0)); // publisher and receiver rollover
 assert(a.suggested(4,true,2000,true)==1);
 a.clear();assert(a.suggested(4,true,2000,true)==0);
 // Lab 3 reported ranges: bright 288–800, dark 1900–2400.
 // These are historical examples only; optional recommendation remains disabled by default.
 assert(!AMBIENT_RECOMMENDATION_ENABLED);
 for(int sample: {288,800,1900,2400}){
  AmbientRecommendation lab;
  assert(lab.observe(sample,100,1,0));
  assert(lab.suggested(100,AMBIENT_RECOMMENDATION_ENABLED,AMBIENT_DARK_THRESHOLD,AMBIENT_LOW_IS_DARK)==0);
  assert(lab.suggested(100,true,AMBIENT_DARK_THRESHOLD,AMBIENT_LOW_IS_DARK)==(sample>=1900?10:1));
 }
 std::cout<<"PASS: Lab 3 reported ADC examples and disabled-by-default recommendation\n";
 std::cout<<"PASS: UI states, ambient publisher age, duplicate/reordered samples, expiry, rollover and reset\n";
}
