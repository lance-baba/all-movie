set -euo pipefail
d=films/skyroad
: "${D:?Set D to an empty temporary directory}"
export HM_FACE="$D/head.bin"
bash "$d/hm/build.sh"
bash "$d/testlook.sh"
for age in 0 1; do
 export HM_AGE=$age
 for light in 0 1 2; do
  "$D/mh" "$light" | ffmpeg -v error -y -f rawvideo -s 800x400 -pix_fmt rgb24 -i - -vf 'crop=330:400,tile=3x1' -q:v 1 -frames:v 1 "$D/age$age-light$light.jpg"
 done
 HM_TRACE="$D/$age.bin" "$D/mh" 3 0 72 | ffmpeg -v error -y -f rawvideo -s 800x400 -pix_fmt rgb24 -r 24 -i - -c:v libx264 -crf 14 -pix_fmt yuv420p "$D/person$age.mp4"
 ffmpeg -v error -y -i "$D/person$age.mp4" -vf "select='not(mod(n,6))+eq(n,29)',crop=400:400,scale=200:200,tile=5x3" -frames:v 1 -q:v 1 "$D/motion$age.jpg"
done
python "$d/hm/audit.py"
