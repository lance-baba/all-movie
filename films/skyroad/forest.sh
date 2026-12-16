#!/bin/bash
# Internal character study. Do not replace the master.
set -euo pipefail
d=films/skyroad
: "${D:?Set D to a new temporary directory}"
mkdir -p "$D"
g++ -DJADE_PERFORMANCE -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -I"$d" -Ilab/daylight -Ilib/v10/vendor "$d/jade-forest.cpp" -l:libembree4.so.4 -o "$D/forest"
"$D/forest" 800 4 0 72 1 | ffmpeg -v error -y -f rawvideo -s 800x400 -pix_fmt rgb24 -r 24 -i - -c:v libx264 -crf 14 -pix_fmt yuv420p "$D/forest.mp4"
ffmpeg -v error -y -i "$D/forest.mp4" -vf "select='not(mod(n,6))+eq(n,29)',scale=360:180,tile=4x4" -frames:v 1 -q:v 1 "$D/road.jpg"
ffmpeg -v error -xerror -i "$D/forest.mp4" -f framemd5 - > "$D/forest.txt"
test "$(grep -c '^0,' "$D/forest.txt")" = 72
