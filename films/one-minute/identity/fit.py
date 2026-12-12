"""Generate vertex shape offsets and a second face UV set for two skinned meshes.
No image processing here. See mesh.mjs for the FBX rest coordinate system."""
import numpy as np, json
from scipy.interpolate import RBFInterpolator
from pathlib import Path
base=Path(__file__).resolve().parent
# UV coordinates on right half of head atlas (u relative to seam, v from top)
# followed by pixel offset from centreline and pixel row on the neutral study.
male=[
 (0,70,0,100),(90,100,226,170),(0,130,0,240),(100,145,250,298),
 (0,169,0,360),(16,170,48,365),(48,171,131,366),(81,177,232,389),
 (0,196,0,437),(25,196,66,455),(31,196,78,451),(34,191,84,432),
 (40,189,99,422),(49,189,130,417),(58,191,162,423),(64,197,188,442),
 (60,202,175,454),(50,203,133,461),(39,201,98,456),(34,198,87,454),
 (50,212,130,490),(80,201,230,455),(105,196,265,437),
 (0,218,0,518),(0,234,0,586),(0,244,0,624),(14,245,46,627),
 (25,244,86,628),(26,231,79,578),(0,251,0,649),(0,261,0,681),
 (0,269,0,718),(0,278.8,0,745),(12,279,40,744),(21,279.6,73,745),
 (32,280.5,108,746),(42,279,140,740),(0,290,0,782),(20,291,74,780),
 (0,307,0,832),(0,322,0,891),(0,339,0,943),(0,352,0,973),
 (30,330,106,902),(60,311,185,839),(70,275,216,720),(74,239,214,593),
 (93,258,254,655),(100,289,257,739),(120,325,254,811),(120,225,281,509)]
female=[
 (0,80,0,154),(0,120,0,235),(94,117,221,243),(0,170,0,396),
 (16,171,55,400),(44,170,121,393),(79,177,229,416),
 (0,195,0,480),(25,196,68,498),(31,196,78,495),(33,191,86,474),
 (39,189,100,461),(46,189,126,454),(54,191,156,460),(60,193,177,469),
 (64,198,198,485),(59,201,176,495),(50,203,129,505),(39,201,96,503),
 (34,198,83,500),(50,214,121,538),(77,200,222,495),(105,195,259,478),
 (0,222,0,576),(0,236,0,632),(0,244,0,665),(11.4,245,39,667),
 (24,246,77,667),(25,234,72,626),(0,252,0,686),(0,262,0,719),
 (0,267,0,741),(0,280,0,776),(11,280,36,776),(21,280,69,776),
 (32,280.5,100,778),(0,294,0,825),(20,293,67,814),
 (0,302,0,855),(0,316,0,901),(0,331,0,946),(0,352,0,979),
 (30,325,105,905),(62,311,179,854),(70,280,212,774),(72,240,211,610),
 (97,253,250,658),(106,290,262,762),(120,329,262,832),(120,224,278,548)]
def smooth(a,b,t):
 q=np.clip((t-a)/(b-a),0,1)
 return q*q*(3-2*q)
for g,lm in enumerate([male,female]):
 a=np.array(json.load(open(base/('id-base%d.json'%g))))
 X,Y,Z,U,V,M=a.T[:6]; x=np.abs(X); u=abs(U-345.)
 # Use continuous fields in cm, including inner mouth, lashes and both halves of UV seams.
 # Taper to zero before the neck, ears, backs of eyes and hair.
 front=smooth(-5,-.5,Z)*smooth(-13.4,-10.8,Y)*smooth(8,5,Y)
 def bell(cx,cy,rx,ry):
  return np.exp(-((x-cx)/rx)**2-((Y-cy)/ry)**2)
 nose=bell(0,-3.25,1.73,2.36)
 lower=smooth(-.85,-5.6,Y)
 if g:
  dx=X*(.078*bell(5,-2.6,3.1,3.7)+.081*bell(2,-6,2.1,1.7)+.057*bell(1.35,-3.7,1.1,1.2))
  dy=-.48*lower-.16*nose
  dz=-.71*nose-.38*bell(0,.6,1.5,2)+.32*bell(4,-2.7,2.15,2.3)+.15*bell(0,-6.4,3,2)
 else:
  dx=X*(.085*bell(5,-3,3.6,4.1)+.055*bell(4,-8.5,3.8,3.3)+.073*bell(2,-7,2.4,1.6))
  dy=-.19*lower-.39*nose+.16*smooth(-8,-11,Y)
  dz=-.84*nose-.48*bell(0,.3,2,2.5)-.44*bell(0,-7.6,2.94,2.6)+.41*bell(4.1,-2.01,2.4,2.5)
 fixed=1-.98*bell(3.1,0,1.44,.92)
 shape=np.array([dx,dy,dz]).T*(front*fixed)[:,None]
 # Normal correction from the area weighted change at each welded neutral vertex.
 # Keep the FBX artist normals and all original hard edges.
 def normals(vertices,index):
  v=vertices.reshape(-1,3,3)
  n=np.cross(v[:,1]-v[:,0],v[:,2]-v[:,0])
  result=np.zeros((index.max()+1,3))
  np.add.at(result,index,np.repeat(n,3,axis=0))
  return (result/np.maximum(1e-7,np.linalg.norm(result,axis=1)[:,None]))[index]
 welded=np.unique(a[:,:3],axis=0,return_inverse=True)[1].flatten()
 diff=normals(a[:,:3]+shape,welded)-normals(a[:,:3],welded)
 # Solve a thin plate spline in the original skin UV chart exactly once.
 features=np.array([(s*a,b,s*c,d) for a,b,c,d in lm for s in ([1,-1] if a else [1])])
 solve=RBFInterpolator(features[:,:2],features[:,2:],smoothing=1.3)
 mask=(M==1)&(V<478)
 out=np.zeros((len(X),6));out[:,:3]=shape
 coords=np.stack([U-345,V],axis=-1)
 pix=solve(coords[mask]);px,py=pix.T
 weight=smooth(137,84,u[mask])*smooth(87,130,V[mask])*smooth(369,335,V[mask])
 weight*=smooth(287,255,abs(px))*smooth(979 if not g else 958,928 if not g else 900,py)
 # Retain the original inside the eyeball sockets, at the jaw underside and behind the ears.
 weight*=smooth(-3.9,-.8,Z[mask])
 centre=np.interp(py,[100,440,640,770,970],[409,411,416,416,408] if not g else [1169,1169,1172,1174,1171])
 out[mask,3:]=np.stack([(centre+px)/1536,1-py/1024,weight],axis=-1)
 assert np.isfinite(out).all() and np.max(np.linalg.norm(shape,axis=1))<1.5
 # Reject inverted triangles in the neutral face before committing a fit.
 def area(pts):
  v=pts.reshape(-1,3,3)
  return np.cross(v[:,1]-v[:,0],v[:,2]-v[:,0])
 original=area(a[:,:3])
 fitted=area(a[:,:3]+shape)
 region=(out[:,5].reshape(-1,3).max(axis=1)>.05)&(np.linalg.norm(original,axis=1)>1e-5)
 assert np.isfinite(diff).all() and np.all(np.sum(original[region]*fitted[region],axis=1)>0)
 print('checked facial triangles',region.sum())
 (diff*.83).astype('<f4').tofile(base/'assets'/('dn%d.bin'%g))
 out.astype('<f4').tofile(base/'assets'/('fit%d.bin'%g))
 print(g,len(out),len(features),'weighted vertices',sum(weight>.5),'max shift cm',np.linalg.norm(shape,axis=1).max().round(3))
