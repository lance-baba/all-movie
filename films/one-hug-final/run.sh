set -eu
mkdir -p "$B/stage" "$B/frames"
python sound.py
bash compile.sh
python shoot.py 3 151 207 247 248 491 510 543 589
