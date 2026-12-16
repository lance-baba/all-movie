set -euo pipefail
d=films/skyroad
: "${D:?Set an output directory}"
mkdir -p "$D"
g++ -DRIDGE -DLOOM -DCHIFFON -DBREEZE -DSERENE -DJADE_WIND -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -I"$d" -Ilab/daylight -Ilib/v10/vendor "$d/jade-profile.cpp" -l:libembree4.so.4 -o "$D/jade-profile"
w=${W:-1280}
for v in 0 1;do
 "$D/jade-profile" "$v" "$w" "${S:-4}" 2>"$D/log$v" | ffmpeg -v error -y -f rawvideo -s "${w}x$((w/2))" -pix_fmt rgb24 -i - -vf 'crop=ih:ih' -start_number 1 "$D/v$v-%d.png"
done
for i in 1 2 3 4;do
 ffmpeg -v error -y -i "$D/v0-$i.png" -i "$D/v1-$i.png" -filter_complex hstack -q:v 1 -frames:v 1 "$D/pair$i.jpg"
done
g++ -DJADE_PROFILE -DPROFILE_STILLS -DRIDGE -DLOOM -DCHIFFON -DBREEZE -DSERENE -DJADE_WIND -O3 -march=native -ffast-math -fopenmp -std=c++17 -Wno-narrowing -I"$d" -Ilab/daylight -Ilib/v10/vendor "$d/jade-leap.cpp" -l:libembree4.so.4 -o "$D/medium"
"$D/medium" 1600 4 1 2>"$D/medium.log" | ffmpeg -v error -y -f rawvideo -s 1600x800 -pix_fmt rgb24 -i - -vf 'tile=1x3' -frames:v 1 -q:v 1 "$D/medium.jpg"
ffmpeg -v error -y -i "$D/pair%d.jpg" -vf 'tile=1x4' -q:v 1 -frames:v 1 "$D/compare.jpg"
