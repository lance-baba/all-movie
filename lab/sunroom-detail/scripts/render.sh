set -eu
: "${D:?Set D to an absolute path to a fresh cache}"
mkdir -p "$D/3" review
python ../../skills/cinematic/gate.py . setup
python shoot.py
python pairs.py
bash scripts/finish.sh
