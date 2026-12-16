set -eu
ffmpeg -y -v error -ss 5 -t 4 -i "${1:?Provide the second take MP4}" -ss 5 -t 4 -i "$D/take.mp4" -filter_complex "[0:v]crop=640:320:80:68[top];[1:v]crop=640:320:80:68[bottom];[top][bottom]vstack,drawbox=x=0:y=319:w=640:h=2:color=black:t=fill" -an -c:v libx264 -crf 15 -profile:v main -level 3.1 -pix_fmt yuv420p -movflags +faststart "$D/compare.mp4"
ffprobe -v error -show_entries stream=width,height,duration,nb_frames -of compact "$D/compare.mp4"
ffmpeg -v error -y -ss 1.45 -i "$D/compare.mp4" -frames:v 1 -q:v 1 "$D/both.jpg"
