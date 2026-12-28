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
if [ "${1:-}" = "test" ]; then
  python shoot.py 2 0 17 27 46 70 96 100 110 114 124 134 147 188 194 207
  python shoot.py 3 249 261
  exit 0
fi
python shoot.py 2 $(seq 0 236)
python shoot.py 3 $(seq 237 263)
python encode.py
python check.py
python playback.py
python - <<'PY'
import zipfile
with zipfile.ZipFile('hand-in-hand.zip','w',zipfile.ZIP_STORED) as z:
 z.write('film.mp4','hand-in-hand.mp4')
 z.write('cover.jpg')
PY
bash seal.sh
