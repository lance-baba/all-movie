"""Run from repository root. Export all four clips with the runtime and attribution."""
import json
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
from lib.hand_pair.v03 import export, CATALOG, encode

out = Path(__file__).parent
with ZipFile(out/'P1-v03.zip','w',ZIP_DEFLATED,compresslevel=9) as z:
    for group in ('hand_motion','hand_contact','hand_pair'):
        for p in sorted((Path('lib')/group).rglob('*')):
            if p.suffix in {'.py','.json','.npz','.md'}:
                z.write(p)
    z.write('lib/hand_pair/V03.md','README.md')
    z.write(out/'overview.png','overview.png')
    for action in CATALOG:
        z.writestr(action+'.json',json.dumps(export(action),default=encode,allow_nan=False,
                                              ensure_ascii=False,separators=(',',':')))
