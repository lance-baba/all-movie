set -eo pipefail
python films/welcome/sound.py
mkdir -p "$D/site"
ffmpeg -loglevel error -y -i "$D/A.mp4" -i "$D/mix.wav" -map 0:v -map 1:a -c:v copy -c:a aac -b:a 160k -movflags faststart "$D/site/watch.mp4"
ffmpeg -v error -y -i "$D/site/watch.mp4" -vf 'fps=2,scale=144:256,tile=11x4' -frames:v 1 -q:v 2 "$D/review.jpg"
python films/welcome/page.py
