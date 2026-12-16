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
void traveller(V origin,float yaw,float phase,float run,float tuck,float crouch,float spread,int grade,float lean=0){
 Frame oldf=place(origin,disk(yaw),Y,disk(yaw+PI/2));
 M silk=grade==0?linen:grade==1?M(0xaac9c2):M(0xebe6d5);
 float w=cosf(phase),q=sinf(phase);
 V waist(.026*run*q,.949-.09*run-.044*run*cosf(phase*2)-crouch-.093*tuck,0);
 V shoulders=waist+V(-lean*.18,.493-.034*run-.056*crouch,-.129*run-.084*tuck-.39*crouch);
 V head=shoulders+Y*.232-Z*.048;
 for(int j:{-1,1}){
 float a=j*w,sw=max(0.f,-q*j),stance=max(0.f,q*j);
 V hip=waist+X*j*.101;
 V lower=V(j*.071,.097,j*.261);
 V sprint=V(j*.113,.097+.51*sw*sw+.044*powf(a,6),-.476*a+.124*sw);
 V foot=mix(lower,sprint,run)+V(j*tuck*.05,tuck*(j>0?.12:.4),j*tuck*.11);
 V delta=foot-hip;
 V toward=V(j*.18,0,-1);V bend=(toward-delta.unit()*toward.dot(delta.unit())).unit();
 V knee=(hip+foot)*.5+bend*sqrtf(max(.003f,.451f*.451f-delta.dot(delta)*.25f));
 loopBody(hip,knee,.115,.083,ink);
 oval(knee,V(.087),ink,10);
 loopBody(knee,foot,.081,.053,hideM);
 for(int l=1;l<7;l++)pipe(mix(knee,foot,l*.117f),mix(knee,foot,l*.117f+.033f),.089-.0037*l,l==1?bronze:linen.scale(.57),9);
 float tilt=sw*run*.98+.29*tuck;
 V toe=V(0,-sin(tilt),-cos(tilt)),up=X.cross(toe);
 Frame ff=place(foot,X,up,-toe);
 oval({0,-.031,-.049},{.074,.06,.155},hideM,12);
 oval({0,-.083,-.055},{.081,.022,.161},ink,12);
 oval(V(0),{.067,.085,.079},hideM,10);F=ff;
 V sh=shoulders+V(j*.189,-.032,-.061*a*run);
 V e=sh+V(j*(.083+.203*spread),-.272+.198*spread+.086*abs(a)*run,.102+.251*a*run+.119*tuck);
 V hand=e+V(j*(.013+.228*spread),-.239+.198*run+.168*spread-.174*a*run,-.204*run+.159*a*run+.109*spread);
 loopBody(sh,e,.114,.081,silk);oval(sh,V(.111),silk,12);oval(e,V(.085),silk,10);
 loopBody(e,mix(e,hand,.72f),.094,.084+.083*spread,silk);
 pipe(mix(e,hand,.65f),mix(e,hand,.74f),.089+.083*spread,ink,12);
 pipe(mix(e,hand,.73f),hand,.046,hideM,9);
 oval(hand,V(.045,.069,.053),skin,12);
 }
 loopBody(waist,shoulders,.164,.219,silk,.673);
 oval(shoulders-Y*.023,{.211,.078,.116},silk,16);
 pipe(waist-Y*.04,waist+Y*.056,.177,hideM,22);
 pipe(waist+Y*.024,waist+Y*.04,.18,bronze,24);
 auto robe=[&](float a,float u){
 float r=.161+.131*u+.018*u*sinf(13*a+T*3);
 return waist+V(r*cosf(a)+u*u*.066*sin(6*T+a),-.038-u*(grade?.61:.36)+u*u*(.076*sin(5*a+T*4)+.094*run),r*sinf(a)+u*u*(.21+.39*spread+.087*sin(T*6+a)));};
 for(int k=0;k<52;k++)for(int l=0;l<6;l++){
 if(k>29&&k<49&&l>=2)continue;
 float a=k*TAU/52,b=a+TAU/52,v=l/6.f,u=v+1/6.f;
 quad(robe(a,v),robe(b,v),robe(b,u),robe(a,u),l==5?ink:k==11||k==15?bronze:silk);}
 pipe(shoulders,head,.077,skin,10);
 oval(head,V(.126,.171,.138),skin,18);
 oval(head+V(0,.042,.025),V(.145,.159,.151),sable,20);
 oval(head+V(0,.182,.075),V(.094,.092,.11),sable,16);
 pipe(head+V(0,.122,.072),head+V(0,.154,.072),.101,bronze,16);
 for(int i=0;i<33;i++){
 float x=.067*sin(i*2.4),z=.061*cos(i*2.4);
 V p=head+V(x,.15,z+.095);
 curve(p,p+V(.03,.103,.23),head+V(x,.036+.118*sin(T*7),.31),head+V(x+.101*sin(T*6)+.13*lean,-.451+.114*sin(T*5.2+i*.06),.616+.13*hash2(i,7)),.019,sable.scale(.67+hash2(i,3)),9);}
 pipe(shoulders+Y*.013,shoulders+Y*.122,.138,rust,18,.116);
 for(int j:{-1,1}){
 auto scarf=[&](float u){return shoulders+V(-u*(j*.123+.293*lean)+.112*u*sin(11*u-T*5),.067+(.135*sin(8*u-6.8*T)+.088*j-.13*run)*u,.105+u*(1.03+.27*j+.24*spread));};
 for(int k=0;k<26;k++){
 V a=scarf(k/26.f),b=scarf((k+1)/26.f);V l=V(.047,.063*cos(k*.35-T*4),0);
 quad(a,b,b+l,a+l,rust.scale(1.43));}}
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
