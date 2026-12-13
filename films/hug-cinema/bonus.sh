#!/usr/bin/env bash
set -eu
ffmpeg -v error -y -i mobile.mp4 -filter_complex "[0:v]select='between(t,8.4,10.7)+between(t,19.22,21.78)',setpts=N/(24*TB),fps=12,scale=225:400:flags=lanczos,split[p][s];[p]palettegen=max_colors=192[c];[s][c]paletteuse=dither=bayer:bayer_scale=4" -loop 0 motion.gif
