#!/bin/bash
# May run concurrently with shoot.sh. Do not carry history across cuts.
set -eu
export D=${D:-/tmp/d9} OMP_NUM_THREADS=${OMP_NUM_THREADS:-4}
python ../../skills/cinematic/gate.py . plan
bash compile.sh
sha256sum resolve.cpp compile.sh pass.sh >review/post.sha256
cd "$D"
mkdir -p alt
for scene in ${SCENES:-0 1 2};do
  last=$(printf "raw/%03d.bin" "$((120*scene+119))")
  until test "$(stat -c%s "$last" 2>/dev/null || true)" = 6553600;do sleep 2;done
  ./resolve "$scene" 0 119 raw rgb
  ./resolve "$scene" 25 37 raw single raw
  if (( scene != 2 ));then
    ./shoot "$scene" 31 31 1280 2 alt 1
    ./resolve "$scene" 31 31 alt alt raw
    mv "alt/$(printf %03d $((scene*120+31))).ppm" "alt/$((scene*120+31))-r.ppm"
  fi
  if (( scene != 0 ));then
    ./shoot "$scene" 31 31 1280 2 alt 4
    ./resolve "$scene" 31 31 alt alt raw
    mv "alt/$(printf %03d $((scene*120+31))).ppm" "alt/$((scene*120+31))-w.ppm"
  fi
  echo "finished $scene"
done
