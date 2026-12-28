import bpy,os,numpy as np
from pathlib import Path
p=Path(bpy.data.filepath)
s=bpy.context.scene
cams=[o for o in s.objects if o.type=='CAMERA']
spec={'stack':(2,2,{'Cart','Stack','Parked'}),'loaded':(4,1,{'Cart','Stack'}),'gift':(5,4,{'Cart','Oranges'}),'big':(8,2,{'Parcel','Flatbed'}),'single':(10,1,{'Orange','Flatbed'})}
n,count,props=spec[p.stem]
assert len(cams)==count+2 and s.camera.name.startswith('%02d'%n)
assert props==set(bpy.data.collections['03 · Props'].objects.keys())
for name in (['Mira'] if p.stem=='loaded' else ['Mira','Zhou']):
 assert s.objects[name].parent==s.objects[name+'Head'].parent==s.objects[name+' · origin']
signs=bpy.data.collections['04 · Signs']
assert not signs.hide_render and len(signs.objects)==(7 if p.stem in ['gift','single'] else 24)
assert all(all(ord(c)<0x3400 for c in obj.name) for obj in s.objects)
assert all(im.packed_file for im in bpy.data.images if im.source=='FILE')
for obj in s.objects:
 if obj.type=='MESH':
  assert len(obj.data.polygons)
  pos=np.empty(3*len(obj.data.vertices),np.float32)
  obj.data.vertices.foreach_get('co',pos)
  assert np.isfinite(pos).all()
s.render.resolution_percentage=25
s.cycles.samples=3
s.cycles.use_denoising=False
s.render.filepath=str(p.with_suffix('.png'))
s.render.image_settings.file_format='PNG'
bpy.ops.render.render(write_still=True)
print('PASS',p.stem,len(cams),props,len(signs.objects),'English signs. Packed images and coordinates checked.')
