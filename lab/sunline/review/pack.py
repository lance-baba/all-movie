"""Package a single study with photo, direction tests and manual A/B guide."""
from pathlib import Path
import os,sys,hashlib,importlib.util,json
from measure import report
# Reuse the previous lossless encoding and raw hash checks without repacking it.
out=Path(os.environ['D']).resolve()
spec=importlib.util.spec_from_file_location('packer','../sunbreak/review/pack.py')
packer=importlib.util.module_from_spec(spec)
os.environ['B']=str(out)
spec.loader.exec_module(packer)
read,sha,site,write=packer.read,packer.sha,packer.site,packer.write
keys={'hero':'light','off':'off','sweep':'early','breaking':'sun','side':'pier','noSignal':'signal-off'}
packer.review('headland',Path('.'),out,keys)
summary=read(Path('review/render.json'))['sets']['headland']
for key in ('mesh.bin','direction.bin','volume.bin','volume.cfg'):
 assert summary[key]==read(Path('../sunbreak/review/render.json'))['sets']['headland'][key]
# Report even single-code differences across independently compiled builds.
import numpy as np
from PIL import Image
prior=read(Path('../sunbreak/review/render.json'))['sets']['headland']
a=Path(os.environ['BASE'])/'7/rain.ppm'
assert sha(a)==prior['rain']==prior['weatherOff']
def rgb(p):
 with Image.open(p) as im:return np.asarray(im,dtype='i')
delta=np.abs(rgb(a)-rgb(out/'7/rain.ppm'))
report_rain=dict(old=prior['rain'],new=summary['rain'],max_code=int(delta.max()),
                 altered_pixels=int((delta.max(axis=2)>0).sum()),pixels=int(delta.shape[0]*delta.shape[1]))
print(report_rain)
write(Path('review/rain.json'),report_rain)
assert report_rain['max_code']<=1 and report_rain['altered_pixels']<delta.shape[0]*delta.shape[1]*.001
data=report()
write(Path('review/measure.json'),data)
print(data)
text=Path('index.html').read_text()
assert text.count('/*MEASURE*/null')==1
(site/'index.html').write_text(text.replace('/*MEASURE*/null',json.dumps(data,separators=(',',':'))))
files=['index.html']+[v+'.jpg' for v in sorted(keys.values())]
assert sorted(files)==sorted(f.name for f in site.iterdir())
Path('SHA256SUMS').write_text(''.join(f'{sha(site/f)}  {f}\n' for f in files))
evidence=['lock.json','jobs.json','index.html','SHA256SUMS','../sunbreak/SHA256SUMS','../sunbreak/review/metrics.json']
evidence+=['review/'+f for f in ('render.json','metrics.json','rain.json','isolate.json','measure.json','timecheck.json','hero-phone.webp','off-phone.webp','isolate.py','measure.py','timecheck.py','pack.py','verify.py','../../sunbreak/review/pack.py')]
write(Path('review/proof.json'),{k:sha(Path(k)) for k in evidence})
