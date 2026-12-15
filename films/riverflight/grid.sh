set -eo pipefail
"$D/fly" 432 1 0 1440 60 2>"$D/grid.log" |ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 432x243 -i - -vf 'scale=352:198,tile=4x6' -frames:v 1 -q:v 2 "$D/grid.jpg"
