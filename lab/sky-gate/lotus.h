void lotus(V p,float r,bool pink){
 Frame back=place(p,X*r,Y*r,Z*r);
 pipe(-Y*3,V(0),.031,0x3a866b);
 for(int i=0;i<19;i++){
 float a=i*2.4f+sin(p.z*8.1);V u=disk(a),v=u.cross(Y);
 auto leaf=[&](float t,float w){
 float l=1-float(i)/26;
 return u*l*(.91*t+.12*t*t)+Y*(t*(1.02+.016*i)-l*.55*t*t+.105*w*w*sinf(t*PI))+v*(.225*w*powf(sat(sinf(PI*t)),.72));};
 for(int j=0;j<17;j++)for(int k=-7;k<7;k++){
 float t=j/17.f,h=(j+1)/17.f,s=k/7.f;
 V hue=pink?V(1.53,.217,.44):V(.19,.71,.98);
 V c=mix(hue,V(1.85,1.59,1.41),powf(t,3))*(.27+.44*hash2(i,0)+.48*t);
 quad(leaf(t,s),leaf(h,s),leaf(h,s+1.f/7),leaf(t,s+1.f/7),M(c*(.82+.082*hash2(i,k)),48));}
 }
 for(int j=0;j<18;j++){V a=disk(j*2.4)*.2+Y*R(.67,1.11);pipe(V(0),a,.008,brass,4);oval(a,V(.038),ember,6);}
 F=back;
}
float river(float s){return 6.2*sinf(s*.058)-4.1*sinf(s*.094);}
void grove(){
 atmosphere({-.25,.26,-1},{1.35,1.56,1.64},{.18,.29,.35},{.087,.235,.284},{.007,.018,.091},.019);
 exposure=1.09;
 panel({0,0,-80},X*550,Z*420,M(0x072339,WATER));
 ridge();for(int i=0;i<9;i++)for(int j:{-1,1})willow({river(i*19)+j*10,1,-19.f*i},R(6,12),0x44746b);
 for(int j:{1,-1})for(int i=0;i<112;i++){
 float s=i*11.09;
 V p(river(s)+j*R(9.2,13),-.1,-s);
 karst(p,{R(2.4,4.6),R(1.63,4.86),R(1.5,3.2)},0x37463c,32);
 if(i%2==0){
 V q=p+X*j*R(12.5,20);
 karst(q,{10,R(9,24),7},0x3d4c48,56);}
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
 if(i%3==0)lotus(p-X*j*4+Y*R(.1,.94),R(.39,.91),i%12==0);
 for(int u=0;u<4;u++){
 V a(river(s)+j*R(2.38,7.64),R(.01,.065),-s+R(-1,1));float r=R(.2,.84);
 lily(a,r);
 if(u==0&&R()<.37)lotus(a+Y*.19,r*.63,true);}
 }
 for(int i=0;i<114;i++){
  float s=R(3,138);
  V a(river(s)+R(2.56,5.86)*(i%2?1:-1),.013,-s);
  lotus(a+Y*.27,R(.26,.78),i%4!=0);
 }
 for(int j:{1,-1}){
 V p(river(124)+j*6.6,.13,-124);lotus(p,4.5,true);
 for(int h=0;h<3;h++)twig(p+X*4*j-Z*R(-8,7),Y*6-X*j*1.6,.53,5,0xcf4284);}
 V a(river(88),3.42,-88);
 ring(a,X,Y,6.7,.97,M(0x456161,ROCK),87);
 ring(a+Z*.92,X,Y,6.58,.016,bronze,94);
 for(int i=0;i<60;i++){float u=TAU*i/60;V e=dir(u),v=dir(u+PI*.5);box3(a+e*6.69+Z*.77,e*1.24,v*.68,Z*.53,M(0x77695b,ROCK).scale(.56+.42*hash2(i,1)));box3(a+e*6.19+Z*1.03,e*.061,v*.69,Z*.08,bronze);if(i%6==0)oval(a+e*6.76+Z*1.06,V(.098),ember,10);}
 for(int k=0;k<7;k++){float arc=PI*(.12+.127*k);V top=a+dir(arc)*7.12+Z*.71;for(int i=0;i<21;i++){V base=top+disk(i*2.41)*(.03*i);V last=base;for(int j=0;j<10;j++){V pt=last-Y*(.07+.019*k)+X*(.043*cos(i+j));pipe(last,pt,.008,old,4);V side=disk(j*2.4+i)*.069;quad(last,last+side,pt+side*.72-Y*.073,pt,M(0x589555,LEAF));last=pt;}}}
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
 dust(t,176,glow({1.91,3.31,1.21}));
 chase(p,yaw,roll,asinf(v.y)*.56,1,.46+.33*sin(t*2.45));
}
