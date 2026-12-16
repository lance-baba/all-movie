void lotus(V p,float r,bool pink){
 Frame back=place(p,X*r,Y*r,Z*r);
 pipe(-Y*3,V(0),.031,0x3a866b);
 for(int i=0;i<19;i++){
 float a=i*2.4f;V u=disk(a),v=u.cross(Y);
 auto leaf=[&](float t,float w){
 float l=1-float(i)/26;
 return u*l*(.61*t+.42*t*t)+Y*(t*(1.02+.016*i)-l*.57*t*t+.12*w*w*sinf(t*PI))+v*(.26*w*sinf(PI*t));};
 for(int j=0;j<11;j++)for(int k=-3;k<3;k++){
 float t=j/11.f,h=(j+1)/11.f,s=k/3.f;
 V hue=pink?V(1.55,.089,.41):V(.032,.72,1.61);
 V c=mix(hue,V(1.85,1.59,1.41),powf(t,3))*(.27+.44*hash2(i,0)+.48*t);
 quad(leaf(t,s),leaf(h,s),leaf(h,s+1.f/3),leaf(t,s+1.f/3),glow(c*(k==-3||k==2?1.15:1)));}
 }
 for(int j=0;j<18;j++){V a=disk(j*2.4)*.2+Y*R(.67,1.11);pipe(V(0),a,.008,brass,4);oval(a,V(.038),ember,6);}
 F=back;
}
float river(float s){return 6.2*sinf(s*.058)-4.1*sinf(s*.094);}
void grove(){
 atmosphere({-.25,.26,-1},{.29,.68,1.31},{.138,.33,.49},{.048,.186,.31},{.007,.018,.091},.019);
 exposure=.86;
 panel({0,0,-80},X*550,Z*420,M(0x072339,WATER));
 peaks(53,166,0x163543);
 for(int j:{1,-1})for(int i=0;i<112;i++){
 float s=i*1.86;
 V p(river(s)+j*R(9.2,13),-.1,-s);
 oval(p,{R(2.4,4.6),R(1.63,4.86),R(1.5,3.2)},M(0x26463c,ROCK),12,.24);
 if(i%2==0){
 V q=p+X*j*R(12.5,20);
 oval(q,{12,R(8,32),7},M(0x24383d,ROCK),10,.17);}
 for(int h=0;h<4;h++){
 V a=p+X*j*R(.4,8)+Z*R(-2,2);
 V d=Y*R(7,17)+X*R(-3,2);
 for(int k=0;k<10;k++){
 V l=a+d*(k*.1);
 pipe(l,l+d*.101,.099,0x397a59,6,.088);
 pipe(l,l+d*.006,.109,0x8bb590,5);
 if(k>3){
 V n=disk(R(0,TAU)),b=l+n*1.24+Y*.53;
 pipe(l,b,.027,old,4,.007);
 for(int r=0;r<20;r++){V e=b+ball()*.64,f=e+n*R(.26,.78)-Y*R(.05,.3);
 tri(e,e+ball()*.13,f,M(0x4a9663,LEAF).scale(R(.51,1.39)));}}}}
 if(i%4==0)lotus(p-X*j*4+Y*R(.1,.94),R(.58,2.27),i%12==0);
 for(int u=0;u<4;u++){
 V a(river(s)+j*R(2.38,7.64),R(.01,.065),-s+R(-1,1));float r=R(.2,.84);
 pipe(a,a+Y*.015,r,M(0x266550,LEAF),11);
 if(u==0&&R()<.37)lotus(a+Y*.19,r*.63,true);}
 }
 for(int j:{1,-1}){
 V p(river(124)+j*6.6,.13,-124);lotus(p,4.5,true);
 for(int h=0;h<3;h++)twig(p+X*4*j-Z*R(-8,7),Y*6-X*j*1.6,.53,5,0xcf4284);}
 V a(river(88),3.42,-88);
 ring(a,X,Y,6.7,.97,M(0x456161,ROCK),87);
 ring(a+Z*.92,X,Y,6.58,.046,ice,94);
 for(int i=0;i<40;i++){
 V p=a+dir(i*PI/20)*6.69;
 curve(p,p+Y*.36,p-Y*.69,p-Y*R(.31,2.19),.08,M(0x236b53));}
}
void dust(float t,int cnt,M m,float spread=12){
 for(int i=0;i<cnt;i++){
 float s=hash2(i,5)*48;
 V a=eye+V((hash2(i,2)-.5f)*spread+sin(t+i)*.26,(hash2(i,6)-.38f)*spread*.59+.31*sin(t*1.36+i),-fmodf(40+T*6+s,48));
 float r=.004+.021*hash2(i,0);tri(a-X*r,a+Y*r*2,a+X*r,m.scale(.38+.6*abs(sinf(t*3+i))));}
}
void second(float t){
 auto pos=[](float s){return V(river(s)*.91,1.33+.54*cos(s*.13)+7*(1-ease(0,32,s))+1.62*pulse(88,13,s)+23*ease(126,170,s),-s);};
 float s=t*10;
 camera(pos(s),pos(s+8)+Y*(.46+.3*sin(t)),.176*sinf(t*1.18)+.044*sin(t*.57),.92);
 dust(t,730,glow({1.81,3.71,1.08}));
 riding(t,.62+.29*pulse(12,2,t),.093,0);
}
