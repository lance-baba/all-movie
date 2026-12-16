set -eo pipefail
mkdir -p "$D/site"
for n in {0..4};do
 if [[ "${PIPELINE:-0}" == 1 ]];then
  until ffprobe -v quiet "$D/part$n.mp4" >/dev/null;do sleep 3;done
 fi
 ffmpeg -v error -threads 2 -i "$D/part$n.mp4" -pix_fmt rgb24 -f rawvideo -
done | python films/skyroad/edit.py | ffmpeg -y -v error -f rawvideo -pix_fmt rgb24 -s 1280x640 -r 24 -i - -i "$D/score.wav" -c:v libx264 -crf 18 -maxrate 7400k -bufsize 13300k -preset fast -threads 4 -pix_fmt yuv420p -profile:v high -level 3.1 -g 48 -force_key_frames 30,60,90 -c:a aac -ar 48000 -b:a 160k -movflags +faststart "$D/site/skyroad.mp4"
cd "$D/site"
for i in 0 1 2 3;do
 sec=30;if [ "$i" = 3 ];then sec=12;fi
 ffmpeg -v error -y -ss $((i*30)) -i skyroad.mp4 -ss $((i*30)) -i ../score.wav -map 0:v -map 1:a -t "$sec" -frames:v $((sec*24)) -c:v copy -c:a aac -ar 48000 -b:a 160k -movflags +faststart "p$i.mp4"
done
ffmpeg -v error -y -ss 99.95 -i skyroad.mp4 -frames:v 1 -q:v 2 cover.jpg
ffmpeg -v error -y -i skyroad.mp4 -vf "fps=1,scale=240:120,tile=4x6" -q:v 2 ../all%d.jpg
ffmpeg -v error -y -i skyroad.mp4 -vf "select='between(n,1608,1631)',scale=216:108,tile=4x6" -frames:v 1 -q:v 2 ../pull.jpg
