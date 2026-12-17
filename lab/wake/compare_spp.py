import sys
import numpy as np,subprocess as sp,json,hashlib
from PIL import Image
from pathlib import Path
d,audit=map(Path,sys.argv[1:])
f=[46,87,129,194,204,220,359,367,391,408,491,535,606,887]
with open(audit/'sample.log','wb') as log,sp.Popen([d/'heaven','1280','9',*map(str,f)],stdout=sp.PIPE,stderr=log) as proc:
 out={}
 for k in f:
  raw=proc.stdout.read(1280*720*3)
  a=np.asarray(Image.open(d/f'p{k:03}-0.png'),dtype=float)
  b=np.frombuffer(raw,np.uint8).reshape(a.shape)
  err=abs(b-a).mean(2)
  out[k]={'mae':round(err.mean(),4),'p95':float(np.percentile(err,95)),'worst80':round(err.reshape(9,80,16,80).mean((1,3)).max(),4),'rgb9':hashlib.sha256(raw).hexdigest()}
  print(k,out[k]['mae'],out[k]['worst80'],flush=True)
 assert not proc.stdout.read() and proc.wait()==0
 (audit/'samples.json').write_text(json.dumps(out,indent=2)+'\n')
