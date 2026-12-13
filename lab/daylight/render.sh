#!/bin/bash
set -eu
D=${D:-/tmp/lc9}
mkdir -p "$D"
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-4}
python type.py "$D"
g++ -O3 -march=native -ffast-math -std=c++17 -fopenmp -I"$D/usr/include" main.cpp -l:libembree4.so.4 -o "$D/day"
cd "$D"
./day "$@"
