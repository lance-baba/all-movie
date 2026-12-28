# Sunny Street · Signs of Life

[Compare all eight locations](https://lance-baba.github.io/all-movie/sunny-home/street/details/) · [24 images](public.md) · [Blender staging](studio/README.md) · [Earlier story](../free-upgrade/README.md)

An English location study with the same eight wide camera views as Free Upgrade, plus new portrait studies. Keep the earlier panels with their own sets for continuity. The wide photos in the online location book now point to the revised versions. No dialogue or plot changes. Compare the revised sets before staging a new short.

## Reuse

Use one location as a starting point. The stage is built first, then the dressing, then the actors. Set EMPTY=1 only on the lens processes for shots without actors. Set CLEAN=1 to remove rendered lettering. Furniture and base stock remain in place. The individual accessories are in items.h, everyday.h, trail.h and neighbors.h. The timetable and classroom diagram are part of town.h. The market stock levels live in stock.h and shop.h. Keep three oranges on the story cart. Check paths and prop contacts again for moving shots.

## Verification

Read REVIEW.md for scope. The reference paths in baseline.json refer to eight JPEGs stored under lab/free-upgrade/places. Dependencies are the V09 and V08 code, C++17 with OpenMP, Embree 4, Node, NumPy, Pillow, the project fonts and optionally Blender 4.3 and Chromium with Playwright. Rebuild in a copy with a fresh writable scratch directory. The browser check serves the extracted ZIP over a loopback connection.

```sh
sha256sum --quiet -c SHA256SUMS
python ../../skills/cinematic/gate.py . stills
python ../../lib/cinema/replay.py .
python review/check.py
(cd studio && sha256sum -c CHECKSUMS)
```

## Rebuild

```sh
export D="$(mktemp -d)" OMP_NUM_THREADS=4
bash run.sh
python tools/guide.py
python pack.py
python tools/extract.py
bash tools/blend.sh
```
