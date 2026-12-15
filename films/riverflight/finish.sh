set -eo pipefail
mkdir -p "$D/site"
cp films/riverflight/index.html "$D/site/"
cd "$D"
ffmpeg -v error -y -i base.mp4 -i music.wav -vf 'hqdn3d=0.85:0.7:1.7:1.3,fade=out:st=59.15:d=0.85,format=yuv420p' -c:v libx264 -threads 4 -preset fast -crf 18 -profile:v high -level 3.1 -maxrate 4100k -bufsize 6700k -g 48 -force_key_frames 30 -c:a aac -ar 48000 -b:a 160k -movflags +faststart site/flight.mp4
ffmpeg -v error -y -ss 26 -i site/flight.mp4 -frames:v 1 -q:v 2 site/cover.jpg
for tag in first last;do
 at=0
 if [ "$tag" = last ];then at=30;fi
 ffmpeg -v error -y -ss "$at" -i site/flight.mp4 -ss "$at" -i music.wav -map 0:v -map 1:a -frames:v 720 -t 30 -c:v copy -c:a aac -ar 48000 -b:a 160k -movflags +faststart "site/$tag.mp4"
done
