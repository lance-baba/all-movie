#include "model.h"
#include "light.h"
#include "green.h"
#include "tower.h"
#include <array>
float step(float l,float r,float x){return smooth(sat((x-l)/(r-l)));}
float center(float s){return -28*step(110,211,s)+59*step(210,319,s)-44*step(330,427,s)+108*step(430,580,s)+54*sinf((s-580)*.021)*step(580,630,s);}
float width(float s){return 12+9*step(45,95,s)-13*step(204,300,s)+7*step(410,520,s)+9*step(610,720,s);}
V at(float s,float x=0,float y=0){return {center(s)+x,y,-s};}
M tile(0x39383a,SHINGLE),wall(0xf2e5cc,CONCRETE),redpaint(0xc43917,PAINT),slate(0x675e54,ROCK);
void plant(V p,float h,int hue,int detail){
 V top=p+Y*h*.66+X*R(-.12,.12)*h;
 pipe(p,top,.025*h,bark,6,h*.008);
 int n=detail?27:10;
 for(int i=0;i<n;i++){
 V d=ball(),q=top+d*h*R(.13,.31);
 float r=h*R(.11,.195);
 M col=M(hue,LEAF).scale((.82+.34*d.y)*R(.66,1.1));
 if(detail)pipe(p+Y*h*R(.24,.45),q,h*.009,bark,4,.009,false);
 oval(q,{r,r*.81f,r},col.scale(.73),detail?8:6,.21);
 for(int j=0;j<(detail?148:18);j++){
 V g=ball(),a=q+g*r*R(.74,1.34),u=disk(R(0,TAU))*r*.15,v=(ball()+Y*.4)*r*.19;
 tri(a-u,a+u,a+v,col.scale(R(.5,1.45)));
 }
 }
}
int green(){int c[]={0x628233,0x7c923c,0x426638,0x48652a,0x8a9b3f,0x395c33,0xb48a26};return c[int(R(0,7))];}
void house(V p,float w,float h,float l,bool detail){
 Frame old=place(p);M m=wall.scale(R(.68,1.08));
 box(Y*h*.5,{w,h,l},m);
 box(Y*.34,{w+.07f,.68,l+.07f},slate);
 for(int s:{-1,1}){
 V ridge=Y*(h+w*.24f);
 V edge=X*s*(w*.5f+.69f)+Y*(h-.11);
 V len=Z*(l+1.55f);
 box3((ridge+edge)*.5,edge-ridge,len,Y*.18,tile);
 tri(X*s*w*.5+Y*h+Z*l*.5,Y*h+Z*l*.5,ridge+Z*l*.5,m);
 box3(edge, X*.16,Y*.22,len,iron);
 if(detail)for(float z=-l*.5f-.7f;z<l*.5f+.71f;z+=.22)pipe(ridge+Z*z+Y*.11,edge+Z*z+Y*.11,.069,tile.scale(R(.86,1.45)),5);
 for(int side=0;side<2;side++){
 V n=(side?X:Z)*s;float b=side?l:w;Frame back=place(n*.5*(side?w:l),Y.cross(n),Y,n);
 for(int j=0;j<int(b/2);j++){
 for(float y=h-1.54f;y>1;y-=3.15){
 V a=X*((j+.5)*b/int(b/2)-b*.5)+Y*y;
 box(a,{1.31,1.67,.11},0x361b0b);
 panel(a+Z*.06,X*1.13,Y*1.48,M(0x36454b,FARGLASS));
 box(a-Y*.82,{1.54,.1,.37},slate);
 if(detail){
 for(int k=-2;k<=2;k++)box(a+X*k*.2+Z*.082,{.048,1.5,.077},oak.scale(.49));
 for(int k:{-1,1})box(a+Y*k*.51+Z*.09,{1.17,.056,.083},oak.scale(.53));
 }
 }}
 if(detail){
 for(float x:{-.42f*b,.42f*b}){
 box({x,h*.5f,.1},{.154,h,.23},oak.scale(.43));
 if(s<0&&side==0)continue;
 V a(x,h-.76,.64);
 pipe(a,a+Y*.76,.014,iron);
 oval(a,{.252,.32,.252},M(0xec3610),12);pipe(a-Y*.29,a-Y*.57,.043,brass);
 }}
 F=back;
 }}
 pipe(Y*(h+w*.24f)-Z*(l*.5+.9),Y*(h+w*.24f)+Z*(l*.5+.9),.16,iron);
 F=old;
}
void bridge(float s){
 Frame old=place(at(s));int n=44;
 for(int i=0;i<n;i++){
 float a=i*PI/n,b=(i+1)*PI/n;
 auto arc=[](float a){return V(cosf(a)*7.8f,sinf(a)*5.65f-.4f,0);};
 V p=arc(a),q=arc(b),u=V(p.x,6.41-.017*p.x*p.x,0),v=V(q.x,6.41-.017*q.x*q.x,0);
 quad(p-Z*2,p+Z*2,q+Z*2,q-Z*2,slate);
 quad(u-Z*2,v-Z*2,v+Z*2,u+Z*2,stone);
 for(int j:{-1,1}){
 V d=Z*j*2;quad(p+d,q+d,v+d,u+d,slate.scale(1.57));
 beam(p+d,q+d,.43,.34,stone.scale(R(.59,1)));
 beam(u+d,v+d,.18,.2,stone);
 beam(u+d+Y*.94,v+d+Y*.94,.118,.144,stone);
 if(i%2==0)pipe(u+d,u+d+Y*1.16,.09,stone);
 }}
 for(int j:{-1,1}){
 box({j*12.f,2.11,0},{8.41,6.57,4.05},slate);
 for(float z:{-2.f,2.f})for(int i=0;i<8;i++){
 V p(j*(8.f+i),5.42,z);box(p+Y*.45,{.17,1.21,.17},stone);box(p+Y*.91,{1,.16,.17},stone);}
 }
 F=old;
}
void city(){
 for(int j:{-1,1}){
 for(int i=0;i<7;i++){
 float s=32*i-20;
 highrise(at(s,j*(width(s)+(i<3?15:23)),1),26,R(42,121),int(R(0,4)));
 for(int k=0;k<3;k++)highrise(at(s,j*(width(s)+60+39*k),0),R(21,31),R(40,145),int(R(0,4)));
 }
 for(int i=0;i<16;i++)highrise(at(210+R(0,35),j*(65+i*22)),R(15,24),R(22,79),int(R(0,4)));
 for(float s=61;s<227;s+=6){
 V p=at(s,j*(width(s)+.44),2);
 pipe(p,p+Y*4.6,.057,iron);pipe(p+Y*4.6,p+Y*4.6+X*j*.85,.067,iron);
 box(p+Y*4.57+X*j*.84,{.58,.113,.24},cream);
 }
 }
 for(float s:{-1.f,56.f}){
 float y=s<0?48:19;
 box(at(s,0,y),{49,.65,5.6},iron);box(at(s,0,y+4),{49,.4,5.6},stone);
 for(int j:{1,-1}){
 panel(at(s+j*2.6,0,y+2),X*47,Y*4,M(0x6299ae,FARGLASS));
 for(int k=-22;k<=22;k++)box(at(s+j*2.68,k,y+2),{.073,4,.13},chrome);
 }}
 Frame old=place(at(147));
 box({0,8,0},{238,1.08,10},stone);box({0,7.44,0},{238,.54,9},redpaint);
 for(int j:{1,-1}){
 for(float z:{-4.9f,4.9f}){
 V p(j*18,0,z),q(j*18,40,z*.29);
 beam(p-Y*2,q,1.54,1.43,redpaint);beam(q,p+Y*8+X*j*9,1.18,1.22,redpaint);
 for(int i=0;i<11;i++){
 V a=mix(q,p,.019*i);
 pipe(a,V(j*(.5f+i*1.42f),8.51,z),.07,cream);
 pipe(a,V(j*(64.f-i*3.2f),8.51,z),.068,cream);
 }
 for(float x=-50;x<50;x+=1.3)box({x,9,z},{.076,1.16,.064},iron);
 box({0,9.58,z},{116,.09,.09},iron);
 }}
 F=old;
}
void landscape(){
 seed=408;
 panel({0,0,-400},X*2500,Z*2100,M(0,WATER));
 for(int j:{-1,1}){
 for(int i=-60;i<1200;i++){
 auto edge=[&](float s){return at(s,j*width(s),1.92-1.27*step(395,470,s));};
 V p=edge(i),q=edge(i+1),a=X*j*870;
 M m=i>405?M(0x566721,LEAF):slate.scale(R(1,1.31));
 quad(p,q,q-Y*3,p-Y*3,m);quad(p,q,q+a,p+a,i<231?stone:M(0x8f922d,21));
 if(i<411){
 beam(p,q,.34,.23,stone);
 if(i<228){if(i%2==0)pipe(p,p+Y*.93,.049,iron);for(float h:{.46f,.92f})beam(p+Y*h,q+Y*h,.045,.046,chrome);}
 }
 if(i>205&&i<620){
 for(int k=0;k<4;k++){V b=p+X*j*R(-.48,.34)+Z*R(-1,0);oval(b-Y*R(.36,1.9),{.58,.58,.71},slate.scale(R(.47,1.5)),10,.21);}
 if(i<307||i>396)for(int k=0;k<9;k++)tuft(p+Z*R(-1,0)+X*j*R(-.26,1),R(.3,1.35),green());
 }
 }
 for(float s=21;s<300;s+=R(3.4,6))plant(at(s,j*(width(s)+R(2,3)),1.7),R(5,13),green(),1);
 for(float s=216;s<425;s+=R(5,9))for(int i=0;i<8;i++)plant(at(s,j*(width(s)+R(25,132)),1),R(5,18),green(),0);
 for(float s=281;s<426;s+=R(9.6,13.1)){
 if(abs(s-354)<9||R()<.16){plant(at(s,j*(width(s)+4),1),R(6,14),green(),1);continue;}
 house(at(s,j*(width(s)+R(5.5,9)),1.52),R(6,9),R(4,9),R(6,9),true);
 house(at(s,j*(width(s)+19),1.56),R(6,11),R(5,12),R(7,10),false);
 }
 for(float s=418;s<565;s+=R(5,13))plant(at(s,j*(width(s)+R(2,6)),.6),R(5,13),green(),1);
 }
 city();bridge(354);
 for(float s:{302.f,326.f,370.f,392.f}){
 int side=s==326||s==392?-1:1;
 Frame old=place(at(s,side*5.86,.22));
 for(int i=0;i<18;i++){
 float z=(i-8.5)*.29,h=powf(abs(z)*.39,3),r=.91-.69*h;
 box({0,.15f*h,z},{2*r,.22,.3},oak.scale(.42));
 for(int j:{-1,1})box({j*r,.18f+.29f*h,z},{.121,.48,.31},oak.scale(.67));
 if(i%4==0)box({0,.2,z},{2*r,.08,.3},oak);}
 for(int j=-8;j<8;j++){float a=j*.19,b=(j+1)*.19;
 V p(sinf(a)*.91,.42+.96*cosf(a),-.4),q(sinf(b)*.91,.42+.96*cosf(b),-.4);
 box3((p+q)*.5,p-q,Y*.063,Z*2.63,M(j%3?0x634325:0x362918,WOOD));}
 oval({.51,1.09,1},{.16,.22,.16},0xcc3110);
 F=old;}
 for(int i=0;i<8;i++){
 float r=8.5-i*.51,y=4.2*i;
 V p(-80,y+.61,-780);pipe(p,p+Y*4.2,r*.62,wall,8);
 pipe(p+Y*3.32,p+Y*4.83,r*1.17,tile,8,r*.42);
 for(int j=0;j<8;j++){
 V q=p+disk(TAU*j/8)*r;
 pipe(q+Y*3.29,q+Y*3.84,.111,redpaint);
 pipe(p+disk(TAU*j/8)*r*.7,p+disk(TAU*j/8)*r*.7+Y*3.45,.23,redpaint);
 }
 }pipe({-80,34,-780},{-80,42,-780},.61,brass,8,.03);

 for(int i=0;i<69;i++){
 float s=R(490,1040),x=R(-451,416);
 if(abs(x-center(s))<width(s)+28||abs(x)<66&&s<805)continue;
 for(int k=0;k<17;k++){
 V p(x+R(-25,25),.56,-s+R(-18,18));
 if(k%3==0)house(p,R(6,10),R(4,8),R(5,9),false);else plant(p,R(6,14),green(),0);
 }}
 for(int j:{1,-1})for(int k=0;k<14;k++){
 V p(j*(37+R(0,32)),.61,-R(528,694));
 if(k%3)plant(p,R(6,15),green(),1);else house(p,8,R(4,8),8,1);
 }
 for(int i=0;i<140;i++){
 float x=R(-295,295),s=R(470,943);if(abs(x-center(s))<width(s)+10||abs(x)<34&&s<748)continue;
 for(int k=0;k<4;k++)plant({x+R(-8,8),.57,-s+R(-7,7)},R(3,9),green(),0);}
 for(int i=0;i<430000;i++){
 float x=R(-38,42),s=R(495,698);
 float wt=step(495,548,s)*(1-step(615,698,s))*(1-step(12,38,abs(x-4)));
 if(R()>.05+.94*wt)continue;
 V p(x,.63,-s);
 float h=(.42+.29*N(x,s*.4)+R(-.09,.14))*wt;
 V d=Y*h+V(.14,0,-.14)*wt,u=disk(R(0,TAU))*.038*wt;
 M m=M(0x9b8529,22).scale(R(.62,1.07));
 tri(p-u,p+u,p+d,m);tri(p+d*.86-u*.43,p+d*.86+u*.43,p+d+V(.11,-.01,-.06)*wt,m.scale(1.38));
 }
 for(int k=0;k<4;k++){
 auto mountain=[&](float x,float s){
 float h=fb(x*.0041+k*14,s*.0037,5);
 float edge=step(275,550,abs(x))+step(830+220*k,1180+220*k,s);
 float height=powf(h,2.23f)*(255+145*k)*sat(edge)*step(300+240*k,680+240*k,s);
 return V(x,height-3,-s);};
 for(int i=-160;i<160;i++)for(int j=0;j<96;j++){
 float x=i*9,s=320+240*k+j*9;
 quad(mountain(x,s),mountain(x+9,s),mountain(x+9,s+9),mountain(x,s+9),M(0x385243,23));}
 }
}
