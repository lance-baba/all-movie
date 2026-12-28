from pathlib import Path
import hashlib,json
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
files=[p for p in Path('.').iterdir() if p.suffix in ['.cpp','.h','.py','.js','.sh'] or p.name in ['WORKSHEET.md','profile.json']]
files+=list(Path('../../lib/home').glob('*.h'))
files += [Path('../kitchen')/n for n in ('kitchen.h','furniture.h','materials.h','garden.h','shapes.h','finish.h','joinery.h','lived.h','breakfast.h')]
files += [Path('../sunroom-detail/walls.h')]
files += [Path("../sunny-home") / n for n in ("structure.h","social.h","private.h","utility.h","daily.h","paths.h")]
files += [Path("../../films/one-hug-final/cat.h")]
Path('lock.json').write_text(json.dumps(dict(engine='cinema-08-09',core=sha(Path('../../lib/cinema/core.json')),files={str(p):sha(p) for p in sorted(files)}),indent=2)+'\n')
# Use the original room and swap only its table dressing. Never patch a signed base.
import os
social=Path('../sunny-home/social.h').read_text()
assert social.count(' tableSetting(extra);')==1, 'check base room adapter'
out=Path(os.environ['D'])
out.mkdir(parents=True,exist_ok=True)
(out/'packed-house.h').write_text(social.replace(' tableSetting(extra);',' packing();'))
