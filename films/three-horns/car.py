from pathlib import Path
import os,sys,subprocess as sp,json,time,tempfile,shutil
import numpy as np
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'lib/c17'))
from gate import climb,save,sha,need,metric
def car(d,k):
    profile=json.loads((here/'profile.json').read_text())
    row=profile['shots'][k]
    a,b=profile['cuts'][k]
    n=b-a+1
    f=row['clock'];end=f+n-1
    w=profile['width']
    key=sorted({f,f+n//2-1,end,f+row['peak'],*([f+29,f+47] if k==2 else [])})
    bin=d/'bin'
    wd=bin/('3' if row['camera']>=4 else '2')
    for file,h in json.loads((here/'review/build.json').read_text()).items():need(sha(bin/file)==h,file)
    need(not set(('METER','DIRECT','HYBRID','GRID49')).intersection(os.environ),'reserved environment')
    hybrid=[False]
    def call(op,lo,hi,folder,s=1,**extra):
        env=dict(os.environ,**extra)
        if hybrid[0]:env["HYBRID"]="1"
        return sp.check_output([bin/("hybrid" if hybrid[0] else "run"),str(row['camera']),op,str(w),str(f),str(end),str(lo),str(hi),folder,'0',str(s)],env=env,cwd=wd,stderr=sp.DEVNULL)
    def measure(folder,i,direct):
        raw=call('resolve',i,i,folder,METER='1',**({'DIRECT':'1'} if direct else {}))
        return np.frombuffer(raw,np.uint8).reshape(w//16,w//8,3)
    start=time.monotonic()
    ref={}
    with tempfile.TemporaryDirectory(dir=d) as tmp:
        for i in key:
            call('trace',i,i,tmp,7,GRID49='1')
            ref[i]=measure(tmp,i,True)
    refTime=time.monotonic()-start
    folder=d/f's{k}'
    folder.mkdir()
    raster=[1]
    def probe(tier):
        hybrid[0]=tier.endswith("mix")
        s=int(tier[0])
        if raster[0]!=s:
            for p in folder.glob('*.bin'):p.unlink()
            raster[0]=s
        # Resolve needs its neighbours. Trace only the probe window before a costly promotion.
        for i in key:
            radius=0 if tier.endswith('raw') else 7
            call('trace',max(f,i-radius),min(end,i+radius),folder,s)
        vals={i-f:metric(ref[i],measure(folder,i,tier.endswith('raw')),row['box'],8) for i in key}
        print(k,tier,vals,flush=True)
        return vals
    def finish(tier):
        call('trace',f,end,folder,raster[0])
        movie=d/f'{k}-{tier}.mp4'
        env=dict(os.environ)
        if hybrid[0]:env["HYBRID"]="1"
        if tier.endswith('raw'):env['DIRECT']='1'
        with sp.Popen([bin/("hybrid" if hybrid[0] else "run"),str(row['camera']),'resolve',str(w),str(f),str(end),str(f),str(end),folder,'0'],cwd=wd,env=env,stdout=sp.PIPE) as p:
            sp.run(['ffmpeg','-v','error','-n','-framerate','24','-f','image2pipe','-vcodec','ppm','-i','-','-pix_fmt','yuv420p','-c:v','libx264','-threads','3','-crf','13',movie],stdin=p.stdout,check=True)
            need(p.wait()==0,'resolve')
        return movie
    from motion import review
    attempts,movie=climb(['1raw','1taa','2taa','2mix','3mix','7raw'],probe,finish,[28,6,25,8],
                        [i-f for i in key],lambda m:review(m,n,k))
    report=dict(shot=k,elapsed=time.monotonic()-start,referenceSeconds=refTime,attempts=attempts,movie=movie.name,hash=sha(movie))
    save(d/f'{k}.json',report)
    for p in folder.glob('*.bin'):p.unlink()
if __name__=='__main__':car(Path(sys.argv[1]).resolve(),int(sys.argv[2]))
