from plan import cuts,film
import sys,json,subprocess,time
from pathlib import Path
import numpy as np,moderngl as gl
from PIL import Image
sys.path.insert(0,'../gongga')
from mesh import unit,grid
import harbor
root=Path(sys.argv[1])
preview=sys.argv[2]=='preview';test=sys.argv[2]=='test'
w=640 if preview or test else 960;size=w,w//2
ctx=gl.create_standalone_context(backend='egl')
p=ctx.program(vertex_shader=Path('sea.vert').read_text(),fragment_shader=Path('sea.frag').read_text())
q=ctx.program(vertex_shader='#version 330\nin vec2 uv;out vec2 v; void main(){v=uv;gl_Position=vec4(2.*uv-1.,0.,1.);}',fragment_shader=Path('../gongga/screen.frag').read_text().replace('50.;','400.;'))
quad=ctx.simple_vertex_array(q,ctx.buffer(np.array([[0,0],[1,0],[0,1],[1,1]],'f')),'uv')
q['tone']=list(film.profile['tone'].values());q['farView']=0
def tex(path):
 im=Image.open(path);a=ctx.texture(im.size,len(im.getbands()),im.tobytes());a.build_mipmaps();a.filter=(gl.LINEAR_MIPMAP_LINEAR,gl.LINEAR);return a
night=tex('assets/128.webp');dawn=tex('assets/129.webp')
noise=tex('../twenty/assets/vapor.png');rock=tex('../gongga/maps/Diffuse.jpg')
noise.use(0);rock.use(1)
p['noiseTex']=0;p['rock']=1;p['clouds']=2;p['reflectTex']=3;p['resolution']=size
def layer():
 a=ctx.texture(size,4,dtype='f2');a.repeat_x=a.repeat_y=False
 d=ctx.depth_texture(size);d.compare_func=''
 return a,d,ctx.framebuffer([a],d)
refl,_,first=layer();hdr,depth,second=layer();final=ctx.simple_framebuffer(size,components=3)
hdr.use(4);depth.use(5);q['hdr']=4;q['depth']=5
def geo(x,idx=None):
 return ctx.simple_vertex_array(p,ctx.buffer(x.astype('f')),'pos','normal','tint','material',index_buffer=None if idx is None else ctx.buffer(idx.astype('i')))
sky=geo(np.pad(np.array([[-1,-1],[3,-1],[-1,3]]),((0,0),(0,8))))
boat=geo(np.fromfile(root/'ferry.dat','f').reshape(-1,10))
dock=geo(*harbor.pier());wall=geo(*harbor.wall());coast=geo(*harbor.coast())
u,v,idx=grid(315,282)
def axis(u):
 a=(u-.5)*2;return a*26+a**7*155
