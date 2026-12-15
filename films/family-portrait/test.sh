set -e
# Run after setting up a cache.
export OMP_NUM_THREADS=4
bash compile.sh
(cd "$D/stage"; ../movie 360 "$@") 2>"$D/test.log"
montage $(printf "$D/frames/%03d.ppm " "$@") -tile 4x -geometry 235x418+1+1 "$D"/actors.jpg
