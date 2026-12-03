#pragma once
#include <stdint.h>
#include "rotary_ui.h"
namespace Handover {
// Logical read-only observations, not a motor/force command or safety interlock.
struct Outputs {
 bool known=false,matrix=false,audio=false,ambient=false;
 void clear(){*this=Outputs{};}
 void update(bool valid,bool m,bool a,bool s){known=valid;matrix=valid&&m;audio=valid&&a;ambient=valid&&s;}
 const char* audioStatus(bool simulated,bool enabled)const{return simulated?"SIM / NO AUDIO":!known?"AUDIO UNKNOWN":!audio?"AUDIO UNAVAILABLE":!enabled?"AUDIO MUTED":"AUDIO REQUEST READY";}
 const char* matrixStatus(bool simulated)const{return simulated?"SIM / NO MATRIX":!known?"MATRIX UNKNOWN":matrix?"MATRIX BUS READY":"MATRIX UNAVAILABLE";}
};
// Keep selection legible until dwell executes or exits. No change to renderer.
inline void keepMenu(WhiteUI::Model& m,const RotaryUI::Controller& c,uint32_t now){
 if((!c.armed&&!c.editing)||m.page!=c.target||!strcmp(m.notice,"SAVE FAILED"))return;
 if(m.current.state!=WhiteUI::State::Confirmed&&m.current.state!=WhiteUI::State::Simulation)return;
 const char* label=c.editing?RotaryUI::Controller::label(c.target,c.option):"STOP TO ENTER";
 if(strcmp(m.notice,label)||uint32_t(now-m.noticeAt)>=1500u)m.message(label,now);
}
// Preview remains on its original page; explicit rotation to Apply is required.
inline void resumePreview(RotaryUI::Controller& c,WhiteUI::Model& m,uint32_t now){
 c.cancel();c.target=WhiteUI::Page::Suggestion;c.editing=true;c.option=3;c.at=now;c.entered=now;c.moved=false;m.lastInput=now;
}
struct Observation {
 uint32_t producedAt=0; uint8_t page=0,mode=0; int option=-1,options=0,desired=-1,applied=-1,step=0;
 bool live=false,sensorHealthy=false,pending=false,simulation=false,available=false;
};
inline Observation observe(const WhiteUI::Model& m,const RotaryUI::Controller& c,uint32_t now,bool live,bool healthy,bool pending,bool simulated,int desired,int applied,int step){
 Observation o;o.producedAt=now;o.page=uint8_t(m.page);o.mode=c.brightnessMode()?2:c.editing?1:c.armed?3:0;o.option=c.editing?c.option:-1;o.options=RotaryUI::Controller::count(m.page);o.live=live&&!simulated;o.sensorHealthy=healthy;o.pending=pending;o.simulation=simulated;o.available=o.live&&healthy&&!pending&&m.confirmed()&&WhiteUI::percentOK(desired)&&desired==applied;
 o.desired=WhiteUI::percentOK(desired)?desired:-1;o.applied=(o.live||simulated)&&WhiteUI::percentOK(applied)?applied:-1;o.step=WhiteUI::stepOK(step)?step:0;return o;
}
inline bool current(const Observation& o,uint32_t now){return o.available&&uint32_t(now-o.producedAt)<=200u;}
}
