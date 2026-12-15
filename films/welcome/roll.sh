set -eo pipefail
cd "$D"
W=${W:-360}
S=${S:-3}
./lens "$W" "$S" 12 2>roll.log | ffmpeg -y -loglevel error -f rawvideo -s "${W}x$((W*16/9))" -pix_fmt rgb24 -framerate 12 -i - -vcodec libx264 -preset fast -g 12 -crf 15 -pix_fmt yuv420p -movflags faststart A.mp4
tail -1 roll.log
