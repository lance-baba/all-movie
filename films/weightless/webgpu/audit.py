"""Measure same-camera fidelity on real raw frames and publish lossless comparisons."""
from pathlib import Path
import json,hashlib,sys,math
from PIL import Image
import numpy as np
from scipy.ndimage import gaussian_filter
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parent/'environment'))
from meter import regions,sha,check
site,out,original=map(Path,sys.argv[1:4])
archive=json.loads((here.parent/'environment/motion-report.json').read_text())
records=json.loads((out/'measure.json').read_text())
assets=json.loads((site/'assets.json').read_text())
take=[0,3,24,29,30,31,35,43,45,59]
def lum(im):
    return np.asarray(im.convert('RGB'),dtype='f') @ np.array([.2126,.7152,.0722],dtype='f')
def mean(a):return round(float(np.mean(a,dtype=np.float64)),4)
def ssim(x,y):
    def blur(v):return gaussian_filter(v,1.5,radius=5)
    a,b=blur(x),blur(y)
    s=((2*a*b+6.5025)*(2*(blur(x*y)-a*b)+58.5225))/((a*a+b*b+6.5025)*(blur(x*x)+blur(y*y)-a*a-b*b+58.5225))
    return mean(s[5:-5,5:-5])
def grab(key):
    with Image.open(out/f'{name}-{key}.png') as im:
        check(im.size==(540,960) and im.getextrema()[3]==(255,255),'gate or alpha')
        return im.convert('RGB')
def save(im,tag):
    dest=site/(name+'-'+tag+'.webp')
    im.save(dest,'WEBP',lossless=True,method=4)
    with Image.open(dest) as f:check(f.convert('RGB').tobytes()==im.tobytes(),'lossless')
    return sha(dest)
results={}
for rec in records['results']:
    name=rec['scene'];i=list(regions).index(name)+2
    check(not rec['errors'] and len(rec['times_ms'])==rec['frames']==60,'draw')
    check(sha(site/(name+'.dat'))==assets[name]['sha256'],'changed data')
    base=archive['records']['trial'+str(i)]
    stats=results[name]={'samples':{},'p95_ms':round(float(np.percentile(rec['times_ms'],95)),2),
       'original_take_s':base['seconds'],'gpu_draw_s':round(sum(rec['times_ms'])*.001,4)}
    prev=None
    for frame in take:
        raw=original/f'trial{i}'/f'{frame}.ppm'
        check(sha(raw)==base['files'][raw.name],'raw mismatch')
        ref=Image.open(raw).transpose(Image.Transpose.ROTATE_270).crop((2,64,542,1024))
        test=grab(frame)
        x,y=lum(ref),lum(test)
        check(y.std()>3,'blank')
        e=y-x;ae=np.abs(e)
        info=dict(mae=mean(ae),p99=round(float(np.percentile(ae,99)),3),ssim=ssim(x,y))
        stats['samples'][frame]=info
        if frame in (30,31):info['residual_change']=mean(np.abs(e-prev))
        if frame==30:
            stats['ref_webp']=save(ref,'cpu');stats['webgpu_webp']=save(test,'gpu')
            repeat,shift=lum(grab('repeat')),lum(grab('shift'))
            stats['same_pose_error']=mean(np.abs(repeat-y))
            stats['shift_55cm_error']=mean(np.abs(shift-y))
            check(stats['same_pose_error']<.1 and stats['shift_55cm_error']>stats['same_pose_error']+.1,'camera control')
        prev=e
    stats['mae']=mean([i['mae'] for i in stats['samples'].values()])
    stats['ssim']=mean([i['ssim'] for i in stats['samples'].values()])
    print(name,stats['mae'],stats['ssim'],stats['samples'][30],stats['same_pose_error'],stats['shift_55cm_error'],flush=True)
if len(results)==3:
    (out/'comparison.json').write_text(json.dumps(results,indent=2)+'\n')
