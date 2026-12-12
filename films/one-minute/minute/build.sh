set -eu
cd "$(dirname "$0")"
mkdir -p ../dist/frames
if [ -n "$(ls -A ../dist/frames)" ]; then echo "Archive dist/frames before rebuilding"; exit 1; fi
python score.py
python finish.py text
python render.py &
pid=$!
python props.py
wait "$pid"
python cut.py
python finish.py
