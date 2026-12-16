set -eo pipefail
bash films/skyroad/build-form.sh
"$D/form" | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 800x400 -i - -vf 'crop=310:400,tile=3x1' -frames:v 1 -q:v 2 "$D/form.jpg"
