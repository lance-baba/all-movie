set -eo pipefail
"$D/asc" "$1" 1280 "${2:-2}" 1 2>"$D/f$1.log" | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 1280x640 -r 24 -i - -c:v libx264 -crf 15 -preset veryfast -threads 2 -g 24 -pix_fmt yuv420p "$D/part$1.mp4"
