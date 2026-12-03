#include "cue_plan.h"
#include <cassert>
#include <iostream>
using namespace preview;
int main(){
 VirtualDial d;
 assert(cueFor(d.status())==Cue::None);
 assert(cueFor(d.rotate(-1))==Cue::LowerLimit);
 assert(cueFor(d.profile(25))==Cue::ProfileChanged);
 assert(cueFor(d.rotate(4))==Cue::Request);
 assert(cueFor(d.apply())==Cue::Applied);
 assert(cueFor(d.rotate(1))==Cue::UpperLimit);
 assert(cueFor(d.link(false))==Cue::LinkUnavailable);
 assert(cueFor(d.sensor(false))==Cue::LinkUnavailable);
 assert(cueFor(d.link(true))==Cue::SensorUnavailable);
 assert(cueFor(d.sensor(true))==Cue::SyncRequired);
 assert(cueFor(d.sync(50))==Cue::Recovered);
 assert(cueFor(d.angle(500))==Cue::InvalidInput);
 for(int v=0;v<=100;v++)for(int step:{1,10,25})for(bool link:{false,true})for(bool sensor:{false,true})for(bool synced:{false,true}){
  Observation o={"PREVIEW_SYNTHETIC_APPLIED",v,v,step,link,sensor,synced};
  auto cue=cueFor(o);assert((cue==Cue::Applied)==(link&&sensor&&synced));
 }
 std::cout<<"PASS: 2424 abstract feedback state combinations and cue priority\n";
}
