#!/bin/bash
set -eo pipefail
cd "$1"
# Pipe samples to the mezzanine to avoid storing 1 GB of raw frames.
./film 540 3 sequence 0 648 2>roll.log | ffmpeg -v error -y -framerate 24 -f rawvideo -pix_fmt rgb24 -s:v 540x960 -i - -c:v libx264 -preset fast -crf 13 -threads 3 -g 24 -pix_fmt yuv420p raw.mp4
tail -2 roll.log
