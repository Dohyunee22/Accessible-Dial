#include <cstdio>
#include "sonic_audio.h"
static void dump(const char* name,const audio::Pattern& p){for(int i=0;i<p.count;i++)std::printf("%s,%u,%u\n",name,unsigned(p.notes[i].hz),unsigned(p.notes[i].duration));}
int main(){dump("01_signature_trout",Sonic::cue(Sonic::Cue::Trout));dump("02_bauhaus_miniature",Sonic::cue(Sonic::Cue::Secret));}
