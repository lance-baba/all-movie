# Export the hard surface parts once in hinge-local coordinates.
exec(open('scene.py').read().split('args=sys.argv')[0])
graph=b.context.evaluated_depsgraph_get()
b.context.view_layer.update()
with open('base.bin','wb') as file:
 for ob in list(s.objects):
  if ob.type!='MESH' or ob in objects:continue
  ev=ob.evaluated_get(graph);me=ev.to_mesh();me.calc_loop_triangles()
  tris=np.empty(len(me.loop_triangles)*3,np.int32);me.loop_triangles.foreach_get('loops',tris)
  xyz=np.empty(3*len(me.vertices),'f');me.vertices.foreach_get('co',xyz)
  indices=np.empty(len(me.loops),np.int32);me.loops.foreach_get('vertex_index',indices)
  nor=np.empty(len(me.corner_normals)*3,'f');me.corner_normals.foreach_get('vector',nor)
  mat=[gold,trim,nylon,silver,teal,cream,navy,red,milk,led].index(ob.data.materials[0])
  group=[None,lid,valve,pump].index(ob.parent)
  rot=np.array(ob.matrix_local)[:3,:3]
  P=xyz.reshape(-1,3)[indices[tris]]@rot.T+np.array(ob.location)
  N=nor.reshape(-1,3)[tris]@rot.T
  np.hstack([P,N,np.tile([mat,group],(len(P),1))]).astype('f').tofile(file)
  ev.to_mesh_clear()
