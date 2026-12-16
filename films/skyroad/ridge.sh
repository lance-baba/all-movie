#!/bin/bash
# Re-render all 288 frames, including the approach.
set -euo pipefail
d=films/skyroad
: "${D:?Choose a new preview directory}"
mkdir -p "$D"
if [[ ! -f "$D/score.wav" ]]; then python "$d/score.py"; fi
g++ -DRIDGE -DLOOM -DCHIFFON -DBREEZE -DSERENE -DJADE_WIND -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -I"$d" -Ilab/daylight -Ilib/v10/vendor "$d/jade-leap.cpp" -l:libembree4.so.4 -o "$D/ridge"
"$D/ridge" 800 4 1 2>"$D/render.log" | ffmpeg -v error -y -f rawvideo -s 800x400 -pix_fmt rgb24 -r 24 -i - -ss 15.5 -t 12 -i "$D/score.wav" -vf 'fade=in:0:4,fade=out:279:9' -af 'afade=in:d=0.2,afade=out:st=10.65:d=1.35' -c:v libx264 -r 24 -fps_mode cfr -profile:v main -level 3.1 -crf 16 -g 48 -pix_fmt yuv420p -c:a aac -b:a 144k -ar 48000 -movflags +faststart "$D/take.mp4"
ffmpeg -v error -y -i "$D/take.mp4" -vf "select='not(mod(n,12))',scale=320:160,tile=4x6" -frames:v 1 -q:v 1 "$D/board.jpg"
ffmpeg -v error -y -ss 6.08 -i "$D/take.mp4" -frames:v 1 -q:v 2 "$D/poster.jpg"
ffmpeg -v error -xerror -i "$D/take.mp4" -map 0:v -f framemd5 - > "$D/check.txt"
test "$(grep -c '^0,' "$D/check.txt")" = 288
python - <<'PY'
import os
from pathlib import Path
p=Path(os.environ['D'])
r=(p/'take.mp4').read_bytes()
assert 0<r.index(b'moov')<r.index(b'mdat')
a=[s.split(',') for s in (p/'render.log').read_text().splitlines() if s.split(',')[0].isdigit()]
assert len(a)==288 and all(int(s[4])==9 for s in a)
print('no scenery occlusions detected, faststart, bytes',len(r))
PY
python "$d/loom-check.py" "$D/render.log"
