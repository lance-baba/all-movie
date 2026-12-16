void sigil(V p,float r,float phase,M glowM,int arms=12){
 ring(p,X,Y,r,r*.009,glowM,96);ring(p,X,Y,r*.94,r*.0028,glowM,80);
 ring(p,X,Y,r*.71,r*.005,glowM,80);
 for(int i=0;i<arms;i++){
 V a=dir(i*TAU/arms+phase),b=a.cross(Z);
 V q=p+a*r*.825;
 for(int k=-1;k<=1;k++){
 V u=q+a*(k*r*.035);
 if((i>>int(k+1))&1)pipe(u-b*r*.064,u+b*r*.064,.007*r,glowM,4);
 else for(int j:{1,-1})pipe(u+b*j*r*.012,u+b*j*r*.062,.007*r,glowM,4);}
 V z=dir((i+.5)*TAU/arms+phase);
 pipe(p+a*r*.71,p+z*r*.536,.004*r,glowM,4);
 pipe(p+dir((i+1)*TAU/arms+phase)*r*.71,p+z*r*.536,.004*r,glowM,4);
 }
}
void flyingBlade(V p,V d,float k,float rotation,M hue){
 d=d.unit();V side=ortho(d),x=side*cosf(rotation)+side.cross(d)*sinf(rotation);
 Frame back=place(p,x*k,d*k,x.cross(d)*k);
 for(int j:{-1,1}){
 V a(.102*j,0,0),b(.071*j,1.93,0),top(0,2.34,0);
 for(int h:{-1,1}){
 V r(0,0,.043*h);
 quad(a,b,r+Y*1.93,r,h>0?M(0x8da9ae,METAL):M(0x486277,METAL));
 tri(b,top,r+Y*1.93,stone);}
 pipe(b,top,.009,hue,4);pipe(a,b,.009,hue,4);
 curve(V(0),{j*.12,.08,0},{j*.23,-.17,0},{j*.34,.07,0},.067,gold,5,.21);
 }
 pipe(-Y*.51,V(0),.042,ebony,6);pipe(-Y*.53,-Y*.44,.068,gold,8);
 oval({0,.038,0},V(.094),bronze,6);
 F=back;
}
void bolt(V a,V b,float w,int n){
 V o=a;
 for(int i=1;i<=n;i++){
 V p=mix(a,b,i/float(n))+ball()*R(0,w*17)*sinf(PI*i/n);
 pipe(o,p,w,glow({2.1,3.29,9.55}),4);
 if(n>11&&i%4==1)bolt(o,o+(b-a)*.19+ball()*w*78,w*.39,8);o=p;
 }}
void trial(){
 atmosphere({-.47,.68,-1},{.33,.35,.88},{.16,.186,.36},{.077,.105,.218},{.018,.009,.035},.014);
 panel({0,-24,-100},X*1400,Z*1500,M(0,26));
 peaks(66,195,0x323c61);
 for(int j:{-1,1})for(int i=0;i<32;i++){
 float z=i*8;
 V p(j*R(13,41),R(4,24),-z);
 if(i%4==0)isle(p-Y*17,9,29);
 flyingBlade(p,V(R(-.31,.31),-1,R(-.33,.33)),R(9,20),R(0,PI),glow({.116,.43,1.3}));
 }
}
void fourth(float t){
 float s=t*14+4*t*t*.23;
 V a(3*sin(.97*t),3+2.6*sin(1.26*t),-s);
 flash=0;
 for(float f:{1.77f,4.78f,8.68f,10.57f}){
 float l=t-f;
 flash+=pulse(0,.106,l)*1.4+pulse(.23,.063,l)*.71;
 if(l>-.096&&l<.31){
 seed=3909+int(6*l)+int(f*21);
 V p(17*sin(4.3*f),-3,-s-36);
 bolt(p+V(-17,64,-2),p,.162,34);}}
 float end=ease(9,12,t);float roll=.23*sin(2.12*t)*(1-end);
 camera(a,a+V(.14*cos(t),.13*cos(t*1.26)+end*.076,-1),roll,.98+.18*pulse(7.7,2.1,t));
 seed=412;for(int i=0;i<860;i++){
 V p=a+V(R(-13,13),fmodf(R(0,18)+180-10*T,18)-9,-fmodf(R(0,28)+28*30-17*t,28));
 pipe(p,p+V(.02,-.42,.12),.004,M(V(.42,.62,.95),LIGHT),3);}
 for(int k=0;k<3;k++){
 V p(0,4,-(185+35*k));float r=15+2*k;
 sigil(p,r,t*.36*(k==1?-1:1),k==0?ice:ember);}
 riding(t,.26*(1-ease(3,5,t))+1.47*ease(7,9.11,t),.33*(1-end),-.16*pulse(6.2,1.19,t));
}
