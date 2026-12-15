set -eo pipefail
cd "$D"
./film 432 24 0 53 2>hd.log | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 432x768 -framerate 24 -i - -c:v libx264 -crf 13 -preset veryfast -threads 3 -g 24 -pix_fmt yuv420p hd.mp4
tail -3 hd.log
