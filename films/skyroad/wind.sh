#!/bin/bash
# Six-second internal control shot and sole audit. Run from repository root.
set -euo pipefail
: "${D:?Use a fresh temporary directory}"
d=films/skyroad
mkdir -p "$D"
for variant in old wind; do
 flags=()
 if [ "$variant" = wind ]; then flags=(-DJADE_WIND); fi
 g++ "${flags[@]}" -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -I"$d" -Ilab/daylight -Ilib/v10/vendor "$d/wind-check.cpp" -l:libembree4.so.4 -o "$D/sole-$variant"
 "$D/sole-$variant" > "$D/$variant.csv"
done
python "$d/wind-check.py"
WIND=1 bash "$d/leap.sh"
