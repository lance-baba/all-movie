"""Verify technical outputs only. No human, artistic or library approval."""
from pathlib import Path
import hashlib,json,subprocess as sp
def sha(k):return hashlib.sha256(Path(k).read_bytes()).hexdigest()
def load(k):return json.loads(Path('review',k+'.json').read_text())
sp.run(['python','../../skills/cinematic/gate.py','.','plan'],check=True)
manifest=dict(line.split()[::-1] for line in Path('SHA256SUMS').read_text().splitlines())
record=load('playback')
assert record['seek_layout_px']==[390,320,1440]
p=record['07']
assert p['frames']>=719 and p['dropped']==0 and p['duration']==30 and p['error'] is None and p['speed']==1
assert manifest['07.mp4']==load('decode')['07']['sha256']==p['sha256']
f=load('frames')['07']
assert f['decoded']==720 and f['black_frames']==f['exact_repeats']==0
assert len(load('cuts'))==9 and len(load('paths')['clearance_by_cut'])==9
assert load('paths')['lock']==load('build')['executable_and_headers']['lock']==sha('lock.json')
assert load('build')['delivery_code']==sha('shoot.py') and load('audio')['synthesis']==sha('sound.py')
controls={}
for frame in [99,516,680]:
 key='%03d'%frame
 controls[key]=row=load(key+'-response')
 for name,value in row.items():
  assert value['sha256']==sha('review/'+key+'-'+name+'.webp')
 for name in ['reflection','surface','occlusion','bounce','history']:assert row[name]['mean']>0
assert controls['099']['rain']['mean']>0 and controls['516']['weather']['mean']>0
assert controls['680']['signal']['mean']>0 and controls['680']['ocean']['mean']>0
Path('review/controls.json').write_text(json.dumps(controls,indent=2)+'\n')
technical={k:'review/'+k+'.json' for k in ('decode','frames','cuts','audio','playback','build','paths','controls')}
result={'technical':technical,'technical_pass':True,'digest':sha('SHA256SUMS'),'lock':sha('lock.json'),
 'normal_speed_review':{'passed':False,'status':'Awaiting independent viewing.'},
 'art_direction':{'passed':False,'status':'Motion not signed off.'},'reuse_approved':False}
Path('review/results.json').write_text(json.dumps(result,indent=2)+'\n')
sp.run(['python','../../skills/cinematic/gate.py','.','preview'],check=True)
