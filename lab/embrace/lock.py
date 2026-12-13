from pathlib import Path
import hashlib,json
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
filelist=[f for f in Path('.').iterdir() if f.suffix in ['.py','.cpp','.h','.mjs'] or f.name in ['profile.json','WORKSHEET.md','run.sh']]
identity=Path('../../films/one-minute/identity')
filelist += [identity/p for p in ['three.module.min.js','curves/NURBSCurve.js','curves/NURBSUtils.js','loaders/FBXLoader.js','libs/fflate.module.js','assets/Male_Adult_07_facial.fbx','assets/m013_head_color.jpg']]
filelist += [Path("../bridal/portrait.jpg"),Path("contact-probe.json"),Path("../../skills/motion-comedy/pair.py"),Path("../../skills/motion-comedy/contact.py")]
Path('lock.json').write_text(json.dumps(dict(engine='cinema-08-09',core=sha(Path('../../lib/cinema/core.json')),files={str(f):sha(f) for f in sorted(filelist)}),indent=2)+'\n')
