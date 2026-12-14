from pathlib import Path
from PIL import Image
import numpy as np, json, os, hashlib, shutil
def sha(p):
    with open(p,'rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def save(p,d):
    Path(p).write_text(json.dumps(d,indent=2)+'\n')
scratch=Path(os.environ['D'])
web=Path(os.environ['SITE'])
web.mkdir(exist_ok=False)
cfg=json.loads(Path('profile.json').read_text())
audit=json.loads(Path('review/render.json').read_text())
review=Path('review')
stats={}
for name,i in cfg['sets'].items():
    wd=scratch/str(i)
    files=audit['sets'][name]
    data=stats[name]={'frames':{}}
    keys=['hero','side','on',*cfg['switches']]+[k for k in ('focus','air','lamps','rain') if k in files]
    for k in keys:
        src=wd/(k+'.ppm')
        assert sha(src)==files[k]
        img=Image.open(src)
        width=cfg['width'] if k=='hero' else cfg['controlWidth']
        assert img.size==(width,width//2)
        out=review/(name+'-'+k+'.webp')
        img.save(out,lossless=True,method=4)
        data['frames'][k]=sha(out)
        if k in ("side","on","surface","reflection","air","occlusion","bounce","lamps","rain"):shutil.copyfile(out,web/out.name)
        if k=='hero':
            img.save(web/(name+'.jpg'),quality=96,subsampling=0,optimize=True)
            img.resize((1000,500),Image.Resampling.LANCZOS).save(web/(name+'.webp'),quality=92)
            img.resize((390,195),Image.Resampling.LANCZOS).save(review/(name+'-phone.webp'),lossless=True)
        elif k=='on':
            base=np.asarray(img,dtype='f')
        elif k!='side':
            diff=np.abs(base-np.asarray(img,dtype='f'))
            data[k]=[float(diff.mean()),float((diff.max(axis=2)>3).mean())]
            print(name,k,data[k])
            assert min(data[k])>0
save('review/metrics.json',stats)
shutil.copyfile('index.html',web/'index.html')
Path('SHA256SUMS').write_text(''.join(sha(f)+'  '+f.name+'\n' for f in sorted(web.iterdir())))
files=[Path('lock.json'),Path('SHA256SUMS'),*sorted(review.glob('*.webp')),review/'render.json',review/'metrics.json']
save('review/proof.json',{str(p):sha(p) for p in files})
