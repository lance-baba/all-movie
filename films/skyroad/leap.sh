#!/bin/bash
# Local motion and identity test only.
set -euo pipefail
: "${D:?Choose a new temporary directory}"
mkdir -p "$D"
d=films/skyroad
g++ ${WIND:+-DJADE_WIND} -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -I"$d" -Ilab/daylight -Ilib/v10/vendor "$d/jade-leap.cpp" -l:libembree4.so.4 -o "$D/leap"
"$D/leap" 800 4 1 2>"$D/render.log" |ffmpeg -v error -y -f rawvideo -s 800x400 -pix_fmt rgb24 -r 24 -i - -c:v libx264 -crf 14 -pix_fmt yuv420p -movflags +faststart "$D/leap.mp4"
ffmpeg -v error -xerror -i "$D/leap.mp4" -f framemd5 - > "$D/leap.txt"
ffmpeg -v error -y -i "$D/leap.mp4" -vf "select='not(mod(n,6))',scale=320:160,tile=4x6" -frames:v 1 -q:v 1 "$D/board.jpg"
python "$d/leap-check.py"
