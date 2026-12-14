#!/usr/bin/env bash
# Run inside lab/ignition, after the temporal experiment check.
set -euo pipefail
D=${MOTION:?absolute motion directory required}
python shoot.py check
python sound.py "$D/mix.wav"
for n in {0..6};do echo "file '$D/takes/$n.mp4'";done > "$D/edl.txt"
ffmpeg -loglevel error -y -f concat -safe 0 -i "$D/edl.txt" -i "$D/mix.wav" \
 -vf "scale=1280:640:flags=lanczos,unsharp=5:5:0.32:3:3:0,setsar=1" -c:v libx264 -crf 16 -preset medium -g 48 -pix_fmt yuv420p -profile:v high -level 4.0 -threads 4 -af volume=-1.2dB -c:a aac -b:a 160k -movflags +faststart -metadata title="雨停之前" delivery/rain.mp4
ffmpeg -loglevel error -y -ss 1.75 -i delivery/rain.mp4 -frames:v 1 -q:v 2 delivery/still.jpg
ffmpeg -v error -y -f concat -safe 0 -i "$D/edl.txt" -i delivery/rain.mp4 -map 0:v:0 -map 1:a:0 -c:a copy -vf setsar=1 -c:v libx264 -preset medium -threads 4 -crf 20 -maxrate 2600k -bufsize 4000k -profile:v high -pix_fmt yuv420p -g 48 -movflags +faststart delivery/mobile.mp4
