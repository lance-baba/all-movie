"""Optional, shot 3 only. Original camera, geometry, timeline and lighting cache."""
from pathlib import Path
import sys,subprocess as sp,os,json
import shoot
d=shoot.d
p=d/'optics'
p.mkdir(exist_ok=True)
if sys.argv[1]=='build':
 for f in ['grid.h','tracer.h']:
  (p/f).write_bytes((d/f).read_bytes())
 s=(d/'mountain.h').read_text()
 for before,include in [(' if(shotID==3&&h.face>=20000000&&p.y>', 'enamel.inc'),(' return air(c,h.t);','glaze.inc')]:
  assert s.count(before)==1
  s=s.replace(before,'#include "'+include+'"\n'+before)
 (p/'mountain.h').write_text(s)
 inc=[p,Path.cwd(),Path('../../lib/cinema').resolve(),Path('../daylight').resolve()]
 sp.run(['g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp',*['-I'+str(a) for a in inc],'main.cpp','-l:libembree4.so.4','-o',p/'take'],check=True)
 (p/'build.json').write_text(json.dumps({f:shoot.sha(p/f) for f in ['mountain.h','take']},indent=2)+'\n')
else:
 original=shoot.take
 def special(*args):
  return [p/'take',*original(*args)[1:]]
 shoot.take=special
 if sys.argv[1]=='pilot':shoot.movie(3,48,62,512,'sheen')
 if sys.argv[1]=='master':
  sp.run(['python','../../skills/cinematic/gate.py','.','plan'],check=True)
  shoot.movie(3,0,shoot.length(3)-1,shoot.cfg['width'],'shot3b')
  prior=d/'shot3.mp4'
  if prior.exists() and not (d/'shot3-before.mp4').exists():
   (d/'shot3-before.mp4').hardlink_to(prior)
  (d/'shot3b.mp4').replace(prior)
