"""Check the actual packaged interchange files against uncompressed hashes."""
import sys, gzip, struct, json, hashlib
from pathlib import Path
import numpy as np

def check(folder):
    def load(kind):
        name='river-dragon-235.'+kind
        body=gzip.decompress((folder/(name+'.gz')).read_bytes())
        match=hashlib.sha256(body).hexdigest()+'  '+name
        if match not in (folder/'README.md').read_text().splitlines():
            raise ValueError('snapshot digest mismatch: '+kind)
        return body
    cage=load('obj').splitlines()
    rows=[line for line in cage if line.startswith(b'v ')]
    faces=[line.split()[1:] for line in cage if line.startswith(b'f ')]
    meta=json.loads((folder/'topology.json').read_text())
    if len(rows)!=meta['vertices'] or sum(len(f)-2 for f in faces)!=meta['triangles']:
        raise ValueError('wrong cage counts')
    if {int(i) for face in faces for i in face}!=set(range(1,len(rows)+1)):
        raise ValueError('wrong index range')
    data=load('glb')
    magic,v,total,size,tag=struct.unpack_from('<4sIII4s',data)
    if (magic,v,total,tag)!=(b'glTF',2,len(data),b'JSON'):
        raise ValueError('bad GLB header')
    spec=json.loads(data[20:20+size])
    n=spec['accessors'][0]['count']
    if n%3 or len(data)!=28+size+28*n or struct.unpack_from('<I4s',data,20+size)!=(28*n,b'BIN\0'):
        raise ValueError('bad GLB length')
    pos,norm=np.frombuffer(data,'<f4',6*n,28+size).reshape(2,n,3)
    if not np.isfinite(pos).all() or not np.allclose(np.linalg.norm(norm,axis=1),1,atol=1e-5):
        raise ValueError('invalid attributes')
    print('snapshot triangles',n//3,'skin vertices',len(rows))
if __name__=='__main__':check(Path(sys.argv[1]))
