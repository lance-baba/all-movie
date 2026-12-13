#!/bin/sh
# Keep each reference excerpt independently playable even without HTTP ranges.
set -eu
for t in 0 3 12; do
  ffmpeg -y -v error -ss "$t" -i "$1" -frames:v 72 -an -c:v libx264 -threads 3 -preset fast -crf 21 -pix_fmt yuv420p -g 48 -movflags +faststart "$2/clip-$t.mp4"
done
