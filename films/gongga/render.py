from story import shots,rooms,film
from pathlib import Path
import numpy as np,moderngl as gl
from PIL import Image
import mesh,sys,time,subprocess,json
from functools import lru_cache
out=Path(sys.argv[1]);w=int(sys.argv[2]);h=w//2;size=(w,h)
ctx=gl.create_standalone_context(backend='egl')
p=ctx.program(vertex_shader=Path('world.vert').read_text(),fragment_shader=Path('world.frag').read_text())
q=ctx.program(vertex_shader='#version 330\nin vec2 uv;out vec2 v; void main(){v=uv;gl_Position=vec4(2.*uv-1.,0.,1.);}',fragment_shader=Path('screen.frag').read_text())
quad=ctx.simple_vertex_array(q,ctx.buffer(np.array([[0,0],[1,0],[0,1],[1,1]],'f')),'uv')
q['tone']=list(film.profile['tone'].values())
tex=[]
for i,(key,path) in enumerate([('noiseTex',out/'bake/n.png'),('relief',out/'bake/mount.png'),('rock','maps/Diffuse.jpg'),('grain','maps/nor_gl.jpg'),('cavity','maps/AO.jpg')]):
 im=Image.open(path)
 a=ctx.texture(im.size,len(im.getbands()),im.tobytes());a.build_mipmaps();a.filter=(gl.LINEAR_MIPMAP_NEAREST,gl.LINEAR)
 a.use(i);p[key]=i;tex.append(a)
def geo(x,idx):
 return ctx.simple_vertex_array(p,ctx.buffer(x.astype('f')),'pos','normal','param',index_buffer=ctx.buffer(idx.astype('i')))
sky=geo(np.pad(np.array([[-1,-1],[3,-1],[-1,3]]),((0,0),(0,8))),np.arange(3))
u,v,idx=mesh.grid(256,256)
height=np.fromfile(out/'bake/mesh','f').reshape(512,512)[::2,::2]
mount=geo(np.pad(np.stack([u*33915.,height,v*33915.],-1),((0,0),(0,0),(0,7))),idx)
@lru_cache(6)
def item(key):return geo(*mesh.local(key))
hdr=ctx.texture(size,4,dtype='f2');hdr.repeat_x=hdr.repeat_y=False
depth=ctx.depth_texture(size);depth.compare_func="";depth.use(6);q["depth"]=6
fb=ctx.framebuffer([hdr],depth)
final=ctx.simple_framebuffer(size,components=4)
hdr.use(5);q['hdr']=5
def norm(a):return a/np.linalg.norm(a)
def frame(i,t,fx=True):
 s=shots[i];a=s['start'];b=shots[i+1]['start'] if i+1<len(shots)else 180
 r=(t-a)/(b-a);m=r*.64+.36*r*r*(3-2*r)
 mode=list(rooms).index(s['scene'])
 def interp(k,l):
  pos=(1-m)*np.array(s[k])+m*np.array(s[l])
  return pos[[0,2,1]]*[66.5,1,66.5] if mode<3 else pos
 e=interp('eye','end');look=interp('look','target')
 z=norm(look-e);x=norm(np.cross(z,[0,1,0]));y=np.cross(x,z)
 roll=(.033 if mode==1 else .012)*np.sin(m*np.pi)
 p['cam'].write(np.array([x*np.cos(roll)+y*np.sin(roll),y*np.cos(roll)-x*np.sin(roll),z],'f'))
 p['eye']=e;p['mode']=mode;p['shot']=i;p['motion']=float(fx)
 f=1/np.tan(np.deg2rad(s['angle']*.5));p['f']=f
 # Estimate half shutter screen-space travel from a second camera pose.
 q["f"]=f;q["farView"]=int(mode<3)
 q["cam"].write(np.array([x*np.cos(roll)+y*np.sin(roll),y*np.cos(roll)-x*np.sin(roll),z],'f'))
 r2=r+1/(96*(b-a));m=r2*.64+.36*r2*r2*(3-2*r2)
 e2=interp('eye','end');z2=norm(interp('look','target')-e2);x2=norm(np.cross(z2,[0,1,0]));y2=np.cross(x2,z2)
 q["delta"]=e-e2
 q["nextCam"].write(np.array([x2*np.cos(roll)+y2*np.sin(roll),y2*np.cos(roll)-x2*np.sin(roll),z2],'f'))
 p['t']=t;p['u']=r;q['t']=t
 q['wet']=float(fx)*(.72 if mode in [5,6] or mode==1 and 68<=t<110 else .28 if mode==3 else 0.)
 q['fade']=min(1.,(b-t)/.52 if i in [1,2,13,17,24,32] else 1.,(t-a)/.39 if i in [2,3,14,18,25,33] else 1.,max(.035,1.-max(0,t-173.4)*.74))
 obj=mount if mode<3 else item('plain' if mode==6 and i<28 else 'scree' if mode in [3,4,6] else s['scene'])
 fb.use();fb.clear()
 ctx.enable(gl.DEPTH_TEST);p['sky']=0;obj.render();p['sky']=1;sky.render()
 ctx.disable(gl.DEPTH_TEST);final.use();quad.render(gl.TRIANGLE_STRIP)
 return final.read(components=3,alignment=1)
def save(i,t,name,fx=True):
 im=Image.frombytes('RGB',size,frame(i,t,fx))
 im.save(out/(str(name)+'.jpg'),quality=94)
if __name__=='__main__':
 t0=time.time()
 for i in list(map(int,sys.argv[3:])) or list(range(len(shots))):
  a=shots[i]['start'];b=shots[i+1]['start']if i+1<len(shots)else 180
  save(i,(a+b)*.5,'s%02d'%i)
  print(i,round(time.time()-t0,2),flush=True)
