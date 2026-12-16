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
 for(int j:{-1,1}){V side=Z*j;for(int h:{-1,1}){V a=side*.045+X*h*.009;pipe(a,a+Y*1.87,.0035,gold,5);pipe(a+Y*.21,a+Y*1.11,.0019,hue,4);}}
 for(int j:{-1,1}){
 V a(.084*j,0,0),b(.055*j,1.93,0),top(0,2.34,0);
 for(int h:{-1,1}){
 V r(0,0,.043*h);
 quad(a,b,r+Y*1.93,r,h>0?M(0x8da9ae,METAL):M(0x486277,METAL));
 tri(b,top,r+Y*1.93,stone);}
 pipe(b,top,.002,hue.scale(.32),5);pipe(a,b,.002,hue.scale(.32),5);
 curve(V(0),{j*.12,.08,0},{j*.23,-.17,0},{j*.34,.07,0},.023,bronze,16,.21);
 }
 for(int j:{-1,1}){for(int k=0;k<15;k++){V a=Y*(.11+.112*k)+Z*j*.045;V b=a+Y*.043;pipe(a,b+X*.026,.003,bronze,5);pipe(a,b-X*.026,.003,bronze,5);}ring(Z*j*.059,X,Y,.062,.008,gold,24);oval(Z*j*.066,V(.025),hue,8);}for(int k=0;k<9;k++)pipe(-Y*(.12+.039*k),-Y*(.13+.039*k),.046,bronze,10);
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
 atmosphere({-.47,.68,-1},{.73,.75,1.26},{.16,.186,.36},{.077,.105,.218},{.018,.009,.035},.019);
 panel({0,-24,-100},X*1400,Z*1500,M(0,26));
 ridge();
 for(int j:{-1,1})for(int i=0;i<32;i++){
 float z=i*8;
 V p(j*R(13,41),R(4,24),-z);
 if(i%4==0)isle(p-Y*17,9,29);
 if(i%3==1){unsigned restore=seed;V q=p+X*j*9-Y*19;float height=R(8,17);karst(q,{8,height,9},0x484754,52);twig(q+Y*(height*.93),Y*3+X*2,.25,4,0x932919);seed=restore;}
 if(i%4==2||i%7==1)continue;
 flyingBlade(p+Y*max(0.f,18.f-p.y),V(R(-.48,.48),-1,R(-.49,.49)),R(9,20),R(0,PI),glow({.27,.54,1.03}));
 }
}
void fourth(float t){
 float slow=ease(4.3,8.66,t);
 float t1=t-2*slow;
 float s=t1*14+t1*t1*.92;
 V a(3.94*sin(.97*t1),2.69+1.82*sin(1.26*t1),-s);
 flash=0;
 for(float f:{1.77f,4.78f,7.67f,10.68f,12.57f}){
 float l=t-f;
 flash+=pulse(0,.119,l)*1.17+pulse(.23,.09,l)*.51;
 if(l>-.096&&l<.31){
 seed=3909+int(6*l)+int(f*21);
 V p(17*sin(4.3*f),-3,-s-36);
 bolt(p+V(-17,64,-2),p,.162,34);}}
 for(int j:{-1,1}){unsigned restore=seed;seed=1932+j;V a(26*j,46,-146),b(14*j,-6,-170);if(pulse(6.38,.18,t)>.05)bolt(a,b,.058*pulse(6.38,.18,t),53);seed=restore;}
 flash+=.20*pulse(6.38,.14,t);float leap=sat((t-5.22)/2.41),jump=4*leap*(1-leap);
 float ang=1.016*pulse(6.71,1.33,t)-.178*sin(1.62*t);
 float roll=.264*sin(t*1.483)+.18*pulse(6,.61,t)-.42*pulse(7.53,.68,t);
 V o=a+V(7.58*sin(ang),1.84+3.97*jump+.62*sin(t*1.87),7.58*cos(ang));
 camera(o,a+Y*(1.25+3.98*jump),roll,.85+.16*pulse(6.32,.69,t));
 seed=412;
 for(int i=0;i<2400;i++){
 V p=a+V(R(-13,13),fmodf(R(0,18)+180-10*T,18)-9,-fmodf(R(0,28)+28*30-17*t,28));
 pipe(p,p+V(.02,-.42,.12),.004,M(V(.28,.39,.54),LIGHT),3);}
 for(int k=0;k<3;k++){
 V p(0,4,-(185+35*k));float r=15+2*k;
 sigil(p,r,t*.36*(k==1?-1:1),k==0?ice:ember);}
 if(t<7.59){
 float v=ease(5.45,7.56,t);
 mount(a+V(-6*v,.027-6.3*v,6*v),-v*.81,0);}
 if(t>=5.6){
 float v=1-ease(5.54,7.63,t);
 mount(a+V(-2.64*v,.027+2.21*v,-10*v),-.39*v,1);}
 float bend=.26*pulse(5.16,.23,t)+.251*pulse(7.74,.225,t);
 traveller(a+Y*(4.05*jump),.06*sin(t)*jump,0,0,.83*jump,bend,.49+.49*jump,1,roll);
}
