from pathlib import Path
from zipfile import ZipFile,ZIP_DEFLATED
from shoot import key
from lib.hand_motion.__main__ import encode
import json
base=Path('../..')
with ZipFile('hand-contact-kit.zip','w',ZIP_DEFLATED) as z:
    for group in ('hand_motion','hand_contact'):
        for path in sorted((base/'lib'/group).rglob('*')):
            if path.suffix in ['.py','.md','.json','.npz','.h']:
                z.write(path,path.relative_to(base))
    z.write(base/'lib/hand_contact/README.md','README.md')
    z.write(base/'lib/hand_motion/CREDITS.md','CREDITS.md')
    def extract(i):
        p=key(i)
        arm=p.pop('arm')
        return dict(frame=i,time=i/24,**vars(arm),**p)
    z.writestr('kitchen.json',json.dumps(dict(fps=24,unit='mm',angle='degrees',
        credits=(base/'lib/hand_motion/CREDITS.md').read_text(),
        changes='Continuous hand surface, synthetic fingertip response and two-bone arm.',
        actions=['HM-008','HM-006','HM-002'],firstFrames=[0,96,192],
        frames=[extract(i) for i in range(288)]),default=encode,allow_nan=False,separators=(',',':')))
