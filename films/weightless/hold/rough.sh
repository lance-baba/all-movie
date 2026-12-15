set -eo pipefail
python board.py | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 360x640 -r 12 -i - -c:v libx264 -crf 17 -pix_fmt yuv420p "$D/A.mp4"
sha256sum "$D/A.mp4"
