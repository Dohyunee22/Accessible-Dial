#include <cassert>
#include <cstdio>
#include <type_traits>
#include "rotary_ui.h"
#include "white_ui_view.h"
using Blocks::Game;
using namespace WhiteUI;
int main(){
 static_assert(std::is_trivially_copyable<Model>::value,"LCD queue requires trivial copy");
 static_assert(sizeof(Game)<160,"bounded game RAM");
 Settings s;s.theme=2;s.favorites[0]=55;s.idle=true;uint8_t b[Settings::Size];s.encode(b);Settings loaded;assert(loaded.decode(b,sizeof(b)));loaded.applyBootTheme();assert(loaded.theme==0&&loaded.favorites[0]==55&&loaded.idle);puts("PASS: boot White after saved high contrast; preserves other settings");
 for(unsigned k=0;k<7;++k){for(unsigned r=0;r<4;++r){auto v=Game::shape(k,r);int n=0;for(int j=0;j<16;++j)n+=(v>>j)&1;assert(n==4&&(v&0xf)&&(v&0x1111));}}puts("PASS: seven tetrominoes and all 28 normalized rotations");
 Game g;g.start(10);assert(g.running()&&g.fits(g.x,g.y,g.orientation));for(int i=0;i<20;++i)g.move(-1);assert(g.x==0);for(int i=0;i<20;++i)g.move(1);assert(!g.fits(g.x+1,g.y,g.orientation));g.kind=0;g.x=1;g.y=0;g.orientation=0;g.turn(1,100,true);int x=g.x;g.tick(749,true);assert(g.orientation==0);g.tick(750,true);assert(g.orientation==1&&g.x==x);g.tick(751,true);assert(g.orientation==1);puts("PASS: bounded horizontal movement, one rotation per 650ms dwell");
 Game r;r.start(1);for(int j=10;j<12;++j)for(int i=0;i<Game::W;++i)r.board[j][i]=1;r.board[9][0]=3;assert(r.clearRows()==2&&r.lines==2&&r.score==400&&r.board[11][0]==3&&r.board[0][0]==0);puts("PASS: adjacent row removal, compaction and score");
 Game q;q.start(100);q.tick(949,true);assert(q.y==0);q.tick(950,true);assert(q.y==1);q.tick(8100,true);assert(q.phase==Game::Finished&&q.reason==Game::IdleExit);assert(q.turn(-1,8200,true));assert(q.turn(1,8899,true));assert(!q.turn(-1,9599,true)&&!q.locked());q.start(10000);q.tick(10001,false);assert(q.reason==Game::SensorLost);assert(q.turn(1,12000,false));assert(!q.turn(1,12700,true));puts("PASS: gravity, idle exit, sensor error, result retention and quiet guard");
 Game w;w.start(UINT32_MAX-300u);w.turn(1,UINT32_MAX-100u,true);w.tick(549u,true);assert(!w.rotatePending);w.tick(7900u,true);assert(w.phase==Game::Finished);puts("PASS: unsigned clock wrap");
 Model m;m.settings.autoHome=true;m.settings.idle=true;m.page=Page::BlocksGame;m.game.start(0);m.tick(61000);assert(m.visiblePage()==Page::BlocksGame&&!m.blank(61000));m.game.finish(Game::StackFull,61000);m.tick(120000);assert(m.visiblePage()==Page::BlocksGame&&!m.blank(120000));puts("PASS: running/result display ownership overrides idle/home and unavailable state");
 uint32_t seed=123;Game z;unsigned games=0;for(uint32_t t=0;t<2000000;t+=23){seed=1664525u*seed+1013904223u;if(!z.running()){z.start(t);++games;}if(seed%9==0)z.turn(seed&1?1:-1,t,true);z.tick(t,true);if(z.running())assert(z.fits(z.x,z.y,z.orientation));for(int j=0;j<Game::H;++j)for(int i=0;i<Game::W;++i)assert(z.cell(i,j)<=7);}printf("PASS: 86,957 deterministic game updates across %u sessions, bounded cells and valid piece placement\n",games);
}
