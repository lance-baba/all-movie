#!/bin/bash
set -eu
export D=${D:-/tmp/d9}
mkdir -p "$D"/{single,rgb,site}
g++ -O3 -march=native -ffast-math -std=c++17 -fopenmp -I"$D" resolve.cpp -l:libembree4.so.4 -o "$D/resolve"
