set -eu
mkdir -p "$B/stage" "$B/frames"
python sound.py
bash compile.sh
python shoot.py 0 2 5 8 10 12 15 17 18 23 29 31 103 235 257 269 287 310
