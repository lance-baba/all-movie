#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
case "${1:-build}" in
preview) python render.py preview; python report.py ;;
check) python verify.py ;;
build) python render.py preview; python report.py; python sound.py music.wav; python render.py; bash finish.sh ;;
*) echo 'bash run.sh [preview|check|build]'; exit 2 ;;
esac
