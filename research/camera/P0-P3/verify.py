from metrics import *
import numpy as np
K=nx('k',range(126,182))|nx('k',range(218,259))
for r in [(126,182),(218,259)]:
 bits=[]
 for i in range(*r):
  M=K[i];R,G,B=np.moveaxis(M,2,0).astype(int)
  YY=((R>165)&(G>165)&(B<154)&(R-B>54)&(G-B>48)&(np.abs(G-R)<65))
  V=YY[428:805,232:615] if i<182 else YY[842:1075,424:656]
  bits.append(int(V.sum()))
 print(r,bits)
