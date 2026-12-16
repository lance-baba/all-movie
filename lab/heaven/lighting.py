"""Match the fixed world to round 6 before compiling, also in an archive."""
from pathlib import Path
import hashlib
ROOT=Path(__file__).resolve().parents[2]
BASE='6e842bfad0c9ced0363fb5f30399009d487e20ad'
EXPECTED='2e5096b936a8499f09218129244d0c25a2f1f1f1ca37a4d69c32f0424ac86fa1'

def signature(root):
    files=[root/'lab/heaven/build',root/'lab/heaven/main.cpp']
    for name in ('lab/heaven','lab/sky-gate','lab/daylight','films/skyroad','lib/v10/vendor'):
        files.extend((root/name).rglob('*.h'))
    digest=hashlib.sha256()
    for file in sorted(files):
        key=file.relative_to(root).as_posix()
        data=file.read_bytes()
        if key=='lab/heaven/creatures.h':
            start=data.index(b'void riverDragon(float t){')
            end=data.index(b'void crane(V p,',start)
            data=data[:start]+data[end:]
        digest.update(key.encode()+b'\0'+hashlib.sha256(data).digest())
    return digest.hexdigest()

def verify(root=ROOT):
    if signature(root)!=EXPECTED:
        raise ValueError('fixed environment or non-dragon source changed since '+BASE)
if __name__=='__main__':
    verify()
