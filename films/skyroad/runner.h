// Positive local Z points behind the traveller. Each boot targets a world-space
// contact point, with the knee solved in the plane of forward travel.
M linen(0x9bb3a9),ink(0x1d2830),rust(0xa32313),hideM(0x392922),sable(0x17141b),skin(0xc18c5f);
void loopBody(V a,V b,float r,float s,M cloth,float squash=1){
 V axis=(b-a).unit(),u=ortho(axis),v=axis.cross(u);
 for(int i=0;i<16;i++){
 V p=u*cos(i*TAU/16)+v*sinf(i*TAU/16)*squash,q=u*cos((i+1)*TAU/16)+v*sinf((i+1)*TAU/16)*squash;
 quad(a+p*r,a+q*r,b+q*s,b+p*s,cloth.scale(.92+.08*cos(i*2.36)));}}
void mount(V p,float angle,int level){
 Frame f=place(p,disk(angle),Y,disk(angle+PI/2));
 M edge=level?gold:M(0xc7e8eb,METAL),light=level?ember:ice;
 for(int j:{-1,1}){
 V a(j*.214,-.028,.84),b(j*.139,-.032,-1.61),c(0,-.028,-2.24),o(0,-.008,.84),v(0,-.008,-1.61);
 quad(a,b,v,o,level?bronze:jade);tri(b,c,v,edge);
 for(float w:{.87f,1.f}){
 V e=mix(o,a,w),g=mix(v,b,w);
 pipe(e,g,.018,w==1?light:edge,5);pipe(g,c,.018,light,5);}
 quad(a,b,b-Y*.047,a-Y*.047,edge);
 curve(o,X*j*.34+Z*.63,X*j*.35+Z*1.02,X*j*.52+Z*.76,.062,edge);
 for(int k=0;k<4;k++){
 float h=.89+k*1.29;
 curve(a+Y*.02,a+Z*.62+Y*.14,a+X*j*.21+Z*1.56+Y*.09*sinf(5*T+h),a+X*(j*.16+k*.028)+Z*(2.5+k*.47)+Y*(.19*sin(h+4*T)-.24),.009,light.scale(.42));}}
 pipe(Z*.82,Z*1.54,.055,hideM,10);pipe(Z*1.49,Z*1.62,.077,edge);
 pipe(Z*.84,Z*(-2.14),.012,light);
 F=f;
}
#include "tailoring.h"
#ifdef SERENE
#include "serene.h"
#endif
void traveller(V origin,float yaw,float phase,float run,float tuck,float crouch,float spread,int grade,float lean=0){
 Frame oldf=place(origin,disk(yaw),Y,disk(yaw+PI/2));
 M silk(grade==2?0xdfd6bf:grade?0x73908b:0x677378,33);
 float w=cosf(phase),q=sinf(phase);
 V waist(.026*run*q,.949-.09*run-.044*run*cosf(phase*2)-crouch-.093*tuck,0);
 V shoulders=waist+V(-lean*.18,.493-.034*run-.056*crouch,-.129*run-.084*tuck-.39*crouch);
#ifdef JADE_PERFORMANCE
 // Shoulder girdle follows the head after four frames. Feet and target stay fixed.
 float follow=.31f*focus(T-4.f/24).yaw;
 float breath=sin(2.36*T-.7);
 shoulders=shoulders+V(.035*follow,.005*breath,-.004*breath);
#endif
#ifdef JADE_WIND
 float airborne=wind::air(T),riding=wind::ride(T),bank=wind::bank(T);
 float shiftY=mix(waist.y,.89f+.029f*ease(17.54,18.97,T)-wind::load(T),airborne)-waist.y;
 waist=waist+V(.22*bank,shiftY,-.03*riding);
 shoulders=shoulders+V(.73*bank,shiftY,-.093*riding-.42*wind::load(T));
#endif
 V head=shoulders+Y*.195-Z*.048;
#ifdef JADE_PROFILE
 if(refineProfile)head=head+Z*.014+Y*.004;
#endif
 for(int j:{-1,1}){
 float a=j*w,sw=max(0.f,-q*j),stance=max(0.f,q*j);
 V hip=waist+X*j*.101;
 V lower=V(j*.071,.097,j*.261);
 V sprint=V(j*.113,.097+.51*sw*sw+.044*powf(a,6),-.476*a+.124*sw);
 V foot=mix(lower,sprint,run)+V(j*tuck*.05,tuck*(j>0?.12:.4),j*tuck*.11);
#ifdef JADE_WIND
 hip=waist+X*j*.087;
 foot=mix(foot,wind::ankle(T,j),airborne);
#endif
 V delta=foot-hip;
 V toward=V(j*.18,0,-1);V bend=(toward-delta.unit()*toward.dot(delta.unit())).unit();
 V knee=(hip+foot)*.5+bend*sqrtf(max(.003f,.451f*.451f-delta.dot(delta)*.25f));
 loopBody(hip,knee,.115,.083,ink);
 oval(knee,V(.087),ink,10);
 loopBody(knee,foot,.081,.053,hideM);
 for(int l=1;l<7;l++)pipe(mix(knee,foot,l*.117f),mix(knee,foot,l*.117f+.033f),.089-.0037*l,band.scale(1.33),9);
 float tilt=sw*run*.98+.29*tuck;
#ifdef JADE_WIND
 tilt=mix(tilt,wind::pitch(T,j),airborne);
#endif
 V toe=V(0,-sin(tilt),-cos(tilt)),up=X.cross(toe);
 Frame ff=place(foot,X,up,-toe);
 oval({0,-.031,-.049},{.074,.06,.155},hideM,12);
#ifdef WIND_TEST
 soleStart[(j+1)/2]=sets[0].tri.size();
#endif
 oval({0,-.083,-.055},{.081,.022,.161},ink,12);
 oval(V(0),{.067,.085,.079},hideM,10);F=ff;
 V sh=shoulders+V(j*.183,-.032,-.061*a*run);
#ifdef JADE_PERFORMANCE
 sh=shoulders+disk(follow)*(j*.183f)+Y*(-.032-.044*j*follow)-Z*(.061*a*run);
#endif
#ifdef JADE_WIND
 sh=shoulders+disk(follow+.14*airborne)*(j*.157f)
 +Y*(-.044-.053*j*follow+.36*j*bank)-Z*(.061*a*run);
#endif
#ifdef CHIFFON
 sh=sh+V(.006*j,.010,-.016)*chiffon::reach(T,j);
#endif
 V e=sh+V(j*(.083+.203*spread),-.272+.198*spread+.086*abs(a)*run,.102+.251*a*run+.119*tuck);
#ifdef JADE_WIND
 float sweep=ease(16.68,17.56,T);
 float reach=.19*pulse(18.14,.51,T)+.126*pulse(19.11,.28,T);
 V arm(j*(.11+reach+.052*riding),-.238+reach*.52-.045*j,.09+.149*j+.071*riding);
 e=mix(e,sh+arm,sweep);
#endif
 // Preserve fixed bone lengths even during an exaggerated swing.
 e=sh+(e-sh).unit()*.302;
 V hand=e+V(j*(.013+.228*spread),-.239+.198*run+.168*spread-.174*a*run,-.204*run+.159*a*run+.109*spread);
 hand=e+(hand-e+V(0,.039*j*spread,-.039*spread)).unit()*.269;
#ifdef JADE_WIND
 V wrist(j*(.177+reach),-.076+.105*reach-.064*j,.155*j+.084*riding);
 hand=e+mix(hand-e,wrist,sweep).unit()*.269;
#endif
#ifdef SERENE
 settle(waist,sh,j,e,hand);
#endif
 sleeve(sh,e,hand,j,spread,silk,grade);
 }
#ifdef JADE
 pipe(shoulders,head,.049,M(0xdb997c,38),44,.042);
#else
 pipe(shoulders,head,.055,M(0xb27c5d,38),44,.047);
#endif
 tailor(waist,shoulders,head,run,spread,grade,lean,phase);
 F=oldf;
}
void chase(V p,float yaw,float bank,float dip,int grade,float arms=.68){
 V x=disk(yaw),z=x.cross(Y);
 V u=x*cosf(bank)+Y*sinf(bank),v=Y*cosf(bank)-x*sinf(bank);
 Frame f=place(p,u,v*cosf(dip)-z*sinf(dip),v*sinf(dip)+z*cosf(dip));
 traveller(V(0),0,0,0,0,.075+.07*abs(bank),arms,grade,bank);
 mount(Y*.027,0,grade>1);
 F=f;
}
