set -eu
python mix.py
python film.py check
python film.py
ffmpeg -v error -y -i balloon.mp4 -vf scale=360:640 -c:v libx264 -profile:v main -level 3.0 -crf 24 -maxrate 500k -bufsize 680k -pix_fmt yuv420p -g 48 -c:a aac -ac 1 -b:a 64k -movflags +faststart mobile.mp4
for f in balloon.mp4 mobile.mp4; do
 ffprobe -v error -show_entries stream=codec_name,nb_frames,duration "$f"
 ffmpeg -v error -xerror -i "$f" -f null -
done
