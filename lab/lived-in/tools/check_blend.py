import bpy,os,numpy as np
from pathlib import Path
p=Path(bpy.data.filepath)
s=bpy.context.scene
cams=[o for o in s.objects if o.type=='CAMERA']
name={'school':'Red backpack','mall':'Book cart','sea':'Sandcastle','dunes':'Route sketch','snow':'Mittens','depot':'Tape dispenser','stop':'Bicycle','fruit':'Large basket'}[p.stem]
assert len(cams)==3 and s.camera.name.startswith('02')
assert name in bpy.data.collections['03 · Props'].objects
assert 1<=len(bpy.data.collections['02 · Cast'].objects)<=2
assert all(all(ord(c)<0x3400 for c in obj.name) for obj in s.objects)
assert all(im.packed_file for im in bpy.data.images if im.source=='FILE')
for obj in s.objects:
 if obj.type=='MESH':
  assert len(obj.data.polygons)
  pos=np.empty(3*len(obj.data.vertices),np.float32)
  obj.data.vertices.foreach_get('co',pos)
  assert np.isfinite(pos).all()
  if not obj.data.uv_layers:
   assert obj.data.color_attributes.get('Pigment')
  elif obj.parent:assert obj.parent.name in bpy.data.collections['03 · Props'].objects
s.render.resolution_percentage=20
s.cycles.samples=5
s.cycles.use_denoising=False
s.render.filepath=str(p.with_suffix('.png'))
s.render.image_settings.file_format='PNG'
bpy.ops.render.render(write_still=True)
print('PASS',p.stem,len(cams),'cameras',len(bpy.data.collections['03 · Props'].objects),'props')
