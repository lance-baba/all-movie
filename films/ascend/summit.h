void rail(V p,float length){
 for(float s=0;s<length;s+=2.52){
 V a=p-Z*s;box(a+Y*.71,{.32,1.59,.32},chalk);
 box(a+Y*1.52,{.46,.23,.46},gold);
 oval(a+Y*1.78,V(.22),gold,8);
 box(a+V(0,.56,-1.22),{.18,.91,2.34},chalk);
 box(a+V(0,1.17,-1.22),{.29,.19,2.52},stone);
 }
}
void citadel(){
 atmosphere({.43,.32,-1},{3.64,2.43,1.23},{.483,.523,.657},{.661,.577,.511},{.046,.23,.48},.00317);
 exposure=.72;
 panel({0,-26,-185},X*3200,Z*2600,M(0xffffff,26));
 peaks(236,444,0x4f5367);
 V center(0,18,-378);
 isle(center-Y*27,87,93);
 for(int i=0;i<5;i++){
 float w=209-19*i;box(center-Y*(12-i*2.66),{w,3.41,w*.57f},i%2?rock:chalk);
 box(center-Y*(11-i*2.66),{w+2,.6,w*.57f+1.43f},gold);}
 for(int i=0;i<34;i++){
 V p(0,8.05+i*.343,-306-i*1.18);
 box(p,{39,.54,1.21},chalk);box(p+Y*.23,{6.45,.114,1.25},vermilion);
 for(int j:{1,-1})box(p+Y*.319+X*j*3.23,{.16,.154,1.23},gold);}
 temple(center+Y*1.58,3.81,4,true);
 for(int j:{-1,1}){
 for(int k=0;k<3;k++){
 V hub(j*(55.f+29*k),18-4.f*k,-365-24*k);
 temple(hub,3.04-k*.29,3+k,true);}
 for(int i=0;i<16;i++){
 V p(j*R(97,243),R(-12,53),-29*i-39);
 float r=R(12,29);
 isle(p,r,49,i%3==1);
 if(i%4!=0)temple(p,r*.129,i%5+1);
 else twig(p,Y*10,.83,5,0xbe2537);}
 for(int i=0;i<5;i++){
 V p(j*(i==0?47:56),-5+2*i,-56-i*54);
 isle(p,23,45,i%2);temple(p,2.14,i%3+2,true);
 }
 for(int i=0;i<11;i++){
 V q(j*12,0,-139-i*10.7);
 box(q-Y*8,{3.4,16,3.3},stone);
 box(q+Y*.35,{3.92,.71,3.88},gold);
 pipe(q,q+Y*7.2,.75,vermilion,12);
 for(float h:{.9f,5.9f,6.31f,7.1f})pipe(q+Y*h,q+Y*(h+.21),.86,gold,12);
 roof(q+Y*7.18,2.14,1.12,4);
 lantern(q+Y*5.81-X*j*1.38,.64);
 if(i%2==1)twig(q+X*j*7,Y*5.9+X*j*.63,.49,5,i%3?0xe8696c:0xb32718);
 }
 rail({j*9.84f,0,-123},132);
 rail({j*16.f,8,-263},44);
 for(int i=0;i<9;i++){
 V p(j*18,8,-264-i*5.11f);
 twig(p,Y*4.8+X*R(-1,1),.43,5,i%2?0xc3271b:0xe97385);}
 }
 box({0,-1.78,-190},{43,3.55,139},chalk);
 box({0,-5,-286},{74,26,56},chalk);
 for(int i=0;i<68;i++){
 float z=-124-i*2;
 for(int j=-5;j<=5;j++){
 box({float(j)*1.91f,0,z},{1.89,.061,1.975},stone.scale(R(.65,1.13)));}
 for(int j:{1,-1})box({j*3.f,.085,z},{.083,.076,2},gold);}
 for(int i=0;i<28;i++)box({0,i*.292f,-244.f-i*.52f},{25,.31,.526},stone);
 arch({0,.16,-147},1.69,true);
 arch({0,8,-264},1.27,true);
}
void master(V p,float t){
 Frame back=place(p);
 M silk(0xb5d3d4),dark(0x132436),hair(0x282234),red(0xd71c0b);
 for(int j:{-1,1}){
 oval({j*.122,.098,-.046},{.109,.094,.203},dark,12);
 pipe({j*.104,.1,0},{j*.115,.94,0},.109,dark,10);
 pipe({j*.215,1.356,0},{j*.303,1.09,.044},.115,silk,12,.101);
 pipe({j*.303,1.09,.044},{j*.329,.806,.054},.112,silk,12,.181);
 pipe({j*.327,.844,.054},{j*.329,.772,.055},.177,dark,12,.189);
 pipe({j*.328,.795,.055},{j*.329,.778,.055},.191,gold,12);
 }
 auto cloth=[&](float angle,float v){
 float q=1-v;
 float r=.97+.061*sin(17*angle+.33*sin(t+angle));
 return V(r*(.161+.265*q*q)*cos(angle)+q*q*.116*sin(3*t),.988-.878*q+.06*sin(angle*3+2*t)*q,
 r*(.139+.23*q*q)*sin(angle)+.29*q*q*(1+.19*cos(4*t+angle)));};
 for(int j=0;j<84;j++){
 float a=j*TAU/84,b=a+TAU/84;
 for(int k=0;k<10;k++){
 float u=k*.1,v=u+.1;
 quad(cloth(a,u),cloth(b,u),cloth(b,v),cloth(a,v),k==0?dark:j==17||j==24?gold:j>17&&j<24?dark:silk);
 }}
 oval({0,1.21,0},{.249,.33,.149},silk,20);
 for(float y:{.927f,.962f,1.01f})pipe({0,y,0},{0,y+.051,0},.177,y==.962f?gold:dark,20);
 pipe({0,1.35,0},{0,1.601,0},.093,0xb68051,14);
 oval({0,1.663,0},{.144,.185,.16},hair,20);
 for(int k=0;k<39;k++){
 float x=.134*sin(k*2.4),z=.121*cos(k*2.4);
 V a(x,1.676,z);
 curve(a,a+V(0,-.17,.065),V(x,1.105,.19),V(.19*sin(3*t)+x,.74+hash2(k,1)*.29,.32+.18*hash2(k,2)),.027,hair,11);}
 oval({0,1.845,.056},{.102,.096,.122},hair);
 pipe({0,1.775,.04},{0,1.824,.04},.123,gold,16);
 pipe({-.194,1.83,.03},{.195,1.87,.03},.011,gold,6);
 pipe({0,1.42,0},{0,1.503,0},.154,red,18,.163);
 for(int k:{0,1}){
 auto q=[&](float u){return V(-.12-u*(1.31+k*.31)+.081*u*sin(6*t+6*u),1.467+u*(.16*sin(6*t-9*u)-k*.29),.153+.58*u+.095*sin(t*4+8*u)*u);};
 for(int i=0;i<42;i++){V a=q(i/42.f),b=q((i+1)/42.f);
 quad(a,b,b-Y*.076,a-Y*.076,red);}}
 F=back;
}
void fifth(float t){
 static Path track={{0,{-6,-17,0}},{3,{9,27,-38}},{6,{-12,33,-81}},{10,{0,9.2,-141}},{12,{.8,4,-175}},{15,{-.68,2.7,-219}},{18,{0,12.2,-257}},{19.65,{0,11.1,-275}},{21.9,{0,9.61,-287}},{28,{0,9.61,-287}}};
 float pull=ease(21.23,26.42,t);
 V p=path(track,t)+V(0,.94*ease(20.55,21.5,t),6.52*pull);
 float pitch=.36*(1-ease(0,3,t))-.38*pulse(7.2,2.3,t)+.114*pulse(15,1.62,t)+.245*ease(17,20,t)-.141*pull+.201*pulse(21.82,.83,t);
 camera(p,p+V(-.19*sin(.94*t)*ease(10,5,t),pitch,-1),.147*sin(t*.94)*(1-ease(7,12,t)),1.02-.026*ease(17,28,t));
 V halo(0,50,-429);
 sigil(halo,74,t*.036,ember,16);ring(halo,X,Y,78,.41,ember,160);
 for(int j:{-1,1})for(int i=0;i<54;i++){
 float s=163+i*1.79;
 float u=ease(s-48,s-17,-p.z);
 float a=t*1.72+i*.34;
 V o(j*(.78+.3*sin(a)+6.62*u),4+cos(a)*.65+3*u,-s);
 flyingBlade(o,V(j*.48*u,-1,.37*u),1.65,a*.09,ember);}
 for(int i=0;i<72;i++){
 float a=i*TAU/72+.068*t;
 V q=dir(a);V o=halo+q*(59+2*sin(t*2+i*.5))-Z*4;
 flyingBlade(o,q,5.7,a,ember);}
 if(t<21.35)riding(t,1.26,.008,-.58*ease(19.98,21.3,t));
 if(t>=21.52)master({0,8.01,-287},t);
 if(t>21.45)flyingBlade({1.21,10.22+.098*sin(2*t),-287.45},{0,-1,.06},.84,.16,ember);
 if(t>19.5){
 for(int j:{1,-1})for(int k=0;k<21;k++){
 float u=ease(21.81+.065*k,24.63+.072*k,t);
 float v=ease(24.16+.038*k,26.41+.041*k,t);
 V pos(j*(2.95+.47*k),4.1+u*(8.45+.17*k-.00051*k*k)-v*(2.38+.13*k),-289.35-.713*k);
 flyingBlade(pos,V(-j*v*.78,1-v*1.52,-.3*v),.96,0,ember);}
 }
 seed=100;
 for(int i=0;i<1000;i++){
 float h=R(0,TAU)+t*3.61;
 V c(19-fmodf(R(0,37)+t*1.79,37),8+fmodf(R(0,18)+72-.76*t,18),-R(249,337));
 V r=V(cosf(h),sinf(h),cosf(h*1.45))*.058f;
 tri(c+r,c-r,c+V(-r.y,r.x,.018),M(0xff8494,LEAF));}
 dust(t,248,glow({4.28,1.59,.156}),18);
}
