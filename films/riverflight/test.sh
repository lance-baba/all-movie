set -eo pipefail
"$D/fly" 640 2 0 1440 24 2>"$D/inspect.log" |ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 640x360 -i - -vf 'scale=256:144,tile=5x6' -q:v 2 "$D/look%d.jpg"
