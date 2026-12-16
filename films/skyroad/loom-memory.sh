set -eu
d=films/skyroad
g++ -DLOOM -DCHIFFON -DBREEZE -DSERENE -DJADE_WIND -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -I"$d" -Ilab/daylight -Ilib/v10/vendor "$d/loom-memory.cpp" -l:libembree4.so.4 -o "$D/memory"
"$D/memory" >"$D/memory.csv" 2>"$D/memory.log"
cat "$D/memory.csv"
