"""Recompute from the original poses and logged surface probes."""
import sys, json, os, hashlib, subprocess as sp
from pathlib import Path
import numpy as np
from PIL import Image
sys.path.insert(0,'.')
from shoot import sample_frame,starts,cuts,pose,CATALOG,clearance

def save(name,data):
    Path('review/'+name+'.json').write_text(json.dumps(data,indent=2)+'\n')

def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()

build=Path(os.environ['B'])
rows=[line for line in (build/'render.log').read_text().splitlines() if line.startswith('GRIP ')]
assert len(rows)==1344
Path('review/skin.tsv').write_text('\n'.join(rows)+'\n')
skin=np.array([r.split()[1:] for r in rows],float).reshape(672,2,10)
assert np.isfinite(skin).all() and (skin[:,:,0]==np.arange(672)[:,None]).all()
assert skin[:,:,2].min()>=0 and skin[:,:,4].min()>0
data,angles=zip(*(sample_frame(i) for i in range(672)))
points=np.array(data)
assert np.array_equal(points,np.fromfile(build/'track.bin','<f4').reshape(points.shape))
assert np.isfinite(points).all()
result={}
for k,(a,b) in enumerate(zip(starts,starts[1:])):
    key='BP-%03d'%(k+1)
    errors=[]
    hand_gap=[]
    blade=[]
    for i in range(a,b):
        f=pose(np.clip(float(points[i,61,1]),0,CATALOG[key][1]),key)
        for j,side in enumerate(('left','right')):
            if f[side+'Secure']:
                errors.extend(skin[i,j,5:])
            f[side]['joints']=points[i,4+j*30:24+j*30].reshape(5,4,3)
        if k:
            gaps=dict(clearance(f))
            assert min(gaps.values())>-.1,(i,min(gaps.items(),key=lambda x:x[1]))
            hand_gap.append(gaps['hands'])
            if k==1:blade.append(gaps['left blade'])
    bend=float(np.max(angles[a:b]))
    jump=float(np.linalg.norm(np.diff(points[a:b,[26,56]],axis=0),axis=-1).max())
    result[key]=dict(frames=b-a,bendDegrees=bend,maxElbowDeltaMM=jump,
        minSkinAboveTableMM=skin[a:b,:,4].min(),maxCorrectionMM=skin[a:b,:,3].max(),
        maxHeldTipGapMM=max(errors),minDigitGapMM=min(hand_gap,default=None),
        minSupportBladeGapMM=min(blade,default=None))
    print(key,result[key])
    assert bend<46 and jump<30 and max(errors)<.1
save('frames',result)
m=json.loads(sp.check_output(['ffprobe','-v','error','-show_entries','stream=codec_name,width,height,duration,avg_frame_rate,nb_frames','-of','json','demo.mp4']))
v,=m['streams']
assert (v['width'],v['height'],v['avg_frame_rate'],float(v['duration']),v['nb_frames'])==(640,360,'24/1',28.,'672')
save('audio',dict(audioStreams=0,reason='Silent motion study'))
sel=[0,30,72,133,155,186,215,219,245,262,280,297,311,347,365,392,412,431,444,460,492,506,548,570,588,605,628,667]
sheet=Image.new('RGB',(4*320,7*180))
with sp.Popen(['ffmpeg','-v','error','-xerror','-i','demo.mp4','-pix_fmt','rgb24','-f','rawvideo','-'],stdout=sp.PIPE) as proc:
    for i in range(672):
        raw=proc.stdout.read(640*360*3)
        assert len(raw)==640*360*3 and np.frombuffer(raw,np.uint8).std()>12
        if i in sel:
            j=sel.index(i)
            sheet.paste(Image.frombytes('RGB',(640,360),raw).resize((320,180)),(320*(j%4),180*(j//4)))
    assert not proc.stdout.read(1) and proc.wait()==0
sheet.save('review/cuts.jpg',quality=92)
save('decode',dict(**m,frames=672,sha256=sha('demo.mp4'),samples=sel))
