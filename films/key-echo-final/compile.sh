set -eu
python ../../skills/cinematic/gate.py . plan
g++ -std=c++17 -O3 -ffast-math -march=native -fopenmp -w -I"$D" -I../../lib/cinema -I../../lab/daylight main.cpp -l:libembree4.so.4 -o "$D/movie"
