#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/../.."
: "${D:?Set D to the kitchen bake directory}"
python lib/v09/verify.py
python lib/cinema/verify.py
python skills/cinematic/gate.py lab/kitchen art
python - "$D" <<'PY'
from hashlib import sha256
from pathlib import Path
import json,sys
pin=json.loads(Path('lab/kitchen/review/render.json').read_text())
for key,sha in [('tracer.h',pin['tracer']),('3/volume.bin',pin['sets']['kitchen']['volume.bin'])]:
    if sha256((Path(sys.argv[1])/key).read_bytes()).hexdigest()!=sha:
        sys.exit('Unexpected kitchen input: '+key)
PY
g++ -w -std=c++17 -O3 -fopenmp -I"$D" -Ilib/cinema -Ilab/daylight lab/longtake/probe.cpp -l:libembree4.so.4 -o "${1:-./probe}"
