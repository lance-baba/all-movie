set -eo pipefail
cd "$D"
./film 144 0 0 53 2>grid.log|ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 144x256 -i - -vf 'tile=9x6' -frames:v 1 -q:v 2 grid.jpg
