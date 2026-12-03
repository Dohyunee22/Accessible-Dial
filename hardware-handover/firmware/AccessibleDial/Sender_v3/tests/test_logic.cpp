#include "dial_logic.h"
#include <cassert>
#include <iostream>
int main(){
 DialLogic d;int c;
 for(int step:{10,25}){assert(d.profile(step));for(int v=0;v<=100;++v){d.sync(v);assert(d.move(1)>=v&&d.move(1)<=100);assert(d.move(-1)<=v&&d.move(-1)>=0);assert(d.move(100)==100&&d.move(-100)==0);}}
 d.profile(10);d.sync(50);assert(d.angle(350,c)&&c==0);assert(d.angle(20,c)&&c==1);assert(d.angle(350,c)&&c==-1);
 d.sync(50);assert(d.angle(100,c)&&c==0);assert(d.angle(110,c)&&c==0);assert(d.angle(130,c)&&c==1);
 assert(!d.angle(-1,c));assert(!d.angle(360,c));assert(!d.angle(NAN,c));d.sync(0);assert(d.angle(0,c));assert(!d.angle(180,c));
 d.sync(0);assert(d.move(-1)==0);d.sync(100);assert(d.move(1)==100);assert(!d.profile(5));
 // Endpoints: six 10-degree outward samples generate two events; reverse immediately.
 for(int boundary:{0,100}){
  d.sync(boundary);int sign=boundary==100?1:-1;int total=0;
  assert(d.angle(180,c)&&c==0);
  for(int i=1;i<=6;i++){assert(d.angle(180+sign*i*10,c));total+=c;}
  assert(total==2*sign);assert(d.angle(180+sign*30,c)&&c==-sign);
  assert(d.move(c)==boundary-sign*10);
 }
 // Direct set clears partial angle and end-stop accumulator.
 d.sync(50);assert(d.angle(100,c));assert(d.angle(120,c)&&c==0);
 d.sync(70);assert(d.angle(130,c)&&c==0);assert(d.angle(140,c)&&c==0);
 // Latest-target coalescing: + + - while an earlier 60% request is pending.
 d.sync(50);d.value=d.move(1);assert(d.value==60);
 d.value=d.move(1);assert(d.value==70);d.value=d.move(1);assert(d.value==80);
 d.value=d.move(-1);assert(d.value==70);
 // Healthy refresh preserves partial travel and latest queued target; changed or rebooted state resets.
 d.sync(50);assert(d.angle(100,c)&&c==0);assert(d.angle(120,c)&&c==0);
 d.observe(50,50,true);assert(d.angle(130,c)&&c==1);
 d.value=70;d.observe(50,50,true);assert(d.value==70);
 d.observe(50,60,true);assert(d.value==60&&!d.initialized&&d.residual==0);
 d.angle(100,c);d.angle(120,c);d.observe(60,60,false);assert(!d.initialized&&d.residual==0);
 // Continuous profile: one full turn across a sequence of valid samples = 100 percent.
 DialLogic smooth; assert(smooth.step==1);
 for(int v=0;v<=100;++v){smooth.sync(v);assert(smooth.move(1)==std::min(100,v+1));assert(smooth.move(-1)==std::max(0,v-1));}
 smooth.sync(0);assert(smooth.angle(0,c));
 for(int i=1;i<=100;i++){assert(smooth.angle(std::fmod(i*3.6,360.0),c));smooth.value=smooth.move(c);}
 assert(smooth.value==100);
 smooth.sync(50);assert(smooth.angle(350,c));assert(smooth.angle(8,c)&&c==5);smooth.value=smooth.move(c);assert(smooth.value==55);
 assert(smooth.angle(350,c)&&c==-5);smooth.value=smooth.move(c);assert(smooth.value==50);
 smooth.sync(100);assert(smooth.angle(0,c));assert(smooth.angle(10,c)&&c==0);assert(smooth.angle(20,c)&&c==0);assert(smooth.angle(30,c)&&c==1);
 assert(smooth.angle(26.4,c)&&c==-1);assert(smooth.move(c)==99);
 smooth.sync(50);assert(smooth.angle(10,c));assert(smooth.angle(11,c)&&c==0);smooth.observe(50,50,true);assert(smooth.angle(13.6,c)&&c==1);
 std::cout<<"PASS: continuous 101-value increments, full turn, wrap, reversal, endpoints and refresh\n";
 std::cout<<"PASS: 202 profile/value combinations, angle, endpoint, reversal, reset, coalescing and healthy refresh tests\n";
}
