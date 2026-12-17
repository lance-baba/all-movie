"""Release only this reviewed 16:9 web cut. No authority over archive profiles."""
import json,sys,hashlib,subprocess,tempfile
from pathlib import Path
here=Path(__file__).resolve().parent
def sha(p):
 with p.open("rb") as f:return hashlib.file_digest(f,'sha256').hexdigest()
def require(ok):
 if not ok:raise SystemExit("HOLD web package mismatch")
def export(cache,dest):
 cert=json.loads((here/'final.json').read_text())
 data=json.loads((here/'metrics.json').read_text())
 report=json.loads((here/'scope.json').read_text())
 require(cert['sha256']==data['sha256'] and cert['frames']==data['frames']==888 and cert['fps']==data['fps']==24)
 require(cert['review']=={'art':data['sha256'],'playback':data['sha256']} and data['screen']==report['probes'])
 require(not dest.exists() and cert['width']==1280 and cert['height']==720)
 require(sha(cache/'score.wav')==cert['mix'])
 with tempfile.TemporaryDirectory(dir=dest.parent) as tmp:
  out=Path(tmp)/'release'
  subprocess.run([sys.executable,'-B',here/'check.py',cache/'ref',cache/'replay',cache/'run',cache/'score.wav',out],check=True)
  fresh=json.loads((out/'metrics.json').read_text())
  require({k:v for k,v in fresh.items() if k!='seconds'}=={k:v for k,v in data.items() if k!='seconds'})
  subprocess.run([sys.executable,'-B',here/'verify_final.py','--movie',out/'wake.mp4'],check=True)
  (out/'index.html').write_bytes((here/'index.html').read_bytes())
  out.rename(dest)
if __name__=='__main__':export(*map(Path,sys.argv[1:]))
