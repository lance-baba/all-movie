"""12 fps technical trial. No production or release authorization."""
from pathlib import Path
import sys,os,subprocess as sp,json,time,hashlib
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'lib/v10rc'))
import studio
out=Path(sys.argv[1]).resolve()
lab=here.parents[1]/'lab/weightless'
os.environ['pilot']=str(out)
binding=studio.read(out/'binding.json')
data,shots,key,cfg=studio.plan(lab,here/'cut-plan.json',Path(os.environ['D']))
assert key==binding['study'] and binding['renderer']==studio.sha(out/'pilot')
for f,v in binding['sources'].items():assert studio.sha(here/f)==v
def shoot(i,w,s,frame,n,d,mask=0):
    d.mkdir(exist_ok=True)
    sp.run(['bash',here/'try.sh',str(i),str(w),str(s),str(frame),str(n),d,str(mask)],check=True)
def encode(d,first,n):
    sp.run(['ffmpeg','-v','error','-framerate','12','-start_number',str(first),'-i',d/'%d.ppm','-frames:v',str(n),'-vf','transpose=1,crop=iw:trunc(iw*8/9)*2,scale=540:960:flags=lanczos,format=yuv420p','-c:v','libx264','-threads','3','-preset','fast','-crf','14','-movflags','+faststart',d/'take.mp4'],check=True)
for i in map(int,sys.argv[3:]):
    a,b=data['cuts'][i]
    risk=(shots[i]['peak']-a)//2
    n=(b-a+1)//2
    start=max(0,min(n-12,risk-6))
    folder=out/(sys.argv[2]+str(i))
    folder.mkdir()
    tm=time.monotonic()
    if sys.argv[2]=='test':
        shoot(i,496,1,start,12,folder)
        encode(folder,start,12)
    elif sys.argv[2]=='controls':
        for mask in (0,1,2,4,8,16,32):
            shoot(i,448,9,risk,1,folder/str(mask),mask)
        from PIL import Image
        import numpy as np
        images=[np.array(Image.open(next((folder/str(m)).glob('*.ppm'))),dtype=float) for m in (0,1,2,4,8,16,32)]
        diff=[abs(im-images[0]).mean() for im in images[1:]]
        assert min(diff)>0
        print('switches',i,diff,flush=True)
    elif sys.argv[2]=='trial':
        assert (out/('test'+str(i))/'record.json').is_file()
        shoot(i,1088,4,0,n,folder)
        encode(folder,0,n)
    else:raise ValueError('unsupported')
    files={str(f.relative_to(folder)):studio.sha(f) for f in folder.rglob('*') if f.is_file()}
    (folder/'record.json').write_text(json.dumps(dict(shot=i,phase=sys.argv[2],binding=binding,seconds=time.monotonic()-tm,files=files),indent=2)+'\n')
