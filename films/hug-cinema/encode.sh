#!/usr/bin/env bash
set -euo pipefail
ffmpeg -v error -y -framerate 24 -i "$D/graded/%03d.jpg" -i ../hug-motion/mix.wav -map 0:v -map 1:a -vf 'scale=in_range=full:out_range=tv:out_color_matrix=bt709,format=yuv420p,hqdn3d=2:1.5:3:2' -color_primaries bt709 -color_trc bt709 -colorspace bt709 -c:v libx264 -crf 18 -maxrate 2700k -bufsize 5400k -g 48 -threads 4 -preset veryfast -c:a aac -b:a 160k -movflags +faststart hug.mp4
ffmpeg -v error -y -i hug.mp4 -vf scale=360:640:flags=lanczos -c:v libx264 -profile:v main -pix_fmt yuv420p -crf 19 -preset veryfast -maxrate 830k -bufsize 1700k -g 48 -c:a aac -b:a 112k -movflags +faststart mobile.mp4
