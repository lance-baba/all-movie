#!/usr/bin/env bash
# Usage: bash validate.sh /path/to/key-echo-assets /path/to/new-test-dir
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
assets=$(realpath "${1:?pass original render assets}")
out=$(realpath -m "${2:?choose a NEW comparison folder}")
mkdir "$out"
export OMP_NUM_THREADS=4
cd "$here/../../films/key-echo-720"
python "$here/build.py" "$assets" "$out/fast"
g++ -std=c++17 -O3 -ffast-math -march=native -fopenmp -w -I"$assets" -I../../lib/cinema -I../../lab/daylight main.cpp -l:libembree4.so.4 -o "$out/baseline"
for test in reference trial; do
 mkdir -p "$out/$test/3" "$out/$test/frames"
 ln -s "$assets/letters" "$assets/speech" "$out/$test/"
 ln -s "$assets/3/volume.bin" "$out/$test/3/"
done
cd "$out/reference/3"
time "$out/baseline" {0..359} 2>"$out/original.log"
cd "$out/trial/3"
time "$out/fast/cached" {0..359} 2>"$out/cached.log"
python "$here/compare.py" "$out/reference/frames" "$out/trial/frames" "$out/report.json"
