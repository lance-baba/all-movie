#!/bin/bash
set -euo pipefail
: "${D:?fresh output directory}"
mkdir -p "$D"
d=films/skyroad
bash "$d/build-iris.sh"
"$D/iris-check"
bash "$d/testlook.sh"
for k in 3 4;do
 "$D/testlook" $k |ffmpeg -v error -y -f rawvideo -s 800x400 -pix_fmt rgb24 -r 24 -i - -c:v libx264 -crf 14 -pix_fmt yuv420p "$D/angle$k.mp4"
 ffmpeg -v error -y -i "$D/angle$k.mp4" -vf "select='not(mod(n,6))',crop=400:400,scale=200:200,tile=4x3" -frames:v 1 -q:v 1 "$D/frame$k.jpg"
done
bash "$d/study.sh"
python "$d/check-iris.py"
