#!/usr/bin/env bash
set -eu
python -B review/verify_lines.py
python -B review/decode.py
bash review/samples.sh
