#!/bin/bash
set -eu
base=$(realpath "$1")
cd "$(dirname "$0")/../../.."
python films/ferry/pilot/mix.py "$base/mix.wav"
ffmpeg -v error -n -i "$base/trials/0/pilot.mp4" -i "$base/mix.wav" -map 0:v -map 1:a -c:v copy -c:a aac -b:a 160k -movflags +faststart "$base/haiyan.mp4"
python - "$base/trials" <<'PY'
import json,sys,hashlib
from pathlib import Path
root=Path(sys.argv[1])
file='0/pilot.mp4'
sha=hashlib.sha256((root/file).read_bytes()).hexdigest()
edl=dict(sources={file:sha},shots=[{'file':file,'in':0,'out':72,'cue':'汽笛消退，空车道露出来，跳板落位，绿灯亮起。'}])
with (root/'edl.json').open('x') as f:
    print(json.dumps(edl,ensure_ascii=False,indent=2),file=f)
PY
python lib/v95/movie.py rough "$base/trials/edl.json" "$base/trials" "$base/trials/edit"
python films/ferry/pilot/audit.py "$base" > "$base/audit.json"
