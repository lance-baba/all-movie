#!/bin/sh
set -eu
ffmpeg -v error -y -i "$1/part0.mp4" -i "$1/music.wav" -c:v copy -c:a aac -b:a 128k -af volume=-2dB -ar 48000 -movflags +faststart -metadata title="二十天后见  /  小贡嘎" -metadata comment="取材自神秘园对松客失踪事件的讲述。AI 情景重构，非现场影像。地形数据 © Mapzen contributors。" "$1/twenty.mp4"
