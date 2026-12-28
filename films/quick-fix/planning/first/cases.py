import bpy as b, math, os, sys
from mathutils import Vector
b.ops.wm.read_factory_settings(use_empty=True)
s=b.context.scene
s.render.engine='CYCLES'
s.cycles.samples=7
s.cycles.use_denoising=False
s.cycles.max_bounces=2
s.cycles.use_adaptive_sampling=False
s.render.film_transparent=True
s.render.resolution_x=720;s.render.resolution_y=1280
s.render.resolution_percentage=100
s.render.image_settings.file_format='PNG'
s.render.image_settings.color_mode='RGBA'
s.render.use_persistent_data=True
s.render.use_border=True
s.render.use_crop_to_border=True
s.render.border_min_y=.11;s.render.border_max_y=.72
s.world=b.data.worlds.new("Ambient")
s.world.color=(.21,.22,.26)
s.view_settings.view_transform='AgX'
s.view_settings.look='AgX - Medium High Contrast'
def face(o,target):
 o.rotation_euler=(Vector(target)-o.location).to_track_quat('-Z','Y').to_euler()
b.ops.object.camera_add(location=(0,-142,92.6))
s.camera=c=b.context.object
c.rotation_euler=(math.pi/2-math.atan(.36),0,0)
c.data.lens=1440*36/1672;c.data.sensor_fit='VERTICAL';c.data.sensor_height=36
c.data.clip_end=1000
def light(p,t,size,w,h,rgb):
 b.ops.object.light_add(type='AREA',location=p)
 a=b.context.object;face(a,t);a.data.shape='RECTANGLE';a.data.size=size;a.data.size_y=h;a.data.energy=w;a.data.color=rgb
light((-78,-52,113),(0,16,10),58,310000,95,(1,.79,.56))
light((46,-80,87),(0,15,23),95,122000,62,(.74,.86,1))
light((-15,80,95),(0,25,30),120,68000,14,(1,.87,.76))
light((102,10,40),(0,15,20),9,25000,80,(.71,.85,1))
def material(name,rgb,rough=.29,metal=.17):
 m=b.data.materials.new(name);m.use_nodes=True
 p=m.node_tree.nodes['Principled BSDF']
 p.inputs['Base Color'].default_value=(*rgb,1)
 p.inputs['Roughness'].default_value=rough;p.inputs['Metallic'].default_value=metal
 return m
black=material('rubber',(.012,.011,.014),.46,.02)
edge=material('polymer',(.031,.029,.028),.29,.31)
silver=material('nickel',(.31,.31,.28),.24,.88)
rubber=material('tread',(.009,.008,.008),.67,.01)
shell=material('ribbed shell',(.49,.03,.03))
b.ops.object.empty_add();root=b.context.object
def finish(m,r):
 o=b.context.object;o.parent=root;o.data.materials.append(m)
 for f in o.data.polygons:f.use_smooth=True
 if r:
  a=o.modifiers.new('edge','BEVEL');a.width=r;a.segments=6 if r>1 else 3
 o.modifiers.new('normal','WEIGHTED_NORMAL')
 return o
def box(p,size,r,m):
 b.ops.mesh.primitive_cube_add(size=1,location=p)
 o=b.context.object;o.dimensions=size;b.ops.object.transform_apply(location=False,rotation=False,scale=True)
 return finish(m,r)
def wheel(p,r,d,m):
 b.ops.mesh.primitive_cylinder_add(vertices=40,radius=r,depth=d,location=p,rotation=(math.pi/2,0,0))
 return finish(m,.14)
box((3,0,23),(70,25.2,45.6),4.1,shell)
box((3,0,23),(70.25,1.6,45.9),.7,black)
box((3,0,23),(70.4,.34,46.05),.15,edge)
for i in range(11):
 box((3,-12.36,4.5+i*3.7),(60,.98,1.72),.484,shell)
for sign in [-1,1]:
 for y in [-8.8,8.8]:
  z=23+sign*18.25
  box((-31.35,y,z),(4.9,6.5,7.1),1.8,black)
  box((-34.1,y,z),(5.5,3.1,3.7),1.3,edge)
  for h in [-1.48,1.48]:
   wheel((-36.3,y+h,z),2.67,1.75,rubber)
   wheel((-36.3,y+h-.81,z),1.98,.31,edge)
   wheel((-36.3,y+h-.95,z),.73,.22,black)
   wheel((-36.3,y+h-1.04,z),.29,.17,silver)
 for y in [-8,8]:
  box((3+22*sign,y,.4),(5,3.6,.8),.36,black)
 box((3+sign*8.3,0,46.1),(4.9,3.6,1.55),.67,black)
 box((3+sign*7.8,0,46.7),(1.85,2.94,1.5),.5,edge)
box((3,0,47.25),(16,2.9,1.4),.65,black)
for x in [32.5,33.7]:
 box((x,-1.1,46.3),(1,4,.42),.19,silver)
cols=[(.45,.022,.024),(.027,.099,.24),(.93,.46,.018)]
def render(col,y,z=0):
 path=os.path.abspath('layers/%d_%03d.png'%(col,y))
 if os.path.exists(path):return
 root.location=(0,y,z)
 shell.node_tree.nodes['Principled BSDF'].inputs['Base Color'].default_value=(*cols[col],1)
 s.render.filepath=path
 b.ops.render.render(write_still=True)
for i,y in enumerate([70,42,14]):render(i,y)
if 'all' in sys.argv:
 sys.path.insert(0,os.getcwd())
 from motion import path,moves
 for k in moves:
  for i,y in reversed(path(k)):
   s.cycles.samples=9 if y==70 else 4
   render(i,y,max(0,14-y)*.21)
