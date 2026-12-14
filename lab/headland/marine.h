// Radial slopes at impacts in the standing water, evaluated in metres.
V impact(V p){
 float spac=.129f;
 int a=floor(p.x/spac),b=floor(p.z/spac);
 V slope;
 for(int dx=-1;dx<=1;dx++)for(int dz=-1;dz<=1;dz++){
  int i=a+dx,j=b+dz;
  float age=fmodf(tmFilm*2.62f+hash2(i-7,j+9),1.f);
  V center((i+hash2(i,j))*spac,p.y,(j+hash2(i+84,j+53))*spac);
  V u=p-center;float r=u.len();
  float wave=r-.126f*age;
  if(abs(wave)<.043f)
   slope=slope+u.unit()*(.091f*cosf(wave*338.f)*expf(-sq(wave*55))*(1-age));
 }
 return slope;
}
struct Wet{V albedo,normal;float wet;};
Wet salt(V p,V n,M mat,float dist){
 int k=mat.k;V c=mat.c;
 bool other=p.z< -48;
 V loc=p;
 if(other){V r=p-twin;loc=V(r.dot(up2.cross(front2)),r.dot(up2),r.dot(front2));}
 float marking=0;
 if(k==LIME&&loc.y>13.952&&loc.y<16.661&&loc.z>.2f&&abs(loc.x)<2.08){
  float s=atan2f(loc.x,loc.z)*.781f+.5f;
  float v=(16.655f-loc.y)/2.697f;
  if(s>0&&s<1)marking=textMap[0][int(255*sat(v))][int(1023*s)]/255.f;
 }
 if(flags&2)return {mix(c,rgb(0x182125),marking),n,.02};
 float f=fbm(p*1.47f,4),fine=noise(p*43.1f),dots=noise(p*162.41f);
 V g=V(noise(p*22),noise(p*22+V(1)),noise(p*22+V(8)))-V(.5);
 float wet=.11,amount=.148;
 if(k==LIME||k==STRIPE){
  float streaks=fbm(loc*V(10.26,.471,10.76),4);
  float rim=0;
  for(float y:{4.8f,9.54f,13.7f,17.8f})rim+=remap(3.67,0,abs(y-loc.y));
  float age=f*.44f+.291f*streaks+.1f*fine+.055*dots+.178*rim;
  float loss=remap(.631,.726,age);
  if(k==STRIPE)c=mix(c,rgb(0xb1a491),loss);
  c=mix(c,V(.013,.02,.02),marking*(1-.62*loss));
  c=mix(c,rgb(0x534537),.837f*remap(.68,.884,age+.037f*fine));
  c=mix(c,rgb(0x914121),.723f*remap(.66,.79,streaks+.047f*fine)*rim);
  c=c*clamp(.97f+(f-.5f)*.53f+.216f*(fine-.5f)+.28f*(dots-.5f)-.34f*rim*streaks,.114f,1.29f);
  float row=loc.y*2.13f;
  c=c*(.924f+.076f*remap(0,.058,abs(row-round(row))));
  wet=.033;amount=.096;
 }else if(k==BASALT||k==CAST){
  float stratum=p.y-.216*p.x+.072*p.z;
  float layers=noise(V(p.x*.31,stratum*11.86,p.z*.41));
  float body=fbm(p*.638,4);
  c=c*(.315f+f*.632f+.34f*fine+.213f*dots+.306f*(body-.5f));
  if(k==BASALT){
   c=c*(.297f+.821*layers);
   c=mix(c,rgb(0x968674),.43f*remap(.59,.77,body+.18f*layers));
   c=mix(c,rgb(0x505833),remap(.639,.837,body+.141f*fine+.103f*n.y)*remap(.3,2,p.y));
   c=c*mix(.476f,1.f,remap(.23,2.531,p.y+f));wet=.642f;amount=.59f;
  }else{
   float pool=0;
   if(n.y>.9&&abs(p.x)<1.8&&p.z>3.5&&p.y<3.62)pool=remap(.349,.472,fb(p.x*1.19,p.z*.84,5)+.032*fine);
   c=c*(.75f-.49f*pool);
   wet=.216f+.784f*pool;amount=.314f*(1-.979f*pool);
   if(pool>.03f&&rain>.01f&&!(flags&32768))n=n+impact(p)*(pool*rain);
  }
 }else if(k==STEEL||k==TARNISH||k==COPPER||k==DOOR||k==SLATE){
  float rusting=remap(.561,.782,f*.63f+fine*.172f+dots*.089f+.228f*noise(p*6.05)+.1f*(k==TARNISH));
  c=mix(c,rgb(0xb2511e)*(.49f+.591f*fine),rusting);
  wet=.64-.51*rusting;amount=.073+.187*rusting;
 }else if(k==LEAF){amount=.18;wet=.067;}
 return {c,(n+g*(amount*remap(87,7,dist))).unit(),wet};
}
