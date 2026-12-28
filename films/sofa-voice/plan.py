"""Bind this production to the signed scene study and the exact approved blocking."""
from pathlib import Path
import hashlib,json,subprocess as sp
def digest(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
old=Path('../sofa-hd')
sp.run(['python','-B','../../skills/cinematic/gate.py',old,'preview'],check=True)
assert digest(old/'sofa-720.mp4')==next(line.split()[0] for line in (old/'SHA256SUMS').read_text().splitlines() if line.endswith('  sofa-720.mp4'))
base=json.loads((old/'lock.json').read_text())
files=[Path(k) for k in base['files'] if k.startswith('../../lib/')]
files.extend(p for p in Path('.').iterdir() if p.suffix in ('.py','.cpp','.h','.tsv','.f32','.srt') or p.name in ('takes.json','pickups.json','accents.json','ensemble.json','diction.json','profile.json','WORKSHEET.md'))
files+=[old/'lock.json',old/'sofa-720.mp4',Path('bed.m4a')]
for sub in ('voices','geometry','foley'):files+=list(Path(sub).glob('*.*'))
out=dict(engine=base['engine'],core=base['core'],proof=base['proof'],files={str(p):digest(p) for p in sorted(set(files))})
Path('lock.json').write_text(json.dumps(out,indent=2)+'\n')
