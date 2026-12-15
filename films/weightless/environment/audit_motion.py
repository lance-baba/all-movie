"""Check the delivered files and every decoded video frame of this trial."""
from pathlib import Path
import hashlib, json, subprocess, sys
import numpy as np

base = Path(__file__).resolve().parent
site = Path(sys.argv[1])
report = json.loads((base / 'motion-report.json').read_text())
for name, digest in report['files'].items():
    if hashlib.sha256((site / name).read_bytes()).hexdigest() != digest:
        raise ValueError(name)
movie = site / 'flight.mp4'
def decode(*args):
    return subprocess.check_output(['ffmpeg','-v','error','-xerror','-i',movie,*args,'-'])
raw = decode('-vf','scale=135:240','-pix_fmt','gray','-f','rawvideo')
luma = np.frombuffer(raw, np.uint8).reshape((348,240,135))
if len({frame.tobytes() for frame in luma}) != len(luma):
    raise ValueError('duplicate decoded image')
if luma.std((1,2)).min() < 1:
    raise ValueError('blank frame')
audio = np.frombuffer(decode('-ar','24000','-ac','2','-f','f32le'),np.float32)
windows = audio[:29*24000*2].reshape(29,24000,2)
if (windows.std(1) < 1.e-5).any():
    raise ValueError('silent channel for one second')
plan = json.loads((base.parent / 'cut-plan.json').read_text())
for shot, (start,end) in enumerate(plan['cuts']):
    frames = luma[start//2:(end+1)//2].astype(np.int16)
    delta = np.abs(np.diff(frames,axis=0)).mean((1,2))
    print(f'{shot}  frames={len(frames)}  luma change min/max={delta.min():.2f}/{delta.max():.2f}')
# Exact audio packet payloads, irrespective of MP4 metadata.
aac = decode('-map','0:a','-c','copy','-f','hash').decode().strip()
if aac!='SHA256=c2a05522741ce45393d6bcac76149dc872b0ac72780758394cd0913e293d4b60':
    raise ValueError('music changed')
# Independently walk both players' compressed image sheets. Compare every
# decoded tile with the MP4 at the same time, allowing WebP and codec losses.
import base64, io
from PIL import Image

def sequence(page, prefix, sides):
    text=(site/page).read_text()
    data,_=json.JSONDecoder().raw_decode(text.split(prefix,1)[1])
    for block in data:
        with Image.open(io.BytesIO(base64.b64decode(block,validate=True))) as im:
            w,h=im.width//(3*sides),im.height//4
            if w*16!=h*9:raise ValueError('aspect')
            for k in range(12):
                tiles=[]
                for j in range(sides):
                    x,y=(k%3*sides+j)*w,(k//3)*h
                    tile=im.crop((x,y,x+w,y+h)).resize((135,240)).convert('L')
                    tiles.append(np.asarray(tile,dtype=np.int16))
                yield tiles

def compare(name, tiles, reference):
    delta=np.abs(tiles-reference.astype(np.int16)).mean(axis=(1,2))
    print(name,len(delta),'maximum frame mean error',round(float(delta.max()),3))
    if delta.max()>=8:raise ValueError('playback correspondence '+name)

compare('backup',np.stack([a for a, in sequence('frames.html','const sheets=',1)]),luma)
pair=np.stack(list(sequence('compare.html','const data=',2)))
compare('revision',pair[:,1],luma[72:252])
if len(sys.argv)>2:
    movie=Path(sys.argv[2])
    old=decode('-vf','scale=135:240','-pix_fmt','gray','-f','rawvideo')
    compare('original',pair[:,0],np.frombuffer(old,np.uint8).reshape(luma.shape)[72:252])
