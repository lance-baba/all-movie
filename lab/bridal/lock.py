from pathlib import Path
import hashlib,json
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
filelist=[f for f in Path('.').iterdir() if f.suffix in ['.py','.cpp','.h'] or f.name in ['profile.json','WORKSHEET.md','run.sh']]
Path('lock.json').write_text(json.dumps(dict(engine='cinema-08-09',core=sha(Path('../../lib/cinema/core.json')),files={f.name:sha(f) for f in sorted(filelist)}),indent=2)+'\n')
