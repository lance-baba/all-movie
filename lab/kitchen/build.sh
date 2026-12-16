set -eu
python lock.py
python ../../skills/cinematic/gate.py . setup
python shoot.py
python gallery.py
python pack.py
python ../../skills/cinematic/gate.py . stills
