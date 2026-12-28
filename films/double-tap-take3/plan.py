import json,hashlib
from pathlib import Path
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def save(f,d):Path(f).write_text(json.dumps(d,indent=2)+'\n')
study=Path('../../lab/kitchen')
cuts=[0,31,50,68,78,116,132,142,156,178,189,216,240]
import subprocess as sp
man=['ACT-002']
woman=['ACT-003']
table=['FIND-001','FIND-002','HOME-004','FOOD-008','FOOD-009','CLOTH-01','HOME-002','HOME-017']
both=man+woman
kitchen=both+table
items=[kitchen,kitchen,kitchen,kitchen,table+woman,kitchen,kitchen,table+woman,kitchen,kitchen,kitchen,man+['FOOD-008','FOOD-009']]
assert len(items)+1==len(cuts)
manifest={str(cuts[i])+'-'+str(cuts[i+1]-1):dict(region="FIC",locality="晴窗家三号厨房",edition="zh",place="home",climate="indoors",season="spring",occasion="daily",pets="home",scale="none",assets=['ROOM-008']+ids)for i,ids in enumerate(items)}
save('shots.json',manifest)
Path('assets.json').write_bytes(sp.check_output(['python','../../assets/registry.py','pin','shots.json']))
save('profile.json' ,dict(engine="cinema-08-09",study=str(study),sets={"kitchen":3},media="motion",asset_registry=True,fps=12,width=270,height=480,frames=240,cuts=[[a,b-1] for a,b in zip(cuts,cuts[1:])],features={}))
files=[f for f in Path('.').iterdir() if f.suffix in ['.py','.h','.cpp','.sh'] or f.name in ['profile.json','WORKSHEET.md','assets.json','shots.json']]
files+=[f for f in Path('audio').rglob('*') if f.is_file()]
files+=[Path("../../lib/home")/f for f in ("objects.h","surface.h","linen.h","paper.h","tabletop.h","entry.h")]
files+=[Path('../../lab/garnish-kit')/i for i in ('meal.h','pots.h','cast.h','main.cpp')]
files+=[Path('../key-echo-720')/i for i in ('action.cpp','props.h','main.cpp')]
files+=[Path('../../lab/day-out-kit/carry.h'),Path('../../lab/sunny-home/social.h')]
save('lock.json' ,dict(engine="cinema-08-09",core=sha(Path('../../lib/cinema/core.json')),proof=sha(study/'review/proof.json'),files={str(f):sha(f) for f in sorted(files)}))
