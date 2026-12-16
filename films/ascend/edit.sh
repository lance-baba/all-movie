set -eo pipefail
mkdir -p "$D/site"
for n in {0..4};do echo "file 'part$n.mp4'";done > "$D/list"
ffmpeg -v error -f concat -safe 0 -i "$D/list" -pix_fmt rgb24 -f rawvideo - | python films/ascend/edit.py | ffmpeg -y -v error -f rawvideo -pix_fmt rgb24 -s 960x480 -r 24 -i - -i "$D/score.wav" -c:v libx264 -crf 18 -maxrate 3570k -bufsize 6000k -preset fast -threads 4 -pix_fmt yuv420p -profile:v high -level 3.1 -g 48 -force_key_frames 30,60 -c:a aac -ar 48000 -b:a 160k -movflags +faststart "$D/site/ascend.mp4"
cd "$D/site"
for i in 0 1 2;do
 sec=30;if [ "$i" = 2 ];then sec=28;fi
 ffmpeg -v error -y -ss $((i*30)) -i ascend.mp4 -ss $((i*30)) -i ../score.wav -map 0:v -map 1:a -t "$sec" -frames:v $((sec*24)) -c:v copy -c:a aac -ar 48000 -b:a 160k -movflags +faststart "p$i.mp4"
done
ffmpeg -v error -y -ss 38.64 -i ascend.mp4 -frames:v 1 -q:v 2 cover.jpg
ffmpeg -v error -y -i ascend.mp4 -vf "fps=1,scale=240:120,tile=4x6" -q:v 2 ../all%d.jpg
ffmpeg -v error -y -i ascend.mp4 -vf "select='between(n,1948,1971)',scale=216:108,tile=4x6" -frames:v 1 -q:v 2 ../pull.jpg
