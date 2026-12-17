import subprocess as sp,os,sys
from pathlib import Path
from PIL import Image
anchors=[0,46,78,87,95,118,129,139,152,164,174,188,194,204,220,242,282,326,344,359,367,377,391,408,457,491,512,526,535,553,570,606,685,758,832,887]
W=1280
def verify(log):
 rows=log.splitlines()
 assert not any(r.startswith(('danger ','body ')) for r in rows)
 assert [int(r.split()[1]) for r in rows if r.startswith('done ')]==anchors
def scan(path):
 path=Path(path)
 with (path/'probes.log').open('wb') as log,sp.Popen([path/'heaven',str(W),'4',*map(str,anchors)],env={**os.environ,'CHECKS':'1'},stderr=log,stdout=sp.PIPE) as proc:
  for f in anchors:
   for k,w in enumerate([W]+[384]*5):
    im=Image.frombytes('RGB',(w,w*9//16),proc.stdout.read(w*w*27//16))
    im.save(path/f'p{f:03}-{k}.png',compress_level=1)
  assert not proc.stdout.read() and proc.wait()==0
 verify((path/'probes.log').read_text())
if __name__=='__main__':scan(sys.argv[1])
