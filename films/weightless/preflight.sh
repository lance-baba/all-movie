#!/bin/bash
set -eu
: "${D:?Specify the rebuilt scene cache directory}"
cd "$(dirname "$0")/../.."
g++ -w -O3 -march=native -std=c++17 -ffast-math -fopenmp -I"$D" -Ilib/cinema -Ilab/daylight -Ilib/v10/vendor films/weightless/preflight.cpp -l:libembree4.so.4 -o "$D/preflight"
for region in 1 2 3 4 5; do "$D/preflight" "$region" || result=1; done
exit "${result:-0}"
