#include "exposure.h"
// No ray files. Retain at most the current frame and seven neighbours each way.
struct Layer{
 Shot s;int f;vector<Pixel> data,ref;
 Layer(int id,int t,int n,int w):s(id,v10::stamp(t),v10::progress(t,n)),f(t){
  trace(s,w,t,data,int(sqrtf(v10::spp)),false);
  if(v10::test(t))trace(s,w,t,ref,7,true);
 }
};
