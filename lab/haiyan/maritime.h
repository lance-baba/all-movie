#include "spray.h"
V cleanNormal(Hit h){
 if(h.mat.k>=TYPE||h.mat.k==GLASS||h.face>=smoothFaces.size())return h.normal;
 auto &r=smoothFaces[h.face];
 if(r[0].dot(r[0])<.1)return h.normal;
 V v=(r[0]*(1-h.u-h.v)+r[1]*h.u+r[2]*h.v).unit();
 return v.dot(h.normal)<0?-v:v;
}
V waterBead(V p,V n,float &wet){
 V u=abs(n.y)>.61f?X:Y;
 V a=n.cross(u).unit(),b=a.cross(n);
 V pt=abs(n.y)>.61f?V(p.x,p.z,0):abs(n.z)>.67f?V(p.x,p.y,0):V(p.z,p.y,0);
 for(float freq:{72.f,147.f}){
  float x=pt.x*freq,y=pt.y*freq;
  int i=floor(x),j=floor(y);
  float q=hash2(i,j);
  if(q<.47f)continue;
  float dx=x-i-.21-.57*hash2(i+419,j),dy=(y-j-.19-.62*hash2(i,j-31))*(abs(n.y)>.61?1:.81);
  float radius=.052f+.162f*sq((q-.47f)/.53f),r=dx*dx+dy*dy;
  if(r<radius*radius){
   wet=1;
   return (n+(a*dx+b*dy)*(.86f/radius)).unit();
  }
 }
 return n;
}
V gather(V o,V d,float &t,int depth,int skip=0){
 Hit h;
 if(!h.find(o,d,170)){
  t=199;
  return horizon(d);
 }
 t=h.t;
 V p=o+d*t;
 int k=h.mat.k;
 V c=h.mat.c;
 if(k>=TYPE){
  float u=h.u+h.v,v=h.v;
  if(h.face%2){u=1-u;v=1-v;}
  if(skip<4&&textMap[k-TYPE][int(sat(1-v)*255)][int(sat(u)*1023)]<128){
   float l;V r=gather(p+d*.00032,d,l,depth,skip+1);t+=l;return r;
  }
  k=0;
 }
 if(k==LIGHT)return flags&32?V(.12):c;
 bool night=true;
 if(k==SEA)return seaRay(p,d);
 V n=cleanNormal(h),q=p+h.normal*.0011f;
 if(k==IRONPLATE||k==GRANITE||k==CLIFF||k==WET){
  if(!(flags&2)){
   float g=noise(p*245),h=noise(p*51),j=noise(p*157);
   float a=fbm(p*V(6,.43,6),4),b=fbm(p*2,4);
   if(k==IRONPLATE){
    float scuff=remap(.614,.705,.30*b+.21*h+.39*a+.10*g+.09*remap(.34,-.2,p.y));
    float pits=remap(.706,.813,.62*j+.38*g);
    if(setID==5){
     float seam=abs(sinf(p.y*4.115+.003*noise(p*15)));
     float tide=remap(-.74,-1.35,p.y+.25*h+.15*a);
     float drip=fbm(p*V(14,.64,14),4);
     float rust=remap(.61,.795,drip+.142*(a-.5f))*remap(.53,-.32,p.y);
     c=c*(1-.31*remap(.47,.69,drip));
     scuff=sat(scuff+.437*rust);
     scuff=sat(scuff+.62*remap(.53,.766,a)*remap(.36,.01,seam)+.062*tide);
     c=c*(1-.71*remap(.007,.0,seam))*(1-.36*tide);
    }
    c=mix(c,rgb(0x65412a),sat(scuff+.213*pits))*(.64+.51*g+.21*b)*(.97-.48*remap(.51,.78,a));
    n=(n+V(g-.5,h-.5,j-.5)*(.045+.29*scuff+.11*pits)).unit();
   }else if(k==CLIFF){
    float vein=fbm(p*V(.48,4.1,.71)+Y*(p.x*.83+.43*p.z+b*2),5);
    c=c*((.31+1.36*vein)*(.36+g*.7+b*.54))*(.53+.65*a);
    n=(n+V(g-.5,h-.5,j-.5)*.57).unit();
   }else{
    c=c*(.24+.89*g+.57*j)*(.49+.86*b);
    n=(n+V(g-.5,h-.5,j-.5)*.13).unit();
   }
  }
 }
 float metalness=0,spread=.004,wet=0;
 if(k==GLASS)k=WIN;
 if(k==METAL||k==NICKEL){metalness=k==NICKEL?.88:.38;spread=k==NICKEL?.024:.11;}
 if(!(flags&2)){
  if(k==LAC||k==WIN||k==NICKEL||k==FLUTE||k==GLAZE){
   V b=V(noise(p*91),noise(p*119),noise(p*81))-V(.5);
   n=(n+b*(k==NICKEL?.017f:.003f)).unit();
   if(night&&depth==0)n=waterBead(p,n,wet);
   if(k==LAC||k==NICKEL){
    if(k==LAC){
     float weak=remap(.67,.85,noise(p*V(68,1.3,61)));
     float soil=weak*remap(.626,.06,p.y);
     float bed=remap(.54,.128,p.y+.101*noise(p*72));
     float pit=remap(.66,.75,.32*noise(p*126)+.68*noise(p*346));
     float spatter=remap(.68,.756,.44*noise(p*91)+.56*noise(p*331))*remap(.716,.109,p.y);
     c=mix(c,rgb(0x947458),sat(spatter*.78+bed*.28+soil*.31));
     c=mix(c,V(.041,.028,.016),pit*.19f);
     spread+=.098*spatter+.09*bed+.038*soil+.0009;
    }
    float filth=remap(.55,.045,p.y+.14f*noise(p*18))*(.47f+.53f*noise(p*66));
    float chips=remap(.783,.906,.64f*noise(p*280)+.36f*noise(p*115));
    n=(n+b*(.032*filth+.096*chips)).unit();
    c=mix(c,V(.103,.065,.039),.44*filth+.63*chips);
    spread+=.072*filth+.09*chips;
   }
  }
  if(k==FLUTE){
   n=(n+X*(.109f*sin(1131*p.x)+.042*sin(351*p.x))+Y*(.046f*sin(701*p.y))).unit();
  }
  if(k==TAR||k==STUCCO||k==RUB||k==BOARD||k==LEATHER){
   float g=noise(p*264),m=noise(p*72),l=fbm(p*1.74,4);
   V r(g-.5,m-.5,noise(p*177)-.5);
   if(k==TAR){
    if(!night){
     float stone=.32*noise(p*64)+.68*noise(p*84);
     c=mix(c,rgb(0x503927),.52*remap(.58,.68,stone));
     c=c*(.84+.38*noise(p*23));
    }
    float x=p.x,z=p.z;
    wet=night?remap(.404,.635,l+.058*m+.112*remap(1.62,2.31,abs(x))):0;
    spread=.011+.132*sq(1-wet);
    c=c*(.52+g+.22*m)*(.42+.88*l)*(1-.74*wet);
    n=(n+r*(.39*sq(1-wet)+.012)+V(m-.5,0,noise(p*41)-.5)*.029).unit();
   }else{
    float leak=fbm(p*V(5,.39,5),4);
    float low=remap(.6,-.12,p.y+.19*l);
    float scale=k==STUCCO?.31:k==BOARD?.185:.043;
    if(k==STUCCO||k==BOARD){
     float erode=remap(.606,.654,.43*l+.46*leak+.135*m+.098*low);
     c=mix(c,rgb(0x6b5846)*(.41+g),erode);
     c=c*(1-.52*remap(.46,.73,leak))*(1-.55*low);
    }
    c=c*(.46+.64*l+.31*g+.166*m);
    n=(n+r*scale).unit();
   }
  }
 }
 float mu=sat(-n.dot(d));
 float f=.038+.962*powf(1-mu,5);
 float coat=k==LAC||k==WIN||k==FLUTE||k==GLAZE||k==MIRROR?1:k==TAR?wet:k==IRONPLATE?.88f:k==GRANITE?.55f:k==CLIFF?.29f:0;
 if(wet>.99&&k!=TAR)f=min(1.f,f+.184f);
 bool glossy=coat>.001||metalness>0;
 V other;
 if(glossy&&!(flags&1)){
  V r=(d-n*(2*d.dot(n))+ball()*spread).unit();
  if(depth<2&&r.dot(h.normal)>0){float length;other=gather(q,r,length,depth+1);}
  else other=horizon(r)*.42;
 }
 if((k==WIN||k==FLUTE)&&depth<2){
  float l;V dir=k==FLUTE?(d-n*.34).unit():d;
  V through=gather(p+dir*.00073,dir,l,depth+1);
  if(k==FLUTE){
   float a=sin(1131*p.x),b=sin(623*p.y);
   float rad=hypotf((abs(p.x)-(.535<abs(p.x)?.769:.419)),p.y-.813)/(.535<abs(p.x)?.126:.089);
   float low=remap(-.006,.053,.813f-p.y);
   float glassCut=.5f+.5f*cosf(554*p.x+floor(p.y*51)*.353);
   float stria=.41+.37*glassCut+.31*powf(sat(a),5)+.19*b+.081*noise(p*69);
   stria*=.18+1.27*low+.75*powf(sat(1-rad),3)+.12*sin(rad*69)+.17*sq(sin(321*p.x));
   V axis=V(p.x>0?.145:-.145,0,1).unit();
   float retro=powf(sat(-axis.dot(d)),5);
   float prism=powf(sat(.58f+.42f*cosf(p.x*533)),11)*(.31f+.64f*sq(sin(p.y*312)));
   through=through*(night?.63:.43)+V(.84,.89,.95)*(night?.085:.072)*stria;
   through=through+V(1,.975,.89)*(night?.115:.264)*prism;
   if(!night){
    float arc=expf(-sq((rad-.794f)*15));
    float bevel=powf(sat(.5+.49*b),6);
    float strip=powf(sat(cosf((p.y-.58)*88+p.x*4)),12);
    float facet=.17f+.74f*sq(sat(.37f+.71f*cosf(290*p.x+floor(p.y*42))));
    through=through*(.41+.81*low)+V(.61,.7,.78)*(.071*arc+.17*bevel+.39*strip)*facet;
    through=through*(.65+.53*remap(.71,.655,p.y));
   }
   if(night&&abs(p.x)>.535&&!(flags&32)){
    float flash=expf(-sq(rad*3))*3.6;
    through=through+V(1,.51,.173)*(.47+retro*4.21)*max(.027f,stria+.45f*prism+flash);
   }
  }
  return mix(through*(k==WIN?V(.329,.469,.486):V(.98,.904,.786)),other,f);
 }
 bool ordinary=k<23&&k!=MIRROR&&k!=METAL;
 V sunColor=night?V():V(3.59,2.66,1.835);
 V s=night?sun:(sun+ball()*.012).unit();
 float sunCos=sat(n.dot(s));
 bool lit=!night&&sunCos>0&&!blocked(q,s,51);
 V amb=night?(setID==2||setID==5?V(.127,.196,.251):V(.059,.096,.133)):V(.457,.497,.532);
 float ao=1;
 if(!(flags&4)&&!ordinary){
  V w=(n+ball()).unit();
  if(blocked(q,w,R(.032,1.81)))ao=.106;else if(blocked(q,w,12))ao=.52;
 }
 V gi=flags&8?V():indirect(q+n*.151);
 V diffuse=c*(amb*(.59+.4*n.y)+gi*(night?.25:1.65))*ao;
 if(night){
  V rim=(V(.142,.336,-.927)+ball()*.129).unit();
  float wash=sat(rim.dot(n));
  if(p.y<1.6&&p.z>-.6&&!(flags&32)){
   V quay=(V(-.48,.226,.85)+ball()*.047).unit();
   if(n.dot(quay)>0&&!blocked(q,quay,31))diffuse=diffuse+c*V(.307,.327,.351)*n.dot(quay)*remap(-1.33,.21,p.z);
  }
  if(wash>0&&!blocked(q,rim,75))diffuse=diffuse+c*V(.46,.51,.59)*wash;
 }
 if(lit)diffuse=diffuse+c*sunColor*sunCos;
 if(ordinary&&h.mat.k<TYPE)diffuse=shade(o,d,depth)*(night?V(.16,.241,.33):V(.815,.926,1.085));
 V spec;
 if(lit&&glossy){
  float glint=powf(sat(n.dot((s-d).unit())),k==LAC?1900:550);
  spec=spec+sunColor*glint*(metalness>0?5:2.1);
 }
 if(!(flags&32))for(auto &l:lamps){
  V v=l.p-p;
  float dist=v.len();
  if(dist>13)continue;
  float cone=remap(l.angle,min(1.f,l.angle+.37f),-l.axis.dot(v)/dist);
  if(cone<.001)continue;
  V dir=(v+ball()*l.size).unit();
  float cosine=sat(n.dot(dir));
  if(cosine<.001||blocked(q,dir,max(.001f,dist-l.size*1.26f)))continue;
  V energy=l.color*(cone*cosine/(.55+dist*dist));
  diffuse=diffuse+c*energy;
  float highlight=powf(sat(n.dot((dir-d).unit())),glossy?680:27);
  spec=spec+energy*highlight*(glossy?1.47:.023);
 }
 if(k==LAC){
  diffuse=diffuse*(.65+.381*sq(1-mu));
  if(!night)other=other*V(.824,.787,.728);
 }
 if(k==NICKEL)diffuse=diffuse*.37;
 if(k==LAC&&night&&wet>.9){
  spec=spec*.49;other=other*.64;
  spec=spec+V(.021,.079,.086)*powf(sat(n.dot(V(-.592,.765,.243).unit())),4);
  spec=spec+V(.118,.219,.25)*sat(n.y)*sq(1-mu);
 }
 if(k==GLAZE)diffuse=diffuse*(.83+.31*sin(p.x*1239));
 if(k==RUB)diffuse=diffuse*.63;
 if(k==TAR&&!(flags&4)&&depth==0&&p.y<.01){
  // Short-range contact samples. Retain the longer AO term for walls and bodywork.
  if(blocked(q,(n+ball()).unit(),R(.018,.181)))diffuse=diffuse*.23;
 }
 if(k==NICKEL&&!night)other=other*V(.789,.732,.658);
 if(k==LAC&&!night)other=other*.93;
 if(k==STUCCO||k==BOARD)diffuse=diffuse*(night?.45:.79);
 V value=metalness>0?mix(diffuse,other*c,metalness):mix(diffuse,other,f*coat);
 if(k==MIRROR)value=other*c;
 return value+spec;
}
V incoming(V o,V d,float &t){
 V c=gather(o,d,t,0);
 if(flags&16)return c;
 if(t>=198.f)return c;float fog=.005f+.0042f*remap(50,83,t);
 V result=mix(c,V(.063,.102,.139)+V(.043,.031,.022)*powf(sat(-d.z),9),1-expf(-fog*t));
 return t>72?mix(result,horizon(d),remap(72,151,t)):result;
}
V dust(V d,float t){
 V r;
 if(!(flags&32))for(auto &l:lamps){
  V x=l.p-eye;
  float k=x.dot(d);
  if(k<0||k>t+.22)continue;
  float h=(x-d*k).len();
  if(h<1.1&&!blocked(eye,x.unit(),x.len()-l.size*1.34))
   r=r+l.color*(.007*expf(-h*8)+.001*expf(-h*3));
  if(l.p.y<.9&&h<.45&&k<t+.23)
   r=r+l.color*(.061*expf(-h*12)+.005*expf(-h*5));
 }
 return r;
}
