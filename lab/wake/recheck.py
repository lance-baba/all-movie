"""Audit a candidate and prove that none of the old entry points can promote it."""
from pathlib import Path
import sys, subprocess as sp, tempfile, json
here=Path(__file__).resolve().parent
root=here.parents[1]
sys.path.insert(0,str(root/'lib/v10rc'))
import release_gate as g
cache,audit=map(lambda x:Path(x).resolve(),sys.argv[1:])
src=cache/'release/wake.mp4'
m=g.read(here/'metrics.json')
g.need(g.sha(src)==m['sha256'],'unknown cut')
g.technical(src,dict(width=1280,height=720,fps=24,frames=888))
for name,sound in [('rough',True),('muted',False)]:
    g.technical(audit/(name+'.mp4'),dict(width=640,height=360,frames=444,fps=12),sound)
g.need(g.video_hash(audit/'rough.mp4')==g.video_hash(audit/'muted.mp4'),'cut mismatch')
g.need(g.sha(audit/'rechecked/wake.mp4')==g.sha(src),'remux drift')
g.need((audit/'lock').read_text().strip()==m['screen'],'view drift')
cases={}
with tempfile.TemporaryDirectory() as tmp:
    for label,args,expected in [
        ('deliver',['lib/v10rc/deliver.py',here,src,Path(tmp)/'master.mp4'],'pilot cannot release'),
        ('compat',['lab/wake/web_export.py',cache,Path(tmp)/'site'],'pilot cannot release'),
        ('archive',['lib/actions/archive.py','release',here],'actions.json'),
        ('batch',['lib/v10rc/studio.py','batch',here,'--cache',cache,'--output',tmp],'technical pilot only')]:
        p=sp.run([sys.executable,'-B',*args],cwd=root,text=True,capture_output=True)
        g.need(p.returncode!=0 and expected in p.stderr+p.stdout and not list(Path(tmp).iterdir()),label)
        cases[label]=expected
print(json.dumps(dict(status='HOLD',movie=g.sha(src),technical=m['frames'],roughFrames=444,
    rough=g.sha(audit/'rough.mp4'),muted=g.sha(audit/'muted.mp4'),gates=cases),indent=2))
