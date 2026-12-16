#!/bin/bash
# Local diagnostics only. Keep masters, evidence and temporary stills separate.
set -euo pipefail
: "${D:?set a temporary output directory}"
d=films/skyroad
mkdir -p "$D"
bash "$d/build.sh"
for entry in "0 0 run" "0 444 lift" "4 574 court";do
 read -r id start tag <<< "$entry"
 "$D/asc" "$id" 960 4 1 "$start" "$((start+36))" |
 ffmpeg -v error -y -f rawvideo -s 960x480 -pix_fmt rgb24 -r 24 -i - -c:v libx264 -crf 14 -pix_fmt yuv420p "$D/$tag.mp4"
 ffmpeg -v error -y -i "$D/$tag.mp4" -vf "select='not(mod(n,3))',scale=272:136,tile=3x4" -frames:v 1 -q:v 2 "$D/$tag.jpg"
 ffmpeg -v error -xerror -i "$D/$tag.mp4" -f framemd5 - > "$D/$tag.md5"
 test "$(grep -c '^0,' "$D/$tag.md5")" = 36
 test "$(grep '^0,' "$D/$tag.md5"|cut -d, -f6|sort -u|wc -l)" = 36
done
