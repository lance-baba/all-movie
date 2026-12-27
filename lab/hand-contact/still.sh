set -euo pipefail
python -B plan.py
python -B ../../skills/cinematic/gate.py . plan
python -B shoot.py > "$B/arms.log"
bash build.sh
cd "$B"
SPP=3 MOVIE_PIPE=1 ./film "$@" 2>still.log | ffmpeg -y -v error -f image2pipe -vcodec ppm -i pipe:0 -q:v 2 -start_number 1 'frames/%02d.jpg'
