#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
export RAYON_NUM_THREADS=3
case "${1:-build}" in
  stills) python sound.py; node render.js; exit;;
  check) python sound.py; node test.js; python review.py; exit;;
  build) ;;
  *) exit 2;;
esac
python sound.py
node test.js
node render.js
node render.js movie | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgba -s 720x1280 -r 24 -i - -i mix.wav -vf scale=out_color_matrix=bt709 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -pix_fmt yuv420p -c:v libx264 -crf 20 -preset medium -threads 3 -g 48 -c:a aac -b:a 160k -movflags +faststart hug.mp4
ffmpeg -loglevel error -y -i hug.mp4 -vf scale=360:640 -c:v libx264 -profile:v main -crf 21 -maxrate 660k -bufsize 990k -g 48 -pix_fmt yuv420p -c:a aac -ac 2 -b:a 112k -movflags +faststart mobile.mp4
python review.py
ffmpeg -loglevel error -y -i mobile.mp4 -filter_complex "[0:v]select='between(t,8.00,10.52)+between(t,18.95,21.75)',setpts=N/(24*TB),fps=12,scale=252:448:flags=lanczos,split[x][p];[p]palettegen=max_colors=192[pal];[x][pal]paletteuse=dither=bayer:bayer_scale=3" -loop 0 action.gif