water=geo(np.pad(np.stack([axis(u),0*u,axis(v)],-1),((0,0),(0,0),(0,7))),idx)
def frame(c,j,on=True):
 a=c['camera'];style=a['style'];k=int(c['src'][1:]);total=c['frames']
 t=(j+.5)/24+c['t'];r=(j+.5)/total
 def camera(r):
  v=r*.74+.26*r*r*(3-2*r)
  def lerp(x,y):return np.array(a[x])*(1-v)+np.array(a[y])*v
  e=lerp('eye','end');look=lerp('look','target')
  roll=.009*np.sin(t*1.25)
  if style=='run':
   e+=[0,.087*np.cos(t*17.),.115*np.sin(t*8.5)];roll=.029*np.sin(t*8.5)
  z=unit(look-e);x=unit(np.cross(z,[0,1,0]));y=np.cross(x,z)
  return e,np.array([x*np.cos(roll)+y*np.sin(roll),y*np.cos(roll)-x*np.sin(roll),z],'f')
 eye,cam=camera(r);e2,nextCam=camera(r+.25/total);f=1/np.tan(np.deg2rad(.5*a['fov']))
 p['cam'].write(cam);q['cam'].write(cam);q['nextCam'].write(nextCam);q['delta']=eye-e2
 p['eye']=eye;p['f']=f;q['f']=f;p['clock']=t;q['t']=t
 pier=style in ['pier','run','red'];ship=style in ['danger','fog','turn','safe','away']
 day=style in ['dawn','bleak'];color=.97 if style=='dawn' else .43 if day else 0.
 p['day']=color;p['storm']=.43 if pier or day else 1.;p['hasDock']=int(pier)
 p['density']=.013 if day else .046 if style in ('fog','empty','away') else .027
 (dawn if day else night).use(2)
 p['beacon']=float(on and style=='red')*(.86+.14*np.sin(6*t))
 q['wet']=0. if day else .32 if t>130 or style=='empty' else .55
 q['fade']=min(1.,(total-j)/14 if k in [13] else 1.,(j+1)/10 if k==2 else 1.)
 x=(j+.5-total*.5)/24*2.69;z=0.;yaw=0.
 if style=='danger':x-=5.
 if style=='turn':
  yaw=min(1.48,(t-117.9)*.337);x=9*np.sin(yaw)-3;z=9*(np.cos(yaw)-1)
 if style=='away':yaw=1.25;x=1;z=-7-2.81*(t-123)
 if style=='safe':yaw=.59
 if not on and not pier:x=z=yaw=0.
 def rot(a):return np.array([[np.cos(a),0,-np.sin(a)],[0,1,0],[np.sin(a),0,np.cos(a)]])
 pitch=.034*np.sin(2.15*t) if on else 0.;roll=.051*np.cos(1.8*t) if on else 0.
 R=np.array([[1,0,0],[0,np.cos(roll),np.sin(roll)],[0,-np.sin(roll),np.cos(roll)]])@np.array([[np.cos(pitch),np.sin(pitch),0],[-np.sin(pitch),np.cos(pitch),0],[0,0,1]])@rot(yaw)
 p['rot'].write(R.astype('f'));p['ship']=(x,.11*np.cos(t*2.3) if on else 0,z) if ship else (501.,0.,0.)
 ctx.enable(gl.DEPTH_TEST)
 for layer,mirror in [(first,-1.),(second,1.)]:
  layer.use();layer.clear()
  (refl if mirror>0 else noise).use(3)
  p['mirror']=mirror;p['group']=0
  if style not in ['bleak','fog','away','turn','danger']:coast.render()
  if pier:dock.render()
  if style in ['danger','turn']:wall.render()
  if ship:p['group']=1;boat.render()
  if mirror>0:p['group']=2;water.render()
  p['group']=3;sky.render()
 final.use();ctx.disable(gl.DEPTH_TEST);quad.render(gl.TRIANGLE_STRIP)
 return final.read(components=3,alignment=1)
start=time.time()
for i,c in enumerate(cuts):
 if c['src'][0]!='S' or (len(sys.argv)>3 and c['src'] not in sys.argv[3:]):continue
 k=int(c['src'][1:]);n=c['frames'];name='s%02d'%k
 if test:
  if k not in [4,11]:continue
  a,b,d=[frame(c,int(n*.83),on)for on in (True,False,True)]
  assert a==d and a!=b
  print(k,np.mean(np.frombuffer(a,'u1')!=np.frombuffer(b,'u1')))
  for x,y in [(a,'on'),(b,'off')]:Image.frombytes('RGB',size,x).save(f'review/{name}-{y}.webp',quality=92)
 elif preview:
  for l,j in enumerate([0,n//2,n-1]):Image.frombytes('RGB',size,frame(c,j)).save(root/(name+str(l)+'.jpg'),quality=94)
 else:
  enc=subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','960x480','-r','24','-i','-','-c:v','libx264','-threads','2','-preset','ultrafast','-crf','13','-pix_fmt','yuv420p','-vf','scale=out_color_matrix=bt709','-colorspace','bt709',str(root/f'take{i:02d}.mp4')],stdin=subprocess.PIPE)
  for j in range(n):enc.stdin.write(frame(c,j))
  enc.stdin.close();assert enc.wait()==0
 print(name,round(time.time()-start,1),flush=True)
