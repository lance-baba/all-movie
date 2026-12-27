from pathlib import Path
from zipfile import ZipFile,ZIP_DEFLATED
from shoot import pose
from lib.hand_pair.__main__ import export
from lib.hand_motion.__main__ import encode
import json
base=Path('../..')
with ZipFile('pair-kit.zip','w',ZIP_DEFLATED) as z:
    for group in ('hand_motion','hand_contact','hand_pair'):
        for path in sorted((base/'lib'/group).rglob('*')):
            if path.suffix in ['.py','.md','.json','.npz','.h']:
                z.write(path,path.relative_to(base))
    for f in ('README.md','CREDITS.md'):z.write(base/'lib/hand_pair'/f,f)
    z.writestr('BP-001.json',json.dumps(export(),default=encode,allow_nan=False,separators=(',',':')))
