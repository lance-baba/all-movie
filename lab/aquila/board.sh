#!/bin/bash
# Four columns: reference, rejected phoenix, clay, current study.
set -eu
cd "$(dirname "$0")"/../..
: "${D:?}"
i=0
for v in 0 1 5;do
 case $v in 0) a=13;;1) a=0;;5) a=19;;esac
 for f in "$D/$a.jpg" lab/living/frames/152-0.jpg "$D/b$v.jpg" "$D/rgb$v.jpg";do
  ffmpeg -v error -y -i "$f" -vf 'scale=384:272:force_original_aspect_ratio=decrease,pad=384:272:(ow-iw)/2:(oh-ih)/2' -frames:v 1 "$D/tile$i.png"
  i=$((i+1))
 done
done
ffmpeg -y -v error -i "$D/tile%d.png" -vf tile=4x3 -frames:v 1 "$D/board.png"
cd "$D"
sha256sum board.png
