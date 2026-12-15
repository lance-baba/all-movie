set -eo pipefail
export OMP_NUM_THREADS=4
"$D/fly" 896 2 0 1440 1 2>"$D/fly.log" | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 896x504 -r 24 -i - -c:v libx264 -crf 14 -pix_fmt yuv420p -preset veryfast -threads 2 -g 24 "$D/base.mp4"
