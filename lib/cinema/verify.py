"""Immutable originals, integration modules, exact V08 regression and V09 lock."""
from pathlib import Path
import hashlib,sys,subprocess as sp,json
core=Path(__file__).resolve().parent
repo=core.parents[1]
def digest(path):
 return hashlib.sha256(path.read_bytes()).hexdigest()
def verify(deep=False):
 cfg=json.loads((core/'core.json').read_text())
 for rel,h in cfg['files'].items():
  if digest(repo/rel)!=h:raise ValueError('changed core '+rel)
 if deep:
  sp.run([sys.executable,repo/'lib/v09/verify.py'],check=True)
  output=sp.check_output(['node',repo/'lib/lightfield08/regression.mjs',core/'v08'])
  if output!=(core/'expected.txt').read_bytes():raise ValueError('V08 radiance mismatch')
  print('PASS V08 byte regression × 4')
 return cfg
if __name__=='__main__':
 verify('--fast' not in sys.argv)
 print('PASS pinned source')
