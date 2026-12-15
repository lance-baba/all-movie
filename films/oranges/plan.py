import json,hashlib
from pathlib import Path
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def save(f,d):Path(f).write_text(json.dumps(d,indent=2)+'\n')
study=Path('../../lab/embrace')
cuts=[0,48,84,132,162,192,242,330,384,480]
save('profile.json',dict(engine="cinema-08-09",study=str(study),sets={"suite":3,"wool":5},media="motion",fps=24,width=1080,source_in=24,frames=cuts[-1],cuts=[[a,b-1] for a,b in zip(cuts,cuts[1:])],features={}))
files=[f for f in Path('.').iterdir() if f.suffix in ['.py','.h','.cpp','.sh'] or f.name in ['profile.json','WORKSHEET.md','lines.json','takes.json','draft.mp4']]
files+=[f for f in Path('audio').rglob('*') if f.is_file()]
save('lock.json',dict(engine="cinema-08-09",core=sha(Path('../../lib/cinema/core.json')),proof=sha(study/'review/proof.json'),files={str(f):sha(f) for f in sorted(files)}))
