set -eo pipefail
mkdir -p "$D/site"
python sound.py
cd "$D"
ffmpeg -v error -y -i A.mp4 -i mix.wav -vf "subtitles=sub.srt:force_style='Fontname=Noto Sans CJK SC,Fontsize=13,Outline=1,MarginV=26,Bold=1'" -pix_fmt yuv420p -c:v libx264 -crf 18 -g 24 -c:a aac -b:a 96k -movflags faststart site/story.mp4
