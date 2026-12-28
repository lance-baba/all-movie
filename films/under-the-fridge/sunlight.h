struct Guide {V normal; float dist,light,ao; V direct,fill;};
thread_local Guide guide;
int samples=getenv("SPP")?atoi(getenv("SPP")):4;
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
Frame monitor;
V led,beamDir,screenOff;float ledGain;
V lighting(V p,V d,V n,V q,V c,int k){
 V a=p-V(2.313,0,-1.206);
 // Local ambient occlusion at the floor, and spill from the window off the honey-coloured boards.
 float bounce=.115f*sat(1.f-a.y/.6f)*sat(.48f-.52f*n.y);
 V add=c*V(1.13,.86,.59)*bounce;
 if(a.y<.42f&&abs(a.x)<.82f){
  V key=V(-.45,.82,.49).unit();
  add=add+c*V(.18,.244,.293)*(.12+.88*sat(key.dot(n)))*sat(1-a.y/.42f);
 }
 if(a.y<.12f&&abs(a.x)<.34f)add=add*mix(1.f,.081f,sat(-a.z/.14f));
 if(ledGain>.01){
  float light=smooth(sat((.61f-(p-led).len())/.39f))*ledGain;
  V fill=V(.72,.86,1.02)*(.113+.249*sat(n.dot(V(.33,.87,.38))));
  add=add+c*fill*light;
  if(k==METAL)add=add+(c*V(.95,.69,.49)*(.3+.35*n.y)+V(.21,.3,.39)*powf(sat(n.dot(V(.71,.17,.68))),14))*light;

  V dl=led-p;float r=dl.len();
  if(r<.56){
   V l=dl.unit();float v=sat(n.dot(l)),cosine=(-l).dot(beamDir);
   float beam=(.046f+.95f*smooth(sat((cosine-.5f)*2.15f)))*smooth(sat((.56f-r)/.29f));
   if(beam>.001f&&v>0&&!blocked(q,l,r-.003f)){
    float fall=ledGain*beam*(.031f/(.019f+r*r));
    add=add+V(.84,.98,1.07)*fall*(c*v+V(k==METAL?.86:.06)*powf(sat(n.dot((l-d).unit())),18));
   }
  }
 }
 return add;
}
