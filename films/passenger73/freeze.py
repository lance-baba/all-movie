from pathlib import Path
import json,hashlib
files='profile.json WORKSHEET.md story.tsv script.tsv cues.json cuts.h paper.py main.cpp scenes.h space.h props.h prepare.py compile.sh pilot.sh shoot.py voice.py ../../lab/daylight/model.h ../daylight09/rig.h ../daylight09/resolve.cpp ../../lib/v09/baseline.json'.split()
Path('lock.json').write_text(json.dumps(dict(engine='V09-orbit',files={n:hashlib.sha256(Path(n).read_bytes()).hexdigest() for n in files}),indent=2)+'\n')
