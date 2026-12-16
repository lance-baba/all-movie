void hut(V p,float w,float h){
 float ang=R(-.26,.26);Frame back=place(p,disk(ang),Y,disk(ang+PI/2));
 M mud=M(0xb39162,CONCRETE).scale(R(.69,1.1));
 box({0,h*.5f,0},{w,h,5.3},mud);
 for(int j:{1,-1}){
 V a=Y*(h+1.46),b=X*j*(.5*w+.7)+Y*(h-.22);
 box3((a+b)*.5,b-a,Y*.24,Z*6.92,M(0x735131,WOOD));
 tri(a+Z*2.65,Y*h+Z*2.65,X*j*w*.5+Y*h+Z*2.65,mud);
 for(int i=0;i<380;i++){
 float z=R(-3.46,3.46);V q=b+Z*z+Y*R(-.14,.14);
 tri(q,q+Z*.067,a+Z*z+Y*.18,M(0x9f7035,WOOD).scale(R(.48,1.16)));
 tri(q,q+Z*.069,q+X*j*R(.03,.25)-Y*R(.1,.34),M(0x916930));}
 for(int side=0;side<2;side++){
 V n=(side?X:Z)*j;Frame f=place(n*(side?w*.5:2.65),Y.cross(n),Y,n);
 box({0,1,0},{1.25,2,.06},ebony);
 for(int i=-3;i<=3;i++)box({i*.16f,1,.05},{.147,2,.04},old.scale(R(.54,.86)));
 for(float k:{-.39f,.39f}){
 box({k*5.2f,h*.5f,.06},{.16,h,.18},old);
 box({k*4,1.62,.05},{1,.83,.04},0x1d1510);
 for(int u=-2;u<=2;u++)box({k*4+u*.18f,1.62,.11},{.05,.93,.065},old);}
 for(int i=0;i<12;i++)oval({R(-2.5,2.5),.08,.15},{.32,.21,.24},rock,6,.21);
 F=f;}}
 F=back;
}
void home(){
 atmosphere({-.61,.24,-1},{3.3,1.99,.97},{.51,.57,.69},{.94,.757,.505},{.127,.244,.369},.0054);
 peaks(68,124,0x69523d);
 panel({0,0,-91},X*740,Z*630,M(0xa4825a,28));
 for(int j:{-1,1}){
 for(int i=0;i<12;i++){
 float s=8*i-2;
 if(i%4!=2)hut({j*R(6.6,9.3),0,-s},R(4.7,6.5),R(2.15,4.05));
 if(i%3==2)twig({j*R(3.9,4.9),0,-s},Y*R(2.1,3.3)+X*R(-.6,.6),.27,5,0);
 if(i%2)hut({j*R(13.4,18),0,-s},6,3.2);
 }
 for(int i=0;i<3700;i++){
 V a(j*R(1.74,33),0,-R(0,170));float h=R(.18,.75);
 for(int k=0;k<8;k++){V r=disk(k*2.4);tri(a+r*.12,a+r*.12+X*.034,a+r*R(.14,.43)+Y*R(.16,h),M(0xbd8b3e,LEAF));}}
 for(int i=0;i<128;i++){
 V p(j*(2.67+.27*sinf(i*.7)),0,-float(i));if(i%8<4||i>95)continue;
 pipe(p,p+Y*R(.83,1.33)+X*.1,.051,old);
 for(float y:{.33f,.73f})pipe(p+Y*y,p+Y*y-Z*1.21,.043,old);}
 for(int k=0;k<90;k++){
 V a(j*R(3,64),-.1,-R(98,185));
 oval(a,{R(1,5),R(.6,2),R(1,4)},rock,8,.32);}
 box({j*16.f,1.56,-105},{32,3.12,1.1},M(0x9c7043,CONCRETE));
 box({j*16.f,3.2,-105},{32,.26,1.41},old);
 pipe({j*2.f,0,-105},{j*2.f,5.1,-105},.16,old);
 }
 box({0,4.55,-105},{5.52,.28,.3},ebony);
 for(int j:{1,-1}){
 for(float s:{11.f,36.f,68.f,86.f}){
 V a(j*4,0,-s);
 for(int k=0;k<20;k++)pipe(a+V(R(-.37,.37),k*.068,-.75),a+V(R(-.42,.42),k*.069,.75),.126,old.scale(R(.5,1.1)));
 V u=a+Y*3.6;pipe(a,u,.071,old);
 for(int k=0;k<12;k++){
 V r=u+V(-.041*k*j,.05*sin(k*.67),.079*k);
 V q=u+V(-.041*(k+1)*j,.05*sin((k+1)*.67),.079*(k+1));
 quad(r,q,q-Y*R(.46,.71),r-Y*.56,vermilion);}}
 for(float s:{28.f,52.f,77.f,97.f}){
 V p(j*3.96,0,-s);
 pipe(p,p+Y*1.88,.99,old,11,.17);
 for(int k=0;k<248;k++){
 V a=p+disk(.21*k)*R(.9,1.22);
 tri(a,a+disk(.21*k+1.57)*.11,p+Y*R(1.81,2.3)+ball()*.26,M(0xb9964e).scale(R(.52,1.13)));}}}
 for(int i=0;i<2700;i++){
 V a(R(-5,5),0,-R(0,122));oval(a,V(R(.018,.12))*V(1,.57,1),rock.scale(R(.53,1.41)),6,.27);}
}
void first(float t){
 static Path journey={{0,{-.49,1.34,0}},{2,{.58,1.65,-12}},{4.3,{.1,.43,-26}},{5.2,{-.48,.61,-31}},{7,{-.8,2.6,-43}},{9.7,{1,1.43,-66}},{11.2,{.4,2,-82}},{13.5,{0,9,-108}},{16,{-2,32,-144}}};
 V p=path(journey,t);float u=ease(2,4,t);
 camera(p,p+V(.095*sin(t*.91),.43*(1-u)-.04+.42*ease(10.8,14,t)-.41*ease(14.1,16,t),-1),.083*sin(t*1.86)+pulse(4.3,.63,t)*.18,.974);
 whale({-13+6.65f*t,14+1.06f*t,-33-2*t},14,t*1.07,V(1,.16,-.29).unit());
 riding(t,.7*ease(4.15,6,t),1-ease(4.4,7,t),-.12*(1-u));
 for(int i=0;i<125;i++){
 float a=fmodf(t*1.74+i*.024f,1.f);
 if(t>3.86&&t<5.24){
 V q=p+V((hash2(i,0)-.5f)*a*2,.051+a*(1-a)*1.6-p.y,-1.64+1.56*a);
 pipe(q,q+V(.014,.018,.099),.006,ember,3);}}
}
