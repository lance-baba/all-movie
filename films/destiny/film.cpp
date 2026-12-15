#include "sky.h"
#include "assets.h"
#include <fstream>
#include <string>
vector<double> marks;
bool sea=false,mesh=false;
void layout(){
 F={};seed=48712;
 if(cut==3){
 ring({-.26,.12,0},X,Y,.424,.062,brass,86);
 ring({.32,-.072,0},X,V(0,.66,.746),.413,.059,brass,86);
 for(int i:{-1,1})ring({-.26,.12,.037f*i},X,Y,.414,.014,chrome,86);
 }
 if(cut==5||cut==6||cut==13||cut==15||cut==16||cut==28||cut==48)rock(cut==16||cut==28||cut==48);
 if(cut==4||cut==8||cut==10||cut==11||cut==18||cut==29)craft(cut!=18&&cut!=29);
 if(cut==14)engine(0,true);
 if(cut==34||cut==35||cut==46)freighter();
 if(cut==36||cut==37){
 for(int i=-5;i<=5;i++)pipe({i*2.f,0,0},{i*2.f,1.2,0},.034,iron);
 for(int i=0;i<3;i++)pipe({-12,.3f+i*.42f,0},{12,.3f+i*.42f,0},.025,iron);
 pipe({-1.1,0,0},{-1.1,12,0},.087,oak);
 for(int k=0;k<5;k++)pipe({-1.1,7+k*.55f,0},{3+k*.52f,0,0},.021,oak);
 }
 if(cut==38||cut==39||cut==43||cut==45)beast(1,V(),0);
 if(cut==42||cut==51||cut==44){
 for(int i=-3;i<=3;i++)beast(.61+.21*sin(7.84*i+.3),{7.f*i+cos(i*8),-.55f,-16.f-3*sin(i*4.1)},cut==51?1.45-.32*i:.46*i);
 }
 if(cut==40||cut==41||cut==49||cut==50||cut==51){
 for(int i=-16;i<=16;i++){
 float h=R(18,74);
 if(i==0)tower({0,0,-148},139,8.4,true);
 else tower({i*10.f,0,-R(132,236)},h,R(2,7));
 }
 }
}
float height,glowX,glowY,glowZ;
void view(){
 sea=cut>=33&&cut!=48&&cut!=52;
 height=-.05+.017*sin(t*1.83);tilt=.012*sin(.88*t);if(sea)tilt*=.54;
 eye={0,0,4};target={};span=2;glowZ=0;
 if(cut==3){eye={.46f-.93f*u,.25,2.3};span=1.79-.186*u;tilt=.41*u-.21;}
 if(cut==5||cut==6||cut==13||cut==15||cut==16||cut==28||cut==48){
   float a=-.42+.5*u;
   if(cut==16||cut==48)a=-.48+.36*u;
   eye={4*sinf(a),.51f,4*cosf(a)};
   if(cut==6){span=.83+.22*u;target={-.465,.263,.45};}
   else if(cut==5)span=4.13-1.57*u;
   else if(cut==13)span=2.57+2.26*u;
   else if(cut==16)span=1.74+1.1*u;
   else if(cut==28){span=6.9;target=V(-2.4+4.3*u,-.38,.1);}
   else if(cut==48)span=1.83+1.71*u;
   else span=3.04;
 }
 if(cut==4||cut==8||cut==10||cut==11||cut==18||cut==29){
  float a=(cut==11?-1.31:cut==29?-2.53:cut==10?-.28:.35)+(cut==29?2.88:.56)*u;
  eye={10*sinf(a),1.82f+1.7f*sin(t*.41f),10*cosf(a)};
  span=cut==10?5.7:cut==8?15:cut==4?11+7*u:cut==11?8:9+u*4;
  if(cut==10)target=V(0,0,.65);
  if(cut==8)target=V(0,4.6,0);
 }
 if(cut==14){eye={3.35f*(1-u),.62,5+28*u*u};span=2.2+22*u*u;glowZ=1;}
 if(cut==34){eye={18,1.1,55};target=V(1,5,0);span=53-28*u;height=-.097;}
 if(cut==35){eye={4,1.38+2*u,8.5};target=V(1.65,3.42+1.39*u,1.7);span=7;height=-.398;}
 if(cut==36||cut==37){eye={-.12,1.55,3};target={.14f+.55f*u,1.72,0};span=4.4;height=.046;}
 if(cut==38||cut==43){eye={-5,1.2,16};target=V(-2,5.65,0);span=cut==38?14-5*u:10.85;height=-4.45/span;}
 if(cut==39||cut==45){eye={-4,10,6};target=V(-3.1+.87*u,10.59,1);span=cut==39?5.82-2.37*u:2.17-1.12*u;height=-.97;}
 if(cut==40||cut==41||cut==50||cut==49||cut==51){
  eye={-10+20*u,1.38,41};target=V(cut==41?28-32*u:0,cut==49?80+35*u:cut==51?58:55,-148);
  span=cut==49?49:cut==41?79:cut==51?157:157-19*u;height=-(target.y-1.4)/span;
 }
 if(cut==42||cut==44){eye={.9f+3*u,1,10};target=V(.2,3,-15);span=31-4*u;height=-.11;}
 if(cut==51){eye.z=5;span=174;height=-.375;}
 if(cut==46){eye={1,5,20};target={.64,4.7,1.4};span=7+6*u;height=-.3;}
 if(cut==47)height=-.67;
 if(cut==52)height=-.6;
 if(cut==2||cut==9||cut==31||cut==12){tilt=0;}
 if(cut==45){height=-1.2;span=1.76-.9*u;target=V(-2.94+.16*u,10.72,1.4);}
 if(cut==43){target.y+=.49*sin(6*u);eye.x+=.73*u;}
 if(cut==46){height=-.52;}
 if(cut==49){target.y=105+22*u;span=72;}
 if(cut==40){target.y=36+35*u;height=-target.y/span;}
 if(cut==51){target.y=44;height=-.28;}

}
V background(float x,float y){
 if(sea){
  V c=ocean(x,y-height,.23,.084,t);
  if(cut==47){float r=sq(x+.08)+sq(y-.22);c=c+V(1.82)*expf(-r*24700);}
  if(cut==37||cut==38){
   float a=y-height+.094;
   if(y<height)c=c+V(.85,.88,.79)*expf(-sq((a-.07*cosf(8*x+3*t))/.033))*sat((read(clouds,750*x+980,1270*y+18*t)-.48)*8);
  }
  return c;
 }
 if(cut==52)return V(.0001);
 float bend=(cut==4||cut==26||cut==30)?sinf(u*PI):0;
 float r=sqrtf(x*x+y*y);
 float w=1+.17*bend*bend/(.028+r*r);
 V c=night(x*w+t*.006,y*w+t*.002);
 if(cut==1||cut==8||cut==19||cut==24||cut==32||cut==27||cut==28){
  float rad=cut==1?.75:cut==8?.163:cut==19?.41:cut==24?.25:cut==32?1.36:.36;
  c=earth(c,x,y,cut==1?.23:0,cut==1?-.53:cut==8?.22:cut==32?-1.32+.49*u:0,rad*(1+.17*u),t*.017);
 }
 if(cut==7||cut==17||cut==20||cut==21||cut==22||cut==23||cut==25){
  float rad=cut==21?1.37:cut==22?.79:cut==20?.48+.4*u:cut==25?.65:.387;
  c=earth(c,x,y,cut==21?.21:0,cut==21?-.71:cut==22?-.29:.041,rad,1.6+t*.012);
 }
 if(cut==3||cut==10||cut==11||cut==18||cut==48)c=earth(c,x,y,0,-1.48+.073*u,1.02,1.3);
 if(cut==0||cut==2||cut==9||cut==12||cut==31)c=c*.21+V(.004,.028,.056)*expf(-4*r);
 if(bend>0)c=c+V(.21,.41,.74)*(powf(bend,7)*expf(-sq((r-.29)*49))*(.18+4*read(clouds,966+633*x,824+728*y-54*t)));
 if(cut==5||cut==4||cut==29||cut==11){
  float l=sq(x+.294)+sq(y-.252);
  c=c+V(1,.701,.46)*(.001/(l+.000061)+.39*expf(-l*62));
 }
 return c;
}
V object(V d,V bg,float x,float y){
 RTCRayHit h{};h.ray=ray(eye,d);h.hit.geomID=RTC_INVALID_GEOMETRY_ID;
 rtcIntersect1(world,&h);
 if(h.hit.geomID==RTC_INVALID_GEOMETRY_ID)return bg;
 float dist=h.ray.tfar;
 V p=eye+d*dist,n=V(h.hit.Ng_x,h.hit.Ng_y,h.hit.Ng_z).unit();
 if(n.dot(d)>0)n=-n;
 if(sea){
  float lift=cut==38?13*(1-go(144.59,146.92)):0;
  if(p.y<lift+.24f*(sin(2*p.x+t*3)+sin(p.z*3+t*2.5f)))return bg;
 }
 auto m=sets[0].mat[h.hit.primID];V c=m.c;
 float rim=powf(1-sat(-d.dot(n)),3),vis=0;
 V l=sea?V(.57,.43,-.69).unit():V(-.86,.47,.21).unit();
 if(m.k==ROCK){
  float a=p.x+1.339*p.z,b=p.y-.671*p.z;
  float g=fb(a*36,b*36,5);
  float f=N(971*a,b*971);
  c=c*(.22+1.5*g*g+.21*f);
  n=(n+V(f-.5,g-.52,N(411*b,a*484)-.51)*.58).unit();
 }
 if(m.k==BARK){
  float a=p.x+p.z*.57,b=p.y-.28*p.z;
  float f=fb(a*4,b*7,5),e=N(a*41,b*57);
  c=c*(.45+f*.73+e*.48);
  n=(n+V(.5-f,e-.49,.2)*.38).unit();
 }
 V q=p+n*.00095;float nl=n.dot(l);
 if(nl>0&&!blocked(q,l,460))vis=nl;
 float ao=blocked(q,n,sea?.86:.072)?.51:1;
 V shade=sea?V(.38,.479,.58)*(.33+.47*sat(n.y)+.22*rim):V(.069,.129,.207)*(.39+.57*sat(n.y)+rim);
 float s=sat(n.dot((l-d).unit()));
 if(m.k==PAINT&&sea){
   float a=p.x+2.79,b=p.y-10.69,r=sqrtf(a*a+b*b);
   c=c*(.48+.64*N(atan2f(a,b)*73,r*6)+.22*N(a*391,b*391));
  }
 V col=m.k==LIGHT?c:c*(shade*ao+V(1,.78,.59)*(vis*(sea?1.4:1.86)));
 if(m.k!=LIGHT)col=col+V(.92,.81,.68)*(powf(s,44)*vis*(m.k==METAL?2.4:.58))+ice*(rim*(sea?.042:.018));
 if(m.k==PAINT&&sea){
  float a=p.x+2.79,b=p.y-10.69,r=sqrtf(a*a+b*b);
  float phi=atan2f(a,b);
  float fiber=N(phi*69,r*16)+.58*N(phi*271,r*37);
  float edge=sat((.262-r)*20)*sat((.31-b)*4);
  col=V(.016,.009,.005)+V(.39,.189,.043)*(edge*(.14+fiber*.63));
 }
 if(sea&&p.z>1.305&&abs(p.x+2.78)<.442&&abs(p.y-10.68)<.37&&m.k!=BARK){
   float a=p.x+2.79,b=p.y-10.69;
   float fog=sat((b+.052)*3)*(.26+.23*N(37*a,46*b));
   col=col+V(.225,.326,.482)*fog+V(.51,.53,.38)*expf(-sq(39*(b-.07-.64*a*a)))*sat(-5*a);
   if(cut==45||cut==39){
    float shut=expf(-sq((u-.57)*14));
    float v=sat((b+.52*a*a-.23+.54*shut)*94);
    col=mix(col,V(.012,.015,.016)*(1+.37*fb(a*69,b*46)),v);
   }
 }
 if(sea){
  float fog=1-expf(-dist*.0048);
  if(cut==39||cut==45)fog*=.22;
  col=mix(col,bg*.85,fog);
  if(cut==38&&p.y<13*(1-go(144.59,146.92))+.54)col=mix(col,V(.83,.85,.85),.74);
 }
 return col;
}
void draw(int W){
 int H=W*16/9;
 vector<unsigned char> data(W*H*3);
 view();
 V fw=(target-eye).unit(),rt=fw.cross(Y).unit(),up=rt.cross(fw);
 if(cut==38){float delta=13*(1-go(144.59,146.92));eye=eye+Y*delta;target=target+Y*delta;}
 float roll=tilt+(cut==32?.64*u:cut==26?2*u:0);
 float cs=cosf(roll),sn=sinf(roll);
 #pragma omp parallel for schedule(static)
 for(int i=0;i<H*W;i++){
  float xx=((i%W+.5f)/W-.5),yy=(H*.5f-(i/W+.5f))/W;
  float x=xx*cs-yy*sn,y=xx*sn+yy*cs;
  V c=background(x,y);
  if(mesh){
   V d=(target-eye+(rt*x+up*y)*span).unit();
   c=object(d,c,x,y);
  }
  if(cut==14||cut==15){
   float a=cut==14?.035*(1-u*.8):.017*(1-go(59.2,60.17));
   float g=sq(x+(cut==15?.186:0))+sq(y-(cut==15?.125:0));
   c=c+V(.22,.58,1.47)*(a*a/(g+.000026f)*4);
  }
  if(t>60.26&&t<62.51){
   float z=go(60.26,60.92)*(1-go(60.93,62.5));
   float a=x+.17,b=y-.142,r=sqrtf(a*a+b*b);
   float v=read(clouds,800+512*a/(z+.066),921+512*b/(z+.066));
   float d=r/(.015+z);
   c=c+V(2.13,1.14,.51)*(z*expf(-d*3.7)*5)+warm*expf(-sq((d-.45-v*.36)*12))*5;
   c=mix(c,V(9,5.2,2.43)*(.25+v*v),sat((.37+.28*v-d)*16)*z);
  }
  if(cut==16){
   float v=go(62.2,64.7);
   for(int j=0;j<15;j++){
    float dx=.94*sin(j*7.13),dy=cos(j*7.13),a=(x+.17)-dx*(.16+.76*v),b=y-.11-dy*(.16+.76*v);
    if(sq(a)+sq(b)<.000006*(1+j%3)*(.35+v*4))c=V(.026+.39*(a>0));
   }
  }
  if(cut==4||cut==26||cut==30)c=c*(1-expf(-sq((u-.61)*18)));
  if(cut==32)c=mix(c,V(2.7,1.74,.87),go(128.6,129.8));
  if(cut==33)c=mix(c,V(2.7,1.74,.87),1-go(129.8,130.8));
  c=c*(1-.49*(x*x+y*y))*(1-go(189,190.32));
  int k=i*3;
  for(float a:{c.x,c.y,c.z})data[k++]=255*sat(.012+.978*sqrtf(film(a)));
 }
 fwrite(data.data(),1,data.size(),stdout);
}
int main(int argc,char**argv){
 ifstream in("cuts.txt");double x;string line;
 while(in>>x){marks.push_back(x);getline(in,line);}marks.push_back(192);
 int W=atoi(argv[1]),fps=atoi(argv[2]),first=atoi(argv[3]),last=atoi(argv[4]);
 double start=omp_get_wtime();bake();
 for(cut=first;cut<last;cut++){
  for(auto &s:sets){s.tri.clear();s.mat.clear();}
  layout();mesh=!sets[0].tri.empty();if(mesh)commit();
  int a=fps?round(fps*marks[cut]):0,b=fps?round(fps*marks[cut+1]):1;
  for(int i=a;i<b;i++){
   u=(i-a+.5)/(b-a);t=mix(marks[cut],marks[cut+1],u);
   draw(W);
  }
  if(mesh)rtcReleaseScene(world);
  fprintf(stderr,"%d  %.3f\n",cut,omp_get_wtime()-start);
 }
}
