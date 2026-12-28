#!/bin/bash
set -eu
ffmpeg -v error -y -i silent.mp4 -i mix.wav -c:v copy -c:a aac -b:a 192k -movflags +faststart -metadata title='最后一格 · 普通话配音版' -metadata comment='AI 情景短剧，普通话合成对白，动作示意。' socket-voice.mp4
ffmpeg -v error -y -i socket-voice.mp4 -vn -c:a copy dialogue.m4a
ffprobe -v error -show_entries stream=duration,nb_frames,codec_name socket-voice.mp4
ffmpeg -v error -y -xerror -i socket-voice.mp4 -vf "fps=1,scale=135:240,tile=8x4" -frames:v 1 -q:v 2 review.jpg
ffmpeg -hide_banner -xerror -i socket-voice.mp4 -af ebur128=peak=true -f null - 2>&1|tail -15
