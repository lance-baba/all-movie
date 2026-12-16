void rail(V p,float length){
 for(float s=0;s<length;s+=2.52){
 V a=p-Z*s;box(a+Y*.71,{.32,1.59,.32},chalk);
 box(a+Y*1.52,{.46,.23,.46},gold);
 oval(a+Y*1.78,V(.22),gold,8);
 box(a+V(0,.56,-1.22),{.18,.91,2.34},chalk);
 box(a+V(0,1.17,-1.22),{.29,.19,2.52},stone);
 }
}
void hall(V p,float w){
 Frame f=place(p,X*w,Y*w,Z*w);
 for(int level=0;level<3;level++){
 float b=37-7*level,y=level*10;
 box({0,y+5,0},{b*1.42f,10,20},ebony);
 box({0,y,0},{b*1.67f,.76,26},stone);
 for(int j=-6;j<=6;j++){
 V a(b*.129*j,y,12);
 pipe(a,a+Y*9,.59,vermilion,12);
 for(float v:{.6f,6.8f,7.3f})pipe(a+Y*v,a+Y*(v+.33),.68,gold,10);
 for(int i=0;i<4;i++)box(a+Y*(7.43+.49*i),{1.6f+.76f*i,.46,1.77f+i*.94f},i==1?gold:jade);
 if(j%2==0)lantern(a+Y*6+Z*2.5,.56);
 if(j==6)continue;
 V m=a+X*b*.0645-Z*1.8+Y*4;
 box(m,{b*.111f,5,.21},glow(V(.34,.166,.067)*(.45+.62*hash2(j,level))));
 for(int u=-9;u<=9;u++){V base=m+X*u*b*.0058+Z*.186;beam(base-Y*2.31,base+Y*2.31,.042,.039,old);}for(int h:{-1,1}){V e=m+Y*h*2.24+Z*.28;box(e,{b*.117,.18,.25},bronze);for(int u=-4;u<=4;u++){V o=e+X*u*b*.012;box3(o+Z*.15,(Y+X)*.16,(Y-X)*.16,Z*.052,gold);}}
 for(int i=-4;i<=4;i++)box(m+X*i*b*.0136+Z*.14,{.126,5,.16},ebony);
 for(int i=-2;i<=2;i++)box(m+Y*i+Z*.14,{b*.115f,.13,.16},ebony);
 }
 for(int j:{-1,1}){
 auto pt=[&](float u,float v){return V(b*u*(.57+.43*v),y+9+10*(1-v)*(1-v)+4.7*powf(abs(u),4)*v*v,j*v*18);};
 for(int k=0;k<144;k++){
 float u=k/72.f-1,r=(k+1)/72.f-1;
 for(int i=0;i<12;i++){
 float v=i/12.f,h=(i+1)/12.f;
 quad(pt(u,v),pt(r,v),pt(r,h),pt(u,h),blacktile.scale(R(.8,1.12)));
 pipe(pt(u,v),pt(u,h),.119,stone.scale(.59),4,-1,false);}
 beam(pt(u,1),pt(r,1),.38,.48,gold);
 beam(pt(u,1)-Y*.48,pt(r,1)-Y*.48,.55,.55,vermilion);}
 for(int n:{-1,1}){
 V q=pt(n,1);
 curve(q,q+X*n*2,q+X*n*3+Y,q+X*n*4+Y*4,.44,gold);
 for(int i=0;i<12;i++){
 float v=i/12.f;
 beam(pt(n,v),pt(n,v+1/12.f),.77,.79,gold);
 quad(pt(n,v),pt(n,v+1/12.f),pt(n,v+1/12.f)-Y*5,pt(n,v)-Y*5,blacktile);}
 lantern(q-Y*2.4,.79);}
 }
 beam({-b*.66f,y+19,0},{b*.66f,y+19,0},1,1,gold);
 }
 F=f;}
