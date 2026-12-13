from build import *
compile_cpp('probe/reference.cpp','reference')
for i in [4,2,3]:
 print(i,flush=True)
 sp.run([d/'reference',str(i)],cwd=d/'motion'/str(i),check=True)
