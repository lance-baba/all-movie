# Run with Blender 4.3. Units: decimeters. Front of shell is sectioned.
import bpy as b, numpy as np, math, os, sys
from mathutils import Vector
from math import pi
b.ops.wm.read_factory_settings(use_empty=True)
s=b.context.scene
s.render.engine='CYCLES';s.cycles.samples=4;s.cycles.max_bounces=3;s.cycles.transparent_max_bounces=6
s.cycles.use_denoising=False
s.render.resolution_x=540;s.render.resolution_y=960;s.render.resolution_percentage=100
s.render.image_settings.file_format='PNG';s.render.image_settings.compression=12
s.world=b.data.worlds.new("Sky");s.world.color=(.24,.28,.32)
s.view_settings.view_transform='AgX';s.view_settings.look='AgX - Medium High Contrast'
def mat(name,c,r=.38,m=0):
 a=b.data.materials.new(name);a.use_nodes=True
 p=a.node_tree.nodes.get('Principled BSDF')
 p.inputs['Base Color'].default_value=(*c,1);p.inputs['Roughness'].default_value=r;p.inputs['Metallic'].default_value=m
 return a
def crinkle(a,scale,strength,dist):
 nt=a.node_tree;p=nt.nodes.get('Principled BSDF')
 n=nt.nodes.new('ShaderNodeTexNoise');n.inputs['Scale'].default_value=scale;n.inputs['Detail'].default_value=3.4
 bump=nt.nodes.new('ShaderNodeBump');bump.inputs['Strength'].default_value=strength;bump.inputs['Distance'].default_value=dist
 nt.links.new(n.outputs[0],bump.inputs['Height']);nt.links.new(bump.outputs[0],p.inputs['Normal'])
gold=mat('sunflower',(1,.48,.006),.27,.09)
trim=mat('rubber',(.019,.013,.012),.44)
nylon=mat('lining',(.054,.048,.042),.75)
silver=mat('alloy',(.52,.51,.5),.26,.86)
teal=mat('teal',(.049,.21,.21),.81)
cream=mat('oatmeal',(.91,.64,.38),.86);crinkle(cream,130,.55,.04)
navy=mat('denim',(.018,.035,.082),.78);crinkle(navy,105,.33,.03)
red=mat('down',(.69,.021,.008),.41);crinkle(red,56,.20,.024)
milk=mat('white',(.97,.93,.83),.29)
led=mat('on',(.01,.21,.99))
p=led.node_tree.nodes.get('Principled BSDF');p.inputs['Emission Color'].default_value=(.01,.29,1,1);p.inputs['Emission Strength'].default_value=7
film=mat('polyethylene',(.89,.97,1),.135,.94)
nt=film.node_tree
mix=nt.nodes.new('ShaderNodeMixShader');tr=nt.nodes.new('ShaderNodeBsdfTransparent')
f=nt.nodes.new('ShaderNodeFresnel');f.inputs[0].default_value=1.45
nt.links.new(f.outputs[0],mix.inputs[0]);nt.links.new(tr.outputs[0],mix.inputs[1]);nt.links.new(nt.nodes.get('Principled BSDF').outputs[0],mix.inputs[2]);nt.links.new(mix.outputs[0],nt.nodes.get('Material Output').inputs[0])
crinkle(film,22,.32,.055)
def empty(name,loc):
 o=b.data.objects.new(name,None);s.collection.objects.link(o);o.location=loc;return o
def finish(a,r,parent):
 o=b.context.object;o.data.materials.append(a)
 if r:
  m=o.modifiers.new('round','BEVEL');m.width=r;m.segments=5;m.harden_normals=True
  o.modifiers.new('normal','WEIGHTED_NORMAL')
 if parent:o.parent=parent
 return o
def box(loc,d,a,r=.05,parent=None):
 b.ops.mesh.primitive_cube_add(size=1,location=loc)
 o=b.context.object
 for v in o.data.vertices:v.co=tuple(x*y for x,y in zip(v.co,d))
 return finish(a,r,parent)
def cyl(loc,r,h,a,parent=None,axis=0,bev=.016):
 b.ops.mesh.primitive_cylinder_add(vertices=48,radius=r,depth=h,location=loc,rotation=(axis,0,0))
 return finish(a,bev,parent)
def aim(o,target):
 o.rotation_euler=(Vector(target)-o.location).to_track_quat('-Z','Y').to_euler()
def light(loc,energy,size,color,point=(0,0,1),width=None):
 b.ops.object.light_add(type='AREA',location=loc)
 o=b.context.object;aim(o,point);o.data.energy=energy;o.data.size=size;o.data.color=color
 if width:o.data.shape='RECTANGLE';o.data.size_y=width
light((4,-4,8),1150,5,(1,.83,.6))
light((-5,-3,4),440,1,(.78,.9,1),width=5)
light((-2,2,8),1000,4,(1,.8,.59),width=1)
light((0,-6,3),190,3,(1,.9,.8))
box((0,0,-.19),(60,40,.3),teal)
box((0,7,7),(60,.2,17),teal)
# parabolic sweep
verts=[(x,3+3.9*np.sin(t),3.86-3.9*np.cos(t)) for t in np.linspace(0,pi/2,41) for x in (-25,25)]
def mesh(name,vs,fs,a):
 d=b.data.meshes.new(name);d.from_pydata(vs,[],fs);d.update()
 o=b.data.objects.new(name,d);s.collection.objects.link(o);d.materials.append(a)
 for p in d.polygons:p.use_smooth=True
 return o
