#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
: "${D:?use a fresh cache}"
export D="$(realpath -m "$D")" OMP_NUM_THREADS=4
mkdir -p "$D"/{stage,frames} review
root="$PWD"
python ../../skills/cinematic/gate.py . plan
(cd ../../lab/embrace; python ../../lib/cinema/build.py)
if test -f lips.py;then python lips.py;else truncate -s 2496 "$D/speech";fi
bash compile.sh
(cd "$D/stage"; ../movie; node "$root/../../lib/cinema/bake.mjs")
python shoot.py
python finish.py
python sound.py
bash encode.sh
python review.py
python ../../skills/cinematic/gate.py . preview
