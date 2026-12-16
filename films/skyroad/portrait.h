// Head-local measurements in millimetres. The front points down -Z.
// Control sections from the chin to the skull, with shared contours for lids and lips.
float contour(float y,int col){
 static const float S[][4]={{-109,2,77,76},{-106,17,91,51},{-98,32,97,23},{-78,54,94,-21},{-55,66,95,-54},{-28,73,96,-74},{-9,76,96,-88},{14,75,98,-94},{40,74,99,-92},{66,69,92,-83},{88,56,74,-66},{106,36,48,-42},{116,1,5,4}};
 int i=0;while(i<11&&y>S[i+1][0])i++;
 float d=S[i+1][0]-S[i][0],u=sat((y-S[i][0])/d);
 int a=max(0,i-1),b=min(12,i+2);
 float m=d*(S[i+1][col]-S[a][col])/(S[i+1][0]-S[a][0]);
 float n=d*(S[b][col]-S[i][col])/(S[b][0]-S[i][0]);
 return mix(S[i][col],S[i+1][col],smooth(u))+u*(1-u)*(m*(1-u)-n*u);
}
float mouthLine(float x){return -60+.39*cos(.36*x)+.033*x+1.04*powf(sat(abs(x)/23),4);}
float relief(float x,float y){
 float u=abs(x),m=y-mouthLine(x);
 return -6*pulse(32,19,u)*pulse(0,11,y)+5.5*pulse(33,22,u)*pulse(14+u*.09,8,y)
 +7.2*pulse(42,21,u)*pulse(-21,22,y)+4*pulse(0,23,u)*pulse(-86,10,y)
 -2.4*pulse(49,14,u)*pulse(-51,16,y)+12*pulse(0,8.4,u)*pulse(-16,27,y)+12*pulse(0,10,u)*pulse(-32,8.7,y)
 +7*pulse(11,5,u)*pulse(-35,6,y)-2.1*pulse(9,3,u)*pulse(-38,2,y)
 +2*pulse(4,2.8,u)*pulse(-47,7,y)+3.8*pulse(0,22,u)*pulse(-57,17,y)
 +pulse(0,18,u)*(3*pulse(3,3,m)+3.6*pulse(-4,3.4,m)-1.7*pulse(0,1,m));}
float front(float x,float y){
 float w=contour(y,1),d=contour(y,2),back=contour(y,3);
 float arc=sqrtf(sat(1-x*x/(w*w)));
 return mix(.5f*(d+back),d,arc)+relief(x,y)*ease(.1,.64,arc);}
