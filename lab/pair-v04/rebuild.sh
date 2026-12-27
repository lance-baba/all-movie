#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
export B="${B:-/tmp/bp4}" D="$PWD/bake" PYTHONDONTWRITEBYTECODE=1
(cd bake && sha256sum -c SHA256SUMS)
bash render.sh
python review/check.py
python review/play.py
python review/gate.py
sha256sum -c SHA256SUMS
