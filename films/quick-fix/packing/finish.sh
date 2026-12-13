#!/bin/bash
set -eu
python cut.py
python sound.py music.wav
python render.py
sh mux.sh
python board.py
ffmpeg -v error -y -ss 7.25 -t 6 -i packing.mp4 -vf "fps=12,crop=720:850:0:242,scale=396:-1:flags=lanczos,split[x][y];[x]palettegen=stats_mode=diff[p];[y][p]paletteuse=dither=bayer:bayer_scale=3" -loop 0 compression.gif
ffmpeg -v error -y -i packing.mp4 -vf "fps=1,scale=180:320,tile=5x5" -frames:v 1 -q:v 2 review.jpg
