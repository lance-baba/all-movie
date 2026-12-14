from pathlib import Path as P
import subprocess as sp,sys,bisect,collections
root=P(sys.argv[1]).resolve()
out=P(sys.argv[2]).resolve()
sp.run(['g++','-c','-O2','profile.cpp','-o',out/'profile.o'],check=True)
sp.run(['g++','-w','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp','-I.','-I'+str(root),'-I../../lib/cinema','-I../daylight','main.cpp',out/'profile.o','-l:libembree4.so.4','-o',out/'profile'],cwd='../haiyan-motion',check=True)
sym={}
for line in sp.check_output(['nm','-nC',out/'profile'],text=True).splitlines():
    if any(kind in line for kind in (' T ',' t ',' W ')):
        n,_,name=line.split(maxsplit=2)
        sym[int(n,16)]=name.split('(')[0]
keys=sorted(sym)
data=sp.check_output([out/'profile','5','896','7',out/'sample.ppm','0','0',str(55/71)],cwd=root/'5',text=True)
counts=collections.Counter()
for line in data.splitlines():
    a,n=line.split()
    pc=int(a,16)
    name='shared libraries' if pc==65535*16 else sym[keys[bisect.bisect_right(keys,pc)-1]]
    counts[name]+=int(n)
print(counts.most_common(15))
