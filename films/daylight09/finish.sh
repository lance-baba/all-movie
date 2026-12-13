#!/bin/bash
set -eu
export D=${D:-/tmp/d9}
python ../../skills/cinematic/gate.py . plan
sha256sum -c review/post.sha256
cp index.html "$D/site"
if [[ ${1:-} != --join ]];then
 for i in 0 1 2;do bash encode.sh "$i";done
fi
printf "file 'site/loop%s.mp4'\n" 0 1 2 >"$D/edit.txt"
ffmpeg -loglevel error -y -f concat -safe 1 -i "$D/edit.txt" -c copy -movflags +faststart "$D/site/daylight.mp4"
python audit.py
(cd "$D/site";sha256sum *) >SHA256SUMS
