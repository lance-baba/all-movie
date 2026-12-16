set -eo pipefail
d=films/skyroad
g++ ${JADE:+-DJADE} -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -I"$d" -Ilab/daylight -Ilib/v10/vendor "$d/testlook.cpp" -l:libembree4.so.4 -o "$D/testlook"
for i in 0 1 2;do "$D/testlook" "$i" |ffmpeg -v error -y -f rawvideo -s 800x400 -pix_fmt rgb24 -i - -vf 'crop=330:400,tile=3x1' -q:v 1 -frames:v 1 "$D/still$i.jpg";done
