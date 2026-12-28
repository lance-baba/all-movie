from pathlib import Path
import hashlib,json
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
files=[p for p in Path('.').iterdir() if p.suffix in ['.cpp','.h','.py','.js','.sh'] or p.name in ['WORKSHEET.md','profile.json']]
files+=list(Path('../../lib/home').glob('*.h'))
files += [Path('../kitchen')/n for n in ('kitchen.h','furniture.h','materials.h','garden.h','shapes.h','finish.h','joinery.h','lived.h','breakfast.h')]
files += [Path('../day-out-kit/carry.h'),Path('../daylight/green.h')]
files += [Path('../courtyard')/n for n in ('yard.h','planting.h','seat.h')]
files += [Path('../parking')/n for n in ('form.h','cargo.h','surface.h')]
Path('lock.json').write_text(json.dumps(dict(engine='cinema-08-09',core=sha(Path('../../lib/cinema/core.json')),files={str(p):sha(p) for p in sorted(files)}),indent=2)+'\n')
