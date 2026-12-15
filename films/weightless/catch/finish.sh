#!/bin/bash
set -eo pipefail
folder=$(cd "$(dirname "$0")" && pwd)
cd "$1"
mkdir -p site
python "$folder/score.py" "$PWD"
ffmpeg -v error -y -i raw.mp4 -i mix.wav -vf "scale=in_color_matrix=bt601:out_color_matrix=bt709,ass=$folder/dialogue.ass,fade=t=out:st=26.58:d=0.42" -map 0:v -map 1:a -c:a aac -b:a 160k -c:v libx264 -crf 17 -pix_fmt yuv420p -profile:v high -level:v 3.1 -preset fast -g 36 -force_key_frames "1.5,3.5,5.25,7,10,12.5,14.25,16.5,18,20.25,22.5,24.25" -movflags +faststart -colorspace bt709 -color_primaries bt709 -color_trc bt709 site/flight.mp4
ffmpeg -loglevel error -y -ss 1.93 -i raw.mp4 -frames:v 1 -q:v 2 site/cover.jpg
ffmpeg -loglevel error -y -i site/flight.mp4 -vn -c:a aac -b:a 96k sound.m4a
ffmpeg -loglevel error -y -i site/flight.mp4 -vf 'fps=2,scale=144:256,tile=9x6' -q:v 2 -frames:v 1 review.jpg
python "$folder/page.py" "$PWD"
