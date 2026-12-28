set -e
sha256sum film.mp4 cover.jpg index.html hand-in-hand-720.zip post.txt public.md PUBLISH.md > SHA256SUMS
sha256sum -c SHA256SUMS
python - <<'PY'
from pathlib import Path
import json,hashlib
def digest(f):return hashlib.sha256(Path(f).read_bytes()).hexdigest()
assert json.loads(Path('review/playback.json').read_text())['end'][:4]==[22,22,720,1280]
Path('review/results.json').write_text(json.dumps(dict(technical=dict(decode='review/decode.json',audio='review/audio.json',cuts='review/cuts.jpg',frames='review/frames.json',playback='review/playback.json'),digest=digest('SHA256SUMS'),lock=digest('lock.json'),technical_pass=True,normal_speed_review={'passed':False},art_direction={'passed':False}),indent=2))
PY
python ../../skills/cinematic/gate.py . preview
