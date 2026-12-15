set -eu
mkdir -p "$D"
python films/welcome/print.py "$D"
g++ -std=c++17 -O3 -ffast-math -march=native -Wno-narrowing -fopenmp -Ilib/v10/vendor -Ilab/daylight films/welcome/story.cpp -l:libembree4.so.4 -o "$D/lens"
