"""Re-render the audit poses backwards in a new process and compare raw RGB checksums."""
import hashlib,subprocess as sp,os,json
from pathlib import Path
b=Path(os.environ['B']).resolve()
frames=[0,95,226,286,374,914,919,927,937,960,991,1027,1033,1283,1305,1459,1572,1780,1990,2560,2950,2987,3273,3565,3757,3972,4273,4294]
def digests():return {str(i):hashlib.sha256((b/'frames'/f'{i:03}.ppm').read_bytes()).hexdigest() for i in frames}
env=dict(os.environ,WIDTH='640',SPP='2',PUPIL='1',OMP_NUM_THREADS='4')
sp.run(['python','../../skills/cinematic/gate.py','.','plan'],check=True)
sp.run([b/'film',*map(str,frames)],env=env,cwd=b,check=True)
before=digests()
sp.run([b/'film',*map(str,frames[::-1])],env=env,cwd=b,check=True)
after=digests()
assert before==after,(before,after)
Path('review/repeat.json').write_text(json.dumps(dict(order=frames,repeat=frames[::-1],identical=before==after,ppm_sha256=before),indent=2)+'\n')
print('Repeat frames match')
