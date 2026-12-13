#!/bin/bash
set -euo pipefail
cd "${D:?}/site"
mkdir -p ../compatible
cp index.html poster.jpg ../compatible/
for f in *.mp4; do
  ffmpeg -nostdin -y -v error -i "$f" -map 0 -c copy -bsf:v h264_metadata=level=3.1:tick_rate=48 -movflags +faststart "../compatible/$f"
  test "$(ffprobe -v error -select_streams v -show_entries stream=level,r_frame_rate,nb_frames -of csv=p=0 "../compatible/$f")" = "31,24/1,$(ffprobe -v error -select_streams v -show_entries stream=nb_frames -of csv=p=0 "$f")"
done
sed -i 's/\.mp4"/.mp4?v=31"/g' ../compatible/index.html
