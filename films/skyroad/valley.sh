#!/bin/bash
set -euo pipefail
"$D/asc" 0 960 4 1 522 558 |
 ffmpeg -v error -y -f rawvideo -s 960x480 -pix_fmt rgb24 -r 24 -i - -c:v libx264 -crf 14 -pix_fmt yuv420p "$D/valley.mp4"
ffmpeg -v error -xerror -y -i "$D/valley.mp4" -vf "select='not(mod(n,3))',scale=272:136,tile=3x4" -frames:v 1 -q:v 2 "$D/valley.jpg"
ffmpeg -v error -xerror -i "$D/valley.mp4" -f framemd5 - > "$D/valley.md5"
test "$(grep -c '^0,' "$D/valley.md5")" = 36
test "$(grep '^0,' "$D/valley.md5"|cut -d, -f6|sort -u|wc -l)" = 36
