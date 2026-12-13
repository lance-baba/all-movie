"""Check immutable V09 dependencies and cross-set preview evidence."""
from pathlib import Path
from hashlib import sha256
import subprocess,sys,json
base=Path(__file__).resolve().parent
repo=base.parents[1]
manifest=json.loads((base/'baseline.json').read_text())
for name,h in manifest['sha256'].items():
 if sha256((repo/name).read_bytes()).hexdigest()!=h:sys.exit('V09 changed '+name)
for rel,stage in [('lab/daylight','plan'),('films/daylight09','preview')]:
 subprocess.run([sys.executable,repo/'skills/cinematic/gate.py',repo/rel,stage],check=True)
print('V09 locked',manifest['commit'])
