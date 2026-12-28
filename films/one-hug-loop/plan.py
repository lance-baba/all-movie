import json,hashlib
from pathlib import Path
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def save(f,d):Path(f).write_text(json.dumps(d,indent=2)+'\n')
study=Path('../../lab/sunroom-detail')
cuts=[0,18,30]+[i+12 for i in [27,36,66,84,108,132,146,174,186,210,222,236,248,261,276,312]]
save('profile.json',dict(engine="cinema-08-09",study=str(study),sets={"sunroom":3},media="motion",fps=12,width=270,height=480,frames=324,cuts=[[a,b-1] for a,b in zip(cuts,cuts[1:])],features={}))
files=[f for f in Path('.').iterdir() if f.suffix in ['.py','.h','.cpp','.sh'] or f.name in ['profile.json','WORKSHEET.md','lines.json','takes.json']]
files+=[f for f in Path('audio').rglob('*') if f.is_file()]
files+=[Path("../../lib/home")/f for f in ("objects.h","surface.h","linen.h","paper.h","tabletop.h","entry.h")]
save('lock.json',dict(engine="cinema-08-09",core=sha(Path('../../lib/cinema/core.json')),proof=sha(study/'review/proof.json'),files={str(f):sha(f) for f in sorted(files)}))
