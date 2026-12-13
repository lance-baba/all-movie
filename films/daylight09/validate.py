import json,hashlib,subprocess as sp,os
from pathlib import Path
def sha(f): return hashlib.sha256(Path(f).read_bytes()).hexdigest()
base=Path(os.getenv('D','/tmp/d9'))
sp.run(['sha256sum','-c',Path('SHA256SUMS').resolve()],cwd=base/'site',check=True)
sp.run(['sha256sum','-c','review/post.sha256'],check=True)
assert 'Full playback at 1× reached 15' in Path('review/playback.txt').read_text()
assert 'Detected cuts [120, 240]' in Path('review/technical.txt').read_text()
result=dict(digest=sha('SHA256SUMS'),lock=sha('lock.json'),technical_pass=True,
 technical=dict(decode='review/technical.txt',cuts='review/technical.txt',audio='review/technical.txt',frames='review/frames.webp',playback='review/playback.txt'),
 normal_speed_review=dict(passed=False,record='review/playback.txt'),art_direction=dict(passed=False,record='REVIEW.md'),reuse_approved=False,reuse={})
Path('review/results.json').write_text(json.dumps(result,indent=2)+'\n')
sp.run(['python','../../skills/cinematic/gate.py','.','preview'],check=True)
