set -eo pipefail
cd "$1"
shift
./film 216 2 "$@" 2>probe.log | ffmpeg -v error -y -f rawvideo -pixel_format rgb24 -video_size 216x384 -i - -vf "tile=5x6" -frames:v 1 -q:v 2 probe.jpg
