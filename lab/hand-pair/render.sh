set -euo pipefail
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-4}
export OPENBLAS_NUM_THREADS=1
python -B ../../skills/cinematic/gate.py . plan
python -B shoot.py > "$B/arms.log"
bash build.sh
out=$PWD/demo.mp4
cd "$B"
SPP=3 PUPIL=2 WIDTH=640 MOVIE_PIPE=1 ./film $(seq 0 215) 2>render.log |
ffmpeg -nostdin -y -v error -framerate 24 -f image2pipe -vcodec ppm -i pipe:0 -pix_fmt yuv420p -c:v libx264 -preset veryfast -crf 17 -g 24 -movflags +faststart "$out"
