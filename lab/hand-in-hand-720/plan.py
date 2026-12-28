import json,hashlib
from pathlib import Path
p=Path('../courtyard')
def digest(f):return hashlib.sha256(f.read_bytes()).hexdigest()
cuts=[0,18,36,55,66,86,116,131,147,159,178,198,223,237,253,264]
Path('profile.json').write_text(json.dumps(dict(engine="cinema-08-09",study=str(p),sets={"bench":2},media="motion",fps=24,width=720,height=1280,frames=2*cuts[-1],cuts=[[2*a,2*b-1] for a,b in zip(cuts,cuts[1:])],features={}),indent=2))
files=[f for f in Path('.').iterdir() if f.suffix in ('.cpp','.h','.py','.sh') or f.name in ['profile.json','WORKSHEET.md','sub.json']]
files+=list(Path("closeups").glob("*"))
files+=list(Path('audio').glob('*.wav'))
for f,h in json.loads((p/'lock.json').read_text())['files'].items():
 if f.endswith('.h') or f=='letters.py':
  assert digest(Path(f))==h
  files.append(Path(f))
Path('lock.json').write_text(json.dumps(dict(engine='cinema-08-09',core=digest(Path('../../lib/cinema/core.json')),proof=digest(p/'review/proof.json'),files={str(f):digest(f) for f in sorted(files)}),indent=2))
