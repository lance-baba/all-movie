void dragon(float t){
 V off(0,0,0);
 auto spine=[&](float u){
 float v=t-u/23;
 float x=12*sinf(v*.92-2.57)+6*sinf(v*.32)-6*pulse(7.48,1.01,v);
 return V(x-9*pulse(8.37,.49,v),10+6.3*sin(1.17*v)+4*cos(.5*v),-129+11.2f*(v-8));
 };
 M pearl(0xc3e7d5),sea(0x389b9a),mane(0x22adb0);
 for(int i=0;i<112;i++){
 float s=i*.74;
 V p=spine(s),q=spine(s+.74),z=(q-p).unit(),x=Y.cross(z).unit(),y=z.cross(x);
 float r=1.79f*(1-.82*pow(s/83,1.5));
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
 M m=(sinf(a)<-.22?pearl:sea).scale(.81+.28*hash2(i,j));
 quad(p+d,p+e,q+e,q+d,m);
 tri(p+d,p+e,q+(d+e)*.54,m.scale(1.32));}
 if(i%2==0)curve(p+y*r*.87,p+y*r*1.41,p+y*r*1.57+z*.22,p+y*r*1.79+z*1.34,.227*r,gold,5);
 if(i%21==2&&i<64)for(int j:{1,-1}){
 V a=p+x*j*r,b=a+x*j*2-Y*2+z*2;
 curve(a,a+x*j*1.8,a-Y*.3,b,.47,pearl,7,.53);
 for(int k=-1;k<=1;k++)curve(b,b+X*k,b-Y*.5,b-Y*1.33+X*k*.76,.175,gold,4);}
 }
}
void skyland(){
 atmosphere({.58,.36,-1},{3.16,2.68,1.95},{.37,.58,.76},{.62,.879,1.08},{.025,.154,.43},.0044);
 exposure=.72;
 panel({0,-46,-110},X*2800,Z*2300,M(0xffffff,26));
 peaks(137,295,0x496669);
 for(int j:{-1,1})for(int i=0;i<14;i++){
 V p(j*(i%2?R(58,151):R(38,57)),R(-17,12),-42*i-21+j*10);
 float r=R(11,19);
 if(i==1&&j==1)p=V(37,-4,-76);
 isle(p,r,R(21,46),i%2==1);
 if(i%3)temple(p,r*.116,i%4+1);else for(int n=0;n<4;n++)twig(p+ball()*3,Y*7+X*2,.56,5,0xb52017);}
 for(int j:{-1,1}){
 V p(j*30.f,3,-208);isle(p,17,36,true);temple(p,1.62,4);
 }
}
void third(float t){
 static Path track={{0,{0,-24,0}},{3,{9,7,-46}},{6,{-4,15,-92}},{9,{6,12,-139}},{12,{-7,7,-185}},{14,{1,13,-217}},{16,{4,36,-252}}};
 V a=path(track,t),b=path(track,t+.9);
 camera(a,b-Y*2,.19*sinf(t*1.06),.933);
 dragon(t);
 riding(t,.83,.032,0);dust(t,153,ember,23);
}
