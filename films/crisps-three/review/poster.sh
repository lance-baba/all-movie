#!/usr/bin/env bash
set -euo pipefail
(cd "$B"; WIDTH=1280 SPP=4 PUPIL=3 MOVIE_PIPE=1 ./film 1695 2>cov.log) | \
  ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 1280x720 -i - -q:v 2 -frames:v 1 cover.jpg
