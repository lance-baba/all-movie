#!/bin/bash
# Run from repo root. Reuse the camera across both versions of the renderer.
set -euo pipefail
: "${D:?Set D to a new temporary directory}"
d=films/skyroad
mkdir -p "$D/base"
git archive 17fc9c1 -- "$d" | tar -x -C "$D/base"
for v in before polish; do
 inc=$d
 if [[ "$v" == before ]]; then inc=$D/base/$d; fi
 # Resolve main.cpp from the selected tree, not from the test driver's directory.
 g++ -x c++ -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -I"$inc" -Ilab/daylight -Ilib/v10/vendor - -l:libembree4.so.4 -o "$D/$v" < "$d/jade-forest.cpp"
 "$D/$v" 800 4 0 72 30 | ffmpeg -v error -y -f rawvideo -s 800x400 -pix_fmt rgb24 -i - -vf 'tile=1x3' -q:v 1 -frames:v 1 "$D/$v.jpg"
done
python "$d/jade-compare.py" "$D/before.jpg" "$D/polish.jpg"
