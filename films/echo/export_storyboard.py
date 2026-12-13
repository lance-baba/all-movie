"""Generate just the shots required for the static review cut, then stage both players."""
from build import build
from shoot import run
from package import assemble
if __name__=='__main__':
 build()
 takes={1000:[3,7,10,12,19,20,21,22,23,25,26,27,28,29,33,38,1.45,7.11,7.96,19.05,29.82],
        896:[30,31,30.24]}
 takes[960]=[k for k in range(1,39) if all(k not in v for v in takes.values())]+[1.13,8.08,17.02,36.05]
 for size,ids in takes.items():run(size,list(map(float,ids)))
 assemble()
