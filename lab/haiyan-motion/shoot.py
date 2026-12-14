"""Bind the compiled motion renderer to its approved rest state and shot plan."""
import json, hashlib, sys, os
from pathlib import Path as P

def sha(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f,'sha256').hexdigest()

cache=P(sys.argv[1]).resolve()
os.chdir(P(__file__).resolve().parent)
src=P('../haiyan')
lock=json.loads((src/'lock.json').read_text())
cfg=json.loads(P('profile.json').read_text())
for f in ('mesh.bin','volume.cfg'):
    if sha(cache/'5'/f)!=sha(cache/'rest'/f):raise ValueError(f)
files={}
for f,h in lock['files'].items():
    if f.endswith('.h') or f=='letters.py':
        if '/' not in f and not P(f).exists():P(f).symlink_to(src/f)
        if sha(P(f))!=h:raise ValueError(f)
        files[f]=h
for f in ('profile.json','WORKSHEET.md','main.cpp','build.py','shoot.py','camera.cpp','resolve.cpp'):
    files[f]=sha(P(f))
doc=dict(engine=cfg['engine'],core=lock['core'],proof=cfg['proof'],renderer=sha(cache/'motion'),files=files)
P('lock.json').write_text(json.dumps(doc,indent=2)+'\n')
