set -eu
mkdir -p "$D/site"
cp post/site/index.html "$D/site/"
cd "$D"
for i in $(seq 0 11);do echo "file 'take$i.mp4'";done > join.txt
ffmpeg -v error -xerror -y -f concat -safe 0 -i join.txt -i adr/sound.wav -map 0:v -map 1:a -t 45 -c:v copy -c:a aac -b:a 192k -movflags +faststart site/twice.mp4
ffmpeg -v error -y -ss 0.583 -i site/twice.mp4 -frames:v 1 -vf scale=1120:560 -q:v 2 site/poster.jpg
ffmpeg -v error -xerror -y -i site/twice.mp4 -i adr/sound.wav -map 0:v -map 1:a -t 45 -vf scale=960:480:flags=lanczos -c:v libx264 -crf 20 -g 48 -preset fast -threads 3 -profile:v main -pix_fmt yuv420p -c:a aac -b:a 128k -movflags +faststart site/lite.mp4
python - <<'PY'
import json
from pathlib import Path
def clock(t):
 n=round(t*1000)
 return '00:00:%02d.%03d'%(n//1000,n%1000)
cues=[(a,max(b+.13,a+.81),text) for a,b,sid,text in json.load(open('adr/lines.json'))]
for t in [.25,1.125,2.125,18.25,19.125,20.125,37.125,39]:cues.append((t,t+.61,'〔咚〕'))
cues.extend([(14.97,16.56,'〔机器停转〕'),(43.23,44.42,'〔脚步声靠近〕')])
Path('site/zh.vtt').write_text('WEBVTT\n\n'+''.join(f'{clock(a)} --> {clock(b)}\n{s}\n\n' for a,b,s in sorted(cues)).rstrip()+'\n')
PY
ls -lh site/
