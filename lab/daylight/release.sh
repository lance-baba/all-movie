#!/bin/bash
# Frozen stills and isolated feature switches. Never writes to the network.
set -eu
export D=${D:-/tmp/lc9}
python ../../skills/cinematic/gate.py . plan
mkdir -p "$D/site" review
bash render.sh 0 2400 7 facade.ppm
for id in 0 1 2;do
  name=(facade lake corner)
  key=${name[$id]}
  if ((id>0));then (cd "$D"; ./day "$id" 2400 7 "$key.ppm");fi
  convert "$D/$key.ppm" -sampling-factor 4:4:4 -quality 95 "$D/site/$key.jpg"
  convert "$D/$key.ppm" -resize 1200 -quality 89 "$D/site/$key.webp"
  for fx in 0 1 2;do
    (cd "$D"; ./day "$id" 800 4 "$id-$fx.ppm" "$fx")
  done
done
cp index.html "$D/site/"
(cd "$D/site";sha256sum *) >SHA256SUMS
python audit.py
