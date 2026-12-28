set -eu
: "${D:?set build folder}"
mkdir -p "$D" views review
python lock.py
python ../../skills/cinematic/gate.py . setup
python -u shoot.py "$@"
