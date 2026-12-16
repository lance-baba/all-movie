set -e
g++ -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -Ilab/daylight -Ilib/v10/vendor films/skyroad/probe.cpp -l:libembree4.so.4 -o "$D/probe.tmp"
mv "$D/probe.tmp" "$D/probe"
