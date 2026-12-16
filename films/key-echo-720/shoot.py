import os,sys,json,hashlib,subprocess as sp
from pathlib import Path
d=Path(os.environ['D']).resolve()
pin=json.loads(Path('../../lab/sunroom-detail/review/render.json').read_text())
for file,key in [('tracer.h',pin['tracer']),('letters',pin['letters']),('3/volume.bin',pin['sets']['sunroom']['volume.bin'])]:
 assert hashlib.sha256((d/file).read_bytes()).hexdigest()==key,file
sp.run(['python','../../skills/cinematic/gate.py','.','plan'],check=True)
frames=sys.argv[1:] or list(map(str,range(360)))
sp.run([d/'movie',*frames],cwd=d/'3',check=True)
