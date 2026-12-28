#!/usr/bin/env bash
# Encode a complete 15 fps sequence or one section with matching parameters.
set -eu
dest=$1
shift
ffmpeg -v error -xerror -y -threads 2 "$@" -map 0:v:0 -an -map_chapters -1 -map_metadata -1 \
  -threads 3 -c:v libx264 -pix_fmt yuv420p -preset faster -crf 17 -maxrate 2520k -bufsize 4500k \
  -g 30 -keyint_min 8 -video_track_timescale 15000 -movflags +faststart "$dest"
