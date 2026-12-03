#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
// Pure wire-contract helpers; no hardware access.
inline bool validIdentityText(const char* s,size_t n){
 if(!s||n==0||n>=24||strlen(s)!=n)return false;
 for(size_t i=0;i<n;i++){char c=s[i];if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'||c=='-'))return false;}
 return true;
}
inline bool validBootText(const char* s,size_t n){
 if(!s||n!=8||strlen(s)!=n)return false;
 for(size_t i=0;i<n;i++)if(!((s[i]>='0'&&s[i]<='9')||(s[i]>='a'&&s[i]<='f')))return false;
 return true;
}
enum class RevisionOrder { Same, Newer, OlderOrAmbiguous };
inline RevisionOrder revisionOrder(uint32_t incoming,uint32_t current){
 uint32_t delta=incoming-current;
 return delta==0?RevisionOrder::Same:delta<0x80000000u?RevisionOrder::Newer:RevisionOrder::OlderOrAmbiguous;
}
inline bool consistentSync(uint32_t incoming,uint32_t current,int value,int actual){
 const auto order=revisionOrder(incoming,current);
 return order==RevisionOrder::Newer||(order==RevisionOrder::Same&&value==actual);
}

// A revision identifies a complete applied command within one receiver session.
// Callers validate both source strings and sequence numbers before using this helper.
inline bool consistentAppliedSync(uint32_t incoming,uint32_t current,int value,int actual,
                                  uint32_t incomingSeq,uint32_t currentSeq,
                                  const char* incomingSource,const char* currentSource){
 if(!incomingSource||!currentSource)return false;
 if(!consistentSync(incoming,current,value,actual))return false;
 return incoming!=current||(incomingSeq==currentSeq&&strcmp(incomingSource,currentSource)==0);
}
