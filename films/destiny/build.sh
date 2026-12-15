set -eu
cp films/destiny/cuts.txt "$D"
g++ -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -Ilab/daylight -Ilib/v10/vendor films/destiny/film.cpp -l:libembree4.so.4 -o "$D/film"
