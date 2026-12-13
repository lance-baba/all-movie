#!/bin/bash
set -eu
export D=${D:-/tmp/d9} OMP_NUM_THREADS=${OMP_NUM_THREADS:-4}
mkdir -p "$D/raw" "$D/site" review
python ../../skills/cinematic/gate.py . plan
python build.py
cd "$D"
for scene in 0 1 2;do
 ./shoot "$scene" 0 119 1280 2 raw 0
done
