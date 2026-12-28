// Evaluator-only intervention: commit one of the four tested actions.
#include "../../052/policy.hpp"
#include <cstring>
extern "C" void commit(void *buf,const char*arm,B input,int a){
 Graph g;memcpy(&g,buf,sizeof g);
 for(B mask:{input,bit(a)}){
    R i{};i[0]=mask;EACH(k,mask)i[k]=1;
    step52(g,39,i,arm);
 }
 memcpy(buf,&g,sizeof g);
}
