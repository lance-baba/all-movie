set -eu
mkdir -p "$B"/frames
cp "$D/3/volume.bin" "$B/"
cp "${ROOM:-/tmp/sunhome}/3/volume.bin" "$B/lounge.bin"
python -B lighting.py
python -B motion.py
g++ -std=c++17 -O3 -ffast-math -march=native -fopenmp -w -I"$B" -I. -I"$D" -I../tile-motion -I../../lib/cinema -I../../lab/daylight main.cpp -l:libembree4.so.4 -o "$B/film"
