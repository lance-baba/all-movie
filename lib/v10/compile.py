"""Generate two adapters beside the immutable reference renders."""
from prepare import *

def edit(s,a,b):
    need(s.count(a)==1,'unmatched renderer hook: '+a[:45])
    return s.replace(a,b)
def compile_one(source,output,includes):
    run(['g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp',
         *['-I'+str(a) for a in [HERE,*includes,LIB,LAB/'daylight']],source,
         '-l:libembree4.so.4','-o',output],env=env())
def station_v10(root):
    old=root/'station'
    q=LAB/'qingling'
    d=root/'platform'
    d.mkdir()
    s=(old/'resolve.cpp').read_text()
    s=edit(s,'action((t+.5f)/fps);','action(v10::stamp(t));')
    s=edit(s,'photograph(shotID,(t+.5f)/count)','photograph(shotID,v10::progress(t,count))')
    s=s[:s.index(' // Compare the same world time')]+"""
 vector<V> before;
 if(v10::test(t)||v10::pair())before=linear;
 v10::recover(linear,W,[&](int i){return self.ray[i].rgb+(shotID==1?self.reflection[i]:V());},
   [&](int i,int k){return self.ray[i].kind==self.ray[k].kind &&
     abs(self.ray[i].z-self.ray[k].z)<.01f+.025f*self.ray[i].z;});
 if(v10::test(t)){
  Record ref;trace(ref,t,count,W,true);
  v10::meter(t,W,[&](int i){return ref.ray[i].rgb+(shotID==1?ref.reflection[i]:V());},before,linear);
 }
"""+s[s.index(' scatter(linear,W,H);'):]
    s=edit(s,' scatter(linear,W,H);',' for(int branch=0;branch<=int(v10::pair());branch++){ if(branch)linear.swap(before); scatter(linear,W,H);')
    s=edit(s,'exit(6);','exit(6); }')
    (d/'resolve.cpp').write_text('#include "exposure.h"\n'+s)
    shutil.copyfile(old/'main.cpp',d/'main.cpp')
    compile_one(d/'main.cpp',d/'take',[old,q])

def drive_v10(root):
    d=root/'drive'
    q=LAB/'ignition'
    s=(q/'main.cpp').read_text()
    s=edit(s,'const char* path,int strata','vector<Pixel>& img,int strata,bool grid')
    s=edit(s,'pose(s);sceneUpdate();','if(!grid){pose(s);sceneUpdate();}')
    s=edit(s,'vector<Pixel> img(w*h);','img.resize(w*h);')
    s=edit(s,'int i=y*w+x;V sum;','if(grid&&(x%8!=4||y%8!=4))continue; int i=y*w+x;V sum;')
    s=s[:s.index(' FILE*out=fopen(path')]+"""
}
#include "drive.inc"
#include "resolve.cpp"
int main(int argc,char**argv){
 if(argc!=7)return 2;
 int id=atoi(argv[1]),n=atoi(argv[4]),w=atoi(argv[5]);
 setID=id<4?2:3;withDriver=(id==1||id==6);scene=3;seed=4817;initNoise();stepSize=.29;
 if(setID==2)harbor();else court();
 flags=0;loadCar();
 auto load=[](const char* name,void* data,size_t count){
  FILE* f=fopen(name,"rb");if(!f||fread(data,1,count,f)!=count)exit(4);fclose(f);};
 load("../letters",textMap,sizeof textMap);load("volume.bin",probes,sizeof probes);
 deque<Layer> layers;int next=0;
 for(int t=0;t<n;t++){
  while(!layers.empty()&&layers.front().f<t-7)layers.pop_front();
  while(next<=min(n-1,t+7))layers.emplace_back(id,next++,n,w);
  develop(layers,t-layers.front().f,w);
 }
}
"""
    (d/'main.cpp').write_text(s)
    s=(q/'resolve.cpp').read_text()
    s=s[s.index('void precipitation'):s.index('void resolve(')]
    s=edit(s,' precipitation(s,image,mid.data,w);',"""
 vector<V> before;
 if(!mid.ref.empty()||v10::pair())before=image;
 auto gain=[&](int i){return s.ev*(1-.256f*(sq((i%w+.5f)/h-1)+sq(.5f-(i/w+.5f)/h)));};
 v10::recover(image,w,[&](int i){return mid.data[i].col()*gain(i);},[&](int i,int k){
   auto a=mid.data[i],b=mid.data[k];
   return a.part==b.part&&a.k==b.k&&abs(int(a.depth)-int(b.depth))<48+.027f*a.depth;
 });
 if(!mid.ref.empty())v10::meter(mid.f,w,[&](int i){return mid.ref[i].col()*gain(i);},before,image);
 for(int branch=0;branch<=int(v10::pair());branch++){ if(branch)image.swap(before);
 precipitation(s,image,mid.data,w);""")
    s=edit(s,'fwrite(bytes.data(),1,bytes.size(),stdout);','if(fwrite(bytes.data(),1,bytes.size(),stdout)!=bytes.size())exit(6); }')
    # A multi-sample pixel represents its centre rather than the single jitter.
    s=edit(s,'V jitter0=jitter(mid.f);','V jitter0=v10::spp==1?jitter(mid.f):V(.5,.5,0);')
    s=edit(s,'V q=r-jitter(l.f);','V q=r-(v10::spp==1?jitter(l.f):V(.5,.5,0));')
    s=edit(s,'printf("P6\\n%d %d\\n255\\n",w,h);','')
    (d/'resolve.cpp').write_text(s)
    compile_one(d/'main.cpp',d/'take',[d,q,ROOT/'lib/v10rc/coach'])
def manifest(root):
    files=['station/binding.json','station/take','platform/take','platform/resolve.cpp',
           'drive/take','drive/resolve.cpp','drive/main.cpp','drive/letters','drive/2/volume.bin','drive/3/volume.bin']
    files.extend('station/'+k for k in read(root/'station/binding.json') if k!='take')
    return {k:sha(root/k) for k in files}
def adapters(root):
    start=time.monotonic()
    station_v10(root)
    drive_v10(root)
    write(root/'binding.json',manifest(root))
    print('V10 adapters',round(time.monotonic()-start,3),flush=True)
if __name__=='__main__':adapters(Path(sys.argv[1]).resolve())
