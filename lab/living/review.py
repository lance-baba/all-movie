import os, subprocess,sys,hashlib
from pathlib import Path
from PIL import Image
out=Path(sys.argv[2]);out.mkdir(exist_ok=True)
frames=[95,152,194,212,457,512,526,553,685]
env=dict(os.environ,CHECKS='1',OMP_NUM_THREADS='4')
for k in ('ORIGINAL','GORGE','ROUTE','CLEAR','FORMS'):env.pop(k,None)
with subprocess.Popen([sys.argv[1],'1280','4',*map(str,frames)],stdout=subprocess.PIPE,env=env) as p:
 for f in frames:
    for i in range(6):
        w=384 if i else 1280
        size=(w,w*9//16)
        raw=p.stdout.read(3*size[0]*size[1])
        im=Image.frombytes('RGB',size,raw)
        im.save(out/f'{f}-{i}.jpg',quality=96,subsampling=0)
        print(f,i,hashlib.sha256(raw).hexdigest(),flush=True)
 if p.stdout.read(1) or p.wait():raise RuntimeError('render failed')
