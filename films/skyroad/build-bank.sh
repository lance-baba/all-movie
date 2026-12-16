set -e
g++ -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -Ilab/daylight -Ilib/v10/vendor films/skyroad/bank.cpp -l:libembree4.so.4 -o "$D/bank.tmp"
mv "$D/bank.tmp" "$D/bank"
