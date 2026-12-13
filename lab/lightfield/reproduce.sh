#!/bin/sh
# Run from lab/lightfield in a checkout with the V07 history.
set -eu
out=${1:-$(mktemp -d)}
mkdir -p "$out/old" "$out/site"
out=$(cd "$out"; pwd)
echo "Output $out"
git -C ../.. archive 03bd7b9:lab/lightfield | tar x -C "$out/old"
node verify.mjs "$out/old"
export LP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1
unset SETS COARSE
python build.py "$out/site"
python "$out/old/offline.py" "$out/before" 1600 proof
for f in "$out/before/"??.webp; do cp "$f" "$out/site/before-$(basename "$f")"; done
python offline.py "$out/site" 1600 proof
SETS=1 COARSE=1 python offline.py "$out/site" 1600 coarse
python "$out/old/offline.py" "$out/old-film" 1152 film
for item in "23 baths" "01 study"; do
  set -- $item
  SETS="$1" python offline.py "$out/$2" 1152 film
  ffmpeg -y -v error -i "$out/$2/study.mp4" -c:v libx264 -threads 3 -preset fast -crf 21 -pix_fmt yuv420p -g 48 -movflags +faststart "$out/site/$2.mp4"
done
sh clips.sh "$out/baths/study.mp4" "$out/site"
sh compare.sh "$out/old-film/study.mp4" "$out/study/study.mp4" "$out/site"
python audit.py "$out/site"
