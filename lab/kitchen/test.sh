set -eu
python lock.py
python ../../skills/cinematic/gate.py . setup
python ../../lib/cinema/build.py
root=$PWD
mkdir -p "$D/3"
cd "$D/3"
../lens 3
node "$root/../../lib/cinema/bake.mjs"
for i in "$@"; do ../lens 3 960 2 t$i.ppm 0 "$i";done
