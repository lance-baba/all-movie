"""Mesa EGL reference and timed output. Use the same scene generator and GLSL as WebGL."""
import os, subprocess as sp, time, tempfile, sys,json,statistics
from pathlib import Path
import moderngl as gl
import numpy as np
from PIL import Image
os.chdir(Path(__file__).parent)
work=tempfile.TemporaryDirectory();tmp=Path(work.name)
sp.run(['node','export.mjs',str(tmp)],check=True)
s=json.loads((tmp/'shaders.json').read_text())
ctx=gl.create_standalone_context(backend='egl')
print(ctx.info['GL_RENDERER'],flush=True)
def code(q):
 return '#version 330\n'+s['prolog'].split('precision highp sampler2DShadow;')[-1]+q
def shader(v,f):
 p=ctx.program(vertex_shader=code(v),fragment_shader=code(f))
 for i,k in enumerate('grain shadowTex mirrorTex viewTex depthTex _ shore volume'.split()):
  if k in p:p[k]=i
 return p
sky=shader(s['screen'],s['fs']+'void main(){outColor=enc(clouds(normalize(ray(uv))));}')
material=shader(s['solid'],s['surface'])
occ=shader('layout(location=0) in vec3 xyz;void main(){gl_Position=vec4(2.*lightPos(xyz)-1.,1.);}','void main(){}')
lake=shader(s['waterVS'],s['water']);final=shader(s['screen'],s['post']);dust=shader(s['dustVS'],s['dustFS'])
meshes={p:ctx.vertex_array(p,[])for p in [sky,final,lake,dust]}
noise=ctx.texture((256,256),4,(tmp/'noise').read_bytes());noise.build_mipmaps();noise.use(0)
def tex(t):
 t.repeat_x=t.repeat_y=False
 return t
dep=tex(ctx.depth_texture((2048,2048)));dep.compare_func='<=';dep.use(1)
shadow=ctx.framebuffer([],dep)
w=int(sys.argv[2]);size=(w,w//2)
def layer(s,i):
 t=tex(ctx.texture(s,4));d=tex(ctx.depth_texture(s));d.compare_func=''
 d.filter=(gl.NEAREST,gl.NEAREST)
 t.use(i)
 if i==3:d.use(4)
 return ctx.framebuffer([t],d)
refl=layer((round(w*.75),round(w*.375)),2);view=layer(size,3);out=ctx.simple_framebuffer(size,components=3)
def unit(a):return a/np.linalg.norm(a)
def basis(d):
 x=unit(np.cross(d,[0,1,0]));return np.array([x,np.cross(x,d),d],'f')
ctx.enable(gl.PROGRAM_POINT_SIZE)
def draw(p,n=None,m=gl.TRIANGLES):
 for k,x in params.items():
  if k not in p:continue
  if k in ['cam','light']:p[k].write(x.astype('f'))
  else:p[k]=x
 meshes[p].render(m,vertices=-1 if n is None else n)
def load(i):
 global params,shore,buffer,n,volume
 a=s['scenes'][i];sun=unit(np.array(a['sun']))
 buffer=ctx.buffer((tmp/f'mesh{i}').read_bytes());n=buffer.size//40
 shore=tex(ctx.texture((512,512),1,(tmp/f'shore{i}').read_bytes()));shore.use(6)
 volume=tex(ctx.texture3d((64,40,80),4,(tmp/f'bounce{i}').read_bytes()))
 volume.repeat_z=False;volume.use(7)
 meshes[material]=ctx.simple_vertex_array(material,buffer,'xyz','n','c','m')
 meshes[occ]=ctx.vertex_array(occ,[(buffer,'3f 28x','xyz')])
 params=dict(light=basis(sun),sun=sun,center=a['center'],span=a['extent'],aspect=2.,res=size,dusk=i)
 ctx.enable(gl.DEPTH_TEST);shadow.use();shadow.clear()
 draw(occ,n-798*i)
def frame(i,k,t,shafts=1,detail=1,bounce=1):
 a,b,c,fov=s['scenes'][i]['shots'][k]
 u=.5-.5*np.cos(np.pi*t/8)
 e=np.array(a)*(1-u)+np.array(b)*u;cam=basis(unit(c-e))
 params.update(time=t,bounce=bounce,shafts=shafts,detail=detail,focal=1/np.tan(np.deg2rad(fov*.5)))
 for flip,f in [(-1,refl),(1,view)]:
  params.update(side=flip,eye=e*[1,flip,1],cam=cam*[1,flip,1])
  f.use();f.clear();ctx.disable(gl.DEPTH_TEST);draw(sky,3)
  ctx.enable(gl.DEPTH_TEST);draw(material)
  if flip>0:
   draw(lake,180*180*6)
   ctx.enable(gl.BLEND);ctx.blend_func=gl.ONE,gl.ONE
   f.depth_mask=False;draw(dust,19000 if i else 900,gl.POINTS);f.depth_mask=True;ctx.disable(gl.BLEND)
 out.use();ctx.disable(gl.DEPTH_TEST);draw(final,3)
 return out.read(components=3,alignment=1)
def image(data):return Image.frombytes('RGB',size,data).transpose(Image.Transpose.FLIP_TOP_BOTTOM)
dest=Path(sys.argv[1]);dest.mkdir(exist_ok=True)
mode=sys.argv[3]
if mode=='film':
 enc=sp.Popen(['ffmpeg','-y','-loglevel','error','-f','rawvideo','-pix_fmt','rgb24','-s',f'{w}x{w//2}','-r','24','-i','-','-vf','vflip,scale=out_color_matrix=bt709','-c:v','libx264','-threads','2','-preset','fast','-crf','16','-colorspace','bt709','-pix_fmt','yuv420p','-g','48','-movflags','+faststart',str(dest/'study.mp4')],stdin=sp.PIPE)
start=time.monotonic()
for i in range(2):
 load(i)
 if mode=='quick':
  for k in range(int(sys.argv[4])):image(frame(i,k,2)).save(dest/f'{i}{k}.jpg',quality=96)
 elif mode=='film':
  for k in [0,1]:
   for j in range(72):
    t=(j+.5)/24
    enc.stdin.write(frame(i,k,t+(.37 if k==0 else 3.94)))
   print(i,k,time.monotonic()-start,flush=True)
 elif mode=='proof':
  image(frame(i,0,2,bounce=0)).save(dest/f'{i}-direct.webp',quality=95)
  for k in range(3):
   image(frame(i,k,2)).save(dest/f'{i}{k}.webp',quality=95)
  for label,h,d in [('off',0,1),('bare',1,0)]:
   image(frame(i,0,2,h,d)).save(dest/f'{i}-{label}.webp',quality=92)
 else:
  a=frame(i,0,2);ts=[]
  image(a).save(dest/f'egl{i}.jpg',quality=95)
  for t in [2,2.25,2.5,2.75,3.,3.25]:
   st=time.monotonic();b=frame(i,0,t);ts.append(time.monotonic()-st)
   assert (a==b)==(t==2)
  print(i,n//3,round(statistics.median(ts),4),ts,flush=True)
if mode=='film':
 enc.stdin.close();assert enc.wait()==0
print('total',time.monotonic()-start)
