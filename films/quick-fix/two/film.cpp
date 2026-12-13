#include <cmath>
#include <algorithm>
#include <cstdio>
#include <vector>
using namespace std;
constexpr float pi=3.14159265f;
struct V{
 float x,y,z;
 V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
 V operator*(V b)const{return{x*b.x,y*b.y,z*b.z};}
 V operator*(float b)const{return{x*b,y*b,z*b};}
 float dot(V b)const{return x*b.x+y*b.y+z*b.z;}
 V cross(V b)const{return {y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
 V unit()const{return *this*(1.f/sqrtf(dot(*this)+1e-19f));}
 V roll(float a){return{x,y*cosf(a)-z*sinf(a),z*cosf(a)+y*sinf(a)};}
};
float sat(float x){return max(0.f,min(1.f,x));}
float smooth(float x){x=sat(x);return x*x*(3-2*x);}
#include <cstdlib>
#include <ctime>
#include <string>
using std::vector;
float tween(float t,float a,float b){return smooth((t-a)/(b-a));}
float arc(float t,float a,float b){return sinf(pi*sat((t-a)/(b-a)));}
V mix(V a,V b,float f){return a+(b-a)*f;}
V X={1,0,0},Y={0,1,0},Z={0,0,1},O={0,0,0};
V rotate(V a,float z,float y){
 float ca=cosf(z),sa=sinf(z),cb=cosf(y),sb=sinf(y);
 float x=a.x*ca-a.y*sa;
 return {x*cb+a.z*sb,a.x*sa+a.y*ca,a.z*cb-x*sb};
}
struct Point{V p,n;};
struct Tri{Point a,b,c;int mat;};
struct Basis{
 V p=O,x=X,y=Y,z=Z;
 V vec(V a){return x*a.x+y*a.y+z*a.z;}
 V pos(V a){return vec(a)+p;}
 Basis sub(V u,float rz=0,float ry=0){return {pos(u),vec(rotate(X,rz,ry)),vec(rotate(Y,rz,ry)),vec(rotate(Z,rz,ry))};}
 Point point(V u,V n){return {pos(u),vec(n)};}
};
vector<Tri> all;
void quad(Point a,Point b,Point c,Point d,int m){all.push_back({a,b,c,m});all.push_back({a,c,d,m});}
enum Mat{WALNUT,OAK,BLUE,RED,RUBBER,CARBON,GOLD,CHROME,WHITE,EYE,BLUSH,LIGHT,TEAL,BLACK,STRIPE,TAN,ORANGE,INDIGO,INK,PALE,PAPER};
V paint[]={{.25,.087,.031},{.86,.438,.163},{.014,.33,.4},{.83,.028,.012},{.026,.032,.041},{.049,.081,.096},{.98,.52,.095},{.76,.8,.83},{1,.935,.805},{.008,.006,.009},{1,.21,.105},{.38,1,1},{.038,.144,.134},{.005,.005,.006},{1,.56,.012},{.56,.34,.13},{.91,.221,.042},{.026,.063,.114},{.075,.079,.07},{.99,.73,.32},{.94,.771,.52}};
int divs=48;
bool small=false;
void lathe(Basis B,vector<pair<float,float>> ring,int m,int count=0,float flute=0,int freq=12){
 int N=count?count:divs;
 vector<Point> A(N),C(N);
 for(int j=0;j<(int)ring.size();j++){
  auto [z,r]=ring[j];auto lo=ring[max(j-1,0)],hi=ring[min(j+1,(int)ring.size()-1)];
  float h=hi.first-lo.first,d=lo.second-hi.second;
  for(int i=0;i<N;i++){
   float t=2*pi*i/N,cs=cosf(t),sn=sinf(t),q=flute*cosf(freq*t),slope=flute*freq*sinf(freq*t)/max(.1f,r);
   V n=V{h*(cs-slope*sn),h*(sn+slope*cs),d}.unit();
   C[i]=B.point({cs*(r+q),sn*(r+q),z},n);
  }
  if(j)for(int i=0,l=N-1;i<N;l=i++)quad(A[l],A[i],C[i],C[l],m);
  swap(C,A);
 }
}
void cyl(Basis B,float low,float high,float r,int m,float b=.014,int n=0){
 b=min({b,(high-low)*.46f,r*.44f});
 if(small)lathe(B,{{low,0},{low,r},{high,r},{high,0}},m,n);
 else lathe(B,{{low,0},{low,r-b},{low+.29f*b,r-.29f*b},{low+b,r},{high-b,r},{high-.29f*b,r-.29f*b},{high,r-b},{high,0}},m,n);
}
void egg(Basis b,V p,V r,int m,int n=24){
 vector<Point> prev(n),cur(n);
 for(int j=0;j<=n/2;j++){
  float a=pi*(2.f*j/n-.5f);
  for(int i=0;i<n;i++){
   float t=2*pi*i/n;
   V v={cosf(a)*cosf(t),cosf(a)*sinf(t),sinf(a)};
   cur[i]=b.point(p+v*r,V{v.x/r.x,v.y/r.y,v.z/r.z}.unit());
  }
  if(j)for(int i=0,l=n-1;i<n;l=i++)quad(prev[l],prev[i],cur[i],cur[l],m);
  swap(prev,cur);
 }
}
void box(Basis b,V p,V dims,int m,float radius=.01f){
 V r=dims*.5f;float a=min({radius,r.x*.95f,r.y*.95f,r.z*.95f});
 for(int face=0;face<6;face++){
  V k=face<2?X:face<4?Y:Z,l=face<2?Y:face<4?Z:X,o=face<2?Z:face<4?X:Y;
  V f=k*((face%2?1.f:-1.f)*(k.dot(r)-a));
  Point grid[4][4];
  for(int i=0;i<4;i++)for(int j=0;j<4;j++){
   V delta=k*(face%2?1.f:-1.f)+l*(i==0?-1.f:i==3?1.f:0.f)+o*(j==0?-1.f:j==3?1.f:0.f);
   V q=f+l*((l.dot(r)-a)*(i<2?-1.f:1.f))+o*((o.dot(r)-a)*(j<2?-1.f:1.f));
   V n=delta.unit();grid[i][j]=b.point(p+q+n*a,n);
   if(i&&j)quad(grid[i-1][j-1],grid[i][j-1],grid[i][j],grid[i-1][j],m);
  }
 }
}
void rod(Basis b,V p,V q,float r,int m,int n=16){
 V z=(q-p).unit(),x=z.cross(abs(z.z)>.96?Y:Z).unit(),y=z.cross(x);
 Basis k={b.pos(p),b.vec(x),b.vec(y),b.vec(z)};
 lathe(k,{{0,r},{(q-p).dot(z),r}},m,n);
}
void line(Basis b,V p,V q,float r,int m){
 rod(b,p,q,r,m);egg(b,p,{r,r,r},m,10);egg(b,q,{r,r,r},m,10);
}
// Time and axis share the same drive parameter.
float turn(float t,bool second){
 float q=0;
 for(int i=0;i<4;i++){
  float a=second?9.04f+i*.395f:5.51f+i*.62f;
  q+=tween(t,a,a+(second?.31f:.49f));
 }
 return q;
}
float screwZ(float q){return .125f+.92f*(1-q/4);}
void screw(Basis B,float q){
 float z=screwZ(q);
 Basis b=B.sub(Z*z,-q*pi*1.64f);
 if(z>.126){
  cyl(B,0,z,.114,CHROME,.008,small?8:24);
  if(!small){
   for(int i=0;i<150;i++){
    float a=-q*pi*1.64f-i*pi/10,b=a-pi/10;
    float h=z-(.92f/3.28f)*i/20;
    if(h<0)break;
    rod(B,{.113f*cosf(a),.113f*sinf(a),h},{.113f*cosf(b),.113f*sinf(b),h-.014f},.029f,CHROME,6);
   }
  }
 }
 lathe(b,{{0,0},{0,.242},{.025,.287},{.128,.287},{.172,.255},{.195,.19},{.195,0}},CHROME);
 for(int k=0;k<2;k++)box(b.sub(O,pi*k/2),{0,0,.195},{.421,.085,.009},BLACK,.003);
 if(!small)for(int k=0;k<3;k++){
  auto c=b.sub(O,k*pi*2/3+.3);
  box(c,{.287,0,.076},{.004,.054,.096},CARBON,.002);
 }
}
void board(Basis b,float t,bool main){
 box(b,{0,0,-.304},{9,4.42,.608},OAK,.108);
 box(b,{0,0,-.516},{8.99,4.41,.042},WALNUT,.012);
 for(int k:{-1,1}){
  box(b,{k*2.06f,0,.064},{1.72,.929,.128},INDIGO,.061);
  cyl(b.sub({k*1.53f,0,0}),.122,.21,.30,GOLD,.018);
  cyl(b.sub({k*1.53f,0,0}),.19,.82,.199,INDIGO,.03);
  screw(b.sub({k*2.397f,0,0}),main?turn(t,k==1):0);
 }
 box(b,{0,0,.903},{3.48,.475,.436},INDIGO,.185);
 for(int k:{-1,1})box(b,{k*1.29f,0,.902},{.082,.483,.448},GOLD,.034);
}
void bit(Basis b,bool electric){
 // ends of the driver meet the cross slot at z=0
 for(int k=0;k<2;k++)box(b.sub(O,k*pi/2),{0,0,.077},{.34,.076,.154},CARBON,.013);
 lathe(b,{{.09,.057},{.22,.148},{.32,.15},{.39,.131},{electric?.6f:2.12f,.131}},CHROME);
 if(!electric){
  cyl(b,1.43,1.64,.139,CARBON,.012);
  cyl(b,1.5,1.56,.142,STRIPE,.006);
 }
}
struct Pix{float depth=-999;V n;int mat=-1;};
struct Screen{
 int w,h;float k;V view,right,down,c;
 vector<Pix> g;
 Screen(int W,int H,float K,V v,V center):w(W),h(H),k(K),view(v.unit()),c(center),g(w*h){
 right=Z.cross(view).unit();down=right.cross(view);}
 V proj(V p){p=p-c;return {p.dot(right)*k+w*.5f,p.dot(down)*k+h*.5f,p.dot(view)};}
 V world(int x,int y,float z){return c+right*((x+.5f-w*.5f)/k)+down*((y+.5f-h*.5f)/k)+view*z;}
 void draw(bool shadow){
 for(auto &v:all){
 V p=proj(v.a.p),q=proj(v.b.p),r=proj(v.c.p);
 int x0=max(0,(int)floorf(min({p.x,q.x,r.x}))),y0=max(0,(int)floorf(min({p.y,q.y,r.y})));
 int x1=min(w-1,(int)max({p.x,q.x,r.x})),y1=min(h-1,(int)max({p.y,q.y,r.y}));
 if(x0>x1||y0>y1)continue;
 q=q-p;r=r-p;float det=q.x*r.y-q.y*r.x;
 if(fabsf(det)<.000001f)continue;
 float inv=1/det;
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
 float dx=x+.5f-p.x,dy=y+.5f-p.y,u=(dx*r.y-dy*r.x)*inv,vv=(dy*q.x-dx*q.y)*inv;
 if(min({u,vv,1-u-vv})<-.00001f)continue;
 Pix &s=g[y*w+x];float z=p.z+q.z*u+r.z*vv;
 if(z>s.depth){
 s.depth=z;
 if(!shadow){s.mat=v.mat;s.n=(v.a.n*(1-u-vv)+v.b.n*u+v.c.n*vv).unit();}
 }
 }
 }}
 float shade(V pos){
 V p=proj(pos);int x=p.x,y=p.y;if(x<5||x>w-6||y<5||y>h-6)return 1;
 float sh=0;
 for(int j=-3;j<=3;j+=2)for(int i=-3;i<=3;i+=2)sh+=sat((g[x+i+(y+j)*w].depth-p.z)*k*.36f-.27f);
 return 1-sh*.0625f;
 }
};
float grain(int x,int y){unsigned v=unsigned(x)*978733u+y*9199u;v=(v^(v>>12))*9065539u;return (v&65535)/65535.f;}
float noise(float x,float y){
 int i=floorf(x),j=floorf(y);float u=smooth(x-i),v=smooth(y-j);
 return (grain(i,j)*(1-u)+grain(i+1,j)*u)*(1-v)+(grain(i,j+1)*(1-u)+grain(i+1,j+1)*u)*v;
}
float sq(float a){return a*a;}
float sp8(float q){q=sat(q);q*=q;q*=q;return q*q;}
unsigned char enc(float x){x=max(0.f,x);return 255*sqrtf(sat(x*(2.51f*x+.03f)/(x*(2.43f*x+.59f)+.14f)));}
struct Camera{V focus;float width,elev,az;};
int W=432,H=768;
vector<unsigned char> shade(Camera a){
 vector<unsigned char> pixels(H*W*3);
 float c=cosf(a.az),s=sinf(a.az);
 V view={s*cosf(a.elev),-c*cosf(a.elev),sinf(a.elev)};
 V K=V{-.57,-.42,1}.unit(),R=V{.28,.9,.68}.unit();
 float dist=max(a.width*1.48f,7.0f);
 Screen cam(W,H,W/a.width,view,a.focus),shadow(1000,1000,540/dist,K,a.focus);
 cam.draw(false);shadow.draw(true);
 V half1=(K+view).unit(),half2=(R+view).unit();
 int dx[12],dy[12];for(int a=0;a<12;a++){
 float t=a*2.39996f,r=1+(.21f*W/540)*a*a;dx[a]=roundf(cosf(t)*r);dy[a]=roundf(sinf(t)*r);}
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
 int idx=x+y*W;auto px=cam.g[idx];
 V p=cam.world(x,y,px.depth),n=px.n;if(n.dot(view)<0)n=n*(-1);
 int m=max(0,px.mat);
 float rnd=grain(x,y)-.5f,ao=0;
 if(x>=42&&x<W-42&&y>=42&&y<H-42){
 for(int a=0;a<12;a++){
 int u=x+dx[a],v=y+dy[a];
 V d=cam.world(u,v,cam.g[v*W+u].depth)-p;
 ao+=sat((n.dot(d.unit())-.075f)*1.7f)*sat(1-d.dot(d)*1.3f);
 }}
 ao=1-.79f*sat(ao/6.8f);
 float sh=shadow.shade(p+n*(1.9f/shadow.k));
 float window=smooth(.5f+1.5f*cosf((p.x*.89f-p.y*.58f+p.z*.27f+1.2f)*.69f));
 float b=.84f+.16f*window;
 V color=paint[m];
 if(m==OAK||m==WALNUT){
 float u=p.x,v=p.y+p.z*.74f+.2f*noise(p.x*.21f,p.y*1.3f);
 float wood=.76f+.29f*noise(.21f*u,15*v)+.16f*noise(.51f*u,48*v)+rnd*.093f;
 color=color*wood;
 }
 if(m==TEAL)color=color*(.58f+.29f*window+.08f*noise(p.x,p.y)+.12f*rnd);
 float front=sat(n.dot(K))*sh*b;
 float rim=sat(n.dot(R));
 V light=V{.25f,.256f,.29f}*(.86f+.22f*n.z)+V{1,.834,.633}*(1.03f*front)+V{.56,.84,1}*(.44f*rim);
 float f=sp8(half1.dot(n)),g=sp8(half2.dot(n));
 V refl=n*(2*n.dot(view))-view;
 float strip=smooth((.15f-fabsf(refl.x+.62f))*26)*sat(1.8f*refl.z+.5f);
 float glint=.8f*sh*sq(sq(f))+.88f*sq(sq(g))+.39f*strip+.29f*sq(1-n.dot(view));
 float spec=m==TEAL?.015f:m==RED||m==BLUE||m==INDIGO?.29f:m==RUBBER?.05f:m==EYE?.12f:.08f;
 V out=(color*light+V{1,.941,.843}*(spec*glint))*ao;
 if(m==CHROME||m==GOLD){
 float reflection=.09f+.47f*smooth(refl.z+.16f)+.72f*smooth(.5f+1.8f*sin(8*refl.x+2*refl.z))*sat(1-abs(refl.y));
 out=(color*(reflection*(.35f+sh*.55f)+.09f)+V{1,.94,.87}*(glint*.94f))*ao;
 }
 if(m==LIGHT)out={.59,1.55,1.8};
 if(m==WHITE)out=out+V{.18,.18,.18};
 if(m==BLACK)out=paint[m];
 if(px.mat<0)out=paint[TEAL]*.5f;
 float vignette=1.04f-.56f*(sq(float(x)/W-.5f)+sq(float(y)/H-.5f));
 out=out*vignette;
 pixels[idx*3]=enc(out.x);pixels[idx*3+1]=enc(out.y);pixels[idx*3+2]=enc(out.z);
 }
 return pixels;
}
float timeS;
void render(float t,Camera cam,const char* path){
 auto buf=shade(cam);
 FILE *file=fopen(path,"wb");fprintf(file,"P6\n%d %d\n255\n",W,H);fwrite(buf.data(),1,buf.size(),file);fclose(file);
}
void closeup(float t){
 Basis b;box(b,{0,0,-.8},{60,60,.37},TEAL,.08);
 board(b,t,true);
 float q=turn(t,false);
 bit(b.sub({-2.397f,0,screwZ(q)+.199f+.68f*(1-tween(t,5.05,5.48))+.6f*tween(t,7.96,8.4)},-q*pi*1.64f),false);
}
float blink(float t,float a){return arc(t,a,a+.21);}
void face(Basis b,float r,float t,bool blue){
 bool asleep=blue&&t>4.1f&&t<20.94f;
 bool shocked=blue?t>=20.94f:t>13.84f;
 float eye=asleep?0.f:1.f;
 for(float k:{.48f,3.1f,4.41f,11.72f,13.28f,18.96f,21.85f})eye*=1-blink(t,k);
 if(blue&&t>20.93&&t<21.2)eye=tween(t,20.94,21.12);
 float look=blue?-.084f:.085f;
 if(!blue&&t>11.3&&t<17)look=.0;
 float dy=(!blue&&t>13.7&&t<17)?-.112f:0;
 float talk=(blue&&t<2.25||!blue&&((t>2.59&&t<4.5)||(t>11.52&&t<12.37)||(t>20.17&&t<21.66)))?.086f*sq(sinf(13*t)):0;
 for(int side:{-1,1}){
  float x=side*.319f;
  if(eye>.18){
   egg(b,{x,-r+.017f,0},{.289f,.17f,(shocked?.394f:.354f)*eye},WHITE);
   V at={x+look,-r-.128f,dy};
   egg(b,at,{.148,.083,.209f*eye},EYE);
   egg(b,at+V{-.044,-.074,.072f*eye},{.044,.025,.052f*eye},WHITE,12);
  }else{
   line(b,{x-.206f,-r+.025f,-.03},{x,-r-.018f,-.087},.044,EYE);
   line(b,{x,-r-.018f,-.087},{x+.206f,-r+.025f,-.03},.044,EYE);
  }
  float a=shocked?.58f:asleep?.314f:.47f;
  float f=!blue&&t<13.35f?-.11f:.055f;
  line(b,{x*.55f,-r-.014f,a+f},{x*1.5f,-r+.076f,a-f*.51f},.055,RUBBER);
  if(!blue)egg(b,{side*.55f,-r+.177f,-.278f},{.112,.065,.058},BLUSH,12);
 }
 if(shocked||asleep||talk>.044f){
  egg(b,{0,-r-.008f,-.562f},{shocked?.122f:.157f,.042f,(shocked?.149f:.091f)+talk},EYE,18);
 }else{
  for(int s:{-1,1})line(b,{0,-r-.018f,-.55f},{s*.179f,-r-.002f,-.47f},.044,EYE);
 }
}
void redTool(Basis b,float t){
 bit(b,false);
 cyl(b,1.93,2.25,.353,RUBBER,.065);
 cyl(b,2.12,2.28,.625,STRIPE,.059);
 lathe(b,{{2.21,0},{2.21,.65},{2.25,.75},{2.39,.764},{2.65,.646},{2.93,.677},{3.44,.841},{3.8,.883},{5.02,.883},{5.34,.827},{5.52,.696},{5.63,.48},{5.69,.11},{5.69,0}},RED);
 cyl(b,2.32,2.42,.768,RUBBER,.026);
 cyl(b,5.20,5.33,.85,STRIPE,.036);
 for(int j=0;j<14;j++){
  auto a=b.sub(O,2*pi*j/14);
  egg(a,{.695,0,3.15},{.085,.068,.403},RUBBER,12);
 }
 cyl(b,5.62,5.71,.362,RUBBER,.034);
 if(!small)face(b.sub(Z*4.29f),.881,t,false);
}
void blueTool(Basis b,float t){
 bit(b,true);
 cyl(b,.46,.83,.36,CARBON,.051);
 cyl(b,.54,.63,.365,CHROME,.012);
 lathe(b,{{.77,.0},{.78,.526},{.85,.659},{1.42,.723},{1.50,.698},{1.52,.0}},RUBBER,80,.019f,20);
 cyl(b,1.43,1.57,.726,LIGHT,.024);
 lathe(b,{{1.53,0},{1.54,.731},{1.61,.803},{2.06,.83},{2.6,.92},{2.94,1.014},{3.4,1.04},{4.38,1.04},{4.77,.986},{4.88,.93},{4.89,0}},BLUE);
 cyl(b,4.78,5.2,1.009,CARBON,.104);
 cyl(b,4.8,4.876,1.022,RUBBER,.022);
 cyl(b,5.19,5.26,.782,BLUE,.029);
 for(int j=-1;j<=1;j++)box(b,{j*.23f,-.986f,4.999f},{.16,.066,.088},j==1&&t>5&&t<21?CARBON:LIGHT,.023);
 for(int j=0;j<8;j++){
  auto a=b.sub(O,pi*.25*j);
  if(j!=6)egg(a,{.825,0,2.443},{.125,.116,.526},RUBBER,14);
 }
 egg(b,{0,-.898,2.381},{.28,.116,.42},CARBON);
 egg(b,{0,-.979,2.395},{.204,.087,.326},ORANGE);
 if(!small)face(b.sub(Z*3.787),1.038,t,true);
}
float knock(float t){return arc(t,19.77,20.2)+arc(t,20.63,21.06);}
void actors(float t){
 float travel=tween(t,8.21,8.94);
 float q=turn(t,t>=8.5f);
 float z0=screwZ(q)+.199f;
 float x=-2.397f+4.794f*travel;
 float z=z0+.68f*(1-tween(t,5.05,5.48))+.63f*arc(t,2.5,3.26);
 if(t>=7.94f&&t<9.04f)z=.324f+.92f*travel+.89f*arc(t,7.94,9.04);
 if(t>10.6)z=.324f+1.51f*tween(t,10.6,11.32)+.49f*arc(t,11.41,12.39);
 if(t>17){
  x+=1.29f*tween(t,17.65,19.43);
  z-=1.421f*tween(t,17.65,19.43)-.43f*arc(t,17.65,18.49)-.418f*arc(t,18.51,19.43);
 }
 float lean=(.162f+.078f*sin(5*t))*(1-tween(t,3.66,4.99))-.177f*arc(t,3,4);
 lean+=.18f*arc(t,8.22,8.93)-.142f*arc(t,11,12.6)+.074f*arc(t,13.9,15.79);
 lean+=.048f*tween(t,17,18.8)+.158f*knock(t)-.134f*arc(t,21.04,21.84);
 float yaw=-q*pi*1.64f;
 if(t<5)yaw=.22f*(1-tween(t,3.51,4.94));
 if(t>=7.94&&t<=9.04)yaw=-(4*pi*1.64f-6*pi)*(1-travel);
 if(t>10.6)yaw=-(4*pi*1.64f-6*pi)*(1-tween(t,10.6,11.14))+.21f*tween(t,17,18);
 redTool(Basis{}.sub({x,0,z},yaw,lean),t);
 float leave=tween(t,3.6,4.94);
 float sleep=tween(t,4.2,5.5)*(1-tween(t,20.97,21.33));
 float bz=1.948f+.25f*arc(t,0,1.52)+.085f*sinf(5*t)*(1-leave)-2.408f*leave+.73f*arc(t,3.6,4.94);
 bz+=.083f*sleep*sinf(t*4.3f)+.586f*arc(t,20.98,21.7)+.153f*arc(t,21.88,22.65);
 float bl=-.14f+.055f*sinf(5*t)*(1-leave)+.34f*arc(t,3.57,4.9);
 bl+=sleep*(.032f+.017f*sinf(t*4.3f))+.157f*arc(t,21.04,21.56)+.022f*knock(t);
 blueTool(Basis{}.sub({2.397f+4.30f*leave,0,bz},-.17f,bl),t);
}
Camera shot(float t){
 if(t<2.5)return {{0,0,3.65f},7.47f-.48f*tween(t,0,2.5),.255,.055};
 if(t>=3.63&&t<5)return {{1.09f,0,3.69f},9.62f,.292,.019};
 if(t<5)return {{-1.87f,0,5.45f-.35f*tween(t,3.42,4.93)},4.41f+.34f*tween(t,2.6,4.72),.134,.084};
 if(t<8.5f)return {{-2.397f+.843f*tween(t,8.09,8.5),0,1.074f-.35f*tween(t,5.54,7.94)},2.71f+.713f*tween(t,7.96,8.5),.455f+.22f*tween(t,5.67,8.21),-.45f+.408f*tween(t,5,8.47)};
 if(t<11)return {{1.1f+1.23f*tween(t,8.5,9.33),0,1.32f-.47f*tween(t,9.21,10.63)},5.429f-2.12f*tween(t,8.58,9.72),.598,.28};
 if(t<13)return {{2.17f,0,4.96f},4.42f,.204,-.125};
 if(t<17){
 float f=tween(t,13,16.37);
 return {mix({2.17f,0,4.96f},{0,-21.0f,.05f},f),4.42f+28.91f*f,.204f+1.054f*f,-.125f*(1-f)};
 }
 if(t<19.67f)return {{6.11f-1.19f*tween(t,17.4,19.63),0,3.48f},4.571f+1.65f*tween(t,17.2,19.51),.137,.016};
 return {{5.041,0,3.818},5.524f-.5f*tween(t,21.54,22.85),.098,.038};
}
#include "decor.inc"
int main(int argc,char**argv){
 W=atoi(argv[1]);H=W*16/9;
 for(int j=2;j<argc;j++){
 all.clear();float t=atoi(argv[j])/24.f;
 bench(t);
 char path[128];sprintf(path,"raw/%03d.ppm",atoi(argv[j]));render(t,shot(t),path);
 }}
