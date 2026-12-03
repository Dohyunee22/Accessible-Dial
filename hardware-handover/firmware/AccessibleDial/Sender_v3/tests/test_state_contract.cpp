#include "state_contract.h"
#include <cassert>
#include <iostream>
int main(){
 assert(validIdentityText("dial_1",6));assert(!validIdentityText("dial\0evil",9));assert(!validIdentityText("bad space",9));assert(!validIdentityText(nullptr,3));
 assert(validBootText("abcd0123",8));assert(!validBootText("ABCDEFGH",8));assert(!validBootText("abcd\0xyz",8));
 assert(revisionOrder(0,0xffffffffu)==RevisionOrder::Newer);assert(revisionOrder(0x80000000u,0)==RevisionOrder::OlderOrAmbiguous);
 assert(consistentSync(5,5,50,50));assert(!consistentSync(5,5,60,50));assert(!consistentSync(4,5,50,50));assert(consistentSync(6,5,60,50));
 assert(consistentAppliedSync(5,5,50,50,8,8,"dial","dial"));
 assert(!consistentAppliedSync(5,5,50,50,9,8,"dial","dial"));
 assert(!consistentAppliedSync(5,5,50,50,8,8,"remote","dial"));
 assert(!consistentAppliedSync(5,5,60,50,8,8,"dial","dial"));
 assert(consistentAppliedSync(6,5,60,50,9,8,"remote","dial"));
 assert(consistentAppliedSync(0,0xffffffffu,60,50,0,8,"remote","dial"));
 assert(!consistentAppliedSync(5,5,50,50,8,8,nullptr,"dial"));
 std::cout<<"PASS: strict state identity, session token, revision rollover and inconsistent equal-revision sync and applied command identity\n";
}
