set -euo pipefail
export B=${B:-/tmp/bp4} D=${D:-/workspace/scratch/kitchen}
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=4 PYTHONDONTWRITEBYTECODE=1
python ../../skills/cinematic/gate.py . plan
if [ "${1:-}" != ready ]; then
 mkdir -p "$B"
 python shoot.py
 bash build.sh
fi
out=$PWD/demo.mp4
cd "$B"
WIDTH=640 SPP=3 PUPIL=1 MOVIE_PIPE=1 ./film $(seq 0 671) 2>render.log |
 ffmpeg -y -v error -f image2pipe -framerate 24 -vcodec ppm -i pipe:0 -an -c:v libx264 -threads 3 -preset veryfast -crf 17 -pix_fmt yuv420p -g 24 -movflags +faststart "$out"
