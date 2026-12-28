"""Compare the approved timings, source sound, set and registered shots."""
import hashlib,json,ast,os
from pathlib import Path
import numpy as np
d=Path(os.environ['B'])
preview=Path('../cherry-beat')
def sha(p):
 return hashlib.sha256(p.read_bytes()).hexdigest()
def load(p):
 return json.loads(p.read_text())
old=load(preview/'profile.json')
new=load(Path('profile.json'))
assert new['fps']==24 and old['fps']==12
assert new['frames']==2*old['frames']==480
assert new['cuts']==[[2*a,2*b+1] for a,b in old['cuts']]
p=load(preview/'shots.json')
q=load(Path('shots.json'))
assert list(p.values())==list(q.values())
def words(path):
 return ast.literal_eval(path.read_text().split('subs=')[1].splitlines()[0])
assert words(Path('encode.py'))==words(preview/'encode.py')
names=sorted(Path('audio').glob('*.wav'))
assert len(names)==10 and all(sha(i)==sha(preview/i) for i in names)
assert sha(d/'mix.wav')=='6f325c04a5b25d67ec29f02c0db8b74eba93c73bc58945d558a84ee83eec6f5e'
ref=load(Path('../../lab/kitchen/review/render.json'))
assert sha(d/'3/volume.bin')==ref['sets']['kitchen']['volume.bin']
assert sha(d/'letters')==ref['letters']
voice=np.fromfile(d/'mouth',dtype='<f4')
assert len(voice)==480 and voice.max()<=1 and voice.min()>=0
assert np.all(voice[250:325]==0)
actions=ast.literal_eval('['+Path('motion.h').read_text().split('int taps[]={')[1].split('}')[0]+']')
assert actions==[82,106,120,130,140,149,158,170,230,237]
assert len(list((d/'3/frames').glob('*.ppm')))>=20
report=dict(locked_shots=len(q),cuts=new['cuts'],captions=len(words(Path('encode.py'))),mix=sha(d/'mix.wav'),source_wave_count=len(names),mouth_samples=len(voice),volume=sha(d/'3/volume.bin'),letters=sha(d/'letters'),press_frames=[2*t for t in actions[:7]],empty_press_frames=[2*t for t in actions[7:]],dry_press_before_reaction_frames=342-actions[7]*2)
Path('review/source.json').write_text(json.dumps(report,indent=2)+'\n')
print('Verified scene pins, cut times, caption track, press beats, mouth envelope and unchanged PCM audio.')
