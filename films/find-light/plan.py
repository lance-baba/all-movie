from pathlib import Path
import json,hashlib
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
base=Path('../../lab/sunroom-detail')
src=json.loads((base/'lock.json').read_text())
files={k:v for k,v in src['files'].items() if k.endswith('.h') or k=='letters.py'}
for p in [*Path('.').glob('*.cpp'),*Path('.').glob('*.py'),*Path('audio').glob('*.wav'),Path('props.h'),Path('profile.json'),Path('WORKSHEET.md'),Path('audition.m4a')]:
 files[str(p)]=sha(p)
for k,v in files.items():assert sha(k)==v,k
Path('lock.json').write_text(json.dumps(dict(engine=src['engine'],core=src['core'],proof=sha(base/'review/proof.json'),files=files),indent=2)+'\n')
