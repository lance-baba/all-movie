set -eu
mkdir -p "$B/3/frames"
cp "$D/letters" "$B/letters"
cp "$D/3/volume.bin" "$B/3/"
python ../../skills/cinematic/gate.py . plan
python lighting.py
g++ -std=c++17 -O3 -ffast-math -march=native -fopenmp -w -I"$B" -I. -I"$D" -I../tile-motion -I../../lib/cinema -I../../lab/daylight main.cpp -l:libembree4.so.4 -o "$B/movie"
(cd "$B/3"; ../movie "$@")
