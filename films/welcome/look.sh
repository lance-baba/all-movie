set -eo pipefail
cd "$D"
./lens 216 2 0 0.1 1.5 2.55 3.83 4.18 4.86 5.59 6.21 6.97 7.93 9.9 10.4 11.48 12.35 14.45 16.25 17.75 20 2>probe.log | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 216x384 -i - -vf 'tile=6x3' -frames:v 1 -q:v 2 grid.jpg
