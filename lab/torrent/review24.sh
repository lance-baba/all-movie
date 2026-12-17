#!/bin/bash
set -euo pipefail
# The common cadence is 12 fps. Exclude the extra samples from the matched comparison.
ffmpeg -v error -y -i motion.mp4 -i spray.mp4 -filter_complex '[1:v]framestep=2[new];[0:v][new]vstack=shortest=1,settb=1/12,setpts=N' -r 12 -c:v libx264 -crf 16 -movflags +faststart -an matched.mp4
ffmpeg -v error -y -i matched.mp4 -vf scale=432:486 -c:v libwebp_anim -q:v 78 -loop 0 matched.webp
python inspect_motion.py spray.mp4 24 >spray.csv
