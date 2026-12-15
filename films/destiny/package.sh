set -eo pipefail
cp films/destiny/index.html "$D/site/"
cd "$D/site"
ffmpeg -v error -y -ss 21.62 -i ../hd.mp4 -frames:v 1 -q:v 2 cover.jpg
for n in {0..7};do
 ffmpeg -v error -y -ss $((24*n)) -i film.mp4 -ss $((24*n)) -i ../audio.wav -map 0:v -map 1:a -frames:v 576 -t 24 -c:v copy -c:a aac -b:a 128k -movflags +faststart part$n.mp4
done
