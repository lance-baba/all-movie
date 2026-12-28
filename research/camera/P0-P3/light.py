from metrics import *
a=nx('c',[354,369,418])
for n,m in a.items():
 for lx,rx,ly,ry in [(208,300,498,548),(208,300,732,782)]:
  patch=m[ly:ry,lx:rx]
  val=patch@[.2126,.7152,.0722]
  print(n,ly, np.round(val.mean(),1),np.round(np.percentile(val,[10,90]),1),np.round(patch.mean(axis=(0,1)),1))
