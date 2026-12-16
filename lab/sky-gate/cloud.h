void dragon(float t){
 V off(0,0,0);
 auto spine=[&](float u){
 float v=t-u/23;
 float x=12*sinf(v*.92-2.57)+6*sinf(v*.32)-6*pulse(7.48,1.01,v);
 return V(x+11*pulse(8.14,.94,v),3+6.3*sin(1.17*v)+4*cos(.5*v),-165+11.2f*(v-8));
 };
 M pearl(0xc3e7d5),sea(0x386d6b),mane(0x467f80);
 for(int i=0;i<148;i++){
 float s=i*.56;
 V p=spine(s),q=spine(s+.56),z=(q-p).unit(),x=Y.cross(z).unit(),y=z.cross(x);
 float r=1.88f*(1-.82*pow(s/83,1.5));
 if(!i){
 Frame old=place(p,x,y,z);
 oval({0,0,-.74},{2.01,1.81,2.58},pearl,18);
 oval({0,-.49,-3.1},{1.33,.93,2.19},pearl,18);
 oval({0,-.99,-3.34},{1.15,.51,1.93},sea,16);
 oval({0,-.48,-4.73},{1.33,.648,.71},sea,16);
 for(int j:{-1,1}){
 oval({j*1.49f,.31,-2.13},{.56,.47,.59},bronze,14);
 oval({j*1.62f,.36,-2.34},{.51,.27,.46},ember,12);
 oval({j*.77f,-.29,-5.193},{.24,.18,.18},ebony);
 for(int k=0;k<6;k++){
 V a(j*(1.21+.08*k),1.02-.42*k,-1.25);
 curve(a,a+X*j*1.2,a+X*2.53*j+Y*1.2,a+Z*5+X*j*2.3+Y*(2-.73*k),.48,mane);}
 V a(j*.96,1.17,-.82),b(j*2.34,4.87,2.51);
 curve(a,a+Y*1.67,b-Y*1.42,b,.38,gold);
 curve(a+Y*1.5+Z*.97,a+Y*2.4+Z*.78,a+Y*2.71,a+Y*3.22+Z*.22,.213,gold);
 curve(a+Y*2.04+Z*1.85,b-X*j*.32-Y*.96,b+X*j,b+X*j*1.23+Z*.74,.21,gold);
 curve({j*1.07f,-.36,-4.8},{j*5.f,.23,-6},{j*6.f,-4+sin(t),-1},{j*7.3f,.84+2*sin(t*1.86),5},.094,ember,20);
 }
 F=old;}
 for(int j=0;j<16;j++){
 float a=j*TAU/16,b=(j+1)*TAU/16;
 V d=(x*cosf(a)+y*sinf(a))*r,e=(x*cosf(b)+y*sinf(b))*r;
 M m=(sinf(a)<-.22?pearl:sea).scale(.83+.21*hash2(i,j));
 quad(p+d,p+e,q+e,q+d,m);
 tri(p+d,p+e,q+(d+e)*.54,m.scale(1.32));}
 if(i%3==0)curve(p+y*r*.87,p+y*r*1.41,p+y*r*1.57+z*.22,p+y*r*1.79+z*1.34,.227*r,gold,5);
 if(i%21==2&&i<64)for(int j:{1,-1}){
 V a=p+x*j*r,b=a+x*j*2-Y*2+z*2;
 curve(a,a+x*j*1.8,a-Y*.3,b,.47,pearl,7,.53);
 for(int k=-1;k<=1;k++)curve(b,b+X*k,b-Y*.5,b-Y*1.33+X*k*.76,.175,gold,4);}
 }
}
void skyland(){
 atmosphere({-.45,.32,-1},{3.68,2.83,1.76},{.37,.58,.76},{.535,.661,.799},{.047,.141,.264},.0039);
 exposure=.77;
 panel({0,-46,-110},X*2800,Z*2300,M(0xffffff,26));
 ridge();
 unsigned saved=seed;for(int i=0;i<103;i++){V p(disk(i*2.4)*R(209,490));float h=R(26,83);p.y=-26;p.z-=108;for(int k=0;k<7;k++){V q=p+disk(k*2.4)*R(3,19);karst(q,{R(12,28),h*R(.35,1),R(9,22)},0x565849,40);}}seed=saved;
 for(int j:{-1,1})for(int i=0;i<14;i++){
 V p(j*(i%2?R(58,151):R(38,57)),R(-17,12),-42*i-21+j*10);
 if(j==1&&i<4)continue;float r=R(11,19);

 isle(p,r,R(21,46),i%2==1);
 if(i%3)temple(p,r*.116,i%4+1);else for(int n=0;n<4;n++)twig(p+ball()*3,Y*7+X*2,.56,5,0xb52017);}
 for(int j:{-1,1}){
 V p(j*30.f,3,-208);isle(p,17,36,true);temple(p,1.62,4);
 }
 V h(36,0,-76);isle(h,21,68,true);temple(h,1.54,5,true);
 for(int j=0;j<9;j++)twig(h+disk(TAU*j/9)*14,Y*4+ball(),.33,4,0xc45134);
 for(int j=0;j<13;j++){
 V p(R(119,185),R(-19,4),R(-233,75));
 isle(p,24,68,j%3==0);temple(p,1.94,j%4+1);}
}
void third(float t){
 static Path track={{-1,{-3,-23,15}},{0,{0,-18,0}},{2,{11,6,-29}},{3.6,{36,11,-44}},{5.3,{67,17,-69}},{6.86,{51,24,-105}},{8.46,{12,23,-98}},{9.74,{-14,17,-83}},{11.3,{-21,8,-103}},{13,{-6,4,-125}},{14.6,{13,-7,-155}},{16.9,{-3,11,-202}},{19.97,{2,38,-259}}};
 V a=path(track,t);
 V d=(path(track,t+1.36)-path(track,t-1.36)).unit();
 V side=d.cross(Y).unit();
 float orbit=ease(1,3.65,t)*ease(11.8,9,t);
 V cam=a-d*(8.77+3.47*orbit)+Y*(2.23+4.73*orbit)+side*(14.6*orbit+1.56*sin(1.37*t));
 V target=a+Y*1.32+d*1.15;
 float roll=.38*orbit-.52*pulse(10.77,1.06,t)+.24*sin(t*1.14);
 camera(cam,target,roll*.72,.89+.089*orbit+.172*pulse(13.72,1.35,t));
 dragon(t-5.17);
 chase(a,atan2f(d.x,-d.z),roll,asinf(d.y)*.69f,1,.85);
 dust(t,156,ember,21);
}
