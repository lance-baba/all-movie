"""Bind the static package and diagnostic extractions, without authorizing motion."""
from pathlib import Path
import hashlib,json,subprocess as sp,sys
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def require(test,msg):
 if not test:raise SystemExit(msg)
sp.run([sys.executable,'../../skills/cinematic/gate.py','.','stills'],check=True)
shots=json.load(open('profile.json'))['sets']
inputs=['review/proof.json','review/diagnostics.json']
d=json.load(open(inputs[1]))
require(set(shots)==set(d['sets']),'incomplete diagnostic set')
expected={path:sha(path) for path in inputs}
for f in sorted(Path('probe').glob('*')):
 if f.is_file():require(sha(f)==d['sources'][str(f)],'check '+str(f))
rig=Path('../../films/daylight09/rig.h').read_text()
code=Path('../../films/daylight09/resolve.cpp').read_text()
for key,src in [('resolver',code[code.index('constexpr int W='):code.index('int main(')]),
                ('rigTypes',rig[:rig.index('Rig camera(')]+rig[rig.index('struct Pixel'):])]:
 require(hashlib.sha256(src.encode()).hexdigest()==d[key],key)
manifest={s[66:]:s[:64] for s in Path('SHA256SUMS').read_text().splitlines()}
for name in shots:
 data=d['sets'][name]
 require(data['frames']==len(set(data['rgb_sha256']))==60,name+' dropped or repeated frame')
 for suffix in ['motion','first','last','fusion','raw','old']:
  require(name+'-'+suffix+'.webp' in manifest,'missing '+name+' '+suffix)
 require(manifest[name+'-old.webp']==sha('../three/review/'+name+'-hero.webp'),'bad reference')
 require(data['decoded_residual']['samples']>0,'no visible samples')
require(not any(x.endswith('.mp4') for x in manifest),'stills only')
binding=Path('review/binding.json')
if sys.argv[1:]==['--bind']:
 binding.write_text(json.dumps(expected,indent=2)+'\n')
require(json.loads(binding.read_text())==expected,'unbound diagnostics')
print('PASS technical diagnostic evidence only')
