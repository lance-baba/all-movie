"""Measure signed tool clearance on +Z-facing material in a V08 bake mesh.

Barycentric depth tests on selected surface triangles, in metres. Limited to
opaque, solid-colour material IDs with distinct linear RGB, an XY contact line
and Z as normal. Do not infer deformation or performance from this test.
"""
import argparse
import hashlib
import json
from pathlib import Path

import numpy as np


def faces(mesh, color):
    value = np.array(list(bytes.fromhex(color)), dtype=float)
    if value.size != 3:
        raise ValueError("Expected six-digit RGB")
    target = (value / 255.0) ** 2
    matches = np.all(np.abs(mesh[:, 0, 6:9] - target) < 0.000001, axis=1)
    return mesh[matches, :, :3].astype(float)


def depth(tri, p):
    a, b, c = tri.transpose(1, 0, 2)
    b = b - a
    c = c - a
    dx = p[0] - a[:, 0]
    dy = p[1] - a[:, 1]
    det = b[:, 0] * c[:, 1] - b[:, 1] * c[:, 0]
    with np.errstate(invalid="ignore", divide="ignore"):
        u = (c[:, 1] * dx - c[:, 0] * dy) / det
        v = (b[:, 0] * dy - b[:, 1] * dx) / det
        hit = (np.abs(det) > 1e-12) & (u >= -1e-6) & (v >= -1e-6) & (u + v <= 1.000001)
    if not hit.any():
        raise ValueError("No surface at " + str(p))
    return a[hit, 2] + u[hit] * b[hit, 2] + v[hit] * c[hit, 2]


def measure(path, cfg):
    mesh = np.fromfile(path, dtype="<f4").reshape(-1, 3, 10)
    tool = faces(mesh, cfg["roller"])
    material = faces(mesh, cfg["fabric"])
    axis = np.array(cfg["direction"], dtype=float)
    if (axis.shape != (2,) or not np.linalg.norm(axis) > 0 or cfg["points"] < 2
            or not cfg["span_m"] > 0 or not cfg["tolerance_mm"] >= 0
            or cfg["roller"].lower() == cfg["fabric"].lower()):
        raise ValueError("Invalid contact probe")
    axis /= np.linalg.norm(axis)
    half = 0.5 * cfg["span_m"]
    points = [cfg["center_xy_m"] + axis * t for t in np.linspace(-half, half, cfg["points"])]
    gaps = [1000 * (depth(tool, p).min() - depth(material, p).max()) for p in points]
    print(f"{len(gaps)} probes, clearance {min(gaps):+.3f} to {max(gaps):+.3f} mm")
    if max(abs(gap) for gap in gaps) > cfg["tolerance_mm"]:
        raise ValueError("Inspect tool contact")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("study", type=Path)
    parser.add_argument("cache", type=Path)
    parser.add_argument("probe", type=Path)
    args = parser.parse_args()
    cfg = json.loads(args.probe.read_text())
    shot = cfg["set"]
    group = json.loads((args.study / "profile.json").read_text())["sets"][shot]
    evidence = json.loads((args.study / "review/render.json").read_text())["sets"][shot]
    mesh = args.cache / str(group) / "mesh.bin"
    if hashlib.sha256(mesh.read_bytes()).hexdigest() != evidence["mesh.bin"]:
        raise ValueError("Unexpected mesh")
    measure(mesh, cfg)