mesh('sweep',verts,[(i,i+1,i+3,i+2) for i in range(0,80,2)],teal)
# fixed lower case in section
box((0,0,.16),(6.6,4.1,.36),gold,.17)
box((0,0,.345),(6.28,3.92,.09),nylon,.04)
for sign in (-1,1):
 x=sign*3.19
 box((x,0,.8),(.22,4.08,1.34),gold,.10)
 box((x,0,1.455),(.25,4.1,.132),trim,.056)
 box((x,0,1.52),(.22,4.078,.026),silver,.009)
 for y in (-1.45,-.76,-.08,.60,1.28):box((x+sign*.11,y,.74),(.09,.15,1.02),gold,.044)
 box((sign*2.99,-1.94,.79),(.54,.21,1.32),gold,.093)
 box((sign*2.99,-1.94,1.46),(.58,.235,.13),trim,.04)
box((0,1.96,.87),(6.36,.18,1.25),nylon,.08)
# stationary knitwear
for h,z,a in [(.24,.5,navy),(.19,.688,cream),(.18,.84,cream)]:
 box((0,0,z),(5.65,3.55,h),a,.088)
for i in range(112):
 box(((i-55.5)*.047,-1.78,.777),(.037,.032,.237),cream,.015)
lid=empty('hinge',(0,2,1.55))
box((0,-2,.078),(6.60,4.1,.156),trim,.074,lid)
box((0,-2,.74),(6.58,4.07,1.24),gold,.34,lid)
box((0,-2,-.001),(6.19,3.7,.026),nylon,.012,lid)
for j in range(12):box((0,-.37-j*.295,1.35),(6.04,.14,.1),gold,.049,lid)
for x in (-1.06,1.06):box((x,-4.046,.44),(.29,.195,.28),trim,.074,lid)
box((0,-4.17,.44),(2.27,.134,.189),trim,.064,lid)
for j in range(100):
 box(((j-49.5)*.062,-4.052,.083),(.032,.025,.047),silver,.009,lid)
# Vacuum bag and garment are separate procedural shells. Surface coordinates in radians.
def sp(a,e):return np.sign(a)*abs(a)**e
def smooth(q):
 q=np.clip(q,0,1);return q*q*(3-2*q)
def vertex(t,bag):
 u,v=np.meshgrid(np.linspace(0,2*pi,224,endpoint=False),np.linspace(-pi/2,pi/2,97))
 # Balanced tessellation near the middle of each panel
 x=np.cos(u)*np.cos(v)
 x=.24*x+.76*sp(x,.47 if bag else .54)
 y=sp(np.sin(u)*np.cos(v),.32 if bag else .42)
 t=np.clip(t+t*(1-t)*(.36*x+.12*np.cos(8*x+1.3*y)-.20*y),0,1)
 z=sp(np.sin(v),.50 if bag else .62)
 phase=x*3.5+y*.021+.036*np.sin(y*6+x*7)
 seam=np.abs(np.cos(phase*pi))
 ripple=np.sin(39*x+6*np.sin(3*y+z)+12*z)*np.sin(31*y+x*8+3*np.sin(8*z))
 h=2.42-2.09*t
 offset=np.sin(5*x+3*y)*.04+np.sin(9*y+2*x)*.035
 swell=(1-t)*(offset-.135*x*x-.08*y*y)
 dent=(.305-.24*t)*(1-seam**.43)
 if bag:
  dent*=.61
  h+=.055
  offset2=(.014+t*.015)*ripple
 else:offset2=.009*ripple
 y*=1.704+(.063 if bag else 0)-dent*.87+offset2
 x*=2.82+(.058 if bag else 0)-.065*t+offset2
 z=.936+(.5+.5*z)*(h+swell-dent+offset2)
 return np.stack([x,y,z],axis=2).reshape(-1,3)
faces=[(i*224+j,i*224+(j+1)%224,(i+1)*224+(j+1)%224,(i+1)*224+j) for i in range(96) for j in range(224)]
objects=[mesh('bag' if k else 'down',vertex(0,k).tolist(),faces,a) for k,a in enumerate([red,film])]
valve=empty('valve',(.77,-.35,0))
cyl((0,0,0),.407,.082,milk,valve)
cyl((0,0,.053),.31,.09,milk,valve)
cyl((0,0,.1),.22,.01,nylon,valve)
pump=empty('motor',(0,0,0));pump.parent=valve
cyl((0,0,.19),.262,.19,milk,pump)
cyl((0,0,.293),.327,.137,milk,pump)
cyl((0,0,.365),.375,.046,nylon,pump)
cyl((0,0,.92),.392,1.10,milk,pump,bev=.074)
cyl((0,0,1.47),.14,.043,milk,pump)
cyl((0,-.391,1.238),.037,.018,led,pump,pi/2)
for j in range(21):
 q=j*pi*2/21
 cyl((.261*np.cos(q),.261*np.sin(q),.172),.012,.076,trim,pump)
b.ops.object.camera_add(location=(2.58,-15.75,6.26))
cam=b.context.object;s.camera=cam;cam.data.lens=40
aim(cam,(0,0,2.13))
def render(i):
 t=float(smooth((i-4)/79))**.79
 for k,o in enumerate(objects):
  o.data.vertices.foreach_set('co',vertex(t,k).astype('f').ravel());o.data.update()
 valve.location.z=3.407-2.05*t
 pump.location.z=8*float(smooth((i-96)/17))
 pump.location.x=2*float(smooth((i-99)/16))
 lid.rotation_euler.x=-math.radians(111)*(1-float(smooth((i-115)/24)))
 s.render.filepath=os.path.abspath('frames/%03d.png'%i)
 b.ops.render.render(write_still=True)
args=sys.argv[sys.argv.index('--')+1:]
if 'draft' in args:
 s.render.resolution_percentage=70
 args.remove('draft')
for i in args:render(int(i))
