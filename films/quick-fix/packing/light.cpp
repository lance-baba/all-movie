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
struct Vertex{V p,n;float mat,group;};
struct Pixel{float z=-100;V n;int mat=-1;};
struct Screen{
 int w,h;float k;V view,right,down,center={0,0,2.06};
 vector<Pixel> g;
 Screen(int W,int H,float K,V v):w(W),h(H),k(K),view(v.unit()),g(w*h){
 right=V{0,0,1}.cross(view).unit();down=right.cross(view);}
 V proj(V p){p=p-center;return {p.dot(right)*k+w*.5f,p.dot(down)*k+h*.5f,p.dot(view)};}
 V world(int x,int y,float z){return center+right*((x+.5f-w*.5f)/k)+down*((y+.5f-h*.5f)/k)+view*z;}
 void draw(const vector<Vertex>& vs,bool film=false){
 for(size_t i=0;i<vs.size();i+=3){
 auto a=vs[i],b=vs[i+1],c=vs[i+2];if((a.mat==10)!=film)continue;
 V p=proj(a.p),q=proj(b.p),r=proj(c.p);
 int x0=max(0,(int)floorf(min({p.x,q.x,r.x}))),y0=max(0,(int)floorf(min({p.y,q.y,r.y})));
 int x1=min(w-1,(int)max({p.x,q.x,r.x})),y1=min(h-1,(int)max({p.y,q.y,r.y}));
 q=q-p;r=r-p;float det=q.x*r.y-q.y*r.x;
 if(fabsf(det)<.00001f)continue;
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
 float dx=x+.5f-p.x,dy=y+.5f-p.y,u=(dx*r.y-dy*r.x)/det,v=(dy*q.x-dx*q.y)/det;
 if(min({u,v,1-u-v})<-.00001f)continue;
 Pixel &s=g[y*w+x];float z=p.z+q.z*u+r.z*v;
 if(z>s.z)s={z,(a.n*(1-u-v)+b.n*u+c.n*v).unit(),(int)a.mat};
 }
 }}
 float shadow(V p){
 V q=proj(p);int x=q.x,y=q.y;if(x<6||x>=w-6||y<6||y>=h-6)return 1;
 float sum=0;
 for(int i=-4;i<=4;i+=2)for(int j=-4;j<=4;j+=2){
 float dz=g[(y+i)*w+x+j].z-q.z;sum+=smooth((dz-.03f)*13);}
 return 1-sum/25;
 }
};
V palette[]={{1,.44,.005},{.019,.014,.013},{.056,.049,.05},{.46,.46,.46},{.041,.193,.197},{.9,.69,.46},{.018,.031,.07},{.76,.023,.008},{.94,.91,.84},{.05,.43,1}};
float rnd(int x,int y){unsigned v=(unsigned)x*978733+y*9199u;v=(v^(v>>12))*9065539u;return (v&65535)/65535.f;}
float glint(V n,V l,V view,float expn){return powf(sat(n.dot((view+l).unit())),expn);}
unsigned char enc(float x){return 255*powf(sat(x*(2.51f*x+.03f)/(x*(2.43f*x+.59f)+.14f)),.45455f);}
extern "C" void render(int i,float height,float *cloth,int length,unsigned char *out){
 static vector<Vertex> base;
 if(base.empty()){
 FILE*f=fopen("base.bin","rb");Vertex a;while(fread(&a,sizeof(a),1,f))base.push_back(a);fclose(f);
 }
 vector<Vertex> vs=base;
 for(auto &v:vs){
 if(v.group==1){
 float angle=-111*pi/180*(1-smooth((i-115)/24.f));v.p=v.p.roll(angle)+V{0,2,1.55f};v.n=v.n.roll(angle);
 }else if(v.group>=2){
 v.p.z+=height;v.p.x+=.77;v.p.y-=.35;
 if(v.group==3){v.p.x+=2*smooth((i-99)/16.f);v.p.z+=8*smooth((i-96)/17.f);}
 }
 }
 Vertex*extra=(Vertex*)cloth;vs.insert(vs.end(),extra,extra+length);
 int w=720,h=1280;V dir={.121,-1,.30};
 Screen main(w,h,94,dir),glass(w,h,94,dir),key(1024,1024,77,{.75,-.4,1}),rim(840,840,63,{-.75,.42,.91});
 #pragma omp parallel sections
 {
 #pragma omp section
 main.draw(vs);
 #pragma omp section
 glass.draw(vs,true);
 #pragma omp section
 key.draw(vs);
 #pragma omp section
 rim.draw(vs);
 }
 V D=main.view,K=key.view,R=rim.view,F=V{-.5f,-.75f,.6f}.unit();
 int dx[12],dy[12];for(int a=0;a<12;a++){
 float t=a*2.39996f,r=2+.191f*a*a;dx[a]=roundf(cosf(t)*r);dy[a]=roundf(sinf(t)*r);}
 #pragma omp parallel for
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
 int idx=x+y*w;auto s=main.g[idx],g=glass.g[idx];
 V p=main.world(x,y,s.z),n=s.n;if(n.dot(D)<0)n=n*(-1);
 int m=max(0,s.mat);V col=palette[m];float grain=rnd(x,y)-.5;
 float ao=0;
 if(x>=32&&x<w-32&&y>=32&&y<h-32){
 for(int a=0;a<12;a++){
 float t=a*2.39996f,r=2+.048f*a*a;
 int u=x+dx[a],v=y+dy[a];
 V d=main.world(u,v,main.g[v*w+u].z)-p;
 ao+=sat((n.dot(d.unit())-.065f)*1.6f)*sat(1-d.dot(d)*1.35f);
 }}
 ao=1-.82f*sat(ao/6);
 float sky=.20f+.09f*n.z+.07f*sat(n.dot(F));
 float keyLight=key.shadow(p+n*.024f),rimLight=rim.shadow(p+n*.02f);
 V light=V{1,.95,.91}*sky+V{1,.76,.51}*(1.08f*sat(n.dot(K))*keyLight)+V{.75,.89,1}*(.94f*sat(n.dot(R))*rimLight);
 float shine=(m==0||m==7||m==8)?.22f:(m==3?.63f:.034f);
 if(m==4){
 float band=.51f+.53f*smooth((.72f-p.x*.32f+p.z*.28f))+.18f*sat(1-p.z*.15f);
 light=light*band;shine=.002f;
 }
 if(m==2)col=col*(.97f+grain*.19f);
 if(m==7)col=col*(.97f+grain*.08f);
 float sp=glint(n,K,D,41)*keyLight+glint(n,R,D,34)*rimLight+.27f*glint(n,F,D,52);
 V color=(col*light+V{1,.95,.93}*(shine*sp))*ao;
 if(m==9)color=(i<84?V{.1,.9,2.8}:V{.05,.11,.17});
 if(g.z>s.z-.001f&&g.mat==10){
 V N=g.n;if(N.dot(D)<0)N=N*(-1);
 V refl=N*(2*N.dot(D))-D;
 float gleam=.5*glint(N,K,D,152)+.6*glint(N,R,D,124)+.43*glint(N,F,D,192);
 gleam+=.42*powf(1-sat(N.dot(D)),3)+.30f*smooth((.082f-fabsf(refl.x+.62f))*48)*sat(refl.z*2);
 color=color*.973f+V{1,1,1}*(.009f+gleam);
 }
 color=color*(.92f+grain*.032f);
 out[idx*3]=enc(color.x);out[idx*3+1]=enc(color.y);out[idx*3+2]=enc(color.z);
 }
}
