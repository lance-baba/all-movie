"""A reproducible HOLD receipt. This does not export or sign off pictures."""
import hashlib
import json
from pathlib import Path
import sys
from review import check, FRAMES, here, root
from screen import audit

def verify_source(record):
    files=[here/'build',here/'main.cpp',here/'review.py',here/'screen.py']
    for directory in [here,root/'lab/sky-gate',root/'lab/daylight',root/'films/skyroad',root/'lib/v10/vendor']:
        files.extend(directory.rglob('*.h'))
    sources={str(p.relative_to(root)):hashlib.sha256(p.read_bytes()).hexdigest() for p in files}
    check(record['source']==hashlib.sha256(json.dumps(sources,sort_keys=True).encode()).hexdigest(),
          'source drift, rebuild both directories')
    check(record['status']=='HOLD' and len(record['rgb'])==len(FRAMES)*8,'invalid status or view count')

def verify_images(first,second):
    check(first.resolve()!=second.resolve(),'independent output directories required')
    a,b=audit(first),audit(second)
    check(a==b,'replay mismatch')
    check(a[0]==json.loads((here/'research-check.json').read_text()),'different research version')
    verify_source(a[0])
    print('HOLD: current source, both captures and reference agree. No artistic approval.')

if __name__=='__main__':
    if len(sys.argv)!=3:raise SystemExit('usage: check_research.py A B')
    verify_images(*map(Path,sys.argv[1:]))
    sys.exit(3)
