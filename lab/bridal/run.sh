#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
: "${D:?use a fresh output folder}"
export D="$(realpath -m "$D")" OMP_NUM_THREADS=4
unset EMPTY_ROOM DETAIL VERTICAL
root="$PWD"
mkdir -p review "$D/3"
python ../../skills/cinematic/gate.py . setup
if [ "${1:-}" = test ]; then
 python ../../lib/cinema/build.py
 (cd "$D/3"; ../lens 3; node "$OLDPWD/../../lib/cinema/bake.mjs"; ../lens 3 900 2 test.ppm 0)
else
 python shoot.py
 (cd "$D/3"; DETAIL=1 ../lens 3 1440 3 detail.ppm 0)
 (cd "$D/5"; VERTICAL=1 ../lens 5 2560 3 vertical.ppm 0)
 mkdir -p "$D/empty"
 (cd "$D/empty"; export EMPTY_ROOM=1; ../lens 3; node "$root/../../lib/cinema/bake.mjs"; ../lens 3 1440 3 empty.ppm 0)
 python pack.py
 sha256sum -c SHA256SUMS
 python ../../skills/cinematic/gate.py . stills
fi
