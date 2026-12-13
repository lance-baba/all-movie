"""Pose the repository FBX, then tessellate the head in UV space for the flat triangle renderer."""
from pathlib import Path
import json
import subprocess as sp
import numpy as np
from PIL import Image


def prepare(folder):
    a = np.array(json.loads(sp.check_output(["node", "cast.mjs"]))).reshape(-1, 3, 5)
    p = a[:, :, :3]
    # Share geometric normals across UV seams. Phong tessellation softens the low-poly jaw.
    _, ids = np.unique(p.reshape(-1, 3).round(5), axis=0, return_inverse=True)
    ids = ids.reshape(-1)
    n = np.zeros((ids.max()+1, 3))
    normals = np.cross(p[:, 1]-p[:, 0], p[:, 2]-p[:, 0])
    np.add.at(n, ids, np.repeat(normals, 3, axis=0))
    n = n[ids].reshape(p.shape)
    n /= np.maximum(1.e-10, np.linalg.norm(n, axis=2, keepdims=True))
    basis = np.eye(3)[None, :, :]
    for _ in range(3):
        u, v, w = basis.transpose(1, 0, 2)
        ab, bc, ca = .5*(u+v), .5*(v+w), .5*(w+u)
        basis = np.stack([[u, ab, ca], [ab, v, bc], [ca, bc, w], [bc, ca, ab]], 0).transpose(0, 2, 1, 3).reshape(-1, 3, 3)
    assert np.allclose(np.abs(np.linalg.det(basis)), 1 / 64)
    flat = basis.reshape(-1, 3)
    xyz = flat @ p
    shift = np.zeros_like(xyz)
    for i in range(3):
        d = ((xyz-p[:, i:i+1])*n[:, i:i+1]).sum(axis=-1, keepdims=True)
        shift += flat[:, i:i+1]*d*n[:, i:i+1]
    xyz -= .71*shift
    uv = basis.mean(1) @ a[:, :, 3:]
    img = np.asarray(Image.open('../../films/one-minute/identity/assets/m013_head_color.jpg').convert('RGB'))
    x, y = (uv*np.array(img.shape[1::-1])).astype(int).transpose(2, 0, 1)
    col = img[y % img.shape[0], x % img.shape[1]].astype(float)/255
    samples = np.column_stack((xyz.reshape(-1, 9), col.reshape(-1, 3)**2)).astype('<f4')
    if not np.isfinite(samples).all() or len(samples) != 197120:
        raise ValueError(f'Invalid head mesh: {len(samples)} triangles')
    samples.tofile(Path(folder)/'actor.bin')
