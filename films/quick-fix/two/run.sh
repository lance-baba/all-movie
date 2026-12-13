#!/bin/bash
set -eu
bash draw.sh
python sound.py music.wav
python cut.py
python board.py
python review.py
sh gif.sh
