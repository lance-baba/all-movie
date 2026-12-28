from pathlib import Path as P
import hashlib,json
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
files=[p for p in P('.').iterdir() if p.suffix in ['.cpp','.h','.py','.js','.sh'] or p.name in ['WORKSHEET.md','profile.json']]
files+=[P('../kitchen')/n for n in ('materials.h','shapes.h','finish.h')]
files += [P("../parking")/n for n in ("car.h","form.h","cabin.h","gate.h","surface.h")]
files += [P("../../lib/home/surface.h"),P("../../lib/cinema/build.py"),P("../../lib/cinema/bake.mjs"),P("../after-school/pupils.h")]
P('lock.json').write_text(json.dumps(dict(engine='cinema-08-09',core=sha(P('../../lib/cinema/core.json')),files={str(p):sha(p) for p in sorted(files)}),indent=2)+'\n')
