from shoot import cuts
from pathlib import Path
import json, hashlib
def sha(f):
    return hashlib.sha256(f.read_bytes()).hexdigest()
def save(f,data):
    Path(f).write_text(json.dumps(data,indent=2,ensure_ascii=False)+'\n')
study=Path('../kitchen')
save('profile.json',dict(engine='cinema-08-09',study=str(study),sets={'kitchen':3},media='motion',fps=24,width=640,height=360,frames=672,cuts=[[a,b-1] for a,b in zip(cuts,cuts[1:])],features={}))
files=[f for f in Path('.').iterdir() if f.suffix in ['.py','.h','.cpp','.sh','.js','.css','.html'] or f.name in ['profile.json','WORKSHEET.md']]
files += [Path(f) for f in json.loads((study/'lock.json').read_text())['files'] if f.startswith('../../lib/')]
files += [f for f in Path('../../lib/hand_motion').rglob('*') if f.suffix in ['.py','.npz','.json']]
files += [f for f in Path('../../lib/hand_contact').rglob('*') if f.suffix in ['.py','.h']]
files += [f for f in Path('../../lib/hand_pair').rglob('*') if f.suffix in ['.py','.json','.npz','.h']]
save('lock.json',dict(engine='cinema-08-09',core=sha(Path('../../lib/cinema/core.json')),proof=sha(study/'review/proof.json'),files={str(f):sha(f) for f in sorted(set(files))}))
