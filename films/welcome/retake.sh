# Partial retake when using the archived first pass. 12 fps, intra every second.
set -eo pipefail
cd "$D"
./lens 360 3 0 $(python -c 'print(*[(i+.5)/12 for i in range(72,87)])') 2>retake.log | ffmpeg -v error -y -f rawvideo -s 360x640 -pix_fmt rgb24 -framerate 12 -i - -vcodec libx264 -preset fast -g 12 -crf 15 -pix_fmt yuv420p patch.mp4
ffmpeg -v error -y -i old/A.mp4 -frames:v 72 -an -c copy -avoid_negative_ts disabled pre.mp4
ffmpeg -v error -y -ss 7.25 -i old/A.mp4 -c copy post.mp4
printf "file pre.mp4\nfile patch.mp4\nfile post.mp4\n" > list
ffmpeg -v error -y -f concat -safe 0 -i list -c copy -movflags faststart A.mp4
ffprobe -v error -select_streams v -show_entries stream=nb_frames,duration A.mp4
