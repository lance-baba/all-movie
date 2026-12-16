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
 V hue=pink?V(1.53,.217,.44):V(.041,.69,1.12);
 V c=mix(hue,V(1.85,1.59,1.41),powf(t,3))*(.27+.44*hash2(i,0)+.48*t);
 quad(leaf(t,s),leaf(h,s),leaf(h,s+1.f/3),leaf(t,s+1.f/3),glow(c*(k==-3||k==2?1.15:1)));}
 }
 for(int j=0;j<18;j++){V a=disk(j*2.4)*.2+Y*R(.67,1.11);pipe(V(0),a,.008,brass,4);oval(a,V(.038),ember,6);}
 F=back;
}
float river(float s){return 6.2*sinf(s*.058)-4.1*sinf(s*.094);}
void grove(){
 atmosphere({-.25,.26,-1},{.45,.93,1.32},{.138,.33,.49},{.087,.235,.284},{.007,.018,.091},.019);
 exposure=.91;
 panel({0,0,-80},X*550,Z*420,M(0x072339,WATER));
 ridge();for(int i=0;i<9;i++)for(int j:{-1,1})willow({river(i*19)+j*10,1,-19.f*i},R(6,12),0x44746b);
 for(int j:{1,-1})for(int i=0;i<112;i++){
 float s=i*1.91;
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
 if(i%4==0)lotus(p-X*j*4+Y*R(.1,.94),R(.56,1.82),i%12==0);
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
 ring(a+Z*.92,X,Y,6.58,.029,ice,94);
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
 auto pos=[](float s){return V(river(s)*.94+1.13*sinf(s*.143),1.22+.58*cos(s*.13)+8*(1-ease(0,30,s))+1.35*pulse(88,13,s)+28*ease(127,176,s),-s);};
 float s=t*10;
 V p=pos(s),v=(pos(s+2)-pos(s-2)).unit();
 float yaw=atan2f(v.x,-v.z),roll=.44*sin(t*1.39);
 float side=2.46*sin(t*1.72)*(.96-.74*pulse(12,1.46,t));
 V cam=pos(s-6.8)+Y*(1.76+1.13*cos(t*1.18))+X*side;
 camera(cam,p+Y*1.18+v*.68,roll*.83,.858f+.122f*sin(t*.914));
 dust(t,553,glow({1.91,3.31,1.21}));
 chase(p,yaw,roll,asinf(v.y)*.56,1,.46+.33*sin(t*2.45));
}
