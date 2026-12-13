#!/bin/sh
set -eu
ffmpeg -v error -y -i part0.mp4 -i music.wav -c:v copy -c:a aac -b:a 192k -af volume=-0.8dB -ar 48000 -movflags +faststart -metadata title="先别费劲 01｜箱子终于合上了" -metadata comment="AI 情景喜剧，虚构演绎。静态叙事与原创三维动作演示。" packing.mp4
