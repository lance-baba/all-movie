// Head-local measurements in millimetres. The front points down -Z.
// Control sections from the chin to the skull, with shared contours for lids and lips.
float contour(float y,int col){
 static const float original[][4]={{-105,.1,84,83},{-103,8,91,64},{-94,19,95,29},{-78,38,94,-18},{-55,56,95,-49},{-28,71,96,-74},{-9,76,96,-88},{14,75,98,-94},{40,74,99,-92},{66,69,92,-83},{88,56,74,-66},{106,36,48,-42},{116,1,5,4}};
#ifdef JADE_PROFILE
 // Shorter lower face, with a broad rounded base and the same cheek anchors.
 // Keep eye spacing and forehead. Round the tip while tapering below the cheek.
 static const float revised[][4]={
 {-98,.1,72,71},{-96,13,79,49},{-90,23.5,84,16},{-78,36,83.5,-17},
 {-55,49,86.5,-45},{-28,66.5,90,-71},{-9,74,93,-88},{14,75,96,-94},
 {40,74,99,-92},{66,69,92,-83},{88,56,74,-66},{106,36,48,-42},{116,1,5,4}};
 const auto& S=refineProfile?revised:original;
#else
 const auto& S=original;
#endif
#ifdef JADE_PROFILE
 if(refineProfile&&col==1&&y<=-96){
 // Tangent of the chin flattens towards the centre.
 float h=sat((y+98)*.5f);
 return sqrtf(.01f+h*(220.f-51.01f*h));
 }
#endif
 int i=0;while(i<11&&y>S[i+1][0])i++;
 float d=S[i+1][0]-S[i][0],u=sat((y-S[i][0])/d);
 int a=max(0,i-1),b=min(12,i+2);
 float m=d*(S[i+1][col]-S[a][col])/(S[i+1][0]-S[a][0]);
 float n=d*(S[b][col]-S[i][col])/(S[b][0]-S[i][0]);
 return mix(S[i][col],S[i+1][col],smooth(u))+u*(1-u)*(m*(1-u)-n*u);
}
float joy(){
#ifdef SERENE
 return 1.36*ease(19.55,20.63,T)*ease(23.58,21.72,T)+.18*ease(22.51,23.58,T);
#endif
 return screenTest?ease(1.72,2.45,T):pulse(21.15,1.41,T);}
float mouthLine(float x){return -57+.018*x+(.93+3.6*joy())*powf(sat(abs(x)/20),2);}
float relief(float x,float y){
 float u=abs(x),m=y-mouthLine(x);
 return -1.5*pulse(32,20,u)*pulse(0,13,y)+3*pulse(32,25,u)*pulse(18,11,y)
 +(5+2.1*joy())*pulse(41,26,u)*pulse(-22+3*joy(),24,y)+2*pulse(0,20,u)*pulse(-84,12,y)
 +9*pulse(0,8,u)*pulse(-15,26,y)+7.6*pulse(0,8.7,u)*pulse(-31,8.4,y)
 +2*pulse(8,6,u)*pulse(-34,5,y)+2*pulse(0,22,u)*pulse(-54,17,y)
 +pulse(0,16,u)*(1.7*pulse(3,3,m)+2*pulse(-4,3,m));}
float front(float x,float y){
 float w=contour(y,1),d=contour(y,2),back=contour(y,3);
 float arc=sqrtf(sat(1-x*x/(w*w)));
 return mix(.5f*(d+back),d,arc)+relief(x,y)*ease(.1,.64,arc);}
