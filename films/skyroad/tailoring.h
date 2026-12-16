// Pattern coordinates follow the cloth so the dye does not swim when the figure turns.
#ifdef JADE
const M braid(0x191925,44),threadM(0xb0844f,33),band(0x302a26,33);
#else
const M braid(0x292220,34),threadM(0xb0844f,33),band(0x302a26,33);
#endif
#ifdef HM08
#include "hm/actor.h"
#endif
#ifdef JADE
#include "jade.h"
#else
#include "portrait.h"
#endif
#include "locks.h"
#ifdef JADE_WIND
#include "wind.h"
#endif
template<class Point,class Dye>
void weave(int around,int rows,Point pt,Dye dye){
#ifdef BREEZE
 if(dye(0,0).k==33){
 silkGrid(around,rows,true,[&](float u,float v){return pt(u*TAU,v);},
 [&](float u,float v){return dye(u*TAU,v);});return;}
#endif
 vector<V> last(around+1);
 for(int j=0;j<=rows;j++){
 float v=j/float(rows);V prev,old;
 for(int i=0;i<=around;i++){
 float u=i*TAU/around;V p=pt(u,v);
 if(i&&j)quad(old,last[i],p,prev,dye(u,v).scale(.9+.17*hash2(i,j)+.09*sin(u*13+v*2)));
 old=last[i];last[i]=prev=p;}}
}
#ifdef CHIFFON
#ifdef LOOM
#include "loom.h"
#include "chiffon.h"
#else
#include "chiffon.h"
#endif

