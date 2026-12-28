from pathlib import Path
import hashlib,json
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
files=[p for p in Path('.').iterdir() if p.suffix in ['.cpp','.h','.py','.js','.sh'] or p.name in ['WORKSHEET.md','profile.json']]
files+=list(Path('../../lib/home').glob('*.h'))
Path('lock.json').write_text(json.dumps(dict(engine='cinema-08-09',core=sha(Path('../../lib/cinema/core.json')),files={str(p):sha(p) for p in sorted(files)}),indent=2)+'\n')
