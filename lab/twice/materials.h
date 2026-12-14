constexpr int CEMENT=31,CORE=32,STEEL=33,SHELL=34,TRIM=35,ROAD=36,ASH=37,PLASTER=38,CAR=39,ROD=40,HAIRLINE=41;
V orbit(V d){return V();}
void surfaces(int &k,V&c,V&n,V p){
 if(k<CEMENT||k>HAIRLINE)return;
 float sc=setID==1?.2f:1.f;
 V v=p*sc;
 float l=fbm(v*2.63f,4),m=fbm(v*22.64,4),g=noise(v*391),b=noise(v*137);
 float pit=remap(.72,.88,b*.67+g*.33),a=0;
 if(k==SHELL||k==TRIM){
  float y=p.y-.30f;
  float r=hypotf(p.x,p.z);
  float rim=remap(.034,.004,min(abs(y-.01f),abs(y-.479f)));
  float scrape=remap(.009,0,abs(y-.235f-.38f*p.x+.009f*b));
  float freckles=fbm(p*V(37,113,37),4);
  float chip=remap(.647,.72,.49f*freckles+.22f*g+.28f*m+rim*.187f+scrape*.11f);
  float dirt=remap(.13,.014,y)*(.5+b*.5)+remap(.428,.474,y)*(.3+.4*g);
  c=c*(.81+.19*m+.089*g-.63*dirt)*(.87+.21*noise(p*685));
  c=mix(c,mix(V(.048,.035,.027),V(.37,.103,.029),remap(.30,.72,b)),chip);
  if(y>.485)c=c*(.72+.45*noise(p*V(43,36,107)));
  a=.018+chip*.137; k=k==TRIM||chip>.8?METAL:PLAIN;
 }else if(k==STEEL||k==ROD||k==CAR){
  float patch=remap(.48,.71,m*.56+b*.27+g*.17);
  if(k==ROD){c=mix(c,V(.052,.028,.017),patch)*(.54+.73*g);a=.123;k=PLAIN;}
  else{c=c*(.66+.28*m+.28*g);a=k==CAR?.009:.086;k=METAL;}
 }else{
  float dust=.33+.77*l+.61*(m-.39)+.38*(g-.52)+.27*(b-.52);
  if(k==CORE) dust*=.52+.76*noise(v*64);
  if(k==PLASTER){
   float stain=fbm(v*V(2.68,.16,2.68),5);
   dust*=.56+.64*stain;
  }
  if(k==ROAD){
   float wet=fbm(v*V(1.4,1,.91),5)+g*.037;
   if(wet>.532f){
    c=mix(V(.095,.114,.129),V(.56,.61,.68),remap(.53,.621,wet));
    n=(n+V(b-.5,0,g-.5)*(.014+.16*remap(.61,.53,wet))).unit();k=MIRROR;return;
   }
   dust*=.52+.61*m;
  }
  if(setID==1) dust*=.53+.49*noise(v*1833)+.4*fbm(v*807,3);
  c=c*(max(.18f,dust)*(1-.76f*pit));
  a=k==CORE?.46:k==CEMENT?.25:k==HAIRLINE?.045:.19;k=PLAIN;
 }
 n=(n+V(g-.5f,b-.5f,m-l)*a).unit();
}
