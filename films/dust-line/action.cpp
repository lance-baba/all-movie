M teal(0x1b776e),tin(0xa8ccd0,METAL),charcoal(0x282c38),milk(0xfff5db),mustard(0xec9323);
const V base(0,0,1.95);
float rise(float a,float b,float c,float d){return span(a,b,c,d);}
void pan(float x,float lift){
 Frame save=place(V(x,lift*.195,0));
 // Dust tray. Black flexible front lip, shallow scooped sides.
 box({.109,.006,0},{.199,.009,.257},teal);
 box({.009,.003,0},{.021,.005,.25},charcoal);
 pipe({.204,.012,-.131},{.204,.012,.131},.009,teal,24);
 for(int s:{1,-1}){
  V a(.012,.008,.126*s),b(.212,.008,.126*s),c=b+Y*.064;
  tri(a,b,c,teal);pipe(a,c,.0043,teal,16);
 }
 box({.209,.04,0},{.006,.069,.26},teal);
 pipe({.21,.04,0},{.291,.10,0},.032,teal,22,.016);
 pipe({.291,.10,0},{.47,1.16,0},.013,tin,32);
 F=save;
}
void brush(float x,float y,int side,float scale){
 auto old=place({x,y,side==1?0:-.04f},X*(scale*side),Y*scale,Z*(scale*side));
 M body=side==1?mustard:M(0xce3d32);
 seed=285;
 box({0,.077,0},{.033,.029,.196},body);
 for(int s:{1,-1}){
  pipe({.017*s,.085,-.098},{.017*s,.085,.098},.005,body,16);
  oval({0,.076,.097*s},{.017,.014,.012},body,16);
 }
 box({0,.062,0},{.034,.006,.198},charcoal);
 pipe({0,.074,0},{-.019,.142,0},.022,body,28,.013);
 pipe({-.019,.142,0},{-.54,1.33,0},.012,oak,32);
 ring({-.018,.14,0},X,Z,.013,.002,brass);
 for(int j=-49;j<=49;j++)for(int i=-4;i<=4;i++){
   float z=j*.00194,dx=.003*i;
   pipe({dx,.061,z},{dx*1.46-.006+R(-.002,.002),.0006+R(0,.001),z*1.10+R(-.003,.003)},.00175,M(j%7==0?0x65362a:0xa26136).scale(R(.44,1.27)),5,.00136);
 }
 F=old;
}
void hoover(float x,float z,float up){
 auto old=place({x,.002+up,z});
 // white pivoting shoe, bronze roller and intake skirt
 box({0,.006,0},{.073,.012,.122},charcoal);
 box({0,.015,0},{.072,.014,.123},milk);
 for(float a:{-.032f,.031f})pipe({a,.015,-.061},{a,.015,.061},.008,milk,24);
 for(int i:{1,-1}){
  pipe({-.018,.015,.062*i},{-.018,.015,.064*i},.007,iron,20);
  pipe({-.018,.015,.064*i},{-.018,.015,.065*i},.004,gilt,16);
 }
 box({-.028,.023,0},{.004,.002,.113},M(0x5dfcee,LIGHT));
 pipe({.009,.021,-.024},{.009,.021,.024},.017,iron,28);
 auto h=pose({.01,.021,0},0,0,1.008+.1*sin(t*3));
 auto cyl=[](float a,float b,float r,M m,float r2=-1){pipe(X*a,X*b,r,m,36,r2);};
 cyl(.002,.069,.018,charcoal);cyl(.055,.061,.02,gilt);
 cyl(.064,.125,.023,milk,.039);cyl(.115,.192,.041,iron);
 for(int i=0;i<14;i++)cyl(.118+i*.005,.120+i*.005,.042,i%4==0?brass:tin);
 cyl(.185,.201,.044,gilt);cyl(.199,.284,.045,milk,.042);cyl(.282,.301,.041,iron,.031);
 for(int i=0;i<6;i++)cyl(.247+i*.004,.249+i*.004,.044,iron);
 pipe({.234,0,0},{.31,-.11,0},.017,iron,24);
 V p(.289,-.073,0);
 oval(p,{.046,.038,.032},skin,24);
 for(int i=-2;i<=1;i++){
 V a=p+V(.008*i,-.015*i,.003);
 form({a+V(.02,.008,-.026),a+V(-.009,-.023,.018),a+V(-.033,-.012,.024),a+V(-.036,.005,.014)},{.012,.012,.01,.007},skin,X);
 }
 form({p+V(.008,.014,.004),p+V(.03,-.013,0),p+V(.28,-.139,0)},{.028,.034,.048},skin,Z);
 form({p+V(.09,-.045,0),p+V(.18,-.094,0),p+V(.41,-.21,0),p+V(.93,-.51,0)},{.046,.059,.077,.096},M(0x215257,WOOL),Z,1,36,48,.004);
 pipe(p+V(.082,-.041,0),p+V(.105,-.053,0),.048,ivory,36);
 F=old;
}
float tap(float time){return .042*(1-beat(time,.075)-beat(time+.32,.075));}
void action(){
 Frame old=place(base);
 float s1=ramp(1.85,2.68),s2=ramp(3.85,4.65);
 float lift=ramp(5.76,6.53);
 float px=-.087+.070*ramp(2.93,3.41)+.072*ramp(4.96,5.45)+.52*lift;
 pan(px,lift);
 float x=-.243+.139*s1-.096*ramp(2.82,3.53)+.166*s2-.156*ramp(4.87,5.66)+.189*ramp(8.72,9.34)-.382*ramp(9.51,10.68)+.292*ramp(10.86,11.95)-.082*ramp(12,12.42);
 float y=.053*rise(2.78,3,3.47,3.74)+.052*rise(4.82,5.05,5.82,6.29)+.087*rise(9.46,9.86,10.3,10.75);
 if(t>12)y+=tap(12.61)*ramp(12,12.31);
 brush(x,y,1,1);
 brush(.532-.087*ramp(18.31,18.82),tap(19.12)-.04*beat(16.45,.057)-.04*beat(16.77,.057),-1,.79);
 float vx=.62-.63*ramp(6.15,7.13)+.322*ramp(8.61,9.65)-.365*ramp(13.17,14.38)+.334*ramp(14.89,16.04)-.35*ramp(16.94,17.68)+.233*ramp(19.55,20.63);
 float vz=-.235+.425*ramp(7.04,8.68)-.191*ramp(9.28,12.99)-.034*ramp(19.55,20.24);
 hoover(vx,vz,.035*rise(8.68,9.14,12.99,13.41)+.038*rise(14.96,15.66,16.81,17.19)+.012*beat(18.18,.18));
 seed=54;
 for(int i=0;i<540;i++){
   seed=975131u*(i+78);
   float a=R(0,1),z=R(-.097,.097),r=R(.001,.0038),dr=R(-.004,.002);
   float pos=-.215+a*.109,dy=0;
   if(i<395){
    bool got1=i%4==0,got2=i%3==0;
    float line1=-.091+dr,line2=-.022+dr;
    pos=max(pos,mix(-.226f,line1,s1));
    if(got1&&s1>.86){float u=ramp(2.55,2.81);pos=mix(pos,px+.024f+a*.066f,u);dy=.012*u;}
    else{
     if(s2>0)pos=max(pos,mix(-.16f,line2,s2));
     if(got2&&s2>.85){float u=ramp(4.49,4.76);pos=mix(pos,px+.026f+a*.067f,u);dy=.012*u;}
    }
    if(got1||got2)dy+=lift*.195;
    else{
     float u=sat((vz+.083-z)/.039);
     if(u>=1||t>8.7)continue;
     pos=mix(pos,vx,u);z=mix(z,vz,u);dy=.011*u;
    }
   }else{
    pos=max(-.347f+a*.065f,-.363f+.292f*ramp(10.86,11.95)+dr+a*.022f);z*=.52;
    if(t>12.95){
     float u=sat((pos+.055-vx)/.028);
     if(u>=1||t>=14.45)continue;
     pos=mix(pos,vx,u);dy=.011*u;
    }
   }
   oval({pos,r*.56+dy,z},{r,r*.68,r*.86},i%6==0?M(0x391d13):i%9==0?ruby:M(0xf6d391),6);
 }
 // Other end of the room, a third little pile near the red hand brush.
 seed=32;
 for(int i=0;i<55;i++)oval({R(.345,.408),.002,R(-.085,.001)},{.003,.002,.0025},ivory,6);
 F=old;
}
