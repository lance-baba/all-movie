"""Compare static architecture at identical world-space cameras. Diagnostics only.
Builds two disposable copies. Tags the outermost building constructor that
emitted each triangle, without changing its vertices or scene order.
"""
import sys, json, re, subprocess as sp, os, tempfile
from pathlib import Path
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
FAMILIES=['palace','temple','arch','bridge','gallery','belfry','observatory','hamlet','tier','lookout','pilgrimSteps','moonGarden']
TAGS="""
struct Mark {
 size_t start; int id;
 static int depth;
 static vector<pair<size_t,int>> limits;
 static int instances;
 Mark(int family):start(sets[0].tri.size()),id(family*10000+(++instances)){++depth;}
 ~Mark(){if(--depth==0&&sets[0].tri.size()>start){
    limits.push_back({start,id});limits.push_back({sets[0].tri.size(),0});
 }}
};
int Mark::depth=0,Mark::instances=0;
vector<pair<size_t,int>> Mark::limits;
"""
ANALYSE="""
#include <map>
int main(){
 scene=2;seed=587;realm();commit();
 vector<int> codes(sets[0].tri.size());
 for(size_t i=0;i<Mark::limits.size();i+=2){
  auto [start,id]=Mark::limits[i];
  fill(codes.begin()+start,codes.begin()+Mark::limits[i+1].first,id);
 }
 for(int frame=0;frame<576;frame+=6){
  T=frame/24.f;dolly(T);
  map<int,int> sizes;
  for(int j=0;j<144;j++)for(int i=0;i<256;i++){
   float u=(2*i+1-256)/256.f,v=(144-2*j-1)/256.f;
   V d=(dirV+(rightV*u+upV*v)*fov).unit();
   RTCRayHit hit{};hit.ray=ray(eye,d);hit.hit.geomID=RTC_INVALID_GEOMETRY_ID;
   rtcIntersect1(world,&hit);
   if(hit.hit.geomID==0)++sizes[codes.at(hit.hit.primID)];
  }
  for(auto [id,count]:sizes)if(id)printf("%d %d %d\\n",frame,id,count);
 }
}
"""
def build(tmp,rev):
    lab=tmp/'lab/heaven'
    lab.mkdir(parents=True)
    for rel in ['films','lab/daylight','lib']:
        (tmp/rel).symlink_to(ROOT/rel)
    for rel in ['lab/sky-gate','lab/heaven']:
        for name in sp.check_output(['git','ls-tree','-r','--name-only',rev,rel],cwd=ROOT,text=True).splitlines():
            if not name.endswith(('.h','/main.cpp','/build')):continue
            dst=tmp/name
            dst.parent.mkdir(parents=True,exist_ok=True)
            dst.write_bytes(sp.check_output(['git','show',rev+':'+name],cwd=ROOT))
    # Pin camera in both versions. No original production world is edited.
    s=(HERE/'main.cpp').read_text().split('int main(')[0]
    if not (lab/"grove.h").exists():s=s.replace('#include "grove.h"','')
    (lab/'main.cpp').write_text(s.replace('#include "life.h"',TAGS+'\n#include "life.h"')+ANALYSE)
    found=set()
    for p in [*lab.glob('*.h'),tmp/'lab/sky-gate/palace.h']:
        s=p.read_text()
        for i,name in enumerate(FAMILIES,1):
            s,n=re.subn(r'(void '+name+r'\([^{}]*\)\s*\{)',lambda m:m[0]+'Mark measure('+str(i)+');',s)
            if n:found.add(name)
        p.write_text(s)
    assert set(FAMILIES[:4])<=found
    sp.run(['bash',lab/'build',tmp],cwd=tmp,check=True)
    raw=sp.check_output([tmp/'heaven'],cwd=tmp,text=True)
    hits={frame:{} for frame in range(0,576,6)}
    for row in raw.splitlines():
        frame,ID,pixel=map(int,row.split())
        # 0.1% minimum screen coverage per instance.
        if pixel>=37:hits[frame][ID]=pixel
    counts={k:0 for k in FAMILIES}
    concurrent={k:0 for k in FAMILIES}
    for row in hits.values():
        for i,k in enumerate(FAMILIES,1):
            n=sum(ID//10000==i for ID in row)
            counts[k]+=n
            concurrent[k]+=int(n>=2)
    return dict(samples=len(hits),instance_appearances=counts,multiple_visible=concurrent,
                any_building=sum(bool(r) for r in hits.values()),
                repeated_family=sum(len(r)>len(set(v//10000 for v in r)) for r in hits.values()))
if __name__=='__main__':
    out={}
    for rev in ['69e60a0','a9249d7','34ef435']:
        with tempfile.TemporaryDirectory() as t:
            out[rev]=build(Path(t),rev)
            print(rev,out[rev],flush=True)
    Path(sys.argv[1]).write_text(json.dumps(out,indent=2)+'\n')
