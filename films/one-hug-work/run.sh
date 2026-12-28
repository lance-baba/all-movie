set -eu
mkdir -p "$B/stage" "$B/frames"
python sound.py
bash compile.sh
python shoot.py 74 90 186 194 202 209 222 227 231 233 235 236 239 247 250 253 258 262 267 272 275 279 290 300
