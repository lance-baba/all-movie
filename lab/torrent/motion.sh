#!/bin/bash
set -euo pipefail
export OMP_NUM_THREADS=4
unset ORIGINAL CHECKS ROUTE GORGE CLEAR FORMS
"$1" 640 4 $(seq 182 2 252) | ffmpeg -v error -y -f rawvideo -pixel_format rgb24 -video_size 640x360 -framerate 12 -i pipe:0 -an -c:v libx264 -crf 14 -preset fast -pix_fmt yuv420p -movflags +faststart "$2"
test "$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$2")" = 36
