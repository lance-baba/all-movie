set -eu
: "${D:?set D to a fresh, absolute, temporary path}"
mkdir -p "$D"/2
python lock.py
python ../../skills/cinematic/gate.py . setup
python ../../lib/cinema/build.py
root=$PWD
cd "$D"/2
../lens 2
node "$root/../../lib/cinema/bake.mjs"
for i in "$@"; do
 case "$i" in 4|5|6|9|12) W=360;; *) W=860;; esac
 ../lens 2 "$W" 2 t$i.ppm 0 "$i"
done
