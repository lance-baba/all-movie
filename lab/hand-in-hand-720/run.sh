#!/usr/bin/env bash
# Use an isolated, freshly unpacked source tree. D is a new absolute scratch path.
set -euo pipefail
: "${D:?new absolute temporary directory required}"
export D B="$D/build" OMP_NUM_THREADS="${OMP_NUM_THREADS:-4}" TAKE=1
mkdir -p "$D/2" "$B"
cd "$(dirname "$0")"
p="$PWD"
python ../../lib/cinema/verify.py
python ../../skills/cinematic/gate.py ../courtyard art
python ../../skills/cinematic/gate.py . plan
(cd ../courtyard && python ../../lib/cinema/build.py)
(cd "$D/2" && ../lens 2 && node "$p/../../lib/cinema/bake.mjs")
python sound.py
python shoot.py build
if [ "${1:-}" = test ]; then
 python shoot.py 720 2 34 89 130 139 185 190 196 215 220 226 238 245 251 263 301 363 370 380 391 498 516
 exit 0
fi
python shoot.py 720
python encode.py
python check.py
python pack.py
python playback.py
bash seal.sh
