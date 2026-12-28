"""Blender 4.3 scene blocking copy with packed English lettering."""
import os,sys,math,bpy
from pathlib import Path
import numpy as np
from mathutils import Vector
base=Path(os.environ['D'])/'interchange'
key=sys.argv[-1]
bpy.context.preferences.filepaths.save_version=0
path=base/key
bpy.ops.wm.read_factory_settings(use_empty=True)
scene=bpy.context.scene
scene.name=key
scene.unit_settings.system='METRIC'
scene.unit_settings.scale_length=1
scene.render.resolution_x=1080
scene.render.resolution_y=1920
scene.render.resolution_percentage=100
scene.world=bpy.data.worlds.new('Day')
scene.world.color=(.55,.63,.68)
scene.render.engine='CYCLES'
scene.cycles.samples=8
scene.cycles.use_denoising=False
scene.view_settings.view_transform='AgX'
def vec(x):return Vector((x[0],-x[2],x[1]))
def group(name):
 c=bpy.data.collections.new(name);scene.collection.children.link(c);return c
stage=group('01 · Set')
actors=group('02 · Cast')
props=group('03 · Props')
labels=[group('04 · Signs')]
cameras=group('06 · Camera')
def put(c,name,data=None):
 o=bpy.data.objects.new(name,data)
 c.objects.link(o)
 return o
mats={}
def material(name,color=(1,1,1),word=None):
 if name in mats:return mats[name]
 m=mats[name]=bpy.data.materials.new(name)
 m.use_nodes=True
 tree=m.node_tree
 shader=tree.nodes.get('Principled BSDF')
 inp=shader.inputs
 if word is None:
  attr=tree.nodes.new('ShaderNodeVertexColor')
  attr.layer_name='Pigment'
  attr.location=(-350,300)
  tree.links.new(attr.outputs['Color'],inp['Base Color'])
  inp['Roughness'].default_value=.69
  if name=='Glass':
   inp['Alpha'].default_value=.22
   inp['Roughness'].default_value=.072
   m.diffuse_color=(.19,.52,.6,.25)
  if name=='Metal':
   inp['Metallic'].default_value=.55
   inp['Roughness'].default_value=.35
  if name=='Lamp':
   tree.links.new(attr.outputs['Color'],inp['Emission Color'])
   inp['Emission Strength'].default_value=1.5
 else:
  im=bpy.data.images.load(str(base/('word%d.png'%word)),check_existing=True)
  im.pack()
  tex=tree.nodes.new('ShaderNodeTexImage')
  tex.image=im
  tex.location=(-350,300)
  tree.links.new(tex.outputs['Alpha'],inp['Alpha'])
  inp['Base Color'].default_value=(*color,1)
  m.diffuse_color=(*color,1)
 return m
def piece(name,target,seq):
 pts=seq[:,:9].reshape(-1,3)[:,[0,2,1]].copy()
 pts[:,1]*=-1
 assert np.isfinite(pts).all()
 verts,faces=np.unique(pts,return_inverse=True,axis=0)
 faces=faces.reshape(-1,3)
 valid=(faces[:,0]!=faces[:,1])&(faces[:,1]!=faces[:,2])&(faces[:,2]!=faces[:,0])
 faces=faces[valid]
 colors=np.repeat(np.minimum(seq[valid,9:12],1),3,0)
 k=seq[valid,12]
 center=(verts.min(0)+verts.max(0))*.5
 if not name.endswith('Head'):center[2]=min(verts[:,2])
 obj=put(target,name,bpy.data.meshes.new(name))
 obj.location=center.tolist()
 mesh=obj.data
 mesh.vertices.add(len(verts))
 mesh.vertices.foreach_set("co",np.ascontiguousarray(verts-center,dtype=np.float32).ravel())
 mesh.loops.add(3*len(faces))
 mesh.loops.foreach_set("vertex_index",np.ascontiguousarray(faces,dtype=np.int32).ravel())
 mesh.polygons.add(len(faces))
 mesh.polygons.foreach_set("loop_start",np.arange(len(faces),dtype=np.int32)*3)
 mesh.update(calc_edges=True)
 cols=mesh.color_attributes.new(name="Pigment",type='FLOAT_COLOR',domain='CORNER')
 cols.data.foreach_set('color',np.column_stack((colors,np.ones(len(colors),'f'))).reshape(-1))
 index=np.zeros(len(k),np.int32)
 for i,(value,slot) in enumerate([(0,'Diffuse'),(5,'Metal'),(7,'Glass'),(12,'Lamp')]):
  mesh.materials.append(material(slot))
  index[k==value]=i
 mesh.polygons.foreach_set('material_index',index)
 assert len(mesh.polygons)==len(faces)
 return obj
