#!/bin/sh
set -eu
d=$(realpath "$1")
python titles.py
python - "$d" <<'PY'
import sys,json,subprocess
from pathlib import Path
p=Path(sys.argv[1]);cuts=json.load(open('timeline.json'))['plan']['shots']
with (p/'list').open('w') as f:
 for i,c in enumerate(cuts):
  name=p/f'take{i:02d}.mp4'
  frames=int(subprocess.check_output(['ffprobe','-v','error','-select_streams','v','-show_entries','stream=nb_frames','-of','csv=p=0',name]))
  assert frames==c['frames'],(i,frames)
  print(f"file '{name}'",file=f)
PY
ffmpeg -y -loglevel error -f concat -safe 0 -i "$d/list" -i "$d/mix.wav" -filter_complex '[0:v]ass=titles.ass,split=2[master][b];[b]scale=672:336:flags=lanczos[light]' \
 -map '[master]' -map 1:a -c:v libx264 -threads:v 3 -preset veryfast -crf 18 -maxrate 1980k -bufsize 2960k -pix_fmt yuv420p -colorspace bt709 -color_primaries bt709 -color_trc bt709 -g 48 -c:a aac -ar 48000 -b:a 128k -af volume=-1dB -movflags +faststart -metadata title='二十天后见 · 混合剪辑版' -metadata comment='AI 情景图和三维重构，取材自神秘园的讲述，地形 © Mapzen contributors，Kokoro 合成旁白。' "$d/hybrid.mp4" \
 -map '[light]' -map 1:a -c:v libx264 -threads:v 2 -preset veryfast -crf 23 -maxrate 594k -bufsize 944k -pix_fmt yuv420p -colorspace bt709 -color_primaries bt709 -color_trc bt709 -g 48 -c:a aac -ar 48000 -b:a 96k -af volume=-1dB -movflags +faststart -metadata title='二十天后见 · 省流版' "$d/lite.mp4"
