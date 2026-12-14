#!/bin/bash
set -eu
D="$(realpath "$1")"
cd "$(dirname "$0")/../../../lab/haiyan-motion"
g++ -w -O3 -std=c++17 -ffast-math -march=native -fopenmp -I. -I"$D" -I../../lib/cinema -I../daylight ../../films/ferry/pilot/contact.cpp -l:libembree4.so.4 -o "$D/contact"
for n in $(seq 0 71);do "$D/contact" "$n";done
