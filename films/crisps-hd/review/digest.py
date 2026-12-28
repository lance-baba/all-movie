import json,hashlib
from pathlib import Path
def digest(name):return hashlib.sha256(Path(name).read_bytes()).hexdigest()
play=json.loads(Path('review/playback.json').read_text())
assert play['playedToEnd']==300 and not play['errors']
for f,h in play['assets'].items():assert digest(('review/'+('cuts.jpg' if f=='shots.jpg' else f)) if f in ('shots.jpg','lines.txt') else f or 'index.html')==h
keys='film.mp4 motion.mp4 index.html cover.jpg zh.srt CREDITS.md script.tsv mix/bed.m4a board.tsv review/cuts.jpg review/lines.txt review/contacts.json review/feet.json review/frames.json review/audio.json review/playback.json'.split()
Path('SHA256SUMS').write_text(''.join(f'{digest(k)}  {k}\n' for k in keys))
data=dict(technical=dict(decode='review/decode.json',cuts='review/cuts.jpg',audio='review/audio.json',hands='review/contacts.json',feet='review/feet.json',frames='review/frames.json',playback='review/playback.json'),
          digest=digest('SHA256SUMS'),lock=digest('lock.json'),technical_pass=True,
          normal_speed_review=dict(passed=False),art_direction=dict(passed=False),reuse_approved=False)
Path('review/results.json').write_text(json.dumps(data,indent=2)+'\n')
