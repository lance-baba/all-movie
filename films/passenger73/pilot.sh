#!/bin/bash
set -euo pipefail
mkdir -p "$D/pilot"
cd "$D"
./film 1 41 512 3 0 -1 >look.bin
for x in '1 2' '20 21' '34 35';do
 read a b <<<"$x"
 ./film "$a" "$b" 576 1 0 |ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 576x288 -r 24 -i - -vcodec libx264 -threads 2 -crf 16 -pix_fmt yuv420p "pilot/$a.mp4"
done
