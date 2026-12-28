import json,hashlib
from pathlib import Path
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def save(f,d):Path(f).write_text(json.dumps(d,indent=2)+'\n')
study=Path('../../lab/kitchen')
cuts=[v*2 for v in [0,15,30,44,56,80,91,126,140,162,176,190,223,240]]
import subprocess as sp
target=['BOX-02','FOOD-009','ACT-003']
other=['BOX-03','FOOD-010','ACT-002']
items=[target+['BOX-03','FOOD-010'],['ACT-002'],['ACT-003'],other,other+['FOOD-008'],['ACT-002'],target,target,target+['FOOD-008'],['FOOD-008','FOOD-009','FOOD-010'],['ACT-002'],['CUT-001','FOOD-008','FOOD-010'],['ACT-003']]
manifest={str(cuts[i])+'-'+str(cuts[i+1]-1):dict(region="FIC",locality="晴窗家三号厨房",edition="zh",place="home",climate="indoors",season="spring",occasion="daily",pets="home",scale="none",assets=['ROOM-008']+ids+(['HOME-001'] if i in [0,3,4,6,7,8,9,11] else []))for i,ids in enumerate(items)}
save('shots.json',manifest)
Path('assets.json').write_bytes(sp.check_output(['python','../../assets/registry.py','pin','shots.json']))
save('profile.json' ,dict(engine="cinema-08-09",study=str(study),sets={"kitchen":3},media="motion",asset_registry=True,fps=24,width=720,height=1280,frames=480,cuts=[[a,b-1] for a,b in zip(cuts,cuts[1:])],features={}))
files=[f for f in Path('.').iterdir() if f.suffix in ['.py','.h','.cpp','.sh'] or f.name in ['profile.json','WORKSHEET.md','assets.json','takes.json']]
files+=[f for f in Path('audio').rglob('*') if f.is_file()]
files+=[Path("../../lib/home")/f for f in ("objects.h","surface.h","linen.h","paper.h","tabletop.h","entry.h")]
files+=[Path('../../lab/garnish-kit')/i for i in ('meal.h','pots.h','cast.h','main.cpp')]
save('lock.json',dict(engine="cinema-08-09",core=sha(Path('../../lib/cinema/core.json')),proof=sha(study/'review/proof.json'),files={str(f):sha(f) for f in sorted(files)}))
