#!/bin/bash
set -eu
mkdir -p raw
sh compile.sh
seq 0 551 | xargs -n 12 -P 4 ./film 900
