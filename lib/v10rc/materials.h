constexpr int CEMENT=31,CORE=32,STEEL=33,ROAD=36,ASH=37,PLASTER=38,CAR=39,ROD=40,
 CHALK=42,ENAMEL10=43,FLOOR=44,CAST=45,YELLOW=46,CHASSIS=47;
V orbit(V d){return {};}
void surfaces(int &k,V&c,V&n,V p){
 if(k<31||k>47)return;
 float l=fbm(p*1.41,5),m=fbm(p*16,3),g=noise(p*356),b=noise(p*93);
 V jitter(g-.5f,b-.5f,m-.45f);
 float pit=remap(.716,.819,b*.56+g*.44);
 float stain=fbm(p*V(4.9,.29,4.9),4);
 float foot=remap(.55,-.17,p.y+.22f*m);
 if(k==ROAD||k==FLOOR){
  bool street=k==ROAD;
  float level=fbm(p*V(.55,1,.72),5)+.031*b+.032*m;
  float depth=remap(street?.325:.51,street?.57:.61,level);
  if(street)depth=.34+.66*depth;
  float y=abs(n.y);
  if(y>.8&&depth>.03){
   c=mix(c*.26,V(.28,.31,.34),depth*.84f)*(.64+.36*g);
   float amp=(street?.065:.042)*sq(1-depth)+.0024;
   n=(n+V(g-.5f,0,b-.5f)*amp+V(m-.5f,0,l-.5f)*.021).unit();
   if(street){
    for(float h:{2.1f,5.3f}){
     float x=p.x*h,z=p.z*h;int i=floor(x),j=floor(z);
     V v=V(x-i-.5,0,z-j-.5);
     float t=hash2(i,j),r=v.len();
     if(t>.77f&&r<.49)n=(n+v.unit()*(sin(69*r-17*t)*remap(.49,.05,r)*.036)).unit();
    }
   }
   k=MIRROR;return;
  }
 }
 if(k==YELLOW){float scrape=remap(.678,.76,.63*m+.37*g);c=mix(c,rgb(0xccb89a),scrape)*(.75+.17*b+.1*g-.65*pit);n=(n+jitter*.014).unit();k=PAINT;return;}
 if(k==CHASSIS){n=(n+jitter*.008).unit();k=MIRROR;return;}
 if(k==CAR){c=c*(.96+.051*g);n=(n+jitter*.002).unit();k=METAL;return;}
 float dirt=.55+.62*l+.45*(m-.48)+.49*(g-.5)+.36*(b-.5);
 float amp=.12;
 if(k==CAST||k==ROD||k==STEEL||k==ENAMEL10||k==YELLOW){
  float corr=remap(.51,.592,.32*l+.28*m+.31*stain+.09*b+foot*.28+(k==ROD?.14:k==CAST?.035:k==YELLOW?-.16:k==STEEL?-.065:0));
  V oxide=mix(rgb(0x392621),rgb(0xad5424),sat(1.8f*b+.61f*g-.72f));
  c=mix(c,oxide,corr)*dirt*(.65+.6*g);
  amp=.041+.39*corr;
  k=PLAIN;
 }else{
  if(k==PLASTER||k==CHALK){
   float peel=remap(.577,.608,.51*l+.23*m+.20*stain+.06*g+.116*foot);
   c=mix(c,mix(rgb(0x71685b),rgb(0x3b3b34),b),peel);
   c=c*(.99-.65*remap(.49,.735,stain));
   if(k==CHALK&&p.y<2.49+.006*g)c=c*V(.19,.4,.39);
  }
  if(k==CORE||k==CEMENT){
   float agg=remap(.57,.69,noise(p*101)*.65+noise(p*44)*.35);
   c=mix(c,V(.12,.092,.069)*(.4+g),agg*.7f);
   amp=k==CORE?.51:.31;
   dirt*=.44+.59*noise(p*74)+.5*b;
  }
  c=c*max(.055f,dirt*(1-.79f*pit)*(1-.39f*foot));
  k=PLAIN;
 }
 n=(n+jitter*amp).unit();
}
