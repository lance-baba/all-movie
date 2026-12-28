"""Blender 4.3 scene blocking copy with two packed language layers."""
import os,sys,math,bpy
from pathlib import Path
import numpy as np
from mathutils import Vector
base=Path(os.environ['D'])/'interchange'
key=sys.argv[-1]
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
stage=group('01 · Set 场地')
actors={n:group('02 · '+n) for n in ['Mira','Zhou']}
props=group('03 · Props 道具')
labels=[group('04 · 中文'),group('05 · English')]
labels[1].hide_render=labels[1].hide_viewport=True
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
roots={}
origins={'stack':[(.358,.12),(-.385,-.095)],'loaded':[(0,.067)],'gift':[(.46,-.034),(-.294,.024)],'big':[(.604,.102),(-.227,-.134)],'single':[(.225,-.124),(-.392,.111)]}
use={'stack':[2,3],'loaded':[4],'gift':[5,6,7],'big':[8,9],'single':[10]}[key]
for name,(x,z) in zip(['Mira','Zhou'],origins[key]):
 root=roots[name]=put(actors[name],name+' · origin')
 root.empty_display_size=.05
 root.location=vec((x,0,z))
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
 mesh.from_pydata((verts-center).tolist(),[],faces.tolist())
 mesh.update()
 cols=mesh.color_attributes.new(name="Pigment",type='FLOAT_COLOR',domain='CORNER')
 cols.data.foreach_set('color',np.column_stack((colors,np.ones(len(colors),'f'))).reshape(-1))
 index=np.zeros(len(k),np.int32)
 for i,(value,slot) in enumerate([(0,'Diffuse'),(5,'Metal'),(7,'Glass'),(12,'Lamp')]):
  mesh.materials.append(material(slot))
  index[k==value]=i
 mesh.polygons.foreach_set('material_index',index)
 assert len(mesh.polygons)==len(faces)
 for n,root in roots.items():
  if name.startswith(n):
   obj.parent=root;obj.location-=root.location
 return obj
def sign(name,i,pair,index):
 c=labels[index]
 word=int(pair[0,12])-60
 if index and word<30:word+=10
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
   for idx in [0,1]:sign(name,i,seq[i:i+2],idx)
  continue
 target=props if name in ('Parcel','Cart','Oranges','Orange','Flatbed','Stack','Parked') else actors.get(name.replace('Head',''),stage)
 obj=piece(name+('Glass' if k=='1' else ''),target,seq)
c=(path/'cameras.txt').read_text().splitlines()
sun=put(cameras,'Sun',bpy.data.lights.new('Sun','SUN'))
sun.data.energy=3.65
sun.data.angle=.028
sun.rotation_euler=(-vec(list(map(float,c[0].split())))).to_track_quat('-Z','Y').to_euler()
names=['Wide 2x1','Reverse 2x1','Lost','Offer','Loaded','Gift','Zhou','Mira','Tiny','Flatbed','Orange']
for i,line in enumerate(c[1:]):
 if i>1 and i not in use:continue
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
 if i==use[0]:scene.camera=obj
for area in bpy.context.screen.areas:
 if area.type=='VIEW_3D':
  space=area.spaces.active
  space.shading.color_type='VERTEX'
  space.shading.light='STUDIO'
  space.overlay.show_overlays=False
  space.region_3d.view_perspective='CAMERA'
note=bpy.data.texts.new('Start here · 使用说明')
note.write('米制排戏副本。两人按各自集合的 origin 移动。手中物件和小车独立。切换招牌时同时切换两个语言集合的视口与渲染。0、1 号相机用 2 比 1，其他用 9 比 16。无贴图依赖，无骨骼。成图光效以原项目为准。\nMetric blocking scene. Move the actors using their origins. Props are independent. Switch both render and viewport visibility of the lettering collections. Cameras 00 and 01 use 2:1, others use 9:16. Static poses. The original renderer supplies the final look.')
bpy.ops.wm.save_as_mainfile(filepath=str(base/(key+'.blend')),compress=True)
