#!/bin/bash
set -euo pipefail
read -r start rows < <(python -c 'from render import *; from math import ceil; print(offset+next(s[0] for s in shots if s[1]=="roller"),ceil(total/6))')
name=$(python -c 'from render import cfg; print("先别费劲 "+cfg["number"]+"｜"+cfg["title"])')
ffmpeg -v error -y -i video.mp4 -i music.wav -c:v copy -c:a aac -b:a 192k -movflags +faststart -metadata title="$name" -metadata comment="AI情景短剧，粘毛动作系程序示意，未做实物测试。" lint.mp4
ffmpeg -v error -y -ss "$start" -t 5 -i lint.mp4 -vf "trim=duration=5,fps=12,scale=288:512:flags=lanczos,split[x][y];[x]palettegen[p];[y][p]paletteuse=dither=bayer:bayer_scale=3" -loop 0 roller.gif
ffmpeg -v error -xerror -y -i lint.mp4 -vf "fps=1,scale=158:280,tile=6x${rows}" -frames:v 1 -q:v 2 review.jpg
python verify.py
