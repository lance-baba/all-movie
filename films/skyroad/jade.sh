set -euo pipefail
d=films/skyroad
: "${D:?Set D to a new temporary directory}"
export JADE=1
bash "$d/testlook.sh"
"$D/testlook" 3 0 72 | ffmpeg -v error -y -f rawvideo -s 800x400 -pix_fmt rgb24 -r 24 -i - -c:v libx264 -crf 14 -pix_fmt yuv420p "$D/jade.mp4"
ffmpeg -v error -y -i "$D/jade.mp4" -vf "select='not(mod(n,6))+eq(n,29)',crop=400:400,scale=240:240,tile=5x3" -frames:v 1 -q:v 1 "$D/motion.jpg"
ffmpeg -v error -xerror -i "$D/jade.mp4" -f framemd5 - > "$D/frames.txt"
test "$(grep -c '^0,' "$D/frames.txt")" = 72
python "$d/jade-check.py"
