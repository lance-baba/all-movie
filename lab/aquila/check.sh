#!/bin/bash
set -eu
cd "$(dirname "$0")"/../..
r=lab/aquila/run
$r build
for v in 0 1 2 3 4 5;do
 $r $v 0 384 4 a$v
 $r $v 1 384 12 b$v
done
for l in a b;do ffmpeg -y -v error -i "$D/$l%d.jpg" -vf tile=2x3 -frames:v 1 -q:v 2 "$D/$l.jpg";done
for v in 0 1 5;do $r $v 2 1280 24 rgb$v;done
