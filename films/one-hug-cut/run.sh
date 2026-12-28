set -eu
mkdir -p "$B/stage" "$B/frames"
python sound.py
bash compile.sh
python shoot.py 63 70 74 76 78 83 84 88 93 99 104 111
