set -e
cd "$D"
ffmpeg -v error -y -i site/flight.mp4 -vf "fps=1,scale=224:126,tile=5x6" -q:v 2 final%d.jpg
ffmpeg -v error -y -i site/flight.mp4 -vf "select='between(n,103,117)+between(n,284,298)+between(n,701,715)',scale=160:90,tile=5x9" -fps_mode passthrough -q:v 2 bridges.jpg
