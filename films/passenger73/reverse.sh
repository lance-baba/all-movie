#!/bin/bash
set -euo pipefail
sed 's/  make(id);build();/  make(id);ca.x=-ca.x;cb.x=-cb.x;build();/' main.cpp >"$D/reverse.cpp"
g++ -w -O3 -march=native -ffast-math -std=c++17 -fopenmp -I"$D" -I. "$D/reverse.cpp" -l:libembree4.so.4 -o "$D/reverse"
cd "$D"
for k in 9 20 35;do ./reverse "$k" "$k" 640 3 0 -1;done|ffmpeg -v error -y -s 640x320 -pix_fmt rgb24 -f rawvideo -i - -vf 'tile=1x3' -frames:v 1 -q:v 2 reverse.jpg
