from pathlib import Path
import os,sys,subprocess as sp,hashlib,json
def sha(f):
 return hashlib.sha256(Path(f).read_bytes()).hexdigest()
def gate(stage):
 return [sys.executable,'../../skills/cinematic/gate.py','.',stage]
sp.run([sys.executable,'../../lib/v09/verify.py'],check=True)
sp.run(gate('plan'),check=True)
sp.run(['sha256sum','-c',Path('SHA256SUMS').resolve()],cwd=Path(os.environ['D'])/'site',check=True)
sp.run(['sha256sum','-c','review/post.sha256'],check=True)
for i in range(1,7):
 assert Path(f'review/chapter{i}.webp').stat().st_size>0
assert '1x lite / 180.00 s' in Path('review/playback.txt').read_text()
assert 'PASS technical' in Path('review/technical.txt').read_text()
assert Path('review/timing.txt').read_text().count('PTS within')==8
assert len(Path('review/shots.tsv').read_text().splitlines())==42
path=Path('review/results.json')
if not path.exists():
 result=dict(digest=sha('SHA256SUMS'),lock=sha('lock.json'),technical_pass=True,
  technical=dict(decode='review/technical.txt',cuts='review/shots.tsv',audio='review/timing.txt',frames='review/chapter1.webp',playback='review/playback.txt'),
  normal_speed_review=dict(passed=False,record='review/playback.txt'),art_direction=dict(passed=False,record='REVIEW.md'),reuse_approved=False,reuse={})
 path.write_text(json.dumps(result,indent=2)+'\n')
sp.run(gate('preview'),check=True)
