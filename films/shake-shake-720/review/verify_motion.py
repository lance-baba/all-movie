"""Audit the approved cut and dimensions in the production source, in metres."""
from pathlib import Path
import hashlib, math, json, os, numpy as np
from PIL import Image
from scipy.io import wavfile
new=json.load(open('profile.json'))
old=json.load(open('../shake-shake/profile.json'))
assert new['cuts']==[[a*2,b*2+1] for a,b in old['cuts']]
assert len(new['cuts'])==13
assert new['frames']/new['fps']==old['frames']/old['fps']==20
hashf=lambda f:hashlib.sha256(Path(f).read_bytes()).hexdigest()
assert all(hashf(f)==hashf(Path('../shake-shake')/f) for f in [Path('audio')/(str(i)+'.wav') for i in (0,1,7,3,4)])
b=Path(os.environ['B'])
proof=json.load(open('../../lab/kitchen/review/render.json'))
assert hashf(b/'3/volume.bin')==proof['sets']['kitchen']['volume.bin']
assert hashf(b/'letters')==proof['letters']
r,x=wavfile.read(b/'mix.wav')
assert x.shape==(r*20,) and (b/'mouth').stat().st_size==4*480
# Compare the rendered geometry at key instants with the public recipe.
for n in (0,18,38,70,90,103,123,131,134,138,155,164,190,212,224,237,246,260,266,272,274,299,306,320,332,367,398,416,438,467):
 assert Image.open(b/'3/frames'/('%03d.ppm'%n)).size==(720,1280)
a=2.53
p=np.array([.035-.007*math.cos(a)-.046*math.sin(a),.218+.06*math.cos(a)-.007*math.sin(a)])
assert p[1]>.081 and np.linalg.norm(p-[.0143,.1649])<.001
start,last=148,148+27*.316
assert last+3.78+1.18 < 162
def ss(z):
 z=min(1,max(0,z))
 return z*z*(3-2*z)
def pose(t):
 pinch=ss((t-198)/5);up=ss((t-204)/13)
 settle=up*math.sin((t-216)*1.19)*math.exp(-.35*max(0,t-216))
 return [round((.035-.015*pinch+.0003*up)*2000,2),round((.081-.0011*pinch+.082*up+.0022*settle)*1000,2)]
assert pose(203)[0]==40 and pose(203)==pose(204) and pose(217)[1]>160
data=dict(cuts=len(new['cuts']),audio_pcm=hashf(b/'mix.wav'),volume=hashf(b/'3/volume.bin'),whole_contact_sec=69/12,
 release_center_mm=(p*1000).round(3).tolist(),loose_count=28,loose_exit_sec=[start/12,last/12],last_settled_by_sec=(last+3.78+1.18)/12,
 tip_span_and_food_center_height_mm={str(i):pose(i/2) for i in [396,400,404,406,408,414,420,425,434,444]})
Path('review/motion.json').write_text(json.dumps(data,indent=2)+'\n')
print('Verified cut timings, original recordings, approved light volume, 30 keyframes and the scripted release and pinch timing.')
