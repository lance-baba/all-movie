set -eo pipefail
mkdir -p "$D/site"
ffmpeg -v error -i "$D/hd.mp4" -pix_fmt rgb24 -f rawvideo - | python films/destiny/overlay.py 24 | ffmpeg -loglevel error -y -f rawvideo -s 432x768 -pix_fmt rgb24 -framerate 24 -i - -i "$D/audio.wav" -vcodec libx264 -crf 19 -maxrate 2150k -bufsize 4200k -pix_fmt yuv420p -preset fast -threads 4 -g 48 -force_key_frames 'expr:gte(t,n_forced*24)' -c:a aac -b:a 128k -movflags faststart "$D/site/film.mp4"