V atFace(float x,float y,float raise=0){return V(x,y,-front(x,y)-raise)*.001;}
void portrait(V head,float run,float lean,int grade){
 Frame before=place(head);
 M flesh(0xfbd3b6,38),dark(0x241827,39);
 const int W=208,H=196; V last[W+1];
 for(int j=0;j<=H;j++){
 float y=-105+221.f*j/H;
#ifdef JADE_PROFILE
 if(refineProfile&&y<-55){
 float t=(y+105)/50.f;
 y=-98+43*t*(.2f+.8f*t);
 }
#endif
 float w=contour(y,1),d=contour(y,2),b=contour(y,3);
 V old,left;
 for(int i=0;i<=W;i++){
 float a=i*TAU/W,x=w*cos(a),s=sin(a);
 V p=s<0?atFace(x,y):V(x,y,-mix((b+d)*.5f,b,s))*.001;
 if(i&&j){
 float blush=pulse(44,18,abs(x))*pulse(-23,17,y);
 float under=pulse(31,19,abs(x))*pulse(0,9,y);
 V tint=mix(flesh.c,rgb(0xf68a78),.35*blush+.14*pulse(0,14,x)*pulse(-30,12,y));
 if(s<0)tint=tint*(1-.1*under-.12*pulse(9,4,abs(x))*pulse(-38,2,y));
 // Keep the scalp under the swept hair, including the rear hairline.
 bool scalp=y>78 || (s>.24 && y>-45*s);
 quad(old,last[i],p,left,scalp?braid:M(tint,38));}
 old=last[i];last[i]=left=p;}}
 float blink=focus(T).blink;
 for(int sign:{-1,1}){
 V ear=V(.074*sign,-.014,.002);
 oval(ear,{.011,.03,.016},flesh,28);
 oval(ear+X*sign*.008,{.0037,.015,.009},M(0xdb8a78,38),24);
 auto earPt=[&](float y,float z){return ear+V(sign*.012,y*.001,z*.001);};
 curve(earPt(-11,2),earPt(8,-1),earPt(8,12),earPt(15,6),.0018,M(0xf7b592,38));
 curve(earPt(9,7),earPt(16,0),earPt(9,-9),earPt(5,-7),.0012,M(0xba685f,39));
 oval(earPt(-3,-7),{.002,.006,.005},M(0xf6ba9b,38),16);
 for(int k=0;k<31;k++){
 auto helix=[&](float a){return ear+V(sign*.01,.024*cos(a),.012*sin(a));};
 pipe(helix(k*.171),helix((k+1)*.171),.0023,flesh,7);}
 auto lid=[&](float u,float v){
 float x=31+u*18,arch=powf(sat(1-u*u),.74);
 float y=1+u*2.45+arch*(v*15.3*(1-blink)*(1-.1*joy())-6.7+blink*3.6+2.1*joy());
 return atFace(sign*x,y,.51+arch*(1.5+1.6*sin(PI*v)*(1-blink)));};
 auto brow=[&](float u,float offset){
 float arch=powf(sat(1-u*u),.58);
 float y=19+3.55*u+3*sin(2.8*(u+1)*.5)+13*focus(T).up+joy()*(1.5-1.8*u);
 return atFace(sign*(33+22*u),y+offset*arch*(2.32-.68*u),.72);};
 for(int i=0;i<64;i++){
 float u=i/32.f-1,t=u+1/32.f;
 for(int k=0;k<18;k++){
 float v=k/18.f,h=v+1/18.f;
 quad(lid(u,v),lid(t,v),lid(t,h),lid(u,h),M(V(1-.35*v),41));}
 float w=sqrtf(sat(1-u*u));
 pipe(lid(u,1),lid(t,1),.00049+.00123*w+.00026*u,dark,7,-1,false);
 if(u>.28||u<-.72)pipe(lid(u,0),lid(t,0),.00039,M(0x774441,39),5,-1,false);
 if(abs(u)<.87){
 auto crease=[&](float u){V a=lid(u,1)*1000;return atFace(a.x,a.y+3.6+blink*3,.35);};
 pipe(crease(u),crease(t),.00026,M(0xc67d70,39),5,-1,false);}
 quad(brow(u,-1),brow(t,-1),brow(t,1),brow(u,1),dark);}
 V end=lid(.82,1);
 curve(end,end+X*sign*.003,end+X*sign*.006+Y*.001+Z*.003,end+X*sign*.009+Y*.005+Z*.005,.00114,dark);
 curve(atFace(sign*4,-35,.31),atFace(sign*6,-34,.41),atFace(sign*7,-34,.42),atFace(sign*8,-35,.28),.00057,M(0xad594a,39));}
 for(int i=-40;i<40;i++){
 auto lip=[&](int k,float v){
 float x=k*.49,h=sat(1-x*x/386);
 return atFace(x,mouthLine(x)+v*h*(v<0?4:2.8),.39);};
 for(int j=-4;j<4;j++){
 float v=j*.25;
 quad(lip(i,v),lip(i+1,v),lip(i+1,v+.25),lip(i,v+.25),M(j<0?0xf8a89b:0xe48c80,38));}
 pipe(lip(i,0),lip(i+1,0),.00076,M(0x683036,39),6,-1,false);}
 F=before;}
