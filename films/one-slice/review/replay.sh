# Optional geometry-only validation of every camera segment in a fresh process.
set -eu
cd "$B"
CHECK=1 OMP_NUM_THREADS=2 "$B"/film $(seq 0 4319) > "$B"/verify-route.log 2>&1
grep '^ROUTE 4319 ' "$B"/verify-route.log
