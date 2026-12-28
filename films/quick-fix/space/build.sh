#!/bin/bash
set -eu
cd "$(dirname "$0")"
for k in socket meal; do
 python movie.py "$k" preview
 python sound.py "$k"
 python movie.py "$k"
done
python verify.py
bash compare.sh
