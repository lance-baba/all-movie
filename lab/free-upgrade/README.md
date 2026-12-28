# Sunny Street 01 · Free Upgrade

[Story](https://lance-baba.github.io/all-movie/sunny-home/street/free-upgrade/) · [Wordless](https://lance-baba.github.io/all-movie/sunny-home/street/free-upgrade/?lang=clean) · [Script](editions.txt) · [Frame notes](REVIEW.md) · [Staging](studio/)

This original English cut uses a tip, a mock upgrade and one dry comeback. It has its own shot order, dialogue, signage, performance cues, titles, copy and subtitles. The older nine-panel story is archived separately. The two versions share locations and a cast. The cut has ten still frames and a separate synthetic dialogue demo. No audience claims.

|Panel|Set|Camera|Action|
|---|---|---|---|
|1–2|stack|02, 03|Three cartons, the little cart, the parked flatbed|
|3|loaded|04|Clear sightline|
|4–7|gift|05, 11, 06, 07|The handoff, a silent insert of three oranges and both reactions|
|8–9|big|08, 09|Tiny parcel, oversized flatbed|
|10|single|10|One orange in a paper cup|

## Reuse

For a clean set, remove the Signs collection from both render and viewport, or run the tracer with CLEAN=1. The sign dictionary for the shops lives in letters.py. The other six sets use tools/signs.json with the slot order of after-school. Use the verified after-school cache with SCHOOL to rebuild these backdrops. Most static actor and cart positions share the previous corner meshes. Heights, load support, lettering, shot order and facial cues are specific to this cut. No measured transport performance.

The ZIP includes the offline reader, 20 portraits at 1080 × 1920, eight landscape views at 1920 × 960, the English script, nine spoken clips, the full demo and timed captions. Original speech sources and their continuation files are private. The sound editor uses them only when recutting, including the two retained opening lines. The premise is a gift between neighbors, not a tipping guide. Check the character and prop contacts again for motion.

## Verification

Run commands from this folder, with the V08/V09 toolchain, DejaVu Sans, Noto, NumPy, Pillow, Node, Embree 4, OpenMP and a C++17 compiler. The replay command works from the project archive. The page check needs Chromium and Playwright. Use fresh scratch directories for a new build.

```sh
sha256sum -c SHA256SUMS
python ../../skills/cinematic/gate.py . stills
python ../../lib/cinema/replay.py .
python review/check_page.py
```

Rebuild in a copy only. The optional SCHOOL variable must point at the cached school study with the matching hashes. The source archive already includes the final landscapes.

```sh
export D="$(mktemp -d)" OMP_NUM_THREADS=4
bash run.sh
if [ -n "${SCHOOL:-}" ]; then python tools/places.py; fi
python pack.py
python tools/extract.py
bash tools/blend.sh
```
