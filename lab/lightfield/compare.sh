#!/bin/sh
# Inputs are first-pass renders of the same camera paths and timestamps.
set -eu
old=$1
new=$2
site=$3
for f in "$old" "$new"; do
  test "$(ffprobe -v error -select_streams v:0 -show_entries stream=width,height,r_frame_rate,nb_frames -of csv=p=0 "$f")" = "1152,576,24/1,288"
done
ffmpeg -y -v error -i "$old" -i "$new" -filter_complex "[0:v][1:v]vstack=inputs=2[v]" -map "[v]" -pix_fmt yuv420p -c:v libx264 -threads 3 -crf 22 -preset fast -g 48 -movflags +faststart "$site/compare.mp4"
ffmpeg -y -v error -i "$site/compare.mp4" -frames:v 1 -quality 86 "$site/poster.webp"
