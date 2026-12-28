#!/bin/bash
set -eu
ffmpeg -nostdin -v error -y -ss 9.5 -t 6 -i socket.mp4 -ss 9.5 -t 6 -i meal.mp4 -filter_complex '[0:v]fps=10,scale=216:384[l];[1:v]fps=10,scale=216:384[r];[l][r]hstack,split[a][b];[a]palettegen[p];[b][p]paletteuse=dither=bayer:bayer_scale=4' -loop 0 space.gif
