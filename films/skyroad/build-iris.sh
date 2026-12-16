set -e
g++ -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -Ilab/daylight -Ilib/v10/vendor films/skyroad/iris-check.cpp -l:libembree4.so.4 -o "$D/iris-check.tmp"
mv "$D/iris-check.tmp" "$D/iris-check"
