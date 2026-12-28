"""Keep the project archive in the shared workspace only."""
from pathlib import Path
from zipfile import ZipFile,ZIP_DEFLATED
import shutil
here=Path.cwd()
out=Path('/workspace/shared/downloads')
assert here.name=='shake-shake-720'
names={'film.mp4':'shake-shake-720.mp4','cover.jpg':'shake-shake-720.jpg','PUBLISH.md':'shake-shake-720-publish.md','post.txt':'shake-shake-720.txt'}
for n,dst in names.items():
 shutil.copyfile(n,out/dst)
 assert (out/dst).read_bytes()==Path(n).read_bytes()
with ZipFile(out/'shake-shake-720.zip','w',ZIP_DEFLATED) as f:
 for n,dst in names.items():
  if n!='PUBLISH.md':f.write(n,dst)
with ZipFile(out/'shake-shake-720-production.zip','w',ZIP_DEFLATED) as f:
 for d in [here,here.parent.parent/'lab/garnish-kit']:
  for n in sorted(d.rglob('*')):
   if n.is_file() and n.suffix not in ['.mp4','.zip','.pyc'] and '__pycache__' not in n.parts:
    f.write(n,n.relative_to(here.parent.parent))
 for p in ['components.tsv','identities.json','index.json','README.md']:
  f.write('../../assets/'+p,'assets/'+p)
for k in ('shake-shake-720.zip','shake-shake-720-production.zip'):
 with ZipFile(out/k) as f:assert f.testzip() is None
 print(k,(out/k).stat().st_size)
