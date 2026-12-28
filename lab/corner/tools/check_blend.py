import bpy,os,numpy as np
from pathlib import Path
p=Path(bpy.data.filepath)
s=bpy.context.scene
cams=[o for o in s.objects if o.type=='CAMERA']
assert len(cams)==8 and s.camera.name.startswith('02')
assert {'Zhou','Mira','MiraHead','ZhouHead','Cart',('Parcel' if p.stem=='parcel' else 'Oranges')}<=set(s.objects.keys())
for name in ['Mira','Zhou']:
 assert s.objects[name].parent==s.objects[name+'Head'].parent==s.objects[name+' · origin']
cn=bpy.data.collections['04 · 中文']
en=bpy.data.collections['05 · English']
assert not cn.hide_render and en.hide_render and len(cn.objects)==len(en.objects)==7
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
print('PASS',p.stem,'8 cameras, 2 actors, 2 props, 7 sign pairs. Packed images and coordinates checked.')
