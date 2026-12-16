set -eo pipefail
d=films/skyroad
g++ -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -I"$d" -Ilab/daylight -Ilib/v10/vendor "$d/head.cpp" -l:libembree4.so.4 -o "$D/head"
"$D/head" "${2:-.1}" |ffmpeg -v error -y -f rawvideo -s 800x400 -pix_fmt rgb24 -i - -vf 'crop=330:400,tile=3x1' -q:v 1 -frames:v 1 "$D/$1.jpg"
