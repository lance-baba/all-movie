from pathlib import Path
import json,hashlib,subprocess
def sha(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def read(n):
    return json.loads(Path('review/'+n+'.json').read_text())
assert read('playback')['time']==28 and read('decode')['sha256']==sha('demo.mp4')
assert len(read('frames'))==4
files=['demo.mp4','lock.json','CREDITS.md','REVIEW.md','review/cuts.jpg','review/skin.tsv','bake/SHA256SUMS']
tech={k:'review/'+k+'.json' for k in ['decode','audio','frames','playback']}
Path('SHA256SUMS').write_text(''.join(sha(f)+'  '+f+'\n' for f in files+list(tech.values())))
tech.update(cuts='review/cuts.jpg')
Path('review/results.json').write_text(json.dumps(dict(technical=tech,digest=sha('SHA256SUMS'),
    lock=sha('lock.json'),technical_pass=True,normal_speed_review=dict(passed=False),
    art_direction=dict(passed=False),reuse_approved=False),indent=2)+'\n')
subprocess.run(['python','../../skills/cinematic/gate.py','.','preview'],check=True)
