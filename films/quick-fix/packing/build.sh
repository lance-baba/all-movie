#!/bin/bash
set -eu
mkdir -p frames
if [ ! -f base.bin ]; then blender -b -t 4 -P export.py; fi
g++ -O3 -ffast-math -fopenmp -fPIC -shared light.cpp -o light.so
export OMP_NUM_THREADS=4
python animate.py $(seq 0 2 82) 84 $(seq 96 2 114) $(seq 115 139)
