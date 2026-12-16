#!/bin/bash
# Local, unapproved research evidence. Never overwrite the master.
set -euo pipefail
: "${D:?set an unused temporary output directory}"
d=films/skyroad
mkdir -p "$D"
bash "$d/build-bank.sh"
"$D/bank"
if "$D/bank" 8;then echo "shoreline negative control failed" >&2;exit 1;fi
bash "$d/head.sh" portrait
"$D/head" 1.19|ffmpeg -y -v error -f rawvideo -s 800x400 -pix_fmt rgb24 -i - -vf 'crop=330:400,tile=3x1' -frames:v 1 -q:v 1 "$D/closed.jpg"
bash "$d/form.sh"
bash "$d/compile-probe.sh"
"$D/probe" 0
bash "$d/study.sh"
bash "$d/valley.sh"
python "$d/measure.py"
