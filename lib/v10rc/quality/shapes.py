"""Orthographic masks from ranges of real V08 bake faces, before lighting."""
import hashlib
import numpy as np
from PIL import Image, ImageDraw

def need(condition, message):
    if not condition:
        raise ValueError("object review: " + message)

def digest(data):
    return hashlib.sha256(data).hexdigest()

def hull_widths(tri):
    """Transverse sections at -1.45 m, away from the ramp and fenders.
    Only for the Haiyan family in its authored, deck-zero coordinates.
    """
    a, b = tri, np.roll(tri, -1, axis=1)
    crosses = (a[...,1] < -1.45) != (b[...,1] < -1.45)
    n = crosses.sum(1) == 2
    mask = crosses & n[:,None]
    a, b = a[mask], b[mask]
    points = a + ((-1.45-a[:,1])/(b[:,1]-a[:,1]))[:,None]*(b-a)
    need(len(points)>0, "missing hull section")
    start, end = points.reshape(-1,2,3).transpose(1,0,2)
    widths = []
    for z in np.linspace(points[:,2].min(), points[:,2].max(), 41)[1:-1]:
        keep = (start[:,2]<z) != (end[:,2]<z)
        a,b = start[keep], end[keep]
        need(len(a)>=2, "open hull section")
        x = a[:,0]+(z-a[:,2])*(b[:,0]-a[:,0])/(b[:,2]-a[:,2])
        widths.append(round(float(np.ptp(x)),3))
    return widths

def measure(mesh, spec):
    i,j=spec['faces']
    need(type(i) is type(j) is int and 0<=i<j<=len(mesh), 'invalid face interval')
    tri=np.ascontiguousarray(mesh[i:j,:,:3])
    need(np.isfinite(tri).all(), 'invalid vertices')
    lower=tri.min(axis=(0,1))
    size=tri.max(axis=(0,1))-lower
    need(min(size)>0, 'flat placeholder')
    data=dict(geometry=digest(tri.tobytes()), extent_m=[round(float(v),4) for v in size])
    if spec.get('kind')=='haiyan':
        data['widths_m']=hull_widths(tri)
    # Front, side and plan views. The scale is isotropic within each view.
    sheet=Image.new('L',(3*384,240))
    draw=ImageDraw.Draw(sheet)
    for k,(x,y) in enumerate([(0,1),(2,1),(2,0)]):
        scale=min(360/size[x],216/size[y])
        xy=(tri[:,:,[x,y]]-lower[[x,y]]-size[[x,y]]*.5)*[scale,-scale]
        pix=np.rint(xy+[192+k*384,120]).astype('i')
        for poly in pix.reshape(-1,6).tolist():
            draw.polygon(poly,fill=255)
    data['mask']=digest(sheet.tobytes())
    return data,sheet

def validate(data,spec):
    need(len(data['extent_m'])==len(spec['size_m'])==3, 'three axes required')
    for span,(low,high) in zip(data['extent_m'],spec['size_m']):
        need(0<low<=span<=high and high>low, 'unexpected object scale')
    if spec.get('kind')=='haiyan':
        widths=data['widths_m']
        need(len(widths)==39 and min(widths)>0, 'missing hull widths')
        need(max(widths)-min(widths)>=1.0, 'box-like Haiyan hull')
