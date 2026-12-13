"""Check evidence consistency. This never signs off on visual quality."""
from pathlib import Path
import hashlib,json,subprocess as sp,sys,math
def sha(f):return hashlib.sha256(Path(f).read_bytes()).hexdigest()
def need(ok,what):
 if not ok:raise SystemExit('FAIL '+what)
def read(f):return json.loads(Path(f).read_text())
sp.run([sys.executable,'../../skills/cinematic/gate.py','.','stills'],check=True)
prior=read('../patina/review/diagnostics.json')['sets']
report=read('review/motion.json')
manifest={line[66:]:line[:64] for line in Path('SHA256SUMS').read_text().splitlines()}
need(report['basis']==sha('../patina/review/diagnostics.json'),'mismatched prior motion study')
need(set(prior)==set(report['sets'])==set(read('profile.json')['sets']),'set coverage')
need(not any(f.endswith('.mp4') for f in manifest),'unexpected clip')
for name,row in report['sets'].items():
 need(row['oldClip']['hash']==prior[name]['clip_sha256'],'prior encoding '+name)
 need(abs(row['qualityClip']['bytes']/row['oldClip']['bytes']-1)<.02,'unequal size '+name)
 need(set(row['views'])=={'8','30','52'},'view positions')
 need(row['views']['30']['reference']==read('../patina/review/render.json')['sets'][name]['hero'],'reference mismatch')
 need(manifest[name+'-old.webp']==sha('../patina/review/'+name+'-hero.webp'),'static reference')
 for label in ('old','quality'):
  for frame in [0,8,30,52,59]:
   need(name+'-'+label+str(frame)+'.webp' in manifest,'missing view')
  avg=sum(x[label]['MAE'] for x in row['views'].values())/3
  need(math.isclose(row[label+'Average'],avg),'bad average')
  need(row[label+'Clip']['residual']['samples']==prior[name]['decoded_residual']['samples'],'changed sample mask')
  need(math.isclose(row[label+'Clip']['MAE'],row['views']['30'][label]['MAE']),'different centre')
 for key in ['pooled','fine','quiet','ref8','ref30','ref52']:
  need(name+'-'+key+'.webp' in manifest,'diagnostic view')
need(manifest['index.html']==sha('index.html'),'stale page')
files=['review/proof.json','review/motion.json','review/mobile.txt']
files.extend(str(x) for x in sorted(Path('probe').glob('*')) if x.is_file())
seal={x:sha(x) for x in files}
if sys.argv[1:]==['--bind']:
 Path('review/research.json').write_text(json.dumps(seal,indent=2)+'\n')
need(seal==read('review/research.json'),'stale research record')
print('PASS matched-size sample evidence, 3 sets. No film or library approval.')
