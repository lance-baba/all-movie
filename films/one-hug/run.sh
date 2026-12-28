set -eu
mkdir -p "$D/stage" "$D/frames"
python sound.py
bash compile.sh
python shoot.py 31 37 44 50 55 59 64 88 94 99 103 107 109
