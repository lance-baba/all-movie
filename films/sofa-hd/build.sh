set -eu
mkdir -p "$B"
python -B plan.py
python -B ../../skills/cinematic/gate.py . plan
python -B lighting.py
python -B prep.py
python -B motion.py
python -B faces.py
g++ -std=c++17 -O3 -ffast-math -march=native -fopenmp -w -I"$B" -I. -I"$D" -I../../lib/cinema -I../../lab/daylight main.cpp -l:libembree4.so.4 -o "$B/film"
