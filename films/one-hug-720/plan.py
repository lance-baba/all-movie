import json,hashlib
from pathlib import Path
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def save(f,d):Path(f).write_text(json.dumps(d,indent=2)+'\n')
study=Path('../../lab/embrace')
cuts=[0,27,36,66,84,108,132,146,174,186,216,238,252,288]
save('profile.json',dict(engine="cinema-08-09",study=str(study),sets={"suite":3,"wool":5},media="motion",fps=24,width=720,height=480,frames=576,cuts=[[2*a,2*b-1] for a,b in zip(cuts,cuts[1:])],features={}))
files=[f for f in Path('.').iterdir() if f.suffix in ['.py','.h','.cpp','.sh'] or f.name in ['profile.json','WORKSHEET.md']]
files+=list(Path("audio").glob("*.wav"))
save('lock.json',dict(engine="cinema-08-09",core=sha(Path('../../lib/cinema/core.json')),proof=sha(study/'review/proof.json'),files={str(f):sha(f) for f in sorted(files)}))
