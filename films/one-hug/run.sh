set -eu
mkdir -p "$D/stage" "$D/frames"
python sound.py
bash compile.sh
python shoot.py 6 51 94 112 135 157 180 218 227 235 249 258
