"""Build a separate scored pilot and verify its stream against the signed silent take."""
import numpy as np, hashlib, json, sys, subprocess as sp
from pathlib import Path
from scipy.io import wavfile
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parent/'score'))
from master import measure
src,mix,out=map(Path,sys.argv[1:])
sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
if sha(src)!=json.loads((here/'metrics.json').read_text())['video']:raise ValueError('wrong silent pilot')
out.mkdir(exist_ok=True)
def track(key):
    rate,x=wavfile.read(mix/(key+'-raw.wav'))
    if rate!=48000 or x.shape!=(1440000,2):raise ValueError('stem size')
    return x
t=np.arange(1440000)/48000
def duck(at,w):return np.exp(-((t-at)/w)**2)[:,None]
music=track('score')*(1-.28*duck(9.36,.84)-.19*duck(21.74,.48))
fx=track('air')*(2.12-.59*duck(9.36,1.53)+.56*duck(3.5,1.35)+.42*duck(21.74,.45))
def ff(*v):return sp.check_output(['ffmpeg','-nostdin','-v','error',*v])
movie=out/'ascent.mp4'
for name,x in [('music',music),('foley',fx),('full',music+fx)]:
    path=mix/(name+'.wav')
    wavfile.write(path,48000,x.astype('f'))
    m=measure(path)
    gain=min(-1.95-m['dBTP'],(-21 if name=='foley' else -16)-m['LUFS'])
    opts=['-af',f'volume={gain}dB','-c:a','aac','-b:a','256k','-movflags','+faststart']
    if name=='full':ff('-i',src,'-i',path,'-map','0:v','-map','1:a','-c:v','copy',*opts,movie)
    else:ff('-i',path,*opts,out/(name+'.m4a'))
def video(f):return ff('-i',f,'-map','0:v','-c','copy','-f','hash','-').decode().strip()
def probe(f):
    return json.loads(sp.check_output(['ffprobe','-v','error','-show_streams','-of','json',f]))['streams']
v,a=probe(movie)
if video(src)!=video(movie) or (v['nb_frames'],v['avg_frame_rate'],a['channels'],float(a['duration']))!=('720','24/1',2,30.):raise ValueError('drift')
ff('-xerror','-i',movie,'-f','null','-')
report=dict(source=sha(src),picture=video(movie),mux=sha(movie))
for f in [movie,out/'music.m4a',out/'foley.m4a']:
    x=np.frombuffer(ff('-i',f,'-map','0:a','-f','f32le','-'),'<f4').reshape(-1,2)
    m=measure(f)
    m['mono_dB']=round(float(10*np.log10(np.mean(x.mean(1)**2)/np.mean(x**2))),2)
    if m['dBTP']>-1 or m['mono_dB']<-3.5 or abs(len(x)-1440000)>1024:raise ValueError((f,m))
    report[f.name]=m
print(report)
(out/'review.json').write_text(json.dumps(report,indent=2)+'\n')
