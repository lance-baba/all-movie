#!/usr/bin/env bash
set -eu
python -B review/verify_lines.py
bash mix/finish.sh
python -B review/decode.py
python -B review/samples.py
python -B review/sound_check.py
