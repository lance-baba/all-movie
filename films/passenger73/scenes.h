#include "cuts.h"
// Shot numbers are one-based here and in the worksheet.
int shot;float secs,T;
bool indoor,recall;
V ca,cb,lookA,lookB;float lens,rollA,rollB;
void dolly(V a,V b,V c,V d,float f,float r=0,float s=0){ca=a;cb=b;lookA=c;lookB=d;lens=f;rollA=r;rollB=s;}
void view(V a,V b,V q,float f,float r=0){dolly(a,b,q,q,f,r,r);}
float ease(float u,float a,float b){return smooth(sat((u-a)/(b-a)));}
float tap(float s,float t){return s<t?0:expf(-19*(s-t))*sinf((s-t)*112);}
float shake(float s){
 float v=0;for(float a:{.18f,.59f,1.01f,20.24f,20.64f,21.91f,22.24f,22.6f,60.08f,60.41f,60.74f,64.38f,64.75f,157.26f,157.68f,158.12f,165.62f,166.14f})v+=tap(s,a);
 return v+tap(s,69.77)*3+tap(s,88.38)*1.5+tap(s,151.16)*4;
}
Rig camera(float t){
 V o=mix(ca,cb,t),q=mix(lookA,lookB,t);
 float sec=starts[shot-1]/24.f+t*secs;
 float g=shake(sec)*.013f;
 o=o+V(.003*sinf(4*t+shot),g,.002*sinf(8*t));
 Rig v(o,q,lens);
 float r=mix(rollA,rollB,t)+g*.37f;
 v.a=v.a*cosf(r)+v.b*sinf(r);v.b=v.a.cross(v.f);return v;
}
struct Pose{
 V o;float yaw=0,pitch=0,roll=0,scale=1;
 V pt(V p)const{
  float x=p.x*cosf(yaw)+p.z*sinf(yaw),z=p.z*cosf(yaw)-p.x*sinf(yaw);
  float y=p.y*cosf(pitch)-z*sinf(pitch);z=z*cosf(pitch)+p.y*sinf(pitch);
  return o+V(x*cosf(roll)-y*sinf(roll),y*cosf(roll)+x*sinf(roll),z)*scale;
 }
};
Pose pose(float t,int g){
 if(!g)return {};
 float s=sin(t*PI),d=ease(t,.1,.83);
 switch(shot){
 case 3:return {{5.74f+.035f*s,-.87f,1.48f},-.28,.04,.017};
 case 7:return {{2-t*4,1-1.4f*t,5*t},.13f*t};
 case 8:return {{2.22f-t*1.44f,-.63f,-1.2f},-.54,.07,.09};
 case 9:case 14:return {{.042f*s,.083f, (shot==9?(.138f):.138f+(.068f*(1-cosf(min(3.f,t*12)*TAU))*.5f))},-.08,.18,.12};
 case 10:return {{-.12f+.114f*d,.011f*s,0},-.64f+.8f*d,.13f-.21f*d,-.065f*s};
 case 13:case 15:return {{.19f-.13f*d,.04f*s,-.69f},-.2f+.18f*d,.07f-.14f*s,.09f-.15f*d};
 case 19:return {{-.47f+.37f*d,1.22f-.29f*d,1.23f-.55f*d},.12f,.19f,-.09f*s,.76};
 case 20:case 23:{
  float a=shot==20?ease(t,.16,.59):1-ease(t,.31,.64);
  if(g==1)return {{0,-.48f*a,0}};
  return {{0,.491f-.48f*a+(shot==23?.49f*ease(t,.18,.77):.16f*(1-ease(t,0,.16))),.37f}};}
 case 22:return {{5.57f+6.03f*t*t,0,1.25f+t*.6f},-.24,.06,.08f*t};
 case 24:return {{.26f-t*.63f,.34f-.8f*t,-3.7f*t},.13f+t*.97f,.38f*t,-.61f*t};
 case 25:case 29:return {{0,0,0},2.78f+.45f*t,.13f-.22f*t,-.28f+t*.38f};
 case 26:if(g==2)return {{4.f-t*7.f,1.f-t*2.f,t*6.f}};return {{-3.8f+6*t,-.66f+1.2f*t,-.2f-t},.47,.15,.22};
 case 30:return {{-.75f+1.6f*t,0,0},.27f,-.13f-2.94f*smooth(t),.06f};
 case 31:return {{.6f-t*.88f,.04f+.25f*s,-.37f*t},2.7f+.58f*t,.11,.05f-.36f*t};
 case 34:return {{2.1f-1.98f*t,-.63f+.61f*t,7.23f-5.21f*t},.45f-.36f*t,.08,-.42f+.31f*t};
 case 35:case 36:case 39:{
  float r=shot==35?1-ease(t,0,.385f):0;
  return {{.12f*r,-.014f*r,.9205f+1.0995f*r},.09f*r,.08f*r,-.11f*r};}
 case 41:return {{-3.78f+6.9f*t,-.57f+t*.9f,-1.3f-5*t},.72,-.24,.16};
 default:return {};
 }
}
void dust(int n,float farz){
 for(int i=0;i<n;i++){
  V a(R(-19,19),R(-10,10),R(-farz,-1.3));
  float h=R(.018,.073); if(i%13==0)h=R(.165,.591);
  oval(a,V(h,h*R(.36,1.2),h*.79),M(0x8dacc3,ROCK),6,.4);}
}
void viewport(){
 for(int s:{-1,1}){
  box({s*2.36,0,-.31},{2.61,7,.36},graphite);
  box({0,s*1.47,-.31},{6,1.69,.36},deep);
  conduit({s*1.07,-1,-.061},{s*1.07,1,-.061},.084,silver);
  box({0,s*.664,-.028},{2.3,.07,.081},silver);
  box({0,s*.701,.014},{1.93,.033,.043},recall?amber:ice);
  for(int j=0;j<7;j++)cyl({s*1.19f,.706f-j*.218f,-.075},.052,.139,iron,6);}
}
void make(int id){
 shot=id;secs=(starts[id]-starts[id-1])/24.f;
 seed=84735;group=0;
 indoor=shot==1||shot==2||shot==4||shot==5||shot==6||shot==8||shot==12||shot==13||shot==14||shot==15||shot==17||shot==18||shot==21||shot==27||shot==32||shot==37||shot==38||shot==40;
 recall=id>=12&&id<=15;
 sun=V(-.78,.71,.47).unit();
 switch(id){
 case 1:hatch();view({-.44,.21,1.62},{.13,.12,2.79},{0,.115,.15},69,-.08);break;
 case 2:case 40:display(true);view({id==2?-.51f:.61f,.17,2.34},{.02,0,1.81},{0,.023,.1},61);break;
 case 3:{Frame f=place({-8.1,0,0});station();F=f;group=1;shuttle();view({6.5,4.1,15},{2.05,2.13,14},{1.23,0,0},72,-.1);break;}
 case 4:case 18:case 27:case 32:
 corridor();
 if(id==4)view({-.44,.08,2.71},{.42,-.11,-2.74},{0,0,-10},81);
 if(id==18)view({.61,-.81,2},{.27,-.47,-6},{0,0,-14},76,.14);
 if(id==27)view({.63,.32,-12},{-.26,.06,-16.3},{0,-.19,-19},72);
 if(id==32)view({-.08,.08,3.36},{0,.11,-.74},{0,0,-17},88);
 break;
 case 5:hatch();dolly({1.23,.526,1.01},{1.11,-.6,1.26},{.85,.52,.09},{.65,-.36,.09},56);break;
 case 6:hatch();view({1.5,-.27,3.7},{-.11,.1,2.77},{0,0,0},68);break;
 case 7:group=1;dust(952,18);view({0,.26,4},{2,-.11,2},{0,0,-8},81,.14);break;
 case 8:viewport();group=1;robot();view({-.14,.02,2},{-.46,.12,1},{0,.1,-.41},68);break;
 case 9:case 14:
  deck();if(id==9)stripe({0,-.43,.038},20,2,.097);
  group=1;finger({});arm({.61,.61,.17},{0,.05,-.1},.094);
  view({-.62,.42,1.17},{id==9?-.29f:-.73f,.16,.96},{0,.02,.19},49,id==9?.07:-.19);break;
 case 10:group=1;robot();view({.33,.034,2.33},{-.12,.179,1.38},{0,.1,.24},54);break;
 case 11:robot();view({.28,-.37,.964},{-.044,-.226,.845},{.072,-.223,.246},57,-.1);break;
 case 12:
  viewport();box({0,-.72,1.54},{2.9,.316,2.23},ivory);box({0,-.57,1.61},{1.91,.198,2.04},stone);
  oval({-.26,-.422,.861},{.678,.132,.301},cream,26,.012);
  for(int i=0;i<22;i++)box({0,-.44,1.6f+i*.05f},{1.92,.094f+.03f*sinf(i),.055},i%4?deep:ivory);
  for(int s:{-1,1}){conduit({s*1.07,-.31,.38},{s*1.07,-.31,2.66},.032,chrome);
  for(int i=0;i<7;i++)pipe({1.07*s,-.72,.38f+i*.36f},{1.07*s,-.31,.38f+i*.36f},.023,chrome);}
  view({-1.13,.57,3.31},{.43,.117,2.41},{0,-.274,.38},64);break;
 case 13:case 15:viewport();group=1;robot();
  if(id==13)view({-.22,-.27,2.35},{.08,-.21,1.59},{0,0,-1},63);
  else view({.31,-.22,.51},{-.12,.032,.72},{0,.08,-.55},61);
  break;
 case 16:case 19:case 20:case 23:
  handle();group=1;if(id==19){group=0;bar();group=1;robot();view({-.92,.47,3.16},{-.28,.54,2.41},{-.11,.69,.31},71);break;}
  bar();
  if(id==16){view({-1.09,1.17,2.13},{.26,.71,1.69},{0,.369,.09},66);break;}
  group=2;finger({});arm({.41,.66,.24},{0,.044,-.044},.092);
  if(id==20)dolly({-.85,.51,1.58},{-.64,.23,1.33},{0,.34,.21},{0,-.149,.23},66);
  else view({.756,.04,1.24},{1.47,.67,1.63},{0,.06,.22},71);
  break;
 case 17:case 21:display(false);
  if(id==17)view({-.61,.13,2.16},{.21,.04,1.57},{.26,.016,.2},64);
  else view({1.104,.265,1.47},{.73,.032,1.08},{.649,.02,.137},51);break;
 case 22:{Frame f=place({-8.5,0,0});station();F=f;group=1;shuttle();dolly({6,-1.4,13},{10.8,-.81,16},{3,0,0},{5.91,.18,0},64,.061,.15);break;}
 case 24:case 25:case 29:case 31:
  dust(413,26);group=1;robot();
  if(id==24)view({0,.09,2.26},{.39,-.22,4.76},{0,0,0},67,-.11);
  if(id==25)view({-.58,.28,2.42},{-.08,.1,1.48},{0,0,.37},68);
  if(id==29)view({.47,.63,1.36},{.08,.27,1.07},{0,.16,.46},57);
  if(id==31)view({-.21,.041,8.83},{0,.021,5.13},{0,0,0},51);
  break;
 case 26:case 30:case 41:
  if(id!=41)dust(324,46);if(id==26){group=2;dust(151,15);}
  group=1;shuttle();
  if(id==26)view({-5.51,3.7,9.32},{-1,1.02,8.67},{0,0,0},68);
  if(id==30)dolly({-4.51,1.68,7.36},{1.05,3.15,8.3},{-.56,0,0},{.58,0,0},70,-.26,.34);
  if(id==41)view({-4,1,10.6},{-1,.14,13.1},{0,0,0},71,-.09);
  break;
 case 28:case 33:case 34:case 35:case 36:case 39:
  magnet();
  if(id==28)view({-2.67,.61,1.67},{-.59,.23,3.36},{0,0,.3},61,-.32);
  if(id==33)view({.36,-.24,2.95},{.01,.04,1.62},{0,0,.32},64);
  if(id==34||id==35||id==36||id==39){group=1;robot();}
  if(id==34)dolly({-3.11,1.19,10.72},{-3,.67,4.16},{1.72,-.42,5},{0,0,1.81},63,.12,-.19);
  if(id==35)view({-2.63,.16,1.13},{-2.19,.21,1.58},{0,.09,1.01},67);
  if(id==36)view({.8,.41,2.57},{.37,.18,2.15},{0,.112,1.368},64);
  if(id==39)view({-.277,.016,2.032},{-.129,.196,2.37},{0,.156,1.432},61);
  break;
 case 37:case 38:hatch(true);
  if(id==37)view({.45,-.62,1.29},{.22,.1,1.49},{0,-.113,.143},63,.2);
  else view({-.38,.32,2.58},{-.32,.31,2.48},{0,.047,0},58);
  break;
 }
}