def sign(name,i,pair,index):
 c=labels[index]
 word=int(pair[0,12])-60

 o=put(c,name+' · '+str(i),bpy.data.meshes.new('Letters'))
 v=pair[:,:9].reshape(-1,3)
 o.location=vec(v.mean(0))
 o.data.from_pydata([vec(v[k])-o.location for k in (0,1,2,4)],[],[(0,1,2,3)])
 layer=o.data.uv_layers.new()
 for d,uv in zip(layer.data,[(0,0),(1,0),(1,1),(0,1)]):d.uv=uv
 rgb=tuple(pair[0,9:12])
 o.data.materials.append(material('Sign %d'%word,rgb,word))
for f in sorted(path.glob('*.bin')):
 name,k=f.stem.split('-')
 seq=np.fromfile(f,'<f').reshape(-1,13)
 if k=='2':
  for i in range(0,len(seq),2):
   sign(name,i,seq[i:i+2],0)
  continue
 target=stage if name=='Location' else actors if name in ['Actor A','Actor B','Mira','Zhou'] else props
 obj=piece(name+('Glass' if k=='1' else ''),target,seq)
for sign in labels[0].objects:
 prefix=sign.name.split(' · ')[0]
 if prefix in props.objects:
  world=sign.matrix_basis.copy()
  root=props.objects[prefix]
  sign.parent=root
  sign.matrix_basis=root.matrix_basis.inverted() @ world
c=(path/'cameras.txt').read_text().splitlines()
sun=put(cameras,'Sun',bpy.data.lights.new('Sun','SUN'))
sun.data.energy=3.65
for j,(x,z,h,r,power) in enumerate({
 'school':[(-1.85,-.46,2.78,2.8,124),(.94,1.24,2.75,2.5,85)],
 'mall':[(-1.93,.48,3.04,2.6,78),(1.85,-1,3.18,2.6,74)],
 'depot':[(-1.78,.47,2.53,1.82,86),(1.06,0,2.65,2.18,80)],
 'fruit':[(-1.85,.4,2.2,1.1,22),(1.8,.4,2.2,1.1,22)]
}.get(key,[])):
 a=put(cameras,'Work light '+str(j+1),bpy.data.lights.new('Room fill','AREA'))
 a.location=vec((x,h,z))
 a.data.energy=power
 a.data.size=r
 a.data.color=(1,.944,.834)
sun.data.angle=.028
sun.rotation_euler=(-vec(list(map(float,c[0].split())))).to_track_quat('-Z','Y').to_euler()
names=['Wide 2x1','Reverse 2x1','Detail 9x16']
for i,line in enumerate(c[1:]):

 data=list(map(float,line.split()))
 obj=put(cameras,'%02d '%i+names[i],bpy.data.cameras.new(names[i]))
 obj.location=vec(data[1:4])
 diff=vec(data[4:7])-obj.location
 obj.rotation_euler=diff.to_track_quat('-Z','Y').to_euler()
 obj.data.sensor_fit='HORIZONTAL'
 obj.data.angle=math.radians(data[7])
 obj.data.display_size=.09
 obj.data.clip_start=.008
 obj.data.dof.focus_distance=diff.length
 if i==2:scene.camera=obj
for area in bpy.context.screen.areas:
 if area.type=='VIEW_3D':
  space=area.spaces.active
  space.shading.color_type='VERTEX'
  space.shading.show_shadows=True
  space.shading.show_cavity=True
  space.shading.light='STUDIO'
  space.overlay.show_overlays=False
  space.region_3d.view_perspective='CAMERA'
note=bpy.data.texts.new('Start here')
note.write('Sunny Street • Signs of Life. Use Props for individual dressing objects. Hide Cast for an empty location. Use Signs for English lettering in rendered views. 02 is the detail view. Set output to 1920 × 960 for cameras 00 and 01. Static metric staging copy. Lighting, sky, water and procedural surface treatment rely on the source renderer.')
bpy.ops.wm.save_as_mainfile(filepath=str(base/(key+'.blend')),compress=True)