void citadel(){
 atmosphere({-.42,.34,-1},{4.2,3.13,1.91},{.336,.409,.47},{.631,.59,.53},{.115,.27,.41},.0023);
 exposure=.72;
 panel({0,-26,-185},X*3200,Z*2600,M(0xffffff,26));
 Frame ff=place({0,0,-246});ridge();F=ff;
 V center(0,18,-378);
 isle(center-Y*27,87,93);
 for(int i=0;i<5;i++){
 float w=209-19*i;box(center-Y*(12-i*2.66),{w,3.41,w*.57f},i%2?rock:chalk);
 box(center-Y*(11-i*2.66),{w+2,.6,w*.57f+1.43f},gold);}
 for(int i=0;i<34;i++){
 V p(0,8.05+i*.343,-306-i*1.18);
 box(p,{39,.54,1.21},stone.scale(.5));box(p+Y*.23,{6.45,.114,1.25},vermilion);
 for(int j:{1,-1})box(p+Y*.319+X*j*3.23,{.16,.154,1.23},gold);}
 hall(center+Y*1.58,1.19);
 for(int j:{-1,1}){
 for(int k=0;k<3;k++){
 V hub(j*(55.f+29*k),18-4.f*k,-365-24*k);
 if(k==0)hall(hub,.54);else if(k==2)temple(hub,3.1,5,true);}
 for(int i=0;i<16;i++){
 V p(j*R(97,243),R(-12,53),-29*i-39);
 float r=R(26,48);
 isle(p,r,49,i%3==1);
 if(i%4==2)temple(p,r*.129,i%5+1);
 else twig(p,Y*10,.83,5,0xbe2537);}
 for(int i=0;i<5;i++){
 V p(j*(i==0?47:56),-5+2*i,-56-i*54);
 isle(p,29,58,i%2);if(i%2)temple(p,2.14,i%3+2,true);else willow(p,16,0x728545);
 }
 for(int i=0;i<11;i++){
 V q(j*12,0,-139-i*10.7);
 box(q-Y*8,{3.4,16,3.3},stone);
 box(q+Y*.35,{3.92,.71,3.88},gold);
 pipe(q,q+Y*7.2,.75,vermilion,12);
 for(float h:{.9f,5.9f,6.31f,7.1f})pipe(q+Y*h,q+Y*(h+.21),.86,gold,12);
 roof(q+Y*7.18,2.14,1.12,4);
 lantern(q+Y*5.81-X*j*1.38,.64);
 if(i%2==1)willow(q+X*j*3,12,0x87934a);
 }
 rail({j*9.84f,0,-123},132);
 rail({j*16.f,8,-263},44);
 for(int i=0;i<9;i++){
 for(int k=0;k<6;k++){float d=k*.51;V p(j*(16.7+2.35*sin(i*6+k)),8,-264-i*5.11f+d);oval(p,{.51,.54,.54},M(0x45462d,ROCK),12,.21);pine(p,R(.89,2.4));}
 V p(j*18,8,-264-i*5.11f);
 twig(p,Y*4.8+X*R(-1,1),.265,5,i%2?0x902717:0xd17054);}
 }
 box({0,-1.78,-190},{43,3.55,139},chalk);
 box({0,-5.06,-286},{74,26,56},rock);court();
 for(int i=0;i<68;i++){
 float z=-124-i*2;
 for(int j=-5;j<=5;j++){
 box({float(j)*1.91f,0,z},{1.89,.061,1.975},stone.scale(R(.65,1.13)));}
 for(int j:{1,-1})box({j*3.f,.085,z},{.083,.076,2},gold);}
 for(int i=0;i<28;i++){for(int k=-6;k<=6;k++){V q(k*1.92f,i*.292f,-244.f-i*.52f);box(q,{1.91,.31,.526},stone.scale(.47+.23*hash2(i,k)));box(q+Y*.121+Z*.249,{1.91,.076,.078},chalk.scale(.63));}for(int j:{-1,1})if(i%4==0){V p(j*8.84f,i*.292f,-244.f-i*.52f);box(p+Y*.67,{.44,1.71,.44},chalk);oval(p+Y*1.65,V(.29),rock,12);beam(p+Y*1.14,p+Y*2.308-Z*2.08,.26,.26,chalk);}}
 arch({0,.16,-147},1.69,true);
 arch({0,8,-264},1.27,true);
 for(int j:{-1,1})for(int i=0;i<670;i++){V a(j*R(3.6,12.1),0,-244-R(0,14.32));a.y=.292*round((-244-a.z)/.52)+.164;V u=disk(R(0,TAU));quad(a,a+u*.09+Y*.014,a+u*.13+X*.04,a+X*.031,M(i%4?0xaf5221:0xd49331,LEAF));}
}
void fifth(float t){
 static Path track={{0,{-6,-17,0}},{3,{9,27,-38}},{6,{-12,33,-81}},{10,{0,9.2,-141}},{12,{.8,4,-175}},{15,{-.68,2.7,-219}},{18,{0,12.2,-257}},{19.65,{0,11.1,-275}},{21.9,{0,9.61,-287}},{28,{0,9.61,-287}}};
 float land=ease(18,21.9,t),pull=ease(21,27,t);
 V p=path(track,t)-Y*1.6*land;
 float sway=ease(11,6,t);
 V cam=p+V(-3.6*sin(.89*t)*sway,1.87+2.45*pulse(7,2.6,t)-1.59*pulse(1,1.9,t)-.65*pull,7.7+1.3*sway-.24*pull);
 camera(cam,p+Y*(1.26+.77*land+.42*pull)+V(0,0,-.44),.316*sin(t*.94)*sway,.93+.066*pull);
 float bank=.41*sin(.94*t)*sway;
 if(t<18)chase(p,.44*cos(.87*t)*sway,bank,-.21*pulse(2,2,t)+.23*pulse(7,2.2,t),2);
 else{
 traveller(p,0,0,0,0,.075*(1-land)+.28*pulse(21.73,.31,t),.68*(1-ease(21.45,22.69,t))+.86*ease(23,24.7,t),2);
 float away=ease(21.48,22.72,t);
 if(away<1)mount(p+Y*.027+V(1.72*away,31*away*away,-23*away),0,1);}
 V halo(0,50,-429);
 sigil(halo,74,t*.036,ember.scale(.23),16);ring(halo,X,Y,78,.41,ember,160);
 for(int j:{-1,1})for(int i=0;i<54;i++){
 float s=163+i*1.79;
 float u=ease(s-48,s-17,-p.z);
 float a=t*1.72+i*.34;
 V o(j*(.78+.3*sin(a)+6.62*u),4+cos(a)*.65+3*u,-s);
 flyingBlade(o,V(j*.48*u,-1,.37*u),1.65,a*.09,ember.scale(.37));}
 for(int i=0;i<72;i++){
 float a=i*TAU/72+.068*t;
 V q=dir(a);V o=halo+q*(59+2*sin(t*2+i*.5))-Z*4;
 flyingBlade(o,q,5.7,a,ember);}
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
 V a=V(-r.y,r.x,.018)*.48;
 quad(c+r,c+a,c-r,c-a+Y*.009,M(0xb96a55,LEAF));}
 dust(t,248,glow({4.28,1.59,.156}),18);
}
