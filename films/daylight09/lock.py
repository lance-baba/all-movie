"""Run only after inspecting the change and before shooting."""
import json,hashlib
from pathlib import Path
base=Path('../../lab/daylight')
files=[base/k for k in ('model.h','light.h','green.h','park.h','tower.h','lane.h','type.py')]
files+=[Path(k) for k in ('build.py','rig.h','camera.cpp','wind.h','shoot.sh','WORKSHEET.md','profile.json','lock.py')]
Path('lock.json').write_text(json.dumps(dict(engine='daylight09',files={str(p):hashlib.sha256(p.read_bytes()).hexdigest() for p in files}),indent=2)+'\n')
