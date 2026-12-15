set -eu
g++ -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -Ilab/daylight -Ilib/v10/vendor films/riverflight/flight.cpp -l:libembree4.so.4 -o "$D/fly"
