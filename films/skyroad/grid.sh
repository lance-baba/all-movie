set -eo pipefail
"$D/asc" "$1" 480 1 24 2>"$D/grid$1.log" | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 480x240 -i - -vf "scale=320:160,tile=4x${2:-4}" -frames:v 1 -q:v 2 "$D/grid$1.jpg"
