"""Write a new candidate lock in a fresh directory. Existing baselines are immutable."""
import json
from build import profile,root
from film import lock,sha
def pin():
 files=sorted([str(p.relative_to(root)) for glob in ['*.js','*.mjs','cache/*.bin'] for p in root.glob(glob)]+['build.py','profile.json','player.html','film.py','bake.py','../../vendor/three.js']+['../rain/'+k for k in ['shared.js','transport.js','car.js','car.gz','lens.js']]+['../studio/maps/'+p.name for p in (root.parent/'studio/maps').glob('*.webp')])
 result=dict(profile=profile['id'],files={k:sha((root/k).read_bytes()) for k in files})
 with (root/'lock.json').open('x') as f:json.dump(result,f,indent=2);f.write('\n')
 print(lock())
if __name__=='__main__':pin()
