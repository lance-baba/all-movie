#pragma once
namespace garnish {
// D-shaped dispenser with a flat heel, rounded spout and half-opening lid.
vector<V> outline(float w,float x0,float x1,bool rounded){
 vector<V> a;
 float l=rounded?w:.008;
 for(int side:{-1,1}){
  float center=side<0?x0+l:x1-.008;
  float r=side<0?l:.008;
  for(int k:{1,-1}){
   for(int j=0;j<=10;j++){
    float ang=(side<0?0.5f:1.5f)*PI+(j/10.f+(k==1?0:1))*PI*.5f;
    a.push_back({center+r*cos(ang),0,(side<0?k:-k)*(w-r)+r*sin(ang)});
   }
  }
 }
 return a;
}
void extrusion(vector<V> ringPts,float bot,float top,float taper,M mat,bool bottom=true,bool cap=true){
 V c={};for(V p:ringPts)c=c+p*(1.f/ringPts.size());
 V lo=Y*bot,hi=Y*top;
 V prev=ringPts.back();
 for(V v:ringPts){
  quad(prev*taper+lo,v*taper+lo,v+hi,prev+hi,mat);
  if(bottom)tri(lo+c*taper,prev*taper+lo,v*taper+lo,mat);
  if(cap)tri(hi+c,prev+hi,v+hi,mat);
  prev=v;
 }
}
void rail(const vector<V>&a,float y,float w,M mat){
 V last=a.back();for(V v:a){if((v-last).len()>.0001)pipe(last+Y*y,v+Y*y,w,mat,9,w,false);last=v;}
}
void shuttle(float y){
 auto f=place({0,y,0});
 auto o=outline(.027,-.043,.043,true);
 rail(o,0,.00155,lime);
 rail(o,.006,.0013,lime);
 for(int j=-6;j<=6;j++){
  float z=j*.0041,x=-.016-sqrtf(.027*.027-z*z),end=.043-.004*float(abs(j)==6);
  box({(x+end)*.5,.0002,z},{end-x,.002,.0023},lime);
  for(float a:{x,end})pipe({a,0,z},{a,.006,z},.00115,lime);
 }
 for(float k:{-.012f,.017f})box({k,0,0},{.002,.002,.053},lime);
 for(int i=-4;i<=6;i++)for(int s:{-1,1})box({i*.006,.003,s*.027},{.002,.007,.002},lime);
 pipe({.005,0,0},{.005,.082,0},.00365,lime,20,.0022);
 pipe({.005,.002,0},{.005,.014,0},.0051,lime,24,.00335);
 F=f;
}
void shaker(float travel,float angle){
 auto o=outline(.032,-.050,.050,true);
 extrusion(o,.002,.094,.91,M(0xe3e9d1,GLASS),true,false);
 auto edge=outline(.0291,-.0455,.0455,true);
 rail(edge,.002,.0018,M(0xc7deda));
 rail(o,.0915,.0012,0xdcf2e7);
 // fine edge glints and the two molded side seams
 for(int s:{-1,1}){
  pipe({.044,.004,s*.026},{.0475,.09,s*.029},.00056,0xe2f2dd,7);
  pipe({-.04,.004,s*.017},{-.044,.09,s*.019},.00044,0xecf5ef,7);
 }
 shuttle(.004+travel);
 auto cap=outline(.034,-.053,.053,true);
 rail(cap,.094,.0022,0xb7c5bc);
 rail(cap,.096,.0025,chalk);
 rail(cap,.099,.0025,chalk);
 extrusion(outline(.034,-.008,.053,false),.095,.106,1,chalk);
 pipe({-.009,.105,-.031},{-.009,.105,.031},.0019,0xd1dcd7);
 auto f=pose({-.009,.105,0},0,0,-angle);
 extrusion(outline(.033,-.044,.003,true),-.005,.001,1,chalk);
 rail(outline(.030,-.041,0,true),-.005,.0015,0xe3e7d5);
 box({-.045,-.002,0},{.007,.004,.019},chalk);
 F=f;
}
void ordinary(float capY){
 pipe({0,.001,0},{0,.071,0},.034,M(0xd8dfec,GLASS),60,.038,false);
 pipe({0,.001,0},{0,.0022,0},.034,M(0xe0e3e3,GLASS),60);
 ring({0,.002,0},X,Z,.034,.0017,0xb4d2d6,60);
 for(float y:{.067f,.071f})ring(Y*y,X,Z,.0379,.00125,0xe8f3f3,64);
 if(capY<.35){
  pipe(Y*(.068+capY),Y*(.078+capY),.0405,0xef692a,64,.0402);
  ring(Y*(.077+capY),X,Z,.039,.0019,0xffac64,64);
  pipe(Y*(.078+capY),Y*(.0786+capY),.0352,0xf77a30,58);
 }
}
}
