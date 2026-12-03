#include "angle_input.h"
#include <cassert>
#include <iostream>
int main(){
 uint16_t raw=0;
 for(unsigned i=0;i<4096;++i){assert(decodeAngle(0x20,i>>8,i&255,raw)&&raw==i);}
 for(unsigned s=0;s<256;++s){assert(decodeAngle(s,0,0,raw)==((s&0x38)==0x20));}
 assert(decodeAngle(0x20,0xFF,0xFF,raw)&&raw==4095);
 DialLogic d;AngleInput a;int c;
 d.sync(50);
 assert(a.update(d,4090,0,true,false,c)&&c==0);
 assert(a.update(d,40,20,true,false,c)&&c==1);
 d.value=d.move(c);assert(d.value==51);
 assert(a.update(d,4090,40,true,false,c)&&c==-1);
 d.value=d.move(c);assert(d.value==50);
 assert(a.update(d,2000,200,true,false,c)&&c==0); // gap cannot create a step
 assert(!a.update(d,2200,220,false,false,c)&&c==0);
 assert(a.update(d,3000,240,true,false,c)&&c==0); // rearm after offline
 a.reset(d);assert(a.update(d,4090,260,true,true,c)&&c==0);
 assert(a.update(d,40,280,true,true,c)&&c==-1);
 a.reset(d);assert(a.update(d,0,0xfffffff0,true,false,c)&&c==0);
 assert(a.update(d,41,4,true,false,c)&&c==1); // millis wrap
 assert(!a.update(d,4096,24,true,false,c));
 d.sync(0);a.reset(d);
 assert(a.update(d,0,0,true,false,c));
 for(unsigned i=1;i<=4096;++i){assert(a.update(d,i%4096,i*20,true,false,c));d.value=d.move(c);}
 assert(d.value==100);
 std::cout<<"PASS: 4096 raw codes, 256 status bytes, wrap, reversed direction, gap/offline reset, millis wrap, full turn\n";
}
