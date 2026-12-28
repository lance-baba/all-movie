set -eu
: "${D:?use a fresh build directory}"
unset EXTRA
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-4}
mkdir -p "$D" views review
python lock.py
python ../../skills/cinematic/gate.py . setup
python shoot.py
python gallery.py
python pack.py
sha256sum --check SHA256SUMS
python ../../skills/cinematic/gate.py . stills