V atFace(float x,float y,float raise=0){return V(x,y,-front(x,y)-raise)*.001;}
void portrait(V head,float run,float lean,int grade){
 Frame before=place(head);
 M flesh(0xc59172,38),dark(0x2a1918,39);
 const int W=208,H=196; V last[W+1];
 for(int j=0;j<=H;j++){
 float y=-109+225.f*j/H,w=contour(y,1),d=contour(y,2),b=contour(y,3);
 V old,left;
 for(int i=0;i<=W;i++){
 float a=i*TAU/W,x=w*cos(a),s=sin(a);
 V p=s<0?atFace(x,y):V(x,y,-mix((b+d)*.5f,b,s))*.001;
 if(i&&j){
 float blush=pulse(44,18,abs(x))*pulse(-23,17,y);
 float under=pulse(31,19,abs(x))*pulse(0,9,y);
 V tint=mix(flesh.c,rgb(0xbc6553),.32*blush+.24*pulse(0,14,x)*pulse(-30,12,y));
 if(s<0)tint=tint*(1-.39*under-.43*pulse(9,4,abs(x))*pulse(-38,2,y));
 // Keep the scalp under the swept hair, including the rear hairline.
 bool scalp=y>78 || (s>.24 && y>-45*s);
 quad(old,last[i],p,left,scalp?braid:M(tint,38));}
 old=last[i];last[i]=left=p;}}
 // eyelid closure follows the corneal surface; the highlight vanishes at closure.
 float blink=0;
 for(float center:{1.19f,4.97f,9.81f,15.42f,20.6f,24.8f})
 blink=max(blink,ease(center-.081,center,T)*ease(center+.13,center+.017,T));
 float gaze=1.92*sinf(lean)+.86*sin(1.61*T)+.65*run;
 for(int sign:{-1,1}){
 V ear=V(.074*sign,-.014,.002);
 oval(ear,{.011,.03,.016},flesh,28);
 oval(ear+X*sign*.008,{.0037,.019,.011},M(0xad6955,38),24);
 for(int k=0;k<31;k++){
 auto helix=[&](float a){return ear+V(sign*.01,.024*cos(a),.012*sin(a));};
 pipe(helix(k*.171),helix((k+1)*.171),.0023,flesh,7);}
 auto lid=[&](float u,float v){
 float x=30+u*15,arch=powf(sat(1-u*u),.74);
 float y=.4+u*1.15+arch*(v*(8.94+.34*sign)*(1-.994*blink)-4.14+blink*1.76);
 return atFace(sign*x,y,.82+arch*(1.4+3.1*sin(PI*v)*(1-blink)));};
 for(int i=0;i<56;i++){
 float u=i/28.f-1,t=u+1/28.f;
 for(int k=0;k<18;k++){
 float v=k/18.f,h=v+1/18.f;
 V p=lid(u,v);float l=hypotf(u*15+.41-gaze*sign,p.y*1000-1.2);
 M eye=l<2.95?M(0x100e0d,39):l<6.3?M(0x472a1c,39):M(0xd6c4ac,39);
 quad(p,lid(t,v),lid(t,h),lid(u,h),eye.scale(.87-.42*v));}
 for(int k:{0,1}){
 V p=lid(u,k),q=lid(t,k);
 pipe(p,q,k?.00087:.00049,k?dark:M(0x954d3a,38),6,-1,false);
 V o=V(0,k?.0036+.006*blink:-.0023,.002);
 quad(p+Z*.0002,q+Z*.0002,q+o,p+o,M(0xbc7e64,38));
 if(k&&abs(u)<.86)pipe(p+o-Y*.00057,q+o-Y*.00057,.00036,M(0x754034,38),5,-1,false);
 if(k&&i%2==0)pipe(p,p+Y*.001-Z*(.0015+.001*u)+X*sign*.0008,.00026,dark,4,.00006,false);}
 V brow=atFace(sign*(12+42*i/56.f),11.3+sign*.73+5.55*sin(2.75*i/56.f),1.2);
 for(int k=0;k<4;k++){
 V p=brow+Y*(.0044*(hash2(i,k)-.5)*(1-.39*u));
 curve(p,p+X*sign*.002+Y*.002,p+X*sign*.004+Y*.002,p+X*sign*.006+Y*(.001-.0026*u)+Z*.003,.00039,dark,4,.12);}}
 oval(lid((.13+gaze/15)*sign,.61)-Z*.0006,V(.00083*(1-blink)),glow({1.4,1.2,.98}),10);
 oval(atFace(sign*9,-38,.19),{.003,.0013,.0009},M(0x5c2c23,38),16);}
 for(int i=-40;i<40;i++){
 auto lip=[&](int k,float v){
 float x=k*.56,h=sat(1-x*x/508);
 return atFace(x,mouthLine(x)+v*h*(v<0?7:4.6+1.8*pulse(6,4,abs(x))),.32);};
 for(int j=-8;j<8;j++){
 float v=j*.125;
 quad(lip(i,v),lip(i+1,v),lip(i+1,v+.125),lip(i,v+.125),M(j<0?0xac6652:0x925347,38));}
 pipe(lip(i,0),lip(i+1,0),.00062,M(0x502822,39),6,-1,false);}
 F=before;}
