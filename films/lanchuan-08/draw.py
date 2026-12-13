from pathlib import Path
import os,sys,json,time
import numpy as np
import moderngl as gl
from PIL import Image
root=Path(sys.argv[1]);src=root/'src'
w=int(sys.argv[2]);h=w//2
out=root/sys.argv[3];out.mkdir(exist_ok=True)
s=json.loads((src/'data.json').read_text())
ctx=gl.create_standalone_context(backend='egl')
print(ctx.info['GL_RENDERER'],flush=True)
buf=ctx.buffer((src/'mesh').read_bytes())
def make(a,b):
 def code(n):return '#version 330\n'+s['pre']+s[n]
 p=ctx.program(vertex_shader=code(a),fragment_shader=code(b))
 for i,key in enumerate(['grain','shadeMap','mirrorTex','viewTex','volume']):
  if key in p:p[key]=i
 if a=='solid':vao=ctx.simple_vertex_array(p,buf,'xyz','normal','uvIn','tint','material')
 elif a=='caster':vao=ctx.vertex_array(p,[(buf,'3f 12x 2f 12x 1f','xyz','uvIn','material')])
 else:vao=ctx.vertex_array(p,[])
 return p,vao
sky=make('screen','heavens');mat=make('solid','surface');sun=make('caster','depthOnly')
lake=make('riverVS','water');grade=make('screen','post')
noise=ctx.texture((256,256),4,(src/'map').read_bytes());noise.build_mipmaps();noise.use(0)
def clamp(t):t.repeat_x=t.repeat_y=False;return t
D=clamp(ctx.depth_texture((3072,3072)));D.compare_func='<=';D.use(1)
shadow=ctx.framebuffer([],D)
def layer(k,i):
 size=(round(k*w),round(k*h))
 col=clamp(ctx.texture(size,4));col.use(i)
 return ctx.framebuffer([col],ctx.depth_renderbuffer(size))
refl=layer(.58,2);view=layer(1,3);target=ctx.simple_framebuffer((w,h),components=3)
def draw(pair,params,n=3,ranges=None):
 p,vao=pair
 for name,v in params.items():
  if name in p:
   if name=='cam' or name=='light':p[name].write(np.array(v,'f'))
   else:p[name]=v
 if ranges is None:vao.render(vertices=n)
 else:
  for first,count in ranges:vao.render(first=int(first),vertices=int(count))
batch=np.array(s['batches'])
def visible(params):
 c=(batch[:,2:5]-params['eye'])@np.array(params['cam']).reshape(3,3).T
 z=c[:,2];r=batch[:,5];d=params['focal']
 mask=(z+r>0)&(abs(c[:,0])*d<2*z+r*np.hypot(d,2))&(abs(c[:,1])*d<z+r*np.hypot(d,1))
 mask[-1]=True
 ranges=[]
 for a,n in batch[mask,:2]:
  if ranges and sum(ranges[-1])==a:ranges[-1][1]+=n
  else:ranges.append([a,n])
 return ranges
layout=json.loads((src/'layout.json').read_text())
probe=ctx.texture3d(layout['size'],4)
probe.repeat_x=probe.repeat_y=probe.repeat_z=False
probe.use(4)
cut=-1
def render(j):
 global cut
 par=s['timeline'][j].copy();par['res']=(w,h)
 par.update(stepSize=layout['step'],gridOrigin=layout['origin'],fx=list(map(float,os.getenv('FX','111').strip())))
 if par['cut']!=cut:
  cut=par['cut'];ctx.enable(gl.DEPTH_TEST)
  probe.write((src/f"probe{cut}").read_bytes())
 if cut==6 or j%72==0 or cut!=getattr(render,"last",-1):
  render.last=cut;ctx.enable(gl.DEPTH_TEST)
  shadow.use();shadow.clear();draw(sun,par,-1)
 for flip,dest in [(-1,refl),(1,view)]:
  kw=dict(par,flip=flip,eye=np.array(par['eye'])*[1,flip,1],cam=np.array(par['cam'])*([1,flip,1]*3))
  dest.use();dest.clear();ctx.disable(gl.DEPTH_TEST);draw(sky,kw)
  ctx.enable(gl.DEPTH_TEST);draw(mat,kw,ranges=visible(kw))
  if flip==1:draw(lake,kw,80*20*6)
 view.color_attachments[0].build_mipmaps()
 target.use();ctx.disable(gl.DEPTH_TEST);draw(grade,kw)
 return Image.frombytes('RGB',(w,h),target.read(components=3,alignment=1)).transpose(Image.Transpose.FLIP_TOP_BOTTOM)
st=time.monotonic()
if sys.argv[4]=='film':
 for j in range(*map(int,sys.argv[5:])):
  file=out/f'{j:03}.png'
  if not file.exists():render(j).save(file,compress_level=1)
  if j%24==23:print(j,round(time.monotonic()-st,2),flush=True)
else:
 for j in map(int,sys.argv[4:]):
  if os.getenv("LOSSLESS"):render(j).save(out/f"{j:03}.png")
  else:render(j).save(out/f"{j:03}.jpg",quality=96)
print('duration',time.monotonic()-st)
