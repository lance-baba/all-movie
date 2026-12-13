"""Create a new lock deliberately. Do not re-lock to bypass a mismatch."""
from pathlib import Path
import hashlib,subprocess as sp,json
old='c054421c71296aaa80586de2f2495c4876c2661a'
for f in ['shots.js','sound.js','mix.mjs']:
 if Path(f).read_bytes()!=sp.check_output(['git','show',old+':films/lanchuan/'+f]):
  raise SystemExit('Changed baseline '+f)
files=['profile.json','WORKSHEET.md','../../lib/lightfield08/transport.js','../../lib/lightfield08/atmosphere.js']
files+=sorted(str(p) for p in Path('.').iterdir() if p.suffix in ('.js','.mjs','.py','.html'))
data={'engine':'lightfield08-urban-rc1','source':old,'files':{k:hashlib.sha256(Path(k).read_bytes()).hexdigest() for k in files}}
Path('lock.json').write_text(json.dumps(data,indent=2)+'\n')
