set -eu
mkdir -p "$B"/frames
cp "$D/3/volume.bin" "$B/"
python lighting.py
g++ -std=c++17 -O3 -ffast-math -march=native -fopenmp -w -I"$B" -I. -I"$D" -I../../films/tile-motion -I../../lib/cinema -I../../lab/daylight main.cpp -l:libembree4.so.4 -o "$B/film"
