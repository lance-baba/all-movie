#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
: "${D:?use a fresh output folder}"
export D="$(realpath -m "$D")" OMP_NUM_THREADS=4
unset EMPTY_ROOM BOND VERTICAL ALTERNATE
root="$PWD"
mkdir -p review "$D/3"
python ../../skills/cinematic/gate.py . setup
if [ "${1:-}" = test ]; then
 python ../../lib/cinema/build.py
 (cd "$D/3"; ../lens 3; node "$OLDPWD/../../lib/cinema/bake.mjs"; BOND=1 ../lens 3 1024 2 test.ppm 0)
else
 python shoot.py
 (cd "$D/3"; BOND=1 ../lens 3 2560 4 embrace.ppm 0)
 (cd "$D/5"; VERTICAL=1 ../lens 5 2560 2 vertical.ppm 0)
 python pack.py
 sha256sum -c SHA256SUMS
 python ../../skills/cinematic/gate.py . stills
 python ../../skills/motion-comedy/contact.py . "$D" contact-probe.json
 python ../../skills/motion-comedy/pair.py . bond.jpg grip.jpg phone.jpg
fi
