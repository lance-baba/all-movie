#!/usr/bin/env bash
set -eu
input=(-i "$B/encoded.mp4")
if test -s "$B/sections.ffconcat"; then
  input=(-f concat -safe 0 -i "$B/sections.ffconcat")
else
  bash mix/encode.sh "$B/encoded.mp4" -i "$B/picture.mp4"
fi
ffmpeg -loglevel error -y "${input[@]}" -i "$B/mix.wav" -i mix/chapters.txt \
  -map 0:v:0 -map 1:a:0 -map_metadata 2 -map_chapters 2 -metadata:s:a:0 language=zho \
  -c:v copy -c:a aac -af volume=-0.75dB -b:a 128k -ar 48000 -movflags +faststart film.mp4
