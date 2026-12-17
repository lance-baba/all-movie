"""One scoped phoenix study, no batch or master. Requires both probe runs."""
import json,hashlib,subprocess as sp,sys,time,os
from pathlib import Path
import numpy as np
from PIL import Image
from probe import W,anchors,verify
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'lib/v10rc'))
from sky import digest,read,sha
import sky_screen
from build import lighting
def check(ok,msg):
 if not ok: raise ValueError(msg)
def rgb(b):return hashlib.sha256(b).hexdigest()
def measure(d,r):
 lighting.verify()
 for folder in (d,r):
  log=(folder/'clear').read_text().splitlines()
  check(not any(x.startswith('overlap ') for x in log),'opening collision')
  clear=[x.split()[1:] for x in log if x.startswith('geometry ')]
  check(len(clear)==288 and all(int(n)==0 and abs(float(t)-i/24)<1e-5 for i,(t,n) in enumerate(clear)),'incomplete opening check')
  path=(folder/'route').read_text().splitlines()
  check(len([x for x in path if x.startswith('cam ')])==889 and not any(x.startswith('hit ') for x in path),'camera clearance')
 check(sha(d/'route')==sha(r/'route'),'route drift')
 check(not (d/'heaven').samefile(r/'heaven') and sha(d/'heaven')==sha(r/'heaven'),'independent binaries')
 for root in (d,r):verify((root/'probes.log').read_text())
 out={}
 for f in anchors:
  views=[]
  for k in range(6):
   p=f'p{f:03}-{k}.png'
   im=Image.open(d/p);w=384 if k else W
   check(im.size==(w,w*9//16) and im.mode=='RGB' and sha(d/p)==sha(r/p),'probe mismatch '+p)
   out[p]=rgb(im.tobytes())
   views.append(np.asarray(im.resize((240,135)),float))
  diff=lambda i,j:np.abs(views[i]-views[j]).mean()
  check(diff(0,5)<15 and diff(1,2)>.5 and diff(3,5)>.5 and diff(4,5)>.5 and views[0].std()>10,'probe veto '+str(f))
 return dict(frames=out,source={p.name:sha(p) for p in [here/'world.in',here/'contact.in',here/'build.py',here/'probe.py',here/'skin.in',here/'gust.in']})
def run(d,r,out):
 ev=measure(d,r)
 review=read(here/'scope.json')
 check(review['probes']==digest(ev) and review['scope']=='pilot only' and review['reviewer'] and len(review['notes'])==len(anchors),'review drift')
 out.mkdir(exist_ok=False)
 start=time.monotonic();n=W*W*27//16
 args=[d/'heaven',str(W),'4',*map(str,range(888))]
 cmd=f'ffmpeg -nostdin -v error -f rawvideo -pix_fmt rgb24 -s {W}x{W*9//16} -r 24 -i - -vf scale=out_color_matrix=bt709 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -pix_fmt yuv420p -c:v libx264 -threads 2 -preset fast -crf 18 -g 24 -movflags +faststart'.split()
 hashes=[]
 with (out/'log').open('wb') as log,sp.Popen(args,env=dict(PATH=os.environ['PATH'],OMP_NUM_THREADS='4'),stderr=log,stdout=sp.PIPE) as p,sp.Popen(cmd+[out/'trial.mp4'],stdin=sp.PIPE) as enc:
  for i in range(888):
   data=p.stdout.read(n);check(len(data)==n,'short frame')
   if i in anchors:check(rgb(data)==ev['frames'][f'p{i:03}-0.png'],'anchor drift '+str(i))
   hashes.append(rgb(data));enc.stdin.write(data)
   if i%4==0:Image.frombytes('RGB',(W,W*9//16),data).resize((288,162)).save(out/f'{i:03}.jpg',quality=91)
   if i%12==0:print(i,round(time.monotonic()-start,2),flush=True)
  enc.stdin.close();check(not p.stdout.read() and p.wait()==enc.wait()==0,'encode')
 lines=(out/'log').read_text().splitlines()
 check(not any(l.startswith(('danger ','body ')) for l in lines),'collision')
 check([int(l.split()[1]) for l in lines if l.startswith('done ')]==list(range(888)) and len(set(hashes))==888,'order')
 (out/'trial.json').write_text(json.dumps(dict(rgb=hashes,video=sha(out/'trial.mp4'),screen=digest(ev),seconds=time.monotonic()-start)))
if __name__=='__main__':
 d,r=map(Path,sys.argv[1:3])
 if len(sys.argv)==3:print(digest(measure(d,r)))
 else:run(d,r,Path(sys.argv[3]))
