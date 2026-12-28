struct Guide {V normal; float dist,light,ao; V direct,fill;};
thread_local Guide guide;
int samples=getenv("SPP")?atoi(getenv("SPP")):16;
// Equal solid-angle strata on the original spherical window light.
float sunVisibility(V p){
 float phase=R(0,TAU),u=R(),cs=cosf(phase),sn=sinf(phase);
 int clear=0;
 for(int i=0;i<samples;i++){
  float y=2*(i+u)/samples-1,r=.007f*sqrtf(1-y*y);
  clear+=!blocked(p,sun+V(cs*r,y*.007f,sn*r),2000);
  float nx=-.73736888f*cs-.67549029f*sn;
  sn=.67549029f*cs-.73736888f*sn;cs=nx;
 }
 return float(clear)/samples;
}
