import json,hashlib,csv
from pathlib import Path
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def save(f,d):Path(f).write_text(json.dumps(d,indent=2,ensure_ascii=False)+'\n')
fileshape=Path('../tile-motion/shapes.h')
rows=list(csv.DictReader(open('props.tsv'),delimiter='\t'))
assert len(rows)==len(set(i['id'] for i in rows))
for i in rows: assert i['function']+'(' in Path(i['source']).read_text()
save('continuity.json',dict(region="FIC",locality="晴窗家厨房",edition="zh",place="home",climate="indoors",season="spring",occasion="daily",pets="none",scale="m",start=0,end=4319,assets=[r['id'] for r in rows]))
study=Path('../../lab/kitchen')
save('profile.json',dict(engine='cinema-08-09',study=str(study),sets={'kitchen':3},media='motion',fps=24,width=640,height=360,frames=4320,cuts=[[0,4319]],features={}))
files=[f for f in Path('.').iterdir() if f.suffix in ['.py','.h','.cpp','.sh','.tsv'] or f.name in ['profile.json','WORKSHEET.md','continuity.json']]
files+=[fileshape]
files+=sorted(Path('audio').glob('*.wav'))
files+=[Path('../../lib/home')/f for f in ('objects.h','surface.h','linen.h','paper.h','tabletop.h','entry.h')]
save('lock.json',dict(engine='cinema-08-09',core=sha(Path('../../lib/cinema/core.json')),proof=sha(study/'review/proof.json'),files={str(f):sha(f) for f in sorted(files)}))
