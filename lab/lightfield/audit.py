"""Check published stills, continuous motion, cut placement and common file structure."""
from pathlib import Path
import json, subprocess as sp, sys
from PIL import Image
import numpy as np

here = Path(sys.argv[1])
def rgb(stem):
    a = np.array(Image.open(here / (stem+'.webp')).convert('RGB'), dtype='f')
    assert a.shape == (800,1600,3), stem
    return a

def change(stem, control):
    d = np.abs(rgb(stem) - rgb(control)).mean(axis=2)
    assert d.mean() > .01, control
    return '%.2f (%.1f%%)' % (d.mean(), (d>10).mean()*100)

for scene in '0123':
    print(scene,'bounce / air / materials', *[change(scene+'0',scene+'-'+s) for s in ['direct','off','bare']])
    for v in '012':
        key = scene+v
        print(key,change(key,'before-'+key),change(key,'coarse-'+key) if scene=='1' else '')

def check(name,shots,height):
    path = here / (name+'.mp4')
    meta = json.loads(sp.check_output(['ffprobe','-v','error','-show_streams','-of','json',path]))
    assert len(meta['streams']) == 1
    stream = meta['streams'][0]
    assert [stream[k] for k in ('width','height','r_frame_rate','pix_fmt','nb_frames')] == [1152,height,'24/1','yuv420p',str(shots*72)]
    data = path.read_bytes()
    assert 0 < data.find(b'moov') < data.find(b'mdat')
    frame = (144 if height==1152 else 72,144)
    samples = sp.check_output(['ffmpeg','-v','error','-xerror','-threads','2','-i',path,'-vf','scale=144:%s'%frame[0],'-pix_fmt','gray','-f','rawvideo','-'])
    samples = np.frombuffer(samples,dtype=np.uint8).astype('f').reshape((shots,72,*frame))
    for row in range(0,frame[0],72):
        image = samples[:,:,row:row+72,:]
        delta = np.abs(np.diff(image,axis=1)).mean(axis=(2,3))
        assert delta.min() > 0, name
        assert image.mean(axis=(2,3)).min()>5, name
        cuts = np.abs(image[1:,0]-image[:-1,-1]).mean(axis=(1,2))
        assert shots==1 or min(cuts) > np.median(delta), name
        print(name,row,'adjacent mean abs diff, 0/50/100th percentile', np.percentile(delta,[0,50,100]).round(2),'cuts',cuts.round(2))
    return samples

if 'images' not in sys.argv:
    original = check('baths',6,576)
    for t in (0,3,12):
        cut = check('clip-'+str(t),1,576)
        assert np.abs(cut[0]-original[t//3]).mean()<2
    if 'baths' not in sys.argv:
        single = check('study',4,576)
        stack = check('compare',4,1152)
        assert np.abs(single-stack[:,:,72:,:]).mean()<2
