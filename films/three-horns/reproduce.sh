#!/bin/bash
# One-shot candidate build. The original 49 spp PPMs are supplied only to the checker.
set -eu
export OMP_NUM_THREADS=4 OPENBLAS_NUM_THREADS=1 PYTHONDONTWRITEBYTECODE=1
unset METER DIRECT HYBRID GRID49
: "${MOTION:?ignition motion cache}" "${KIT:?haiyan cold kit}" "${TAKE:?cold executable}" "${GOLD:?haiyan original PPM directory}"
d=$(mktemp -d)
echo "$d"
cd "$(dirname "$0")"
python build.py "$MOTION" "$d/bin"
python refine.py "$d/bin"
for i in 0 1 2 3; do python car.py "$d" "$i"; done
python ship.py "$d" "$KIT" "$TAKE" "$GOLD"
python cut.py "$d"
python verify.py "$d"
