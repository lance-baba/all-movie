set -eu
: "${D:?absolute build directory}"
mkdir -p "$D/frames" "$D/3" review
if [ ! -f "$D/3/volume.bin" ]; then
 (cd ../../lab/sunroom-detail && python ../../lib/cinema/build.py)
 root=$PWD
 (cd "$D/3"; ../lens 3; node "$root/../../lib/cinema/bake.mjs")
fi
python sound.py
bash compile.sh
python shoot.py
python encode.py
