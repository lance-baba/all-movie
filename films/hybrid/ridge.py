"""Distant walking silhouettes on a talus ridge. X uphill, Y up, Z towards observer."""
import numpy as np, moderngl as gl,sys,subprocess
from pathlib import Path
from PIL import Image
from math import sin,cos,pi,sqrt
from plan import cuts
sys.path.insert(0,'../gongga')
from mesh import grid
root=Path(sys.argv[1]);ctx=gl.create_standalone_context(backend='egl')
prog=ctx.program(vertex_shader="""#version 330
uniform mat3 cam; uniform vec3 eye; uniform float f;
in vec3 pos,norm;in float kind;
out vec3 P,N;out float id;
void main(){
 P=pos; N=norm;id=kind;
 vec3 a=(pos-eye)*cam;
 gl_Position=vec4(a.x*.5*f,-a.y*f,a.z*1.0008-.16,a.z);
}""",fragment_shader=Path('ridge.frag').read_text())
w,h=960,480
fb=ctx.simple_framebuffer((w,h));fb.use();ctx.enable(gl.DEPTH_TEST)
textures=[]
for i,(key,path) in enumerate([('stone','../gongga/maps/Diffuse.jpg'),('crack','../gongga/maps/AO.jpg'),('cloud','../twenty/assets/vapor.png')]):
 im=Image.open(path);tex=ctx.texture(im.size,len(im.getbands()),im.tobytes())
 tex.build_mipmaps();tex.use(i);prog[key]=i;textures.append(tex)
def unit(a):return a/np.maximum(1e-7,np.linalg.norm(a,axis=-1,keepdims=True))
def make(a,n,k):
 return np.concatenate((a,n,np.broadcast_to(k,a.shape[:-1])[...,None]),-1).astype('f').reshape(-1,7)
def geo(v,ix):
 return ctx.simple_vertex_array(prog,ctx.buffer(v.astype('f')),'pos','norm','kind',index_buffer=ctx.buffer(ix.astype('i')))
grade=.165
def land(x,z):
 return grade*x-.037*z*z+.19*np.sin(.64*x+z*.34+variant)+.065*np.cos(1.34*x+.9*z)+.020*np.sin(x*3.7+z*4.4)
def setpiece():
 rng=np.random.default_rng(1511+variant)
 u,v,ix=grid(232,139);x=(u-.5)*63;z=(.5-v)*39;y=land(x,z)+.012*rng.normal(size=x.shape)
 a=np.stack([x,y,z],-1)
 ground=geo(make(a,unit(np.cross(np.gradient(a,axis=1),np.gradient(a,axis=0))),0),ix)
 # Glacial erratics leave the walking lanes clear.
 u,v,ix=grid(8,6);q=u*pi*2;b=(v-.5)*3.14
 vec=np.stack([np.cos(q)*np.cos(b),np.sin(b),np.sin(q)*np.cos(b)],-1)
 n=4100;x,z=rng.uniform([-22,-10],[22,10],(n,2)).T
 r=.054+(.17+.51*np.clip((np.abs(z)-1.95)/4,0,1))*rng.random(n)**2
 r*=np.where(abs(z)<2,.28,1)
 pts=np.stack([x,land(x,z)-r*.18,z],-1)
 dirs=np.sign(vec)*np.abs(vec)**.74
 scale=rng.uniform(.68,1.26,(n,6,8,1));scale[:,:,-1]=scale[:,:,0]
 a=pts[:,None,None,:]+dirs*r[:,None,None,None]*[1,.83,1]*scale
 rocks=geo(make(a,np.broadcast_to(vec,a.shape),rng.uniform(.06,.95,(n,1,1))),(ix+np.arange(n)[:,None]*u.size).ravel())
 # Successive distant ridges are geometry, with increasing depth haze.
 u,v,ix=grid(411,71);x=(u-.5)*260;z=-8-v*94
 y=-20+v*57+(np.sin(x*.127+z*.22)*4+np.sin(x*.056-z*.4)*4+np.cos(x*.5+z*.41)+np.sin(.8*x-1.1*z)*.6+rng.normal(size=x.shape)*.28)*(.5+v)
 a=np.stack([x,y,z],-1)
 hills=geo(make(a,unit(np.cross(np.gradient(a,axis=1),np.gradient(a,axis=0))),1),ix)
 return hills,ground,rocks

