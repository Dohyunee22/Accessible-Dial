#pragma once
#include <stdint.h>
// Use sample completion time, not MQTT processing time. Reject missed samples
// rather than estimating motion across an unknown interval.
struct SampleGuard {
 bool seen=false;
 uint32_t lastNumber=0,lastAt=0;
 bool expired(uint32_t now) const {return seen && uint32_t(now-lastAt)>100u;}
 bool observe(uint32_t number,uint32_t at,uint32_t now){
  bool fresh=uint32_t(now-at)<=100u;
  bool continuous=!seen || (uint32_t(number-lastNumber)==1u && uint32_t(at-lastAt)<=100u);
  seen=true;lastNumber=number;lastAt=at;
  return fresh&&continuous;
 }
};
