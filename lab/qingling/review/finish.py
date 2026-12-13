"""Only assess the technical preview. No artistic, release or library sign-off."""
from pathlib import Path
import json,hashlib,subprocess as sp
def digest(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def load(k):return json.loads(Path('review',k+'.json').read_text())
sp.run(['python','../../skills/cinematic/gate.py','.','plan'],check=True)
technical={k:'review/'+k+'.json' for k in ('decode','frames','cuts','audio','playback','build','paths','controls')}
manifest=dict(line.split()[::-1] for line in Path('SHA256SUMS').read_text().splitlines())
report=load('playback')
assert report['switch_seek_hash_layout_px']==[390,320,1440]
for k,n in [('a',384),('b',432)]:
 assert report[k]['duration']*24==n and report[k]['error'] is None and report[k]['speed']==1
 assert report[k]['frames']>=n-1 and report[k]['dropped']==0
 assert manifest[k+'.mp4']==load('decode')[k]['sha256']==report[k]['sha256']
 rec=load('frames')[k]
 assert rec['decoded']==n and rec['black_frames']==rec['exact_repeats']==0
assert len(load('cuts'))==7 and len(load('paths'))==7
assert load('build')['delivery_code']==digest('deliver.py')
assert load('audio')['b']['synthesis']==digest('sound.py')
for shot,records in load('controls').items():
 for flag,row in records.items():
  assert row['sha256']==digest('review/'+shot+'-'+flag+'.webp')
  if flag!='0':assert row['rgb8_MAE']>0
result={'technical':technical,'technical_pass':True,'digest':digest('SHA256SUMS'),'lock':digest('lock.json'),
 'normal_speed_review':{'passed':False,'status':'Independent viewing pending. Browser playback recorded separately.'},
 'art_direction':{'passed':False,'status':'The still study alone was approved.'},'reuse_approved':False}
Path('review/results.json').write_text(json.dumps(result,indent=2)+'\n')
sp.run(['python','../../skills/cinematic/gate.py','.','preview'],check=True)
