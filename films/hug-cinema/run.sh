#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
: "${D:?choose a fresh cache directory}"
export D="$(realpath -m "$D")" OMP_NUM_THREADS=4
mkdir -p "$D"/{stage,frames} review
root="$PWD"
python ../../skills/cinematic/gate.py . plan
# Build the approved emitter and tracer. The old head is not used by the film.
(cd ../../lab/embrace; python ../../lib/cinema/build.py)
(cd ../hug-motion; python sound.py)
python - <<'PY'
import json,numpy as np,os
np.array(json.load(open('../hug-motion/mouth.json')),'<f4').tofile(os.environ['D']+'/speech')
PY
bash compile.sh
(cd "$D/stage"; ../movie; node "$root/../../lib/cinema/bake.mjs")
python shoot.py
python finish.py
bash encode.sh
bash bonus.sh
python review.py
python ../../skills/cinematic/gate.py . preview
