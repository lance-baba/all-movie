#!/bin/bash
set -eu
python prepare.py
g++ -w -O3 -march=native -ffast-math -std=c++17 -fopenmp -I"$D" main.cpp -l:libembree4.so.4 -o "$D/film"
cd "$D"
./film
