#!/bin/sh
set -e
ffmpeg -nostdin -v error -y -ss 5 -t 6 -i "${1:-two.mp4}" -vf "trim=duration=6,fps=12,scale=324:576:flags=lanczos,split[a][b];[a]palettegen[p];[b][p]paletteuse=dither=bayer:bayer_scale=4" -loop 0 screws.gif
