#!/bin/bash
# Top is the prior 24 fps screening encode. Match frames, not wall-clock seek.
set -euo pipefail
ffmpeg -v error -y -i "$1" -i "$2" -filter_complex "[0:v]trim=start_frame=182:end_frame=254,framestep=2,setpts=N/(12*TB),scale=640:360[top];[top][1:v]vstack=shortest=1,split[a][b];[a]fps=24[real];[b]setpts=2*PTS,fps=24[slow];[real][slow]concat=n=2:v=1:a=0[out]" -map '[out]' -an -c:v libx264 -crf 15 -pix_fmt yuv420p -movflags +faststart "$3"
