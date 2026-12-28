set -eu
g++ -std=c++17 -O3 -ffast-math -march=native -fopenmp -w -I"$B" -I. -I"$D" -I../tile-motion -I../../lib/cinema -I../../lab/daylight review/route.cpp -l:libembree4.so.4 -o "$B/route"
(cd "$B"; ./route) > review/route.csv