cube=geo(make(np.array([[-440,-380,-110],[440,-380,-110],[-440,380,-110],[440,380,-110]]),np.zeros((4,3)),2),np.array([0,1,2,2,1,3]))
u,v,indices=grid(11,8)
sphere=np.stack([np.cos(u*2*pi)*np.cos((v-.5)*pi),np.sin((v-.5)*pi),np.sin(u*2*pi)*np.cos((v-.5)*pi)],-1).reshape(-1,3)
def body(x,z,phase,step,solo):
 # One stride spans two footfalls. Anchor the stance in world space and solve knees.
 y=land(x,z)+.879-.023*cos(phase*4*pi)
 hip=np.array([x,y,z+.027*sin(phase*2*pi)])
 reach=sin(phase*2*pi)
 head=hip+[.192,.668,0]
 pieces=[]
 def ball(p,rad,k):pieces.append((p,np.diag(rad),k))
 def limb(a,b,width,k):
  axis=unit(b-a);e=unit(np.cross(axis,[0,0,1]))
  pieces.append(((a+b)*.5,np.array([e*width,(b-a)*.64,np.cross(e,axis)*width]),k))
 coat=3 if not solo else 4
 limb(hip-[0,.025,0],hip+[.145,.436,0],.177,coat)
 ball(hip+[.123,.43,0],[.158,.125,.243],coat)
 ball(hip+[-.106,.342,0],[.148,.32,.208],5 if solo else 4)
 ball(hip+[-.117,.555,0],[.133,.114,.181],5 if solo else 4)
 ball(hip+[.123,.515,0],[.168,.14,.154],coat)
 ball(hip+[.04,.121,0],[.173,.153,.197],coat)
 ball(hip+[-.112,.38,0],[.155,.274,.223],5 if solo else 4)
 ball(head-[0,.04,0],[.125,.164,.125],4)
 ball(head+[0,.059,0],[.146,.105,.146],4 if solo else 6)
 if not solo:ball(head+[.131,.043,0],[.043,.035,.047],7)
 for s in [-1,1]:
  ph=(phase+(.5 if s<0 else 0))%1
  f=max(0,(ph-.59)/.41)
  px=x+step*(.295-ph+f*f*(3-2*f));pz=z+s*.105
  foot=np.array([px,land(px,pz)+.1+.12*sin(pi*f),pz])
  top=hip+[0,0,.093*s]
  delta=foot-top
  knee=(top+foot)/2+unit(np.cross([0,0,1],delta))*sqrt(max(.002,.455**2-np.dot(delta,delta)*.25))
  if s==1:
   # A trekking pole follows the opposite planted foot.
   phase2=(phase+.5)%1
   a=max(0.,(phase2-.59)/.41)
   ax=x+step*(.295-phase2+a*a*(3-2*a))+.19
   pole=[ax,land(ax,z+.36)+.13*sin(pi*a),z+.36]
  limb(top,knee,.103,4);limb(knee,foot,.074,4)
  ball(foot+[.045,-.043,0],[.148,.072,.083],4)
  arm=hip+[.119,.421,.224*s]
  elbow=arm+[-.084-.164*s*cos(phase*pi*2-1.56),-.258,0]
  hand=elbow+[.23-.045*s*reach,-.154,.025*s]
  limb(arm-[.14,-.06,.032*s],arm+[.117,-.24,-.067*s],.036,4)
  limb(arm,elbow,.079,coat);limb(elbow,hand,.067,coat);ball(hand,[.058,.072,.062],4)
  if s==1 and solo:limb(hand,np.array(pole),.011,4)
 return pieces,head+[.177,.043,0],hip
from cameras import views
def frame(i,t,d,walk=True):
 a,b,f,count=views[i]
 u=t/d;e=np.array(a)*(1-u)+np.array(b)*u
 aim=np.array([.39*(t-d*.5),.73 if i!=2 else 1.08,0])
 look=unit(aim-e);side=unit(np.cross(look,[0,1,0]))
 prog['cam'].write(np.array([side,np.cross(side,look),look],'f'))
 prog['eye']=e;prog['f']=f
 prog['night']=int(i in [1,4,5,6]);prog['solo']=int(count==1)
 prog['clock']=t+i*7
 pieces=[];heads=np.full((3,3),-100,'f');hips=heads.copy()
 for j in range(count):
  dt=(t-.5*d) if walk else 0
  stride=1.04-.07*j
  cycle=dt*(.74+.043*j)+(i*.17+j*.11)%1
  x=(1-j)*(3.84 if i in [7,8] else 3.06) if count>1 else 0
  z=([1.68,-1.75,.16] if i in [7,8] else [.44,-.55,.16])[j]
  arr,heads[j],hips[j]=body(x+stride*cycle,z,cycle+j*.24,stride,count==1)
  pieces+=arr
 prog['head'].write(heads);prog['hip'].write(hips)
 base,orient,k=map(np.array,zip(*pieces))
 xyz=sphere@orient+base[:,None,:]
 normals=unit(sphere@np.linalg.inv(orient).transpose(0,2,1))
 actors=geo(make(xyz,normals,k[:,None]),(indices+np.arange(len(k))[:,None]*len(sphere)).ravel())
 fb.clear(*((.084,.163,.22) if i in [1,4,5,6] else (.78,.705,.58) if count==1 else (.63,.68,.7)))
 for obj in [cube,*scene,actors]:obj.render()
 actors.index_buffer.release()
 for vbo in actors._content:vbo[0].release()
 actors.release()
 return fb.read(components=3,alignment=1)
for c in cuts:
 if not c['src'].startswith('W'):continue
 i=int(c['src'][1:]);d=c['frames']/24
 variant=i if i<7 else 7
 grade=[0,.064,.18,.049,.123,-.065,-.087,.121,.121][i]
 scene=setpiece()
 if sys.argv[2]=='preview':
  for j,t in enumerate([0,d*.5,d-1/24]):
   Image.frombytes('RGB',(w,h),frame(i,t,d)).save(root/f'w{i}{j}.jpg',quality=95)
 elif sys.argv[2]=='test':
  if i not in [4,7]:continue
  a,b,a2=[frame(i,d*.8,d,walk=on) for on in [True,False,True]]
  assert a==a2 and a!=b
  print(i,np.mean(np.frombuffer(a,'u1')!=np.frombuffer(b,'u1')))
  for x,name in [(a,'on'),(b,'off')]:Image.frombytes('RGB',(w,h),x).save('review/'+str(i)+name+'.webp',quality=92)
 elif len(sys.argv)==3 or str(i) in sys.argv[3:]:
  enc=subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','960x480','-r','24','-i','-','-c:v','libx264','-threads','2','-preset','ultrafast','-crf','13','-pix_fmt','yuv420p','-vf','scale=out_color_matrix=bt709','-colorspace','bt709',str(root/f'W{i}.mp4')],stdin=subprocess.PIPE)
  for j in range(c['frames']):enc.stdin.write(frame(i,(j+.5)/24,d))
  enc.stdin.close();assert enc.wait()==0;print('rendered',i,flush=True)
