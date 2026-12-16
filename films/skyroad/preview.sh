#!/bin/bash
# Explicit process preview, 12 s at 24 fps. Render the old take if no prefix is supplied.
set -euo pipefail
d=films/skyroad
: "${D:?Choose a new preview directory}"
mkdir -p "$D"
if [[ ! -f "$D/leap.mp4" ]]; then WIND=1 bash "$d/leap.sh"; fi
if [[ ! -f "$D/score.wav" ]]; then python "$d/score.py"; fi
g++ -DSERENE -DJADE_WIND -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -I"$d" -Ilab/daylight -Ilib/v10/vendor "$d/jade-leap.cpp" -l:libembree4.so.4 -o "$D/serene"
"$D/serene" 800 4 1 2>"$D/tail.log" | ffmpeg -v error -y -f rawvideo -s 800x400 -pix_fmt rgb24 -r 24 -i - -c:v libx264 -crf 14 -pix_fmt yuv420p "$D/tail.mp4"
ffmpeg -v error -y -i "$D/leap.mp4" -i "$D/tail.mp4" -ss 15.5 -t 12 -i "$D/score.wav" -filter_complex "[0:v]trim=end_frame=96,setpts=PTS-STARTPTS[a];[1:v]setpts=PTS-STARTPTS[b];[a][b]concat=n=2:v=1:a=0,fade=in:0:4,fade=out:279:9[v];[2:a]afade=in:d=0.2,afade=out:st=10.65:d=1.35[s]" -map "[v]" -map "[s]" -c:v libx264 -r 24 -fps_mode cfr -profile:v main -level 3.1 -crf 16 -g 48 -pix_fmt yuv420p -c:a aac -b:a 144k -ar 48000 -movflags +faststart "$D/take.mp4"
ffmpeg -v error -y -i "$D/take.mp4" -vf "select='not(mod(n,12))',scale=320:160,tile=4x6" -frames:v 1 -q:v 1 "$D/board.jpg"
ffmpeg -v error -y -ss 6.08 -i "$D/take.mp4" -frames:v 1 -q:v 2 "$D/poster.jpg"
ffmpeg -v error -xerror -i "$D/take.mp4" -map 0:v -f framemd5 - > "$D/check.txt"
test "$(grep -c '^0,' "$D/check.txt")" = 288
