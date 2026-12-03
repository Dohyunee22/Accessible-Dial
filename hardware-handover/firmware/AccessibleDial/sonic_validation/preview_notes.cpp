#include <cstdio>
#include "sonic_audio.h"
static void dump(const char* name,const audio::Pattern& p){for(int i=0;i<p.count;i++)std::printf("%s,%u,%u\n",name,unsigned(p.notes[i].hz),unsigned(p.notes[i].duration));}
int main(){dump("01_up",Sonic::cue(Sonic::Cue::Up));dump("02_down",Sonic::cue(Sonic::Cue::Down));dump("03_enter",Sonic::cue(Sonic::Cue::Enter));dump("04_option",Sonic::cue(Sonic::Cue::Option));dump("05_applied",Sonic::cue(Sonic::Cue::Applied));dump("06_cancel",Sonic::cue(Sonic::Cue::Cancel));dump("07_warning",Sonic::cue(Sonic::Cue::Warning));dump("08_minimum",Sonic::brightness(1,0));dump("09_maximum",Sonic::brightness(99,100));dump("10_trout",Sonic::cue(Sonic::Cue::Trout));}
