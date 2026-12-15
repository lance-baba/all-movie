#!/bin/bash
set -eu
export C17_FPS=12 C17_SPP=$3 V10_START=0 V10_SPAN=1 V10_CLOCK=0 C17_CHECK=,
regions=(1 1 2 3 4 5 1)
cd "$D/${regions[$1]}"
"$pilot/pilot" "$1" "$2" "$4" "$5" "${7:-0}" "$6"
