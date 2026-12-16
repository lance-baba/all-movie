#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
: "${D:?Set D to a fresh cache outside the repository}"
export D="$(realpath -m "$D")" OMP_NUM_THREADS="${OMP_NUM_THREADS:-4}"
mkdir -p "$D" review views
python ../../skills/cinematic/gate.py . setup
python shoot.py
python extra.py
python vertical/test.py
python vertical/thumbs.py
python pack.py
python ../../skills/cinematic/gate.py . stills
sha256sum -c SHA256SUMS
