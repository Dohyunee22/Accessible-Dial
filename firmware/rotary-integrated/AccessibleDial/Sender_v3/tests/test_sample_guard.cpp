#include "sample_guard.h"
#include "dial_logic.h"
#include <cassert>
#include <iostream>
#include <random>
int main(){
 SampleGuard g;
 assert(g.observe(1,10,10));assert(g.observe(2,30,40));assert(!g.observe(4,70,71));assert(g.observe(5,90,91));
 assert(!g.observe(6,110,211));assert(g.expired(211));assert(!g.observe(7,250,250));assert(g.observe(8,270,270));
 SampleGuard wrap;assert(wrap.observe(0xffffffffu,0xfffffff0u,0xfffffff0u));assert(wrap.observe(0,4,8));assert(!wrap.expired(104));assert(wrap.expired(105));
 std::mt19937 rng(20261201);std::uniform_real_distribution<double> delta(-50,50);DialLogic d;d.sync(50);int c=0;double a=0;assert(d.angle(a,c));
 for(int i=0;i<100000;++i){a=std::fmod(a+delta(rng)+360.,360.);assert(d.angle(a,c));int prev=d.value;d.value=d.move(c);assert(d.value>=0&&d.value<=100);if(c>0)assert(d.value>=prev);if(c<0)assert(d.value<=prev);if((d.value==100&&d.residual>0)||(d.value==0&&d.residual<0))d.residual=0;assert(std::abs(d.residual)<3.60000001);}
 std::cout<<"PASS: mailbox skipped samples, delayed and expired samples, sequence/time wrap, 100000 seeded continuous-angle invariants\n";
}
