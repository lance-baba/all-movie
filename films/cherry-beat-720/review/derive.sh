#!/bin/bash
set -eu
python review/evidence.py
ffmpeg -v error -y -i film.mp4 -vf scale=360:640:flags=lanczos -c:v libx264 -crf 20 -preset fast -g 48 -c:a copy -movflags +faststart phone.mp4
python review/streams.py
python review/sequence.py
python review/mixmatch.py
python review/closeups.py
python review/hold.py
python review/timestamps.py
