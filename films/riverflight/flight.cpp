#include "world.h"
const int L=1600;
V dome[L+1][L+1];
float clockT;
void skies(){
 sun=V(.354,.289,-1).unit();
 #pragma omp parallel for
 for(int i=0;i<=L;i++)for(int j=0;j<=L;j++){
 float x=2.f*i/L-1,z=2.f*j/L-1;V d=V(x,1-abs(x)-abs(z),z).unit();
 float y=max(.007f,d.y),a=powf(sat(d.dot(sun)),7),b=y+.08;
 float u=d.x*2.15/b+17,v=d.z*1.83/b+41;
 float f=fb(u,v,8),w=smooth(sat((f-.511)*6))*step(0,.16,y),edge=sat(.42+(f-fb(u+.13,v-.15,6))*5);
 V c=mix(V(.8,1,1.12),V(.044,.239,.55),sat(powf(y,.7)*1.46f));
 c=mix(c,V(.69,.74,.81)+V(1.25,1.11,.98)*edge,w);
 dome[i][j]=c+V(1,.634,.31)*(.84*a+3.2*powf(sat(d.dot(sun)),130)+43*powf(sat(d.dot(sun)),9750));
 }}
V air(V d){
 float t=(L*.5f)/(abs(d.x)+abs(d.y)+abs(d.z)),x=d.x*t+L*.5f,z=d.z*t+L*.5f;
 int i=min(L-1,int(x)),j=min(L-1,int(z));
 return mix(mix(dome[i][j],dome[i+1][j],x-i),mix(dome[i][j+1],dome[i+1][j+1],x-i),z-j);
}
V fog(V c,float t,V d){
 float f=1-expf(-.00144f*t);
 return mix(c,V(.438,.613,.75)+V(.63,.39,.18)*powf(sat(d.dot(sun)),10),f);
}
V view(V o,V d,int dep=0){
 RTCRayHit r{};r.ray=ray(o,d);r.hit.geomID=RTC_INVALID_GEOMETRY_ID;rtcIntersect1(world,&r);
 if(r.hit.geomID==RTC_INVALID_GEOMETRY_ID)return air(d);
 float t=r.ray.tfar;V p=o+d*t,n=V(r.hit.Ng_x,r.hit.Ng_y,r.hit.Ng_z).unit();
 if(n.dot(d)>0)n=-n;
 auto m=sets[r.hit.geomID].mat[r.hit.primID];int k=m.k; V c=m.c;
 float x=p.x,y=p.y,z=p.z;
 V q=p+n*max(.001f,t*.000021f);
 if(k==WATER){
 float u=x+.32f*clockT,v=z-.24f*clockT;
 float a=N(u*1.17,v*4.1),b=N(u*2.73+v,v*11);
 float amp=.117/(1+.058*t);
 V nor=V((a+b-1)*amp*.64,1,(N(u*3,v*7)+N(u*4,v*11)-1)*amp).unit();
 V ref=d-nor*(2*d.dot(nor));ref.y=abs(ref.y);
 V refl=dep?air(ref):view(q,ref,1);
 float f=.092+.87*powf(1-sat(-d.y),3.8);
 V base=V(.023,.137,.143)*(t<54&&blocked(q,sun,175)?.37:1.);
 return fog(mix(base,refl,f)+V(24,18,9)*powf(sat(ref.dot(sun)),2070),t,d);
 }
 if(k==FARGLASS){
 V dir=d-n*(2*d.dot(n));dir.y+=.011*sinf(y*1.79)*sinf((x+z)*3.15);
 V env=dep||t>130?air(dir):view(q,dir,1);
 return fog(c*(env*2.41+V(.051,.129,.18)),t,d);}
 if(k==21){
 float u=x*.91-z*.41,v=z*.91+x*.41;
 float g=u+.65*sinf(v*.06)+2.17*sinf(v*.037),h=v+1.7*sinf(u*.081);
 int a=floorf(g/25),b=floorf(h/43);
 float j=hash2(a,b),dist=min(abs(remainderf(g,25)),abs(remainderf(h,43)));
 c=mix(rgb(0x547026),rgb(0xc3a04a),j);
 if(j<.13)c=mix(rgb(0x47755a),air(V(d.x,-d.y,d.z)),.48f);
 if(j>.84)c=rgb(0x648329);if(dist<.54)c=rgb(dist<.13?0x927237:0x435821);
 float mask=fb(x*.18,z*.18,4);
 c=c*(.37+.87*mask+.19*N(x*9,z*9)+.103*cosf(g*13)*sat(33/t)+.071*cosf(g*2.8));
 }else if(k==23)c=c*(.39+fb(x*.035,z*.023)*1.27);
 else if(k==CONCRETE||k==ROCK||k==WOOD||k==SHINGLE){
 float u=x+n.x*z,v=z+y;
 float grain=N(u*31,v*31);
 c=c*(.52+.54*fb(u*.71,v,4)+grain*.29+.12*N(u*6,v*7));
 if(k==ROCK)c=c*(.53+.47*sat(y*1.45));}
 if(k==22)c=mix(c*V(.88,.91,1.83),rgb(0x92823e),step(12,57,t))*(.63+.32*N(x*.86,z*.52)+.32*N(x*3,z*2));
 float nd=n.dot(sun);bool leaf=k==LEAF||k==22;
 float lit=leaf?.29+.58*abs(nd):sat(nd);
 if(lit&&t<510&&blocked(leaf?p+sun*.001f:q,sun,262))lit=0;
 V amb=mix(V(.207,.179,.155),V(.341,.481,.678),sat(n.y*.58+.5));
 if(leaf)amb=V(.184,.268,.235);
 if(k==22)amb=amb*(.46+sat(y-.61));
 if(!dep&&!leaf&&t<35&&k!=21&&blocked(q,(n+V(.46,.82,-.23)).unit(),1.21))amb=amb*.53;
 V color=c*(amb+V(3.27,2.59,1.64)*lit);
 if(k==METAL)color=mix(color,air(d-n*(2*d.dot(n)))*c,.34f);
 return fog(color,t,d);
}
float height(float s){
 return 64-61.9f*step(-21,82,s)+4.3*step(85,134,s)-5.06*step(135,181,s)+5*step(176,232,s)-4.8*step(241,291,s)+2.3*step(294,318,s)-2.1*step(319,351,s)+17.7*step(368,463,s)-17.1*step(473,564,s)+40*step(589,766,s);
}
V route(float s){
 float x=center(s)+mix(-7.6f,5.f,step(-9,65,s))-11*step(75,130,s)+12*step(133,180,s)-6*step(186,219,s)+2.7*sin(s*.061)*step(220,276,s)*(1-step(301,348,s));
 return {mix(x,-10.f+22*sinf((s-516)*.023),step(422,493,s)),height(s),-s};
}
#include "birds.h"
void frame(float t,int W,int S){
 clockT=t;float s=t*12;int H=W*9/16;
 eye=route(s);
 V f=(route(s+13)-route(s-3)).unit();
 float slope=sat(1-step(0,70,s));
 f.y=f.y*(.71+slope*.37)-.064-.23*step(605,717,s)-.085*step(378,434,s)+.085*step(464,514,s);
 f=f.unit(); V a=f.cross(Y).unit(),b=a.cross(f);
 float roll=-.334f*((route(s+30)-eye).unit().x-(eye-route(s-30)).unit().x)+.29f*(1-step(0,59,s));
 a=a*cosf(roll)+b*sinf(roll);b=a.cross(f);
 float scale=.95-.22*step(622,720,s)+.17*(1-step(0,50,s));
 V move=(route(s+.082f)-route(s-.082f));vector<unsigned char> buf(W*H*3);
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
 V col;float u=(2.f*i+1-W)/W,v=(H-1.f-2*j)/W;
 for(int k=0;k<S;k++){
 float h=(k+.5)/S-.5,g=((S==4?(k*2+k/2+1)%4:k*3%S)+.5)/S-.5;
 if(S==2&&((j+i)&1))g=-g;V d=(f+(a*(u+2*h/W)+b*(v-2*g/W))*scale).unit();
 V c=view(eye+move*h,d);col=col+V(min(5.f,c.x),min(5.f,c.y),min(5.f,c.z));}
 col=col*((.795-.137*(u*u+v*v))/S);
 col=V(film(col.x),film(col.y),film(col.z));float l=col.dot({.27,.65,.08});col=mix(V(l),col,1.062f);
 int n=3*(j*W+i);
 for(float x:{col.x,col.y,col.z})buf[n++]=255*sqrtf(sat(x))+.49f;
 }
 birds(t,W,H,buf,f,a,b,scale);
 fwrite(buf.data(),1,buf.size(),stdout);
}
int main(int argc,char**argv){
 double start=omp_get_wtime();landscape();commit();skies();
 fprintf(stderr,"build %.2f\n",omp_get_wtime()-start);
 for(int i=atoi(argv[3]);i<atoi(argv[4]);i+=atoi(argv[5])){
 frame(i/24.f,atoi(argv[1]),atoi(argv[2]));
 if(i%24==0)fprintf(stderr,"%d %.3f\n",i,omp_get_wtime()-start);}
 return 0;
}
