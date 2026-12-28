set -eu
python lock.py
python ../../skills/cinematic/gate.py . setup
python ../../lib/cinema/build.py
"$D"/lens 3 0 0 _ 0 99
