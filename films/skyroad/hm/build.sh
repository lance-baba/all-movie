set -euo pipefail
d=films/skyroad
python "$d/hm/bake.py"
g++ -DHM08 -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -I"$d" -Ilab/daylight -Ilib/v10/vendor "$d/testlook.cpp" -l:libembree4.so.4 -o "$D/mh"
