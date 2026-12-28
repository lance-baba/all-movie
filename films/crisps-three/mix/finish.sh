#!/usr/bin/env bash
set -euo pipefail
input=(-i "$B/full.mp4")
if [[ -n "${PLAYLIST:-}" ]]; then input=(-f concat -safe 0 -i "$PLAYLIST"); fi
ffmpeg -v error -y "${input[@]}" -i "$B/mix.wav" -i mix/chapters.txt \
  -map 0:v:0 -map 1:a:0 -map_metadata 2 -map_chapters 2 -metadata:s:a:0 language=zho \
  -c:v copy -c:a aac -af volume=-0.85dB -b:a 128k -ar 48000 -movflags +faststart film.mp4
