import hashlib,json,pathlib
p=pathlib.Path
files=['WORKSHEET.md','profile.json']+[f.name for f in sorted(p('.').glob('*.cpp'))]+[f.name for f in sorted(p('.').glob('*.h'))]+['lock.py','render.sh','type.py','release.sh']
p('lock.json').write_text(json.dumps(dict(engine='daylight-01',files={n:hashlib.sha256(p(n).read_bytes()).hexdigest() for n in files}),indent=2)+'\n')
