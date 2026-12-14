V incoming(V o,V d,float &t){
 Hit h;
 if(!h.find(o,d,320)){
  t=99;
  if(setID==3)return V(.003,.007,.022);
  V c=sky(d);float mu=sat(d.dot(sun));
  return c*V(1.06,.89,.69)+V(5.1,2.1,.52)*powf(mu,64);
 }
 t=h.t;
 V c=shade(o,d);
 if(setID==1)return c;
 V n=h.normal,p=o+d*t,q=p+n*.0015;
 if(setID==2){
  if(flags&16)return c;
  float amount=1-expf(-.004*max(0.f,t-5));
  return mix(c,V(.51,.53,.57),amount);
 }
 if(h.mat.k==LIGHT)return c;
 c=c*V(.075,.124,.227);
 if(h.mat.k>=TYPE)c=c*V(2.75,2.12,1.63);
 if(h.mat.k<TYPE&&!(flags&32)){
  int k=h.mat.k;V base=h.mat.c;
  if(!(flags&2))surfaces(k,base,n,p);
  bool wet=k==MIRROR;
  if(wet){
   V r=d-n*(2*d.dot(n));Hit b;
   V ref;
   if(!(flags&1)&&b.find(q,r,21))ref=b.mat.k==LIGHT?b.mat.c:b.mat.c*.067;
   c=c*.18f+base*ref*.745f;
  }
  for(auto &l:lamps){
   V v=l.p-p;
   float r=v.len(),beam=remap(l.angle,l.angle+.38,-l.axis.dot(v)/r);
   if(beam<.001)continue;
   V dir=(v+ball()*l.size).unit();
   float cosine=sat(n.dot(dir));
   if(cosine<.001||blocked(q,dir,max(.01f,r-l.size*1.33f)))continue;
   V halfv=(dir-d).unit();
   float spec=powf(sat(halfv.dot(n)),wet?620:k==METAL?73:28);
   c=c+(base*(wet?.084f:1.f)+V(spec*(wet?2.1f:k==METAL?.66f:.038f)))*l.color*(beam*cosine/(.67f+r*r));
  }
 }
 return flags&16?c:mix(c,V(.009,.021,.043),1-expf(-.042*t));
}
V dust(V d,float t){
 if(setID==1)return {};
 if(setID==2){
  float mu=sat(d.dot(sun)),s=0;
  float ds=min(t,43.f)/20;
  for(int i=0;i<20;i++){
   V p=eye+d*((i+R())*ds);
   if(!blocked(p,sun,80))s+=ds*(.23+.9f*fbm(p*.36,3));
  }
  return V(1,.594,.276)*s*(.00084+.0092*powf(mu,12));
 }
 if(flags&32)return {};
 V scatter;
 for(auto l:lamps){
  float along=(l.p-eye).dot(d);
  if(along<.01)continue;
  float radius=(l.p-eye-d*along).len();
  if(along<t+.42&&!blocked(eye,(l.p-eye).unit(),(l.p-eye).len()-.44))
   scatter=scatter+l.color*(.043*exp(-radius*6.71)+.0024*exp(-radius*1.85));
  if(l.size<.22)continue;
  float ds=min(15.f,t)/40;
  for(int i=0;i<40;i++){
   V p=eye+d*((i+R())*ds),v=l.p-p;
   float r=v.len(),mu=-l.axis.dot(v)/r;
   float beam=remap(l.angle,l.angle+.46,mu);
   if(beam>0&&!blocked(p,v.unit(),max(.01f,r-.33f)))scatter=scatter+l.color*(.0027f*ds*beam*(.23f+noise(p*.71f))/(1.2f+r*r));
  }
 }
 return scatter;
}
