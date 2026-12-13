#!/bin/bash
# Independent IDR at the start of each 5 s shot. Only fetch a loop when requested.
set -eu
D=${D:-/tmp/d9}
cd "$D"
i=$1
ffmpeg -loglevel error -y -framerate 24 -start_number "$((i*120))" -i "rgb/%03d.ppm" -frames:v 120 -an \
 -vf 'scale=out_color_matrix=bt709,format=yuv420p,hqdn3d=1.9:1.5:2.6:2.1' -color_primaries bt709 -color_trc bt709 -colorspace bt709 \
 -c:v libx264 -preset fast -crf 20 -threads 3 -g 40 -sc_threshold 0 -movflags +faststart "site/loop$i.mp4"