// Curved locks in head space. Each cross section is a flattened ellipse.
void fringe(){
 auto lock=[](V a,V b,V c,V e,float radius,int hue){
 // Delay the tips behind a change of gaze. Roots stay attached.
 float inertia=focus(T-.115).yaw-focus(T).yaw;
 float wind=sin(T*2.83+a.x*.052)+.36*sin(T*5.12+a.z*.041);
 float drift=(2.3*wind+22*inertia)*ease(55,-75,e.y);
 e=e+X*drift-Z*(1.8*wind);c=c+X*(drift*.44);
 V last[15];
 for(int i=0;i<=30;i++){
 float t=i/30.f,s=1-t;
 V p=a*s*s*s+b*3*s*s*t+c*3*s*t*t+e*t*t*t;
#ifdef BREEZE
 float freedom=ease(75,-67,e.y);
 float gust=sin(7.4*T-4*t+a.x*.043)+.5*sin(4.3*T-3*t);
 float sway=t*t*freedom;
 p=p+V((a.x<0?-1:1)*(9+6*gust),7*gust,29+17*gust)*sway;
#endif
 V axis=((b-a)*s*s+(c-b)*2*s*t+(e-c)*t*t).unit();
 V right=axis.cross(Z).unit(),out=axis.cross(right);
 float w=radius*(.8+.45*sin(PI*t))*powf(s,.78);
 V prev,old;
 for(int j=0;j<=14;j++){
 float u=TAU*j/14;
 V q=(p+(right*cos(u)+out*(.55*sin(u)))*w)*.001;
 float ribbon=.82+.22*cos(3*u+.5*t)+.085*sin(7*u);
 if(i&&j)quad(old,last[j],q,prev,M(hue,44).scale(ribbon));
 old=last[j];last[j]=prev=q;}}};
 for(int side:{-1,1}){
 float s=side;
 for(int i=0;i<5;i++){
 float x=i*5;
 lock({s*(36+x),93,-58},{s*(81+x*.3),76,-81+x},{s*(65+x),-1,-61+x},{s*(66+x*.9+4*sin(T*3+i)),-70-i*14,-29+x+9*sin(T*3+i)},11-i,0x192034);}
 for(int i=0;i<4;i++){
 float k=i*9;
 lock({-14+s*k*.4,101,-59},{-14+s*(28+k),100,-112+k*.48},{s*(65+k*.32),55,-96+k*.44},{s*(52+k*.7),3+k,-86+k*.97},13-i,0x202439);}}
 for(int i=0;i<13;i++){
 float a=.33+i*.206;
 float x=cos(a),z=sin(a);
 lock({65*x,47,82*z},{90*x,20,99*z},{69*x,-40,94*z},{54*x,-65-15*z,72*z},13,0x161621);}
 // Soft broken crescent framing the part, with a few flyaways.
 lock({-19,97,-69},{-51,102,-99},{-68,65,-89},{-70,1,-62},13,0x1d1f34);
 lock({-18,96,-68},{23,115,-97},{62,74,-90},{62,23,-73},16,0x20243a);
 for(int side:{-1,1}){
 float u=side;
 lock({u*47,79,-67},{u*87,61,-89},{u*54,-16,-93},{u*62,-83,-73},3,0x202135);
 lock({u*39,90,-61},{u*79,76,-92},{u*93,8,-54},{u*95,-48,-41},1.2,0x252334);
 lock({u*47,92,-63},{u*89,71,-90},{u*71,-50,-92},{u*94,-111,-63},1.6,0x1b1c2a);}
 lock({-21,104,-54},{-29,89,-124},{12,62,-111},{1,15+2*sin(T*4),-107},12,0x24263c);
 lock({-23,104,-54},{-48,84,-110},{-21,59,-114},{-46,12,-96},9,0x1e2133);
 lock({-20,99,-68},{-15,76,-122},{33,64,-111},{40,20,-99},7,0x202337);
 lock({-24,100,-59},{-29,68,-123},{-3,56,-119},{-14,24,-106},4,0x1d2130);
}
