#!/usr/bin/env bash
set -eu
# Uninterrupted world and camera time. Replace an exact frame span if revoiced.
args=(-i "$B/picture.mp4")
if [[ ${1:-} == pickups ]];then
  args+=(-i "$B/retake.mp4")
  filter='[0:v]split=2[a][d];[a]trim=end_frame=5232,setpts=PTS-STARTPTS[p];[1:v]setpts=PTS-STARTPTS[m];[d]trim=start_frame=5664,setpts=PTS-STARTPTS[q];[p][m][q]concat=n=3:v=1:a=0,'
  snd=2
else
  filter='[0:v]'
  snd=1
fi
ffmpeg -v error -y "${args[@]}" -i "$B/mix.wav" -i mix/chapters.txt \
  -filter_complex "${filter}settb=1/12000,setpts=N*1000,hqdn3d=1.45:1.35:2:1.85,format=yuv420p[v]" \
  -map '[v]' -map "$snd:a" -map_metadata "$((snd+1))" -map_chapters "$((snd+1))" \
  -metadata:s:a:0 language=zho -c:v libx264 -threads 4 -preset veryfast -crf 21.5 -maxrate 2300k -bufsize 4600k \
  -r 12 -g 24 -af volume=-1.8dB -c:a aac -ar 48000 -b:a 112k -movflags +faststart film.mp4
