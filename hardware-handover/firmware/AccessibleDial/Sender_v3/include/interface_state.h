#pragma once
#include <stdint.h>
// Logical UI only. No motor, driver, PWM, torque or actuator interface.
enum class InterfaceState { Simulation, Unavailable, Pending, Confirmed };
inline InterfaceState interfaceState(bool simulated, bool ready, bool pending, bool queryPending, int desired, int actual){
 if(simulated) return InterfaceState::Simulation;
 if(!ready) return InterfaceState::Unavailable;
 if(pending || queryPending || desired!=actual) return InterfaceState::Pending;
 return InterfaceState::Confirmed;
}
inline const char* interfaceStateName(InterfaceState s){
 switch(s){case InterfaceState::Simulation:return "simulated";case InterfaceState::Unavailable:return "unavailable";case InterfaceState::Pending:return "pending";case InterfaceState::Confirmed:return "confirmed";}
 return "unavailable";
}
// Ambient samples are relative ADC counts, not lux. A recommendation is advisory only.
struct AmbientRecommendation {
 bool valid=false, seen=false; int raw=0; uint32_t received=0, sampled=0, ageAtSend=0;
 void clear(){valid=false;seen=false;}
 bool observe(int sample,uint32_t now,uint32_t sampleUptime,uint32_t age){
  if(sample<0||sample>4095||age>1000u)return false;
  const uint32_t advance=sampleUptime-sampled;
  if(seen&&(advance==0u||advance>=0x80000000u))return false;
  raw=sample;received=now;sampled=sampleUptime;ageAtSend=age;valid=true;seen=true;return true;
 }
 int suggested(uint32_t now,bool enabled,int threshold,bool lowIsDark) const {
  if(!enabled||!valid||threshold<0||threshold>4095||uint32_t(now-received)>3000u-ageAtSend)return 0;
  bool dark=lowIsDark?raw<threshold:raw>threshold;
  return dark?10:1;
 }
};
