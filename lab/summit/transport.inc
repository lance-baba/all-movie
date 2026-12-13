// In the masking model signs are real, opaque panels. Interpolate on the
// two triangles of a face, keeping lettering visible in secondary rays.
if(k>=TYPE){
 float u=h.u+h.v,v=h.v;
 if(h.face%2){u=1-u;v=1-v;}
 float ink=textMap[k-TYPE][int(sat(1-v)*255)][int(sat(u)*1023)]/255.f;
 bool dark=h.mat.c.y<.22f;
 h.mat.c=mix(h.mat.c,dark?rgb(0xfff4da):rgb(0x1b2a2b),ink);
 k=h.mat.k=ENAMEL;
}
if(k==GLASS){
 float dist;
 V nn=(flags&2)?n:roughen(n,p,1.71,.045);
 float cosTheta=sat(-nn.dot(d));
 float fr=.128f+.817f*powf(1-cosTheta,4);
 V b=d-nn*(2*nn.dot(d));
 V ref=(flags&1)?V():depth>=2?climate(b):radiance(q,b,depth+1,dist);
 V thru=depth>3?V(.08f):radiance(p-n*.001f,d,depth+1,dist);
 float dust=(flags&2)?0:remap(.44,.82,fbm(p*V(29,1.54,22),4))*.156f;
 return air(mix(thru*V(.786,.879,.858),ref,fr)*(1-dust)+V(.131,.124,.097)*dust,h.t);
}
if(k==WICK)return (flags&512)?V(.13,.115,.083):V(4.55,2.41,.673);
if(k==BULB)return air(h.mat.c,h.t);
if(k==CRAG||k==FIR){
 float r=noise(p*.947);
 float bright=cloudy()?.84f:.38f+1.49f*sat(n.dot(sun));
 V tone=h.mat.c;
 if(k==CRAG&&!(flags&2)){
  float ledge=fbm(p*V(.284,.624,.284),4);
  float thicket=fbm(p*.694f+V(r*.37),4);
  float terrace=remap(.43,.641,ledge+.48f*(thicket-.51f));
  tone=mix(rgb(0x203632),tone*1.47f,terrace);
  bright=mix(.861f,bright,.37f)*(.638f+.81f*thicket);
 }
 return air(tone*(bright*(.64f+.74f*r)),h.t);
}
