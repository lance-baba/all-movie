set -eu
mkdir -p "$B/stage" "$B/frames"
python sound.py
bash compile.sh
python shoot.py 94 114 201 240 533
