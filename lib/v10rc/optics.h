V incoming(V o,V d,float &t){
 Hit h;
 if(!h.find(o,d,340)){
  t=100;
  if(setID==2)return V(.018,.062,.105);
  return sky(d)*V(1.55,1.21,.86)+V(4.9,2.8,.92)*powf(sat(d.dot(sun)),24);
 }
 t=h.t;
 V c=shade(o,d);
 if(h.mat.k==LIGHT)return c;
 if(setID==3)c=c*V(1.21,1.32,1.38);
 if(setID==2){
  if(h.mat.k>=TYPE)return c;
  c=c*V(.275,.61,.83);if(h.mat.k==CHASSIS)c=c+V(.013,.021,.031)*sat(h.normal.y+.35);
 }
 if(!lamps.empty()&&!(flags&32)&&h.mat.k<TYPE){
  V p=o+d*t,n=h.normal,q=p+n*.00167f;
  int k=h.mat.k;V base=h.mat.c;
  if(!(flags&2))surfaces(k,base,n,p);
  bool wet=k==MIRROR;
  if(wet&&setID==2){
    V v=d-n*(2*d.dot(n));Hit b;
    if(!(flags&1)&&b.find(q,v,88)&&b.mat.k==LIGHT)c=c+base*b.mat.c*.61;
  }
  for(auto &l:lamps){
   V v=l.p-p;
   float r=v.len();
   if(r>14)continue;
   float beam=remap(l.angle,min(1.f,l.angle+.37f),-l.axis.dot(v)/r);
   if(beam<.001)continue;
   V dir=(v+ball()*l.size).unit();
   float cosine=sat(n.dot(dir));
   if(cosine<.001||blocked(q,dir,max(.01f,r-l.size*1.33f)))continue;
   V hv=(dir-d).unit();
   float spec=powf(sat(hv.dot(n)),wet?440:k==METAL?92:25);
   c=c+(base*(wet?.087f:1.f)+V(spec*(wet?2.3f:k==METAL?.55f:.035f)))*l.color*(beam*cosine/(.63f+r*r));
  }
 }
 if(flags&16)return c;
 float extinction=setID==2?.029f:setID==3?.011f:.030f;
 V haze=setID==2?V(.014,.059,.099):setID==3?V(.097,.128,.148):V(.34,.31,.26);
 return mix(c,haze,1-expf(-extinction*t));
}
V dust(V d,float t){
 V scatter;
 if(setID!=2){
  float sum=0,ds=min(t,36.f)/84;
  for(int i=0;i<84;i++){
   V p=eye+d*((i+R())*ds);
   if(!blocked(p,sun,100))sum+=ds*(.48+.75*fbm(p*.42,3));
  }
  scatter=V(1,.67,.34)*sum*(setID==3?.028:.010)*(.49+1.15*powf(sat(d.dot(sun)),6));
 }
 if(!(flags&32))for(auto &l:lamps){
  V v=l.p-eye;float along=v.dot(d);
  if(along<.1||along>t+.31)continue;
  float r=(v-d*along).len();if(r>2.5)continue;
  if(!blocked(eye,v.unit(),v.len()-.34))
    scatter=scatter+l.color*(.018*expf(-r*5.5)+.0017*expf(-r*1.91));
 }
 return scatter;
}
