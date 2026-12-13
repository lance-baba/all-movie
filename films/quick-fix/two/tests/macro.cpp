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
    float a=i*pi/10,b=a+pi/10;
    float h=z-.28f*i/20;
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
 float vignette=1.04f-.39f*(sq(float(x)/W-.5f)+sq(float(y)/H-.5f));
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
int main(int argc,char**argv){
 W=atoi(argv[1]);H=W*16/9;
 for(int j=2;j<argc;j++){
 all.clear();float t=atoi(argv[j])/24.f;
 closeup(t);Camera cam={{-2.397,0,.94},2.85,.44,-.48};
 char path[128];sprintf(path,"tests/%03d.ppm",atoi(argv[j]));render(t,cam,path);
 }}
