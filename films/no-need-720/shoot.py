import subprocess as sp,os,json,hashlib,sys
from pathlib import Path
p=Path(os.environ['D'])
r=json.loads(Path('../../lab/kitchen/review/render.json').read_text())
for file,key in [('tracer.h',r['tracer']),('letters',r['letters']),('3/volume.bin',r['sets']['kitchen']['volume.bin'])]:
 assert hashlib.sha256((p/file).read_bytes()).hexdigest()==key
sp.run(['bash','run.sh',*(sys.argv[1:] or map(str,range(480)))],check=True)