#endif
void sleeve(V p,V elbow,V hand,int j,float open,M cloth,int grade){
 V a=(elbow-p).unit(),b=(hand-elbow).unit();
#ifdef CHIFFON
 chiffon::arm(p,elbow,hand,j,cloth);
#else
 V edge=a.cross(b);if(edge.len()<.01)edge=ortho(a);
 edge=edge.unit();
 weave(48,64,[&](float u,float v){
 V axis=mix(a,b,ease(.32,.68,v)).unit(),up=edge.cross(axis);
 V c=v<.5?mix(p,elbow,v*2):mix(elbow,hand,(v-.5)*1.78);
 float width=.079+.008*cos(v*6)+.008*pulse(.2,.16,v)-.031*ease(.73,1,v)+open*.078*ease(.57,.93,v);
#ifdef JADE_WIND
 width=.062+.005*cos(v*6)+.006*pulse(.2,.16,v)-.021*ease(.73,1,v)
 +(.029+.012*sin(6*T-3*v+j))*open*ease(.45,.94,v);
#endif
 float r=width+.007*sin(9*u+3*v)+.003*sin(15*u-7*v)+.005*sinf(42*v+3*sin(2*u+v))*pulse(.53,.187,v);
#ifdef SERENE
 // Carry the fabric to the wrist and lift the cuff when the palm opens.
 float release=ease(19.45,19.85,T)*ease(.55,1,v);
 c=c+b*(.022*release);
#ifdef BREEZE
 // Extra volume hangs from the underside, with a travelling crease toward the cuff.
 V ring=edge*cos(u)+up*sin(u);
 float slack=ease(.16,.7,v)*ease(1,.91,v)*ease(19.35,20.6,T);
 float draft=sin(7*T-7*v+j);
 float drape=slack*(.23+.075*draft)*ease(.18,-.9,ring.y);
 return c+ring*(r+.025*slack*sin(6*u+3*v+draft))+
 V(j*.031*sin(6*T-4*v),-1,.49+.38*cos(6*T-4*v))*drape-Y*(.014+.066*open)*v*(1-.9*release);
#else
 return c+(edge*cos(u)+up*sin(u))*r-Y*(.014+.066*open)*v*(1-.9*release);
#endif
#else
 return c+(edge*cos(u)+up*sin(u))*r-Y*(.014+.066*open)*v;
#endif
 },[&](float u,float v){return v>.93?band:grade&&v>.91?threadM:cloth;});
 // Close the top of the sleeve with a sloped shoulder seam.
 weave(48,12,[&](float u,float v){
 V lift=-X*j*.082+Y*.062;
 float width=(.087+.008*pulse(.2,.16,0)+.007*sin(9*u)+.003*sin(15*u)+.005*sinf(3*sin(2*u))*pulse(.53,.187,0));
#ifdef JADE_WIND
 width-=.020+.002*pulse(.2,.16,0);
 lift=-X*j*.067+Y*.048;
#endif
 return p+lift*v+(edge*cos(u)+edge.cross(a)*sin(u))*(width*sqrtf(sat(1-v*v)));
 },[&](float,float){return cloth;});
#endif
#ifdef SERENE
 if(T>=19.5){
 // Shape a relaxed palm and spread the fingertips along the forearm axis.
 float fold=ease(22.08+.058*j,23.74+.058*j,T);
 V forward=(b-Y*(.18+.26*fold)).unit();
 V across=forward.cross(Y).unit()*j,normal=across.cross(forward).unit();
 Frame saved=place(hand,across,normal,forward);
 M peach(0xe4ab8c,38);
 oval({0,0,.012},{.037,.018,.047},peach,16);
 for(int i=0;i<4;i++){
 float k=i-1.5,x=k*.016,l=.066-.008*abs(k)-.006*(i==3);
 V base(x,0,.042),tip(x*(1.44-.37*fold),-.009-.032*fold,.042+l-.016*fold);
 curve(base,base+Z*.031,tip+Y*(.009+.02*fold)-Z*.018,tip,.009,peach,7,.65);
 oval(tip,V(.006),peach,8);}
 curve({-.025,0,0},{-.044,.002,.018},{-.055,-.009,.04},{-.053,-.014,.055},.014,peach,7,.54);
 F=saved;return;}
#endif
 oval(hand,V(.039,.05,.042),skin,16);
 for(int i=0;i<4;i++){
 V o=hand+V(j*.006,-.012,(i-1.5)*.017);
 curve(o,o+b*.047,o+b*.062-X*j*.017,o+b*.057-X*j*.041,.011,skin,7,.66);}
 oval(hand-X*j*.029-Z*.017,{.019,.034,.022},skin,12);
}
void tailor(V waist,V sh,V head,float run,float spread,int grade,float lean,float phase){
 M cloth(grade==2?0xdfd6bf:grade?0x73908b:0x677378,33),trim(grade?0x233638:0x373332,33),red(0x852c21,33);
 float sway=.061*run*sin(phase);
#ifdef CHIFFON
 chiffon::Wrap coat{waist,sh,sway};
 chiffon::jacket(coat,cloth);
#else
 auto coat=[&](float a,float v){
 V o=mix(waist,sh,v);
 float r=.164+.051*ease(.04,.77,v)-.117*ease(.91,1.08,v);
#ifdef JADE_WIND
 r=.145+.044*ease(.04,.77,v)-.094*ease(.86,1.04,v);
#endif
 float f=(.009*sin(12*a+3*v)+.005*sin(21*a-6*v)+.009*sin(38*v+4*sin(a*2+v))*pulse(.24,.22,v))*(1-.56*v);
 return o+V((r+f)*cos(a),.04*v-.054*powf(abs(cos(a)),4)*v*v,(.113+.028*sin(v*PI)+f)*sin(a)-sway*v*cos(a));};
 weave(96,62,coat,[&](float a,float v){return v>.965?trim:cloth;});
#ifdef JADE
 // Two overlapping lapels follow the same surface as the tunic.
 for(int side:{-1,1}){
 int steps=side==1?55:105;
 auto seam=[&](int i,float u){
 float t=i/105.f;
 float a=1.5*PI+side*(.67-1.42*t)+u*.092;
 return coat(a,.996-.73*t)+disk(a)*(.004+.0015*side);};
 for(int i=0;i<steps;i++){
 for(int j=-2;j<2;j++){
 float u=.5*j;
 quad(seam(i,u),seam(i+1,u),seam(i+1,u+.5),seam(i,u+.5),M(j==-2?0x896844:0x243442,33));}}
 }
#endif
#endif
 for(int j:{-1,1}){
 float a=PI*.5+j*.42;
 for(int i=0;i<36;i++){
 float v=i/36.f,b=v+1/36.f;
 pipe(coat(a,v),coat(a,b),.0024,trim,4,-1,false);}
 }
#ifdef JADE_WIND
#ifdef LOOM
 loom::train(waist,cloth);
#else
 wind::panels(waist,cloth,trim);
#endif

#endif
 weave(104,54,[&](float a,float v){
 float x=cos(a),z=sin(a),back=ease(-.68,.92,z);
 float f=(.013+.023*v)*sin(13*a+.67*sin(7*v-5*T)*v)+.009*sin(23*a-2*v);
 float r=.175+.095*v+f;
 float l=(grade?.685:.382)*(.73+.27*back)+.033*cos(a*3);
#ifdef JADE_WIND
 r=.158+.067*v+f*.65;
 l=(.225+.207*back)+.021*cos(a*3);
#endif
 return waist+V(r*x+v*v*(.059*sin(T*5+a)+.11*lean),-.014-l*v+v*v*(.05*sin(4*a+4*T)+.07*run),r*z+v*v*(.095+.39*spread+.115*run+.055*sin(5*T+a))+sway*v*x);
 },[&](float a,float v){return v>.952?trim:grade&&(v>.94||abs(a-1.57)<.04)?threadM:cloth;});
 weave(80,18,[&](float a,float v){
 float r=.188+.006*sin(v*16+sin(a*3)*2);
#ifdef JADE_WIND
 r-=.019;
#endif
 return waist+V(cos(a)*r,v*.114-.045+.018*cos(a),sin(a)*r*.802);
 },[&](float a,float v){return grade&&(v<.09||v>.94)?threadM:band;});
 for(int i=0;i<3;i++){
 V a=waist+V(-.124+i*.014,.034,.127);
 curve(a,a+Z*.11-Y*.12,a+X*.19+Z*.17-Y*.23,waist+V(.113,.038,.12),.004,grade?threadM:hideM,22,.97);}
 weave(72,30,[&](float a,float v){
 float r=.115-.023*v+.006*sin(16*v+sin(a*3))+.003*sin(8*a);
#ifdef JADE
 // Tuck the bottom of the scarf beneath the front seam.
 r-=(.017+.033*run)*ease(.5,0,v)*ease(-.52,-.92,sin(a));
#endif
 return sh+disk(a)*r+Y*(.003+v*.105+.017*cos(a*2+v)+.007*sin(3*a));},[&](float,float){return red;});
#ifdef BREEZE
 // Tie the two strips to a common solid knot, not to points behind the collar.
 V knot=sh+V(-.032,.064,.091);
 oval(knot,{.057,.05,.055},red,24);
 for(int j:{-1,1}){
 V path[65];path[0]=knot+X*(.012*j);
 for(int i=1;i<=64;i++){
 float u=i/64.f,s=T-.46*u;
 float wave=7.6*s-4*u+.96*j;
 V dir(-.19+.15*j+.31*sin(wave*.72)*u,
       -.19+.45*sin(wave)+.18*sin(4.3*s+j)+.09*spread,1);
 path[i]=path[i-1]+dir.unit()*((1.05+.18*j)/64);}
 silkGrid(14,64,false,[&](float k,float u){
 int i=roundf(u*64);float w=2*k-1;
 float roll=.62*sin(6*T-7*u+j)*u+.22*j;
 V forward=(path[min(64,i+1)]-path[max(0,i-1)]).unit();
 V across=forward.cross(X*cos(roll)+Y*sin(roll)).unit();
 float halfWidth=.027+.022*sin(PI*u)+.009*ease(.75,1,u);
 return path[i]+across*(w*halfWidth)+forward.cross(across)*(.005*sin(w*5+7*u-4*T))
 -forward*(.06*w*w*powf(u,9));},
 [&](float k,float u){return red.scale(k<.08||k>.92?1.45:1.08);});
 }
#else
 for(int j:{-1,1}){
 auto scarf=[&](float v,float w){
 float h=v*9-5*T+j;
 return sh+V(-.068-v*(j*.131+.27*lean+.147)+v*.105*sin(h)+.026*w*cos(h),.063+v*(.080*sin(h+1.4)-.14-.105*run)+.034*w+.008*cos(5*w+h),.118+v*(.77+.19*j+.21*spread)+.03*w*sin(h));};
 for(int i=0;i<44;i++)for(int k=0;k<9;k++){
 float v=i/44.f,b=v+1/44.f,w=k/4.5f-1,u=w+1/4.5f;
 quad(scarf(v,w),scarf(v,u),scarf(b,u),scarf(b,w),red.scale(k==0?2:1.3));}}
#endif
 Look g=focus(T);
 V right=disk(g.yaw),back=right.cross(Y);
 Frame body=place(head,right,Y*cos(g.pitch)+back*sin(g.pitch),back*cos(g.pitch)-Y*sin(g.pitch));
 cranial=F;head=V(0);
#ifdef HM08
 meshHead();
#else
 portrait(head,run,lean,grade);
#endif
 V tie=head+V(.003,.116,.038);
 auto hair=[&](float a,float v){
 float h=sin(a),c=cos(a),fore=ease(-.43,-.91,h);
 float y=mix(-.006f-.049f*h,.061f+.004f*sin(a*7),fore)+.002*sin(19*a);
 V start=head+V(.079*c*(1-.16*sat(h)),y,h*(h<0?.092:.062));
 V arch=head+V(.102*c,.095+.015*h,.152*h);
 V top=head+V(.039*c,.154+.008*h,.022+.063*h);
 float t=1-v;
 return start*(t*t*t)+arch*(3*v*t*t)+top*(3*v*v*t)+(tie+disk(a)*.022)*(v*v*v);};
 weave(150,38,hair,[&](float a,float v){return M(braid.c*.68,42);});
 for(int i=0;i<369;i++){
 float a=TAU*i/369;
 V b=hair(a,0);M shade=M(braid.c*(.48+hash2(i,5)),42);
 for(int j=1;j<=23;j++){
 float v=j/23.f;V p=hair(a+.043*sin(4*v+i*.1)*v,v)+disk(a)*(.001+.002*hash2(i,22)+.002*sin(13*a+v))*sinf(v*PI);
 pipe(b,p,.00066,shade,4,-1,false);b=p;}}
#ifdef JADE
 fringe();
#else
 for(int i=0;i<87;i++){
 float a=.29+hash2(i,1)*2.6;
 V root=hair(a,.43),end=hair(a,0)-Y*(.021+.052*hash2(i,2));
 curve(root,hair(a,.14)+Z*.014,hair(a,.01)+Z*.008,end+X*.014*sin(4*T+a)+Z*.012,.00142,braid,12);}
 for(int i=0;i<29;i++){
 float a=4.712+(hash2(i/5,11)-.5)*1.57+.065*hash2(i,82);
 V begin=hair(a,.32),mid=hair(a+.23,.07);
 V end=hair(a+.39,0)+V(0,-.008-.028*hash2(i,8),-.002);
 curve(begin,mid-Z*.017,mid-Z*.013-Y*.045,end,.00044,braid,20,.12);}
 for(int i=0;i<82;i++){
 float k=hash2(i,71),a=4.7+(i%2?1:-1)*k*.99;
 V root=hair(a,.46),tip=hair(a,0)+V(.023*sin(a*4),-.002-.022*hash2(i,45),-.002);
 curve(root,hair(a+.09,.22)-Z*.01,hair(a+.12,.08)-Z*.011,tip,.00059,braid.scale(.55+k),18);}
 for(int j:{-1,1})for(int i=0;i<32;i++){
 float f=hash2(i,6),u=hash2(i,5);
 V a=hair(4.71239+j*(.89+.22*f),.28);
 curve(a,head+V(.085*j,.024,-.067),head+V(.08*j,-.082,-.066+.037*f),head+V(j*(.086+.017*f),-.076-.171*u,-.022+.105*run+.042*sin(T*6+3*u)),.00089,braid.scale(.46+f),22);}
 #endif
 oval(tie+Y*.035,{.036,.033,.033},braid,38);
 for(int i=0;i<72;i++){
 V u=disk(i*2.4);
 curve(tie+u*.019,tie+u*.051+Y*.04,tie+u*.031+Y*.067,tie+Y*.065,.0018,braid.scale(.48+hash2(i,9)),13,.6);}
 for(int i=0;i<4;i++)pipe(tie+Y*.005*i,tie+Y*(.005*i+.006),.04,i==2?threadM:grade?bronze:red,24);
 if(grade)pipe(tie-X*.127+Y*.035,tie+X*.122+Y*.068,.005,gold,10);
 pony(tie,run,spread,lean);
 F=body;
}
