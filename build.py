"""Create a self-contained HTML preview. No source rewriting, network or temp assets."""
from pathlib import Path
import json,base64,hashlib,math,sys
root=Path(__file__).resolve().parent
out=root/'dist'
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def manifest():
 files=sorted([*root.glob('lib/*'),*root.glob('vendor/*'),root/'player.html',root/'build.py',root/'shows/return.json',root/'shows/watch.json',*root.glob('reference/*.png')])
 return {str(p.relative_to(root)):digest(p) for p in files}
def check(shot,looks):
 def coords(tr):
  return len(tr)==2 and all(len(v)==3 and all(math.isfinite(n) for n in v) for v in tr)
 if shot['look'] not in looks or shot['set'] not in ['coast','harbor'] or shot['subject']!='ferry':
  raise ValueError('unknown look, set or subject')
 if not all(coords(shot[k]) for k in ('path','aim','camera')) or not 1<shot['fov']<160 or not 0<shot['seconds']<=60:
  raise ValueError('invalid motion or lens')
 if any(p['id']!='beacon' or p['scale']<=0 or len(p['xyz'])!=3 for p in shot['props']):
  raise ValueError('invalid prop')
 if min(v[1] for v in shot['camera'])<=0:raise ValueError('above-water camera required')
def build(draft=False,only=None):
 lock=json.loads((root/'version.json').read_text())
 if not draft and lock['files']!=manifest():raise ValueError('Shared package changed. Use --draft for review or restore the locked version.')
 looks=json.loads((root/'lib/looks.json').read_text())
 shots={p.stem:json.loads(p.read_text()) for p in sorted(root.glob('shows/*.json'))}
 if only:shots={only:shots[only]}
 for s in shots.values():check(s,looks)
 modules={p.stem:'data:text/javascript;base64,'+base64.b64encode(p.read_bytes()).decode() for p in [*root.glob('lib/*.js'),root/'vendor/three.js']}
 page=(root/'player.html').read_text().replace('%%MAP%%',json.dumps(dict(imports=modules))).replace('%%VERSION%%',lock['version']+(' DRAFT' if draft else '')).replace('%%SHOWS%%',json.dumps(dict(looks=looks,shots=shots)).replace('<',r'\u003c'))
 out.mkdir(exist_ok=True);dest=out/(('draft-' if draft else '')+(only or 'index')+'.html')
 dest.write_text(page)
 return dest
if __name__=='__main__':
 import argparse
 parser=argparse.ArgumentParser()
 parser.add_argument('--draft',action='store_true')
 parser.add_argument('--only',choices=[p.stem for p in root.glob('shows/*.json')])
 a=parser.parse_args()
 print(build(a.draft,a.only))
