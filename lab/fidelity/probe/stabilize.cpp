// Low-variance reconstruction in display space after per-ray HDR resolve.
// Keep the coverage of the centre pixel at new silhouettes.
#define STABILIZE
#include "resolve.cpp"
#undef main
bool secondPass;
struct View {vector<float> z;vector<V> color;};
View history[9];
void loadView(int t){
 View &b=history[t%9];
 b.color.resize(W*H);b.z.resize(W*H);
 char path[60];sprintf(path,secondPass?"stable/%03d.ppm":"fine/%03d.ppm",120*scene+t);
 auto fp=fopen(path,"rb");if(!fp)exit(5);
 char hdr[80];for(int i=0;i<3;i++)if(!fgets(hdr,80,fp))exit(4);
 vector<unsigned char> data(W*H*3);
 if(fread(data.data(),1,data.size(),fp)!=data.size())exit(6);
 fclose(fp);readSamples(t);auto &src=frames[t%13];
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int k=i+j*W;
  b.color[k]=V(data[3*k],data[3*k+1],data[3*k+2]);
  int q=2*i+2*j*sw;
  float z[]={src[q].z,src[q+1].z,src[q+sw].z,src[q+sw+1].z};
  // Median foreground depth rejects a single stray subpixel.
  b.z[k]=min(max(z[0],z[1]),min(max(z[2],z[3]),max(min(z[0],z[1]),min(z[2],z[3]))));
 }
}
void filterView(int t,bool tests){
 auto c=camera(t);
 auto &b=history[t%9];vector<V> out(W*H),strong(W*H),soft(W*H);
 vector<Rig> path;for(int j=0;j<60;j++)path.push_back(camera(j));
 #pragma omp parallel for schedule(dynamic,8)
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int i=y*W+x;float z=b.z[i];V col=b.color[i];
  V p=c.o+(c.f+c.a*((x+.5f-H)*c.h/H)+c.b*((H*.5f-y-.5f+shift*H)*c.h/H))*z;
  V sum;float wsum=0;
  int reach=secondPass?2:4;
  for(int j=max(t-reach,0);j<=min(t+reach,59);j++){
   if(t==j)continue;
   auto &a=path[j];auto &q=history[j%9];
   V d=p-a.o;float depth=a.f.dot(d);
   float scale=H/(depth*a.h);
   float u=a.a.dot(d)*scale+H-.5f,v=H*(.5f+shift)-.5f-a.b.dot(d)*scale;
   if(u<0||u>=W-1||v<0||v>=H-1)continue;
   int k=int(u)+int(v)*W;
   float du=u-int(u),dv=v-int(v);
   auto tap=[&](int id,float w){
    float dz=abs(q.z[id]-depth);
    if(dz>depth*.015f+.007f)w*=.045f;
    if(secondPass){
     V error=q.color[id]-col;
     w*=1/(1+error.dot(error)/5000.f);
    }
    sum=sum+q.color[id]*w;wsum+=w;
   };
   tap(k,(1-du)*(1-dv));tap(k+1,du*(1-dv));tap(k+W,(1-du)*dv);tap(k+W+1,du*dv);
  }
  V smooth=(col+sum)/(1+wsum);
  if(secondPass){
   out[i]=mix(col,smooth,.55f)/255.f;
   continue;
  }
  V local=smooth;
  if(x>0&&y>0&&x<W-1&&y<H-1){
   V delta;float weight=0;
   for(int off:{1,-1,W,-W}){
    V diff=b.color[i+off]-col;
    float w=1/(1+diff.dot(diff)/2350.f);
    weight+=w;delta=delta+diff*w;
   }
   local=smooth+delta*(.26f/(1+weight));
  }
  out[i]=local/255.f;
  if(tests){strong[i]=local/255.f;soft[i]=smooth/255.f;}
 }
 output(t,secondPass?"quiet":"stable",out);
 if(tests){output(t,"strong",strong);output(t,"soft",soft);}
}
int main(int argc,char**argv){
 if(argc<2)return 2;
 scene=atoi(argv[1]);seed=1071+scene;
 if(scene==3)factory();else if(scene==4)port();else street();
 home=eye;secondPass=getenv("SECOND")!=nullptr;
 for(int k=0;k<60;k++){
  loadView(k);if(k<4)continue;
  int t=k-4;
  if(argc>2&&abs(t-30)>1&&abs(t-8)>1&&abs(t-19)>1&&abs(t-41)>1&&abs(t-52)>1)continue;
  filterView(t,argc>2);
 }
 if(argc==2)for(int t=56;t<60;t++)filterView(t,false);
}
