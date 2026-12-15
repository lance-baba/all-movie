#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
: "${D:?give a clean draft cache path}"
export D="$(realpath -m "$D")" OMP_NUM_THREADS=4
mkdir -p "$D"/{stage,frames} review
python ../../skills/cinematic/gate.py . plan
root="$PWD"
if test -n "${ROOM_CACHE:-}"; then
 cp "$ROOM_CACHE"/{letters,tracer.h} "$D/"
 cp "$ROOM_CACHE"/stage/{mesh.bin,volume.bin} "$D/stage/"
else
 (cd ../../lab/embrace && python ../../lib/cinema/build.py)
fi
truncate -s 2496 "$D/speech"
bash compile.sh
if test -z "${ROOM_CACHE:-}"; then
 (cd "$D/stage"; ../movie; node "$root/../../lib/cinema/bake.mjs")
fi
python shoot.py
python mix.py
python cut.py
python review.py
python ../../skills/cinematic/gate.py . preview
